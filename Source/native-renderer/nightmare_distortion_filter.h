#pragma once
#include "nvn_vk.h"
#include "catherine_settings_win.h"
#include "distortion_filter_policy.h"

namespace nx::nvn {
// Called with private, linear upload bytes under the existing GPU mutex.
inline bool apply_nightmare_distortion_filter(GpuImage& image,uint8_t* data,size_t size,
        unsigned format,unsigned level=0,bool complete_base=true) {
    const bool enabled=catherine::requested_distortion_filter();
    image.distortion_filter_enabled=enabled;
    if(image.layers!=1 || image.depth!=1 || image.rendered || image.storage)return false;
    // The DDS loader can upload directly from a transfer buffer, leaving its
    // guest texture backing stale. Retain only this identified texture's original
    // compressed bytes so both live toggle directions can restore every mip.
    if(level==0 && complete_base) {
        const bool recognized=(format==0x44||format==0x48)&&image.width==256&&image.height==256&&data&&
            size>=catherine::distortion_filter::base_bytes&&catherine::distortion_filter::fingerprint(data,catherine::distortion_filter::base_bytes)==catherine::distortion_filter::base_fingerprint;
        if(!recognized)image.distortion_source.reset();
        else if(!image.distortion_source)image.distortion_source=std::make_shared<DistortionSource>();
    }
    if(image.distortion_source && level<image.levels) {
        image.distortion_source->levels.resize(image.levels);
        image.distortion_source->levels[level].assign(data,data+size);
    }
    const bool changed=catherine::distortion_filter::apply(enabled,image.nightmare_distortion,
        format,image.width,image.height,level,complete_base,data,size);
    if(changed && level==0 && complete_base)
        log("nvn: DistortionFilter=0: nightmare distortion texture neutralized (%u mip levels)",image.levels);
    return changed;
}
}
