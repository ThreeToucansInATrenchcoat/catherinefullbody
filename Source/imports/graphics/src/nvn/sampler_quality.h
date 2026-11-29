#pragma once
#include <algorithm>
namespace nx::nvn {
inline float resolve_anisotropic_level(unsigned mode,int requested,float maximum) {
    maximum=std::max(1.f,maximum);
    return mode==0?1.f:mode==1?maximum:std::clamp(float(requested),1.f,maximum);
}
// Preserve nearest sampling, non-mipmapped UI atlases and comparison samplers.
// The caller caps the requested level to the physical device's supported limit.
inline bool improve_world_sampler(VkSamplerCreateInfo& ci, bool shadow, unsigned filter, float level) {
    if (shadow || (filter != 3 && filter != 5) || ci.maxLod <= ci.minLod) return false;
    if(level>1.f)ci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    ci.anisotropyEnable = level>1.f?VK_TRUE:VK_FALSE;
    ci.maxAnisotropy = level;
    return true;
}
}
