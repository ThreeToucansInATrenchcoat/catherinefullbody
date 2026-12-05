#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace catherine::visual {
// Head parts are authored around their attachment origin. Goal-door ornaments
// and lighting quads can share Vincent's world origin during a cutscene, but
// their vertex bounds are much larger than his face, hair and horns (under 40
// units in the shipped nightwear meshes). Proximity alone cannot identify them.
inline bool head_attachment_geometry(const uint8_t* vertices,size_t size,uint32_t stride) {
    if(!vertices||stride<12||size<stride||size%stride) return false;
    float lo[3]={64,64,64},hi[3]={-64,-64,-64};
    for(size_t at=0;at<size;at+=stride) {
        float xyz[3];std::memcpy(xyz,vertices+at,12);
        for(unsigned i=0;i<3;++i) {
            if(!std::isfinite(xyz[i])||std::fabs(xyz[i])>64.f) return false;
            if(xyz[i]<lo[i])lo[i]=xyz[i];
            if(xyz[i]>hi[i])hi[i]=xyz[i];
            if(hi[i]-lo[i]>64.f) return false;
        }
    }
    return true;
}
class HeadAttachmentGeometryCache {
    struct Entry {uint64_t key=0;size_t size=0;uint32_t stride=0;bool valid=false,candidate=false;};
    std::array<Entry,256> entries{};
public:
    bool candidate(uint64_t key,const uint8_t* vertices,size_t size,uint32_t stride) {
        auto& e=entries[(key^(key>>32)^size^stride)&255];
        if(!e.valid||e.key!=key||e.size!=size||e.stride!=stride) {
            e={key,size,stride,true,head_attachment_geometry(vertices,size,stride)};
        }
        return e.candidate;
    }
};
} // namespace catherine::visual
