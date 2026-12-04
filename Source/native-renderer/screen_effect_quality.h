#pragma once
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "catherine_resolution_live.h"
#include "C:/catherine/recomp/Source/platform/render_status.h"
#include "catherine_refresh.h"

namespace nx::nvn::screen_effect_quality {
// Replay/GPU owner only. Preserve each authored fraction of the 1280x720
// screen, and freeze one physical size for all aliases in this submit.
inline unsigned render_width=1280, render_height=720, dof_scale=0;
inline bool enabled() {
    static const bool value=[] {const auto* e=std::getenv("CATHERINE_EFFECT_RESOLUTION");return !e || e[0]!='0';}();
    return value;
}
inline void begin_submit() {
    dof_scale=catherine_depth_of_field_scale();
    render_width=catherine_resolution_applied_width();
    render_height=catherine_resolution_applied_height();
    if(!render_width || !render_height) {render_width=1280;render_height=720;}
    catherine::render_status::render_extent.store((uint64_t(render_width)<<32)|render_height,std::memory_order_release);
}
inline unsigned divisor(unsigned width,unsigned height) {
    if(!width || !height || width>=1280 || 1280%width)return 0;
    const unsigned d=1280/width;
    return (d==2 || d==4 || d==8 || d==16) && height*d==720 ? d : 0;
}
inline bool candidate(const Texture& texture) {
    return enabled() && texture.target==1 && texture.depth<=1 && texture.levels==1 &&
           texture.samples<=1 && !texture.stride && format_aspect(texture.format)==0 &&
           divisor(texture.width,texture.height)!=0;
}
inline VkExtent2D extent(const Texture& texture,bool full_resolution=false) {
    if(full_resolution) {
        const auto configured=dof_scale;
        const auto scale=configured ? configured : (render_height>=1440 ? 100u : 50u);
        return {std::max(1u,(render_width*scale+50)/100),std::max(1u,(render_height*scale+50)/100)};
    }
    const auto d=divisor(texture.width,texture.height);
    return d?VkExtent2D{std::max(1u,(render_width+d/2)/d),std::max(1u,(render_height+d/2)/d)}:
             VkExtent2D{texture.width,texture.height};
}
inline bool scaled(const GpuImage& image) {
    return image.effect_base_width && image.effect_base_height &&
           (image.width!=image.effect_base_width || image.height!=image.effect_base_height);
}
inline int coordinate(int position,unsigned physical,unsigned logical) {
    return int(std::lround(double(position)*physical/logical));
}
inline void raster(const GpuImage& image,VkViewport& viewport,VkRect2D& scissor,bool explicit_viewport,bool explicit_scissor) {
    if(!scaled(image))return;
    const float sx=float(image.width)/image.effect_base_width, sy=float(image.height)/image.effect_base_height;
    if(explicit_viewport) {viewport.x*=sx;viewport.y*=sy;viewport.width*=sx;viewport.height*=sy;}
    if(explicit_scissor) {
        const int right=coordinate(scissor.offset.x+int(scissor.extent.width),image.width,image.effect_base_width);
        const int bottom=coordinate(scissor.offset.y+int(scissor.extent.height),image.height,image.effect_base_height);
        scissor.offset.x=std::clamp(coordinate(scissor.offset.x,image.width,image.effect_base_width),0,int(image.width));
        scissor.offset.y=std::clamp(coordinate(scissor.offset.y,image.height,image.effect_base_height),0,int(image.height));
        scissor.extent.width=unsigned(std::clamp(right-scissor.offset.x,0,int(image.width)-scissor.offset.x));
        scissor.extent.height=unsigned(std::clamp(bottom-scissor.offset.y,0,int(image.height)-scissor.offset.y));
    }
}
inline void rectangle(const GpuImage& image,int32_t* region) {
    if(!scaled(image))return;
    const int right=coordinate(region[0]+region[3],image.width,image.effect_base_width);
    const int bottom=coordinate(region[1]+region[4],image.height,image.effect_base_height);
    region[0]=coordinate(region[0],image.width,image.effect_base_width);
    region[1]=coordinate(region[1],image.height,image.effect_base_height);
    region[3]=right-region[0];region[4]=bottom-region[1];
}
inline void transfer(const GpuImage& source,const GpuImage& target,VkImageCopy& copy,VkImageBlit& blit,bool& direct) {
    if(!scaled(source) && !scaled(target))return;
    const auto position=[](const GpuImage& image,VkOffset3D p) {
        if(scaled(image)) {p.x=coordinate(p.x,image.width,image.effect_base_width);p.y=coordinate(p.y,image.height,image.effect_base_height);}
        return p;
    };
    const VkOffset3D end=position(source,{copy.srcOffset.x+int(copy.extent.width),copy.srcOffset.y+int(copy.extent.height),0});
    copy.srcOffset=position(source,copy.srcOffset);copy.dstOffset=position(target,copy.dstOffset);
    copy.extent.width=unsigned(std::max(0,end.x-copy.srcOffset.x));copy.extent.height=unsigned(std::max(0,end.y-copy.srcOffset.y));
    for(unsigned i=0;i<2;++i) {blit.srcOffsets[i]=position(source,blit.srcOffsets[i]);blit.dstOffsets[i]=position(target,blit.dstOffsets[i]);}
    const double sx=scaled(source)?double(source.width)/source.effect_base_width:1.;
    const double sy=scaled(source)?double(source.height)/source.effect_base_height:1.;
    const double dx=scaled(target)?double(target.width)/target.effect_base_width:1.;
    const double dy=scaled(target)?double(target.height)/target.effect_base_height:1.;
    direct=direct && sx==dx && sy==dy;
}
}
