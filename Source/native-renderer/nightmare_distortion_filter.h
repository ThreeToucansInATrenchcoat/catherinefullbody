#pragma once
#include "nvn_vk.h"
#include "catherine_settings_win.h"
#include "distortion_filter_policy.h"

namespace nx::nvn {
// Called with private, linear upload bytes under the existing GPU mutex.
inline bool apply_nightmare_distortion_filter(GpuImage& image,uint8_t* data,size_t size,
        unsigned format,unsigned level=0,bool complete_base=true) {
    if(catherine::requested_distortion_filter())return false;
    if(image.layers!=1 || image.depth!=1 || image.rendered || image.storage)return false;
    const bool changed=catherine::distortion_filter::apply(false,image.nightmare_distortion,
        format,image.width,image.height,level,complete_base,data,size);
    if(changed && level==0 && complete_base)
        log("nvn: DistortionFilter=0: nightmare distortion texture neutralized (%u mip levels)",image.levels);
    return changed;
}
}
