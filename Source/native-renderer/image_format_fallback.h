#pragma once
#include <vulkan/vulkan.h>
#include <cstdint>
#include <cstring>

namespace nx::nvn {
// Three-channel formats are optional on Vulkan implementations. Preserve their
// channel bits in a supported four-channel image; the missing alpha is one.
struct RgbExpansion { VkFormat format=VK_FORMAT_UNDEFINED; uint32_t channel_bytes=0, alpha=0; };
inline RgbExpansion rgb_expansion(VkFormat format) {
    switch(format) {
#define RGB_CASE(bits,kind,alpha) case VK_FORMAT_R##bits##G##bits##B##bits##_##kind: return {VK_FORMAT_R##bits##G##bits##B##bits##A##bits##_##kind,bits/8,alpha};
        RGB_CASE(8,UNORM,255) RGB_CASE(8,SNORM,127) RGB_CASE(8,UINT,1) RGB_CASE(8,SINT,1)
        RGB_CASE(16,SFLOAT,0x3c00) RGB_CASE(16,UNORM,65535) RGB_CASE(16,SNORM,32767)
        RGB_CASE(16,UINT,1) RGB_CASE(16,SINT,1)
        RGB_CASE(32,SFLOAT,0x3f800000) RGB_CASE(32,UINT,1) RGB_CASE(32,SINT,1)
#undef RGB_CASE
        default:return {};
    }
}
inline void expand_rgb_texels(const uint8_t* source,uint8_t* dest,uint64_t count,RgbExpansion expansion) {
    const auto bytes=expansion.channel_bytes;
    for(uint64_t i=0;i<count;++i) {
        std::memcpy(dest+i*bytes*4,source+i*bytes*3,bytes*3);
        std::memcpy(dest+i*bytes*4+bytes*3,&expansion.alpha,bytes);
    }
}
// Pitched compressed textures use block rows, including partial edge blocks.
// Reject incomplete or overlapping rows before the decoder can read them.
inline bool pack_texture_rows(const uint8_t* source,uint64_t available,uint64_t stride,
                              uint64_t row_bytes,uint64_t rows,uint8_t* dest) {
    if(!source||!stride||!row_bytes||stride<row_bytes||!rows||rows>UINT64_MAX/stride ||
       (rows-1)*stride>available || row_bytes>available-(rows-1)*stride) return false;
    for(uint64_t row=0;row<rows;++row)std::memcpy(dest+row*row_bytes,source+row*stride,row_bytes);
    return true;
}
}
