#include <vulkan/vulkan.h>
#include "sampler_quality.h"
#include <cassert>
#include <cstring>

int main() {
    using namespace nx::nvn;
    assert(resolve_anisotropic_level(0, 16, 16) == 1);
    assert(resolve_anisotropic_level(1, 2, 16) == 16);
    assert(resolve_anisotropic_level(1, 16, 8) == 8);
    assert(resolve_anisotropic_level(2, 4, 16) == 4);
    assert(resolve_anisotropic_level(2, 32, 16) == 16);
    assert(resolve_anisotropic_level(2, 16, 1) == 1);
    VkSamplerCreateInfo source{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    source.minFilter = source.magFilter = VK_FILTER_LINEAR;
    source.maxLod = 1000;
    source.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    source.maxAnisotropy = 1;
    auto enhanced = source;
    assert(improve_world_sampler(enhanced, false, 3, 16));
    assert(enhanced.anisotropyEnable && enhanced.maxAnisotropy == 16);
    assert(enhanced.mipmapMode == VK_SAMPLER_MIPMAP_MODE_LINEAR);
    assert(improve_world_sampler(enhanced, false, 5, 1));
    assert(!enhanced.anisotropyEnable && enhanced.maxAnisotropy == 1);
    for (unsigned filter : {0, 1, 2, 4}) {
        auto unfiltered = source;
        assert(!improve_world_sampler(unfiltered, false, filter, 16));
        assert(!std::memcmp(&source, &unfiltered, sizeof source));
    }
    auto shadow = source;
    assert(!improve_world_sampler(shadow, true, 5, 16));
    assert(!std::memcmp(&source, &shadow, sizeof source));
    auto clamped = source; clamped.maxLod = clamped.minLod;
    auto previous = clamped;
    assert(!improve_world_sampler(clamped, false, 5, 16));
    assert(!std::memcmp(&previous, &clamped, sizeof clamped));
}
