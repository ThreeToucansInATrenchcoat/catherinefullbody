// Texture uploads (nvn_pipeline.h): guest pool memory into the host image, untiled, widened where the host stores a
// format wider than NVN does, and checked against what the copies read (docs/nvn/DEBUG.md #50).
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <set>
#include <vector>

#include "nvn_astc.h"
#include "C:/catherine/recomp/Source/native-renderer/image_format_fallback.h"
#include "C:/catherine/recomp/Source/platform/error_log.h"
#include "nvn_pipeline.h"
#include "nvn_tiling.h"
#include "nvn_controller_art.h"
#include "platform.h"
#include "C:/catherine/native-gpu-experiment/Source/shadow_quality.h"
#include "C:/catherine/recomp/Source/native-renderer/screen_effect_quality.h"
#include "C:/catherine/recomp/Source/native-renderer/nightmare_distortion_filter.h"

namespace nx::nvn {

using namespace nx::vk;

namespace {

// R11G11B10F (NVN 0x3f) is stored as RGBA16F (nvn_format.cpp). Its channels are unsigned floats with half's 5-bit
// exponent and bias 15, and 6 (R, G) or 5 (B) mantissa bits: each is a half with the low mantissa bits zero and no
// sign, so shifting it into place is exact (Inf and NaN included). Alpha is 1. Copying the 4-byte texels as they are
// read twice the data: rows side by side, bits reinterpreted, the bottom half from other uploads (the garbage band).
void widen_r11g11b10(const uint8_t* src, uint8_t* dst, uint64_t texels) {
    for (uint64_t k = 0; k < texels; k++) {
        uint32_t v;
        std::memcpy(&v, src + k * 4, 4);
        uint16_t h[4] = {uint16_t((v & 0x7FF) << 4), uint16_t(((v >> 11) & 0x7FF) << 4),
                         uint16_t(((v >> 22) & 0x3FF) << 5), 0x3C00};
        std::memcpy(dst + k * 8, h, 8);
    }
}

// Bytes from `base` to the end of what vkCmdCopyBufferToImage reads for `r`, at `bytes` per bw x bh block.
uint64_t copy_end(const VkBufferImageCopy& r, uint64_t base, uint32_t bw, uint32_t bh, uint32_t bytes) {
    uint64_t row_blocks = ((r.bufferRowLength ? r.bufferRowLength : r.imageExtent.width) + bw - 1) / bw;
    uint64_t image_rows = ((r.bufferImageHeight ? r.bufferImageHeight : r.imageExtent.height) + bh - 1) / bh;
    uint64_t w = (r.imageExtent.width + bw - 1) / bw, h = (r.imageExtent.height + bh - 1) / bh;
    uint64_t slices = uint64_t(r.imageExtent.depth) * r.imageSubresource.layerCount;
    if (!w || !h || !slices) return r.bufferOffset - base;
    return r.bufferOffset - base + ((slices - 1) * image_rows + (h - 1)) * row_blocks * bytes + w * bytes;
}

// The copies read at most `staged` bytes from `base`, counted at the host format's size. A copy past it reads other
// uploads of the submit (or past the buffer): garbage, so the image is cleared instead. NX_NO_UPLOAD_GUARD=1: the old
// way (bisecting).
bool copies_fit(const Texture& t, const VkBufferImageCopy* r, uint32_t n, uint64_t base, uint64_t staged, uint32_t bw,
                uint32_t bh, uint32_t bytes) {
    static const bool off = std::getenv("NX_NO_UPLOAD_GUARD") != nullptr;
    uint64_t need = 0;
    for (uint32_t k = 0; k < n; k++) need = std::max(need, copy_end(r[k], base, bw, bh, bytes));
    if (off || need <= staged) return true;
    static std::set<uint32_t> logged;  // once per format
    if (logged.insert(t.format).second)
        log("nvn/vk: upload short: texture %ux%u format %#x reads %llu bytes, %llu staged: cleared instead", t.width,
            t.height, t.format, (unsigned long long)need, (unsigned long long)staged);
    return false;
}

// ASTC on a GPU without it (nvn_format.cpp): the untiled blocks of every level become RGBA8 texels, and the levels
// are re-laid out for them (each level's layers back to back, 16-byte aligned). Logged every 200 textures: count,
// bytes and CPU time, the cost of the decoder at load.
void decode_astc(uint32_t format, std::vector<uint8_t>& linear, std::vector<LinearLevel>& levels, uint32_t layers,
                 uint32_t bw, uint32_t bh) {
    static uint64_t textures = 0, bytes = 0, ns = 0, invalid = 0;
    const uint64_t t0 = plat::monotonic_ns();
    const bool srgb = format >= 0x87;
    std::vector<LinearLevel> out = levels;
    uint64_t at = 0;
    for (LinearLevel& l : out) {
        l.offset = at;
        l.layer_size = uint64_t(l.width) * l.height * 4;
        l.width_blocks = l.width, l.height_blocks = l.height;
        at += (l.layer_size * layers + 15) & ~15ull;
    }
    std::vector<uint8_t> rgba(at);
    for (size_t k = 0; k < levels.size(); k++)
        if (levels[k].offset + levels[k].layer_size * layers <= linear.size())
            invalid += astc_decode_image(linear.data() + levels[k].offset, levels[k].width, levels[k].height, layers,
                                         bw, bh, srgb, rgba.data() + out[k].offset);
    linear.swap(rgba);
    levels.swap(out);
    const uint64_t spent = plat::monotonic_ns() - t0;
    note_astc_decoded(spent);  // per timing window (nvn_pipeline_cache.cpp)
    bytes += at, ns += spent;
    if (++textures % 200 == 1)
        log("nvn/vk: ASTC decoded on the CPU: %llu textures, %.1f MB, %.0f ms, %llu invalid blocks",
            (unsigned long long)textures, double(bytes) / 1e6, double(ns) / 1e6, (unsigned long long)invalid);
}

// Whether a 1 MB+ upload gets a staging buffer of its own (PHASE4.md U1). In steady state (a course frame stages ~30
// such textures, ~40 MB per second) the ring takes them: a fresh buffer each was an allocation (a kgsl ioctl that
// zero-fills), a page fault per 4 KB of the copy and a free at retire, on the replay thread. A scene load, which
// stages hundreds of MB in one submit, still gets its own buffers: past a quarter of the ring in this submit, or one
// upload over an eighth of it. NX_STAGING_MIN=0: a staging buffer for every 1 MB+ upload, as before.
bool staging_wanted(uint64_t size) {
    static const bool always = [] {
        const char* e = std::getenv("NX_STAGING_MIN");
        return e && e[0] == '0';
    }();
    uint64_t ring = frame_ring_size();
    return always || !ring || frame_upload_used() + size > ring / 4 || size > ring / 8;
}

}  // namespace

// NX_1D_IMAGES=1: NVN 1D textures as Vulkan 1D images again (they are 2D of height 1: Ryujinx samples 1D as 2D, G8).
bool vk_1d_images() {
    static const bool on = std::getenv("NX_1D_IMAGES") != nullptr;
    return on;
}

void clear_image(VkCommandBuffer cb, GpuImage& img, bool magenta) {
    transition(cb, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkImageSubresourceRange r{img.aspect, 0, img.levels, 0, img.layers};
    if (img.aspect == VK_IMAGE_ASPECT_COLOR_BIT) {
        VkClearColorValue v{};
        if (magenta) v = {{1.0f, 0.0f, 1.0f, 1.0f}};
        p_vkCmdClearColorImage(cb, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &v, 1, &r);
    } else {
        VkClearDepthStencilValue v{1.0f, 0};  // far: the course passes test LESS
        p_vkCmdClearDepthStencilImage(cb, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &v, 1, &r);
    }
}

void upload_texture(VkCommandBuffer cb, const Texture& t, GpuImage& img) {
    img.controller_art_id = 0;
    img.uploaded = true;
    // These maps are generated by depth passes. Their guest backing remains
    // 2048 square; never untile that backing as a larger physical image.
    if (shadow_quality::scaled(img) || screen_effect_quality::scaled(img)) return clear_image(cb, img);
    if (gpu_profile_on()) gpu_profile_mark(cb, "texture uploads");
    if (!t.memory || !t.storage_size) return;
    if (std::getenv("NX_TRACE_UPLOADS") && t.storage_size >= (1u << 20)) {
        const uint8_t* m = reinterpret_cast<const uint8_t*>(t.memory);
        size_t nz = 0;
        for (uint64_t k = 0; k < t.storage_size; k += 64) nz += m[k] != 0;
        log("nvn: upload %ux%u fmt %#x stride %u: %zu of %llu sampled bytes non-zero", t.width, t.height, t.format,
            t.stride, nz, (unsigned long long)(t.storage_size / 64));
    }
    uint32_t bw = 1, bh = 1, bytes = 4;
    format_block(t.format, bw, bh, bytes);
    // What the copies read per block: the host format's size (RGBA16F for R11G11B10F), else the NVN one.
    uint32_t host_bytes = vk_block_bytes(img.format) ? vk_block_bytes(img.format) : bytes;
    // NX_R11G11B10_NARROW=1: R11G11B10F copied at 4 bytes per texel, as before (the guard then clears it unless
    // NX_NO_UPLOAD_GUARD=1 too; bisecting).
    static const bool narrow = std::getenv("NX_R11G11B10_NARROW") != nullptr;
    const auto expansion=rgb_expansion(vk_format(t.format));
    const bool rgb=expansion.channel_bytes && expansion.format==img.format;
    bool widen = !narrow && t.format == 0x3f && img.format == VK_FORMAT_R16G16B16A16_SFLOAT && !img.alpha_from_r;
    std::vector<uint8_t> linear;
    std::vector<VkBufferImageCopy> copies;
    uint32_t layers = img.view_type == VK_IMAGE_VIEW_TYPE_3D ? std::max(1u, t.depth) : img.layers;
    if (img.alpha_from_r && t.stride) {  // R8 pitch-linear -> RGBA8 (255, 255, 255, R), level 0
        const uint8_t* src = reinterpret_cast<const uint8_t*>(t.memory);
        uint64_t rows = uint64_t(img.height) * layers;
        if (uint64_t(t.stride) * rows > t.storage_size) rows = t.storage_size / t.stride;
        Upload u = upload_alloc(rows * img.width * 4, 16);
        for (uint64_t y = 0; y < rows; y++) {
            const uint8_t* s = src + y * t.stride;
            uint32_t* d = reinterpret_cast<uint32_t*>(u.ptr + y * img.width * 4);
            for (uint32_t x = 0; x < img.width; x++) d[x] = 0x00FFFFFFu | (uint32_t(s[x]) << 24);
        }
        VkBufferImageCopy r{};
        r.bufferOffset = u.offset;
        r.imageSubresource = {img.aspect, 0, 0, img.layers};
        r.imageExtent = {img.width, uint32_t(std::min<uint64_t>(rows, img.height)), 1};
        transition(cb, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        p_vkCmdCopyBufferToImage(cb, u.buffer, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        return;
    }
    bool decode = bc_host_decode(t.format);  // nvn_bc.cpp: no BC on this GPU
    if (t.stride && (decode || astc_decoded(t.format))) {
        const uint64_t rows=(uint64_t(img.height)+bh-1)/bh;
        const uint64_t row_bytes=((uint64_t(img.width)+bw-1)/bw)*bytes;
        std::vector<uint8_t> blocks(rows*layers*row_bytes);
        if(!pack_texture_rows(reinterpret_cast<const uint8_t*>(t.memory),t.storage_size,t.stride,row_bytes,
                              rows*layers,blocks.data())) {
            static std::set<uint32_t> invalid;
            if(invalid.insert(t.format).second) CATHERINE_ERROR("Renderer", "Compressed texture format 0x%x has invalid pitch/storage bounds",t.format);
            return clear_image(cb,img);
        }
        const uint32_t texel_bytes=decode?bc_decoded_bytes(t.format):4;
        Upload u=upload_alloc(uint64_t(img.width)*img.height*layers*texel_bytes,16);
        if(decode) bc_decode(t.format,blocks.data(),img.width,img.height,layers,u.ptr);
        else {
            const auto invalid=astc_decode_image(blocks.data(),img.width,img.height,layers,bw,bh,t.format>=0x87,u.ptr);
            static bool reported=false;
            if(invalid&&!reported) {reported=true; log("nvn/vk: pitch-linear ASTC texture contains invalid/HDR blocks");}
        }
        VkBufferImageCopy copy{};copy.bufferOffset=u.offset;
        copy.imageSubresource={img.aspect,0,0,img.view_type==VK_IMAGE_VIEW_TYPE_3D?1u:img.layers};
        copy.imageExtent={img.width,img.height,img.view_type==VK_IMAGE_VIEW_TYPE_3D?layers:1u};
        transition(cb,img,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        p_vkCmdCopyBufferToImage(cb,u.buffer,img.image,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,1,&copy);
        return;
    }
    if (t.stride) {  // pitch-linear: rows as they are
        uint64_t rows = (img.height + bh - 1) / bh;
        VkBufferImageCopy r{};
        r.imageSubresource = {img.aspect, 0, 0, img.layers};
        r.imageExtent = {img.width, img.height, 1};
        Upload u;
        uint64_t staged = 0;
        if (rgb) {
            const uint64_t n=rows*layers;
            staged=n*img.width*host_bytes;
            u=upload_alloc(staged,16);std::memset(u.ptr,0,staged);
            const auto* src=reinterpret_cast<const uint8_t*>(t.memory);
            const uint64_t have=std::min<uint64_t>(n,t.storage_size/t.stride);
            const uint64_t texels=std::min<uint64_t>(img.width,t.stride/bytes);
            for(uint64_t row=0;row<have;++row)
                expand_rgb_texels(src+row*t.stride,u.ptr+row*img.width*host_bytes,texels,expansion);
        } else if (widen) {  // tightly packed RGBA16F rows; rows past the storage stay zero
            const uint8_t* src = reinterpret_cast<const uint8_t*>(t.memory);
            uint64_t n = rows * layers, have = std::min<uint64_t>(n, t.storage_size / t.stride);
            uint64_t texels = std::min<uint64_t>(img.width, t.stride / 4);
            staged = n * img.width * 8;
            u = upload_alloc(staged, 16);
            std::memset(u.ptr, 0, staged);
            for (uint64_t y = 0; y < have; y++) widen_r11g11b10(src + y * t.stride, u.ptr + y * img.width * 8, texels);
        } else {
            staged = uint64_t(t.stride) * rows * layers;
            u = upload(reinterpret_cast<const void*>(t.memory), staged, 16);
            r.bufferRowLength = t.stride / bytes * bw;
        }
        r.bufferOffset = u.offset;
        if (!copies_fit(t, &r, 1, u.offset, staged, bw, bh, host_bytes)) return clear_image(cb, img);
        if (!widen && !rgb && r.bufferRowLength == img.width) {
            apply_nightmare_distortion_filter(img,u.ptr,staged,t.format);
            controller_art_identify(img, u.ptr, staged);
        }
        transition(cb, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        p_vkCmdCopyBufferToImage(cb, u.buffer, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        return;
    }
    auto levels = deswizzle_texture(reinterpret_cast<const uint8_t*>(t.memory), t.storage_size, img.width,
                                    img.height, layers, img.levels, bw, bh, bytes, linear, t.block_height_gobs);
    if (levels.empty()) {
        log("nvn/vk: texture %ux%u format %#x: could not untile (%llu bytes)", img.width, img.height, t.format,
            (unsigned long long)t.storage_size);
        return;
    }
    if(img.distortion_source && !img.distortion_source->levels.empty()) {
        const auto& original=img.distortion_source->levels;
        if(original[0].size()==linear.size())linear=original[0];
        else for(size_t k=0;k<levels.size()&&k<original.size();++k) {
            const auto offset=levels[k].offset;
            if(offset<=linear.size()&&original[k].size()<=linear.size()-offset)
                std::copy(original[k].begin(),original[k].end(),linear.begin()+offset);
        }
    }
    apply_nightmare_distortion_filter(img,linear.data(),linear.size(),t.format);
    if (!decode) controller_art_identify(img, linear.data(), linear.size());
    if (decode) {  // every level's blocks -> texels, tightly packed, then copied as an uncompressed image
        uint32_t tb = bc_decoded_bytes(t.format), slices = img.view_type == VK_IMAGE_VIEW_TYPE_3D ? layers : img.layers;
        uint64_t total = 0;
        for (const auto& l : levels) total += uint64_t(l.width) * l.height * slices * tb;
        Upload u = upload_alloc(total, 16);
        uint64_t at = 0;
        for (uint32_t k = 0; k < levels.size(); k++) {
            bc_decode(t.format, linear.data() + levels[k].offset, levels[k].width, levels[k].height, slices, u.ptr + at);
            VkBufferImageCopy r{};
            r.bufferOffset = u.offset + at;
            r.imageSubresource = {img.aspect, k, 0, img.view_type == VK_IMAGE_VIEW_TYPE_3D ? 1u : img.layers};
            r.imageExtent = {levels[k].width, levels[k].height, img.view_type == VK_IMAGE_VIEW_TYPE_3D ? layers : 1u};
            copies.push_back(r);
            at += uint64_t(levels[k].width) * levels[k].height * slices * tb;
        }
        transition(cb, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        p_vkCmdCopyBufferToImage(cb, u.buffer, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, uint32_t(copies.size()),
                                 copies.data());
        return;
    }
    if (astc_decoded(t.format)) {  // RGBA8 texels from here on
        decode_astc(t.format, linear, levels, layers, bw, bh);
        bw = bh = 1, bytes = host_bytes = 4;
    }
    if(rgb) {
        uint64_t total=0;
        for(const auto& level:levels)total+=uint64_t(level.width)*level.height*layers*host_bytes;
        Upload u=upload_alloc(total,16);uint64_t at=0;
        for(uint32_t k=0;k<levels.size();++k) {
            const auto& level=levels[k];const uint64_t texels=uint64_t(level.width)*level.height*layers;
            if(level.offset>linear.size() || texels*bytes>linear.size()-level.offset) return clear_image(cb,img);
            expand_rgb_texels(linear.data()+level.offset,u.ptr+at,texels,expansion);
            VkBufferImageCopy copy{};copy.bufferOffset=u.offset+at;
            copy.imageSubresource={img.aspect,k,0,img.view_type==VK_IMAGE_VIEW_TYPE_3D?1u:img.layers};
            copy.imageExtent={level.width,level.height,img.view_type==VK_IMAGE_VIEW_TYPE_3D?layers:1u};
            copies.push_back(copy);at+=texels*host_bytes;
        }
        transition(cb,img,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        p_vkCmdCopyBufferToImage(cb,u.buffer,img.image,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,uint32_t(copies.size()),copies.data());
        return;
    }
    // Widened, every offset in the linear buffer doubles (level offsets are multiples of the 4-byte texel).
    uint64_t scale = widen ? 2 : 1;
    Upload u;
    if (widen) {
        u = upload_alloc(linear.size() * 2, 16);
        widen_r11g11b10(linear.data(), u.ptr, linear.size() / 4);
    } else if (linear.size() >= (1u << 20) && !std::getenv("NX_STAGING_RING") && staging_wanted(linear.size())) {
        // 1 MB and up: a staging buffer of its own, so a scene load cannot wrap the ring over itself (DEBUG-2 #72).
        // NX_STAGING_RING=1: through the ring, as before (bisecting).
        u = staging_alloc(linear.size());
        std::memcpy(u.ptr, linear.data(), linear.size());
    } else {
        u = upload(linear.data(), linear.size(), 16);
    }
    for (uint32_t k = 0; k < levels.size(); k++) {
        VkBufferImageCopy r{};
        r.bufferOffset = u.offset + levels[k].offset * scale;
        r.imageSubresource = {img.aspect, k, 0, img.view_type == VK_IMAGE_VIEW_TYPE_3D ? 1u : img.layers};
        r.imageExtent = {levels[k].width, levels[k].height, img.view_type == VK_IMAGE_VIEW_TYPE_3D ? layers : 1u};
        copies.push_back(r);
    }
    if (!copies_fit(t, copies.data(), uint32_t(copies.size()), u.offset, linear.size() * scale, bw, bh, host_bytes))
        return clear_image(cb, img);
    transition(cb, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    p_vkCmdCopyBufferToImage(cb, u.buffer, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, uint32_t(copies.size()),
                             copies.data());
}

}  // namespace nx::nvn
