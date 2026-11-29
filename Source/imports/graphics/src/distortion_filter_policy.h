#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace catherine::distortion_filter {
// Metadata for shaders/distortion.dds, identical in all three supported profiles.
// No original texture or mod pixels are embedded in the executable.
inline constexpr size_t base_bytes=256*256;
inline constexpr uint64_t base_fingerprint=0xff287616207049c3ull;
inline uint64_t fingerprint(const uint8_t* data,size_t size) {
    uint64_t value=14695981039346656037ull;
    for(size_t i=0;i<size;++i)value=(value^data[i])*1099511628211ull;
    return value;
}
inline bool apply(bool enabled,bool& recognized,unsigned format,unsigned width,unsigned height,
                  unsigned level,bool complete_base,uint8_t* data,size_t size) {
    if(enabled)return false;
    if((format!=0x44 && format!=0x48) || width!=256 || height!=256 || !data) {
        recognized=false;return false;
    }
    if(level==0 && complete_base)
        recognized=size>=base_bytes && fingerprint(data,base_bytes)==base_fingerprint;
    if(!recognized)return false;
    // A zero BC3 block decodes to transparent black, matching the mod's 4x4 DDS.
    // Keep the original dimensions, and neutralize every subsequent mip upload.
    std::memset(data,0,size);return true;
}
}
