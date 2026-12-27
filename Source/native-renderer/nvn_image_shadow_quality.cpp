// The VkImage behind an NVN texture, and its layout transitions (split from nvn_vk.cpp). Under the GPU lock.
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <map>
#include <memory>
#include <tuple>

#include "nvn_vk.h"
#include "C:/catherine/recomp/Source/native-renderer/image_format_fallback.h"
#include "native_submit_resources.h"
#include "native_texture_bindings.h"
#include "C:/catherine/recomp/Source/platform/error_log.h"
#include "C:/catherine/recomp/Source/native-renderer/screen_effect_quality.h"
#include "C:/catherine/native-gpu-experiment/Source/shadow_quality.h"

namespace nx::nvn {

using namespace nx::vk;

namespace {

bool check(VkResult r, const char* what) {  // as nvn_vk.cpp's
    if (r >= 0) return true;
    CATHERINE_ERROR("Vulkan", "%s failed (VkResult %d)", what, int(r));
    log("nvn/vk: %s failed (%d)", what, int(r));
    if (r == VK_ERROR_DEVICE_LOST) gpu_hung(what);
    return false;
}

// Whether the device can make this image. An unsupported format or usage is undefined behaviour in vkCreateImage:
// NVIDIA's driver divided by zero on one (WINDOWS-PLAN.md). Usages the device refuses (storage, attachment) are
// dropped first; a format it cannot make at all is logged once and the texture gets no image (the dummy).
bool image_supported(VkImageCreateInfo& ci, uint32_t nvn_format) {
    auto ok = [&] {
        VkImageFormatProperties p{};
        return p_vkGetPhysicalDeviceImageFormatProperties(vk_physical(), ci.format, ci.imageType, ci.tiling, ci.usage,
                                                          ci.flags, &p) == VK_SUCCESS &&
               ci.mipLevels <= p.maxMipLevels && ci.arrayLayers <= p.maxArrayLayers &&
               ci.extent.width <= p.maxExtent.width && ci.extent.height <= p.maxExtent.height &&
               ci.extent.depth <= p.maxExtent.depth;
    };
    if (ok()) return true;
    const auto original_format=ci.format;
    const auto expanded=rgb_expansion(ci.format);
    if(expanded.format!=VK_FORMAT_UNDEFINED) {
        ci.format=expanded.format;
        if(ok()) return true;
        ci.format=original_format;
    }
    static std::map<std::pair<uint32_t, uint32_t>, bool> logged;
    const VkImageUsageFlags wanted = ci.usage;
    for (VkImageUsageFlags drop : {VkImageUsageFlags(VK_IMAGE_USAGE_STORAGE_BIT),
                                   VkImageUsageFlags(VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                                                     VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)}) {
        ci.usage = wanted & ~drop;
        if (ok()) {
            if (!logged[{nvn_format, ci.usage}]) {
                logged[{nvn_format, ci.usage}] = true;
                log("nvn/vk: format %#x (Vulkan %d): usage %#x not supported, made with %#x", nvn_format,
                    int(ci.format), wanted, ci.usage);
            }
            return true;
        }
    }
    ci.usage = wanted;
    if (!logged[{nvn_format, 0}]) {
        logged[{nvn_format, 0}] = true;
        CATHERINE_ERROR("Renderer", "GPU cannot create texture format NVN 0x%x / Vulkan %d, %ux%ux%u, levels %u layers %u usage 0x%x",
            nvn_format,int(ci.format),ci.extent.width,ci.extent.height,ci.extent.depth,ci.mipLevels,ci.arrayLayers,ci.usage);
        log("nvn/vk: format %#x (Vulkan %d) %ux%ux%u, %u levels, %u layers, type %d, flags %#x: not supported by this "
            "GPU, texture left without an image",
            nvn_format, int(ci.format), ci.extent.width, ci.extent.height, ci.extent.depth, ci.mipLevels,
            ci.arrayLayers, int(ci.imageType), ci.flags);
    }
    return false;
}

}  // namespace

// The VkImage behind an NVN texture, made on first use. NVN texture targets (GL order): 0 1D, 1 2D, 2 3D, 3 1D array,
// 4 2D array, 5 2D multisample, 6 2D multisample array, 7 rectangle, 8 cube map, 9 cube map array, 10 buffer.
// Arrays and cube maps keep their layer count in the builder's depth.
// Live textures over the same storage share one image: the game renders through one NVNtexture and samples the same
// memory through another (UI capture and blur chains, agl filters). With an image per object the sampled one was a
// stale upload of guest memory: no blur behind the menus, missing UI masks (docs/nvn/DEBUG.md #36).
struct StorageKey {
    uint64_t memory = 0;
    uint32_t format = 0, width = 0, height = 0, depth = 0, levels = 0, target = 0, samples = 0, swizzle = 0, shadow = 0, distortion = 0;
    bool operator<(const StorageKey& o) const {
        return std::tie(memory, format, width, height, depth, levels, target, samples, swizzle, shadow, distortion) <
               std::tie(o.memory, o.format, o.width, o.height, o.depth, o.levels, o.target, o.samples, o.swizzle, o.shadow, o.distortion);
    }
};
std::map<StorageKey, std::weak_ptr<GpuImage>> g_live_images;

// GPU thread only. Map insertion preserves the cursor. Limit work per submit
// and also sweep during upload bursts so unique storage keys cannot outrun cleanup.
void sweep_live_images(size_t budget) {
    static auto cursor = g_live_images.end();
    budget = std::min(budget, g_live_images.size());
    while (budget--) {
        if (cursor == g_live_images.end()) cursor = g_live_images.begin();
        if (cursor->second.expired()) cursor = g_live_images.erase(cursor);
        else ++cursor;
    }
}

GpuImage* image_from_texture_scaled_original(uint64_t guest,Texture& texture,bool effect_target,bool full_resolution=false) {
    Texture* t=&texture;
    auto distortion_source=t->image?t->image->distortion_source:nullptr;
    const unsigned shadow = shadow_quality::target(*t) ? shadow_quality::requested() : 0;
    uint32_t swizzle = uint32_t(t->swizzle[0]) | uint32_t(t->swizzle[1]) << 8 | uint32_t(t->swizzle[2]) << 16 |
                  uint32_t(t->swizzle[3]) << 24;
    // Swizzles apply when sampling (sampled_view, #44): neither the key's nor a pool view's keeps textures from sharing.
    // With them, the shadow map and the UI's text strips were sampled as stale uploads (#46). Env: bisecting.
    static const bool key_swizzle = std::getenv("NX_KEY_SWIZZLE") != nullptr;
    if (!key_swizzle) swizzle = 0;
    const bool widened = t->format == 0x1 && t->pool_swizzle == 0x02010101u;
    StorageKey key{t->memory, t->format, t->width, t->height, t->depth, t->levels, t->target, t->samples, swizzle, shadow,
        unsigned((t->format==0x44||t->format==0x48)&&t->width==256&&t->height==256&&catherine::requested_distortion_filter())};
    std::shared_ptr<GpuImage> latest;
    if (t->memory) {
        if (auto found = g_live_images.find(key); found != g_live_images.end())
            latest = found->second.lock();
        if (latest && latest->alpha_from_r != widened) latest.reset();
    }
    full_resolution=full_resolution || (t->image && t->image->effect_full_resolution) || (latest && latest->effect_full_resolution);
    const auto wanted=effect_target?screen_effect_quality::extent(*t,full_resolution):VkExtent2D{t->width,t->height};
    if(t->image && !effect_target && latest && latest->image && latest->effect_base_width && t->image!=latest) {
        // A different NVN alias was promoted when bound for rendering. All
        // sampled aliases must observe that same physical allocation.
        native_resources::invalidate(guest);retire_gpu_image(std::move(t->image));t->image=latest;
    }
    if(t->image && !distortion_settings_current(*t->image)) {
        native_resources::invalidate(guest);retire_gpu_image(std::move(t->image));
    }
    if(t->image) {
        const bool effect_matches=!effect_target || (t->image->width==wanted.width && t->image->height==wanted.height);
        if(effect_matches && (!shadow || t->image->shadow_requested==shadow)) {
            if(effect_target){t->image->effect_base_width=t->width;t->image->effect_base_height=t->height;t->image->effect_full_resolution=full_resolution;}
            return t->image.get();
        }
        // Invalidate all aliases retained in this replay scope before replacing
        // an effect allocation. Leases keep old GPU work alive until retirement.
        if(effect_target && native_resources::active)native_resources::active->textures.clear();
        native_resources::invalidate(guest);retire_gpu_image(std::move(t->image));
    } else if(effect_target && native_resources::active)native_resources::active->textures.clear();
    static const bool share = std::getenv("NX_NO_IMAGE_SHARE") == nullptr;  // bisecting
    // An R8 image widened for alpha-from-red keeps its own.
    static const bool old_rule = std::getenv("NX_SHARE_NO_POOL_SWIZZLE") != nullptr;  // bisecting
    if (share && t->memory && (old_rule ? t->pool_swizzle == 0 : !widened))
        if (auto it = g_live_images.find(key); it != g_live_images.end())
            if (auto shared = it->second.lock(); shared && shared->image && !shared->alpha_from_r && distortion_settings_current(*shared) &&
                (!effect_target || (shared->width==wanted.width && shared->height==wanted.height))) {
                static uint64_t shares = 0;
                if (++shares % 1000 == 1) log("nvn/vk: %llu textures shared an image with another", (unsigned long long)shares);
                native_resources::invalidate(guest);
                t->image = shared;
                return shared.get();
            }
    if (auto reused = reuse_image(*t)) {
        if (reused->alpha_from_r == widened && distortion_settings_current(*reused) && (!shadow || reused->shadow_requested == shadow) &&
            (!effect_target || (reused->width==wanted.width && reused->height==wanted.height))) {
            native_resources::invalidate(guest);
            t->image = std::move(reused);
            return t->image.get();
        }
        retire_gpu_image(std::move(reused));
    }
    auto img = std::make_shared<GpuImage>();
    img->distortion_source=std::move(distortion_source);
    img->nightmare_distortion=bool(img->distortion_source);
    img->distortion_filter_enabled=catherine::requested_distortion_filter();
    img->format = bc_host_decode(t->format) ? bc_decoded_format(t->format) : vk_format(t->format);  // nvn_bc.cpp
    img->nvn_format = t->format;
    if (widened) {
        img->format = VK_FORMAT_R8G8B8A8_UNORM;
        img->alpha_from_r = true;
    }
    uint32_t aspect = format_aspect(t->format);
    img->aspect = aspect == 0 ? VK_IMAGE_ASPECT_COLOR_BIT
                  : aspect == 1 ? VK_IMAGE_ASPECT_DEPTH_BIT
                  : aspect == 2 ? VK_IMAGE_ASPECT_STENCIL_BIT
                                : VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    bool one_d = vk_1d_images() && (t->target == 0 || t->target == 3);  // else 2D images of height 1 (G8)
    img->width = std::max(1u, t->width);
    img->height = (t->target == 0 || t->target == 3) && !one_d ? 1u : std::max(1u, t->height);
    if(effect_target) {
        img->effect_base_width=t->width;img->effect_base_height=t->height;img->effect_full_resolution=full_resolution;
        img->width=wanted.width;img->height=wanted.height;
    }
    if (shadow) {
        img->shadow_base_width = img->width; img->shadow_base_height = img->height;
        img->shadow_requested = shadow; img->width = img->height = shadow;
        static const unsigned limit = [] {
            VkPhysicalDeviceProperties props{};
            p_vkGetPhysicalDeviceProperties(vk_physical(), &props);
            return std::min({props.limits.maxImageDimension2D, props.limits.maxFramebufferWidth,
                             props.limits.maxFramebufferHeight, props.limits.maxViewportDimensions[0],
                             props.limits.maxViewportDimensions[1]});
        }();
        img->width = img->height = catherine_shadow_resolution_with_limit(img->width, limit);
    }
    img->levels = std::max(1u, t->levels);
    uint32_t depth = std::max(1u, t->target == 3 && !one_d && t->depth <= 1 ? t->height : t->depth);  // GL-style layers
    bool is3d = t->target == 2, cube = t->target == 8 || t->target == 9;
    bool array = t->target == 3 || t->target == 4 || t->target == 6 || t->target == 9;
    img->layers = is3d ? 1 : (array || cube) ? depth : 1;
    img->depth = is3d ? depth : 1;
    if (cube && img->layers < 6) img->layers = 6;
    // NVN takes more levels than the size allows (a 1x1 texture with 5), Metal aborts on it (DEBUG.md #27).
    uint32_t largest = std::max({img->width, img->height, img->depth}), fit = 1;
    while (largest >>= 1) fit++;
    img->levels = std::min(img->levels, fit);
    img->view_type = is3d             ? VK_IMAGE_VIEW_TYPE_3D
                     : t->target == 9 ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY
                     : cube           ? VK_IMAGE_VIEW_TYPE_CUBE
                     : one_d          ? (t->target == 0 ? VK_IMAGE_VIEW_TYPE_1D : VK_IMAGE_VIEW_TYPE_1D_ARRAY)
                     : array          ? VK_IMAGE_VIEW_TYPE_2D_ARRAY  // 1D array (G8), 2D array, 2D MS array
                                      : VK_IMAGE_VIEW_TYPE_2D;
    if (img->format == VK_FORMAT_UNDEFINED) {
        log("nvn/vk: texture %llx has format %#x with no Vulkan equivalent", (unsigned long long)guest, t->format);
        img->format = VK_FORMAT_R8G8B8A8_UNORM;
        img->aspect = VK_IMAGE_ASPECT_COLOR_BIT;
        aspect = 0;
    }
    bool compressed = false;
    {
        uint32_t bw = 1, bh = 1, bytes = 4;
        format_block(t->format, bw, bh, bytes);
        compressed = bw > 1 || bh > 1;
    }
    VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    // 3D textures are rendered one slice at a time (a colour-grading LUT): 2D views of a slice need this flag
    // (Metal otherwise refuses a 2D view of a 3D texture).
    ci.flags = cube ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : is3d ? VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT : 0;
    // Colour images may be viewed in another format of the same size (an sRGB view of RGBA8, docs/nvn/DEBUG.md #29).
    // With ubwc_flags (Android): only where a view can differ, and with the list of those formats, as Adreno keeps
    // its framebuffer compression (UBWC) on an image whose views are listed; MUTABLE_FORMAT alone turns it off
    // (docs/nvn/android-perf/PHASE4.md G1a). In every run the only reinterpretation was RGBA8 viewed as sRGB.
    VkFormat listed[2] = {};
    VkImageFormatListCreateInfo list{VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO};
    img->mutable_format = aspect == 0 && !img->alpha_from_r;
    if (img->mutable_format && ubwc_flags()) {
        auto pair = [&](VkFormat a, VkFormat b) {
            if (img->format != a && img->format != b) return false;
            listed[0] = a, listed[1] = b;
            return true;
        };
        if (pair(VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_SRGB) ||
            pair(VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_B8G8R8A8_SRGB)) {
            list.viewFormatCount = 2, list.pViewFormats = listed;
            ci.pNext = &list;
        } else {
            img->mutable_format = compressed;  // block formats: no UBWC to keep, views of the sRGB variant as before
        }
    }
    if (img->mutable_format) ci.flags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;
    ci.imageType = is3d ? VK_IMAGE_TYPE_3D : one_d ? VK_IMAGE_TYPE_1D : VK_IMAGE_TYPE_2D;
    ci.format = img->format;
    ci.extent = {img->width, ci.imageType == VK_IMAGE_TYPE_1D ? 1 : img->height, is3d ? depth : 1};
    ci.mipLevels = img->levels;
    ci.arrayLayers = img->layers;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    if (!compressed) ci.usage |= aspect ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    {
        VkFormatProperties fp{};
        p_vkGetPhysicalDeviceFormatProperties(vk_physical(), ci.format, &fp);
        img->storage = !compressed && !aspect && (fp.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT);
        if (img->storage) ci.usage |= VK_IMAGE_USAGE_STORAGE_BIT;
    }
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    const auto wanted_usage = ci.usage;
    for (;;) {
        ci.usage = wanted_usage;
        bool ready = image_supported(ci, t->format) && (!shadow || (ci.usage & VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT));
        if (ready) ready = check(p_vkCreateImage(vk_device(), &ci, nullptr, &img->image), "vkCreateImage");
        if (ready) {
            VkMemoryRequirements req{};
            p_vkGetImageMemoryRequirements(vk_device(), img->image, &req);
            VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
            ai.allocationSize = req.size;
            ai.memoryTypeIndex = memory_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
            ready = check(p_vkAllocateMemory(vk_device(), &ai, nullptr, &img->memory), "vkAllocateMemory");
            if (ready) ready = check(p_vkBindImageMemory(vk_device(), img->image, img->memory, 0), "vkBindImageMemory");
        }
        if (ready) break;
        if (img->image) p_vkDestroyImage(vk_device(), img->image, nullptr);
        if (img->memory) p_vkFreeMemory(vk_device(), img->memory, nullptr);
        img->image = VK_NULL_HANDLE; img->memory = VK_NULL_HANDLE;
        if (!shadow || img->width <= 2048) return nullptr;
        img->width = img->height = shadow_quality::smaller(img->width);
        ci.extent.width = img->width; ci.extent.height = img->height;
        log("Shadow map allocation fallback: trying %ux%u", img->width, img->height);
    }
    img->format=ci.format;
    img->usage=ci.usage;
    img->storage=(ci.usage & VK_IMAGE_USAGE_STORAGE_BIT)!=0;
    if (shadow)
        log("Shadow map: %llx original %ux%u -> %ux%u, requested %u, render height %u",
            (unsigned long long)guest, t->width, t->height, img->width, img->height, shadow, shadow_quality::render_height);
    constexpr VkComponentSwizzle kSwizzle[] = {VK_COMPONENT_SWIZZLE_ZERO, VK_COMPONENT_SWIZZLE_ONE, VK_COMPONENT_SWIZZLE_R,
                                               VK_COMPONENT_SWIZZLE_G,    VK_COMPONENT_SWIZZLE_B,   VK_COMPONENT_SWIZZLE_A};
    img->swizzle = {kSwizzle[t->swizzle[0]], kSwizzle[t->swizzle[1]], kSwizzle[t->swizzle[2]], kSwizzle[t->swizzle[3]]};
    if(rgb_expansion(vk_format(t->format)).format==img->format) {
        // RGB sampling supplies alpha=1 even after this image has been rendered.
        for(auto* component:{&img->swizzle.r,&img->swizzle.g,&img->swizzle.b,&img->swizzle.a})
            if(*component==VK_COMPONENT_SWIZZLE_A)*component=VK_COMPONENT_SWIZZLE_ONE;
    }
    VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vi.image = img->image;
    vi.viewType = img->view_type;
    vi.format = img->format;
    // A sampled depth/stencil view reads depth.
    vi.subresourceRange = {aspect == 3 ? VkImageAspectFlags(VK_IMAGE_ASPECT_DEPTH_BIT) : img->aspect, 0, img->levels, 0,
                           img->layers};
    // No commands reference this allocation yet. Publish only a complete image.
    VkImageView view = VK_NULL_HANDLE;
    if (!check(p_vkCreateImageView(vk_device(), &vi, nullptr, &view), "vkCreateImageView") || !view) {
        p_vkDestroyImage(vk_device(), img->image, nullptr);
        if (img->memory) p_vkFreeMemory(vk_device(), img->memory, nullptr);
        img->image = VK_NULL_HANDLE;
        img->memory = VK_NULL_HANDLE;
        return nullptr;
    }
    img->view = view;
    static uint64_t created = 0;
    if (g_trace || ++created % 1000 == 0)  // a sample of what keeps being created
        log("nvn/vk: image %llu for texture %llx (memory %llx): %ux%u x%u layers, %u levels, target %u format %#x -> %d",
            (unsigned long long)created, (unsigned long long)guest, (unsigned long long)t->memory,
            img->width, img->height, img->layers, img->levels, t->target, t->format, int(img->format));
    if(effect_target && screen_effect_quality::scaled(*img))
        log("Screen effect: texture %llx authored %ux%u -> %ux%u, internal %ux%u",(unsigned long long)guest,t->width,t->height,img->width,img->height,screen_effect_quality::render_width,screen_effect_quality::render_height);
    native_resources::invalidate(guest);
    t->image = img;
    if (t->memory) {
        sweep_live_images(4);
        g_live_images[key] = img;
    }
    return img.get();
}
bool image_fast_eligible(const Texture& t,bool effect_target) {
    // Only the four authored screen-effect dimensions can acquire a promoted
    // alias. Other existing images need only the live shadow/distortion checks.
    return t.image && !effect_target && !t.image->effect_base_width &&
           !screen_effect_quality::divisor(t.width,t.height) &&
           (!shadow_quality::target(t)||t.image->shadow_requested==shadow_quality::requested()) &&
           distortion_settings_current(*t.image);
}

std::atomic<int> frame_prep_image_mode{-1};
uint64_t frame_prep_image_fast_hits=0,frame_prep_image_oracle_hits=0;
GpuImage* image_from_texture_scaled(uint64_t guest,Texture& texture,bool effect_target,bool full_resolution=false) {
    int mode=frame_prep_image_mode.load(std::memory_order_relaxed);
    if(mode<0) {const auto* e=std::getenv("CATHERINE_FRAME_PREP_IMAGE");mode=e?std::atoi(e):1;frame_prep_image_mode.store(mode,std::memory_order_relaxed);}
    if(mode && image_fast_eligible(texture,effect_target)) {
        auto* candidate=texture.image.get();
        if(mode==2) {
            auto* reference=image_from_texture_scaled_original(guest,texture,effect_target,full_resolution);
            if(reference!=candidate)fatal("Frame preparation image oracle differs from original allocation");
            ++frame_prep_image_oracle_hits;
        } else ++frame_prep_image_fast_hits;
        return candidate;
    }
    return image_from_texture_scaled_original(guest,texture,effect_target,full_resolution);
}

GpuImage* image_from_texture_native(uint64_t guest,Texture& texture) {
    return image_from_texture_scaled(guest,texture,false);
}

void prepare_depth_of_field_texture(uint64_t guest) {
    auto* texture=get<Texture>(guest);
    if(!texture || !screen_effect_quality::candidate(*texture))return;
    auto* image=image_from_texture_scaled(guest,*texture,true,true);
    native_resources::retain(guest,image);
}

void prepare_screen_effect_texture(uint64_t guest) {
    auto* texture=get<Texture>(guest);
    if(!texture || !screen_effect_quality::candidate(*texture))return;
    auto* image=image_from_texture_scaled(guest,*texture,true);
    native_resources::retain(guest,image);
}

GpuImage* image_of_compat(uint64_t guest) {
    auto* texture=get<Texture>(guest);return texture?image_from_texture_native(guest,*texture):nullptr;
}
namespace {
namespace prepared_image {
int mode(){static const int v=[] {const auto*p=std::getenv("CATHERINE_VULKAN_PREPARED_IMAGE");return p&&!std::strcmp(p,"1")?1:p&&!std::strcmp(p,"2")?2:0;}();return v;}
struct Census {uint64_t requests=0,direct=0,fallback=0,compared=0;} census;
void report(){if(census.requests==1||census.requests%100000==0)log("Prepared image allocation: requests %llu direct %llu fallback %llu compared %llu",(unsigned long long)census.requests,(unsigned long long)census.direct,(unsigned long long)census.fallback,(unsigned long long)census.compared);}
GpuImage* resolve_original(const native_bindings::Binding& binding,Texture* texture) {
    const auto guest=binding.texture.key;
    if(auto* image=native_resources::cached(guest);image&&distortion_settings_current(*image)) {
        if(native_bindings::mode()==2&&texture->image.get()!=image)fatal("Native bound image cache differs from Texture allocation");
        return image;
    }
    auto* image=image_from_texture_native(guest,*texture);
    native_resources::retain(guest,image);return image;
}
}
}

GpuImage* image_of_bound(const native_bindings::Binding& binding) {
    auto* texture=native_bindings::checked(binding);if(!texture)return nullptr;
    if(screen_effect_quality::candidate(*texture))return prepared_image::resolve_original(binding,texture);
    const int mode=prepared_image::mode();
    if(mode) {
        ++prepared_image::census.requests;
        auto* image=binding.prepared.allocation.get();
        if(binding.prepared.prepared&&image&&image->image&&texture->image.get()==image&&
           (!shadow_quality::target(*texture)||image->shadow_requested==shadow_quality::requested()) && distortion_settings_current(*image)) {
            // This checked lease belongs to the active ReplayScope. The
            // original image factory returns texture->image on its first line.
            // Retain all existing debug oracles without running content work twice.
            if(mode==2||native_resources::mode()==2||native_bindings::mode()==2) {
                auto* original=prepared_image::resolve_original(binding,texture);
                if(original!=image||binding.prepared.allocation.get()!=image||binding.texture.get()!=texture)
                    fatal("Prepared image allocation differs from original scoped resolution");
                ++prepared_image::census.compared;
            }
            ++prepared_image::census.direct;prepared_image::report();return image;
        }
        ++prepared_image::census.fallback;prepared_image::report();
    }
    return prepared_image::resolve_original(binding,texture);
}
GpuImage* image_of(uint64_t guest) {
    if (auto* image = native_resources::cached(guest)) return image;
    auto* image = image_of_compat(guest);
    native_resources::retain(guest,image);
    return image;
}


void transition(VkCommandBuffer cb, GpuImage& img, VkImageLayout to) {
    if (to == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) img.msaa_valid = false;
    if (img.layout == to) return;
    // Late descriptor uploads can discover an image transition after the pass was chosen.
    if (pass_open()) draw_end_rendering(cb, 2);
    VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
    b.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    b.oldLayout = img.layout;
    b.newLayout = to;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = img.image;
    b.subresourceRange = {img.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    p_vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0,
                           nullptr, 1, &b);
    img.layout = to;
}

void prune_live_images() { sweep_live_images(8); }

}  // namespace nx::nvn
