#pragma once
#include <algorithm>
#include "catherine_settings_win.h"
#include "config_pc_host.h"

namespace catherine {
// A menu edit changes the Config draft. The renderer sees it only after Apply.
inline int graphics_menu_setting(unsigned field,int change) {
    if(field<PC_VSYNC||field>PC_FAST_CUTSCENE_SKIP)return -1;
    auto value=host_settings();int index=0,count=2;
    static constexpr int internal[]{1,0,2,3,4},shadows[]{0,2048,4096,8192,16384},dof[]{0,25,50,100};
    const int *choices=nullptr;int *setting=nullptr;bool *toggle=nullptr;
    switch(field) {
    case PC_FPS_COUNTER:setting=&value.fps_counter;count=5;break;
    case PC_CLASSIC_FONT:toggle=&value.classic_font;break;
    case PC_FAST_CUTSCENE_SKIP:toggle=&value.fast_cutscene_skip;break;
    case PC_SKIP_INTRO:toggle=&value.skip_startup_logos;break;
    case PC_VSYNC:toggle=&value.vsync;break;
    case PC_INTERNAL_RESOLUTION:choices=internal;setting=&value.internal_upscaling;count=5;break;
    case PC_SHADOW_RESOLUTION:choices=shadows;setting=&value.shadow_resolution;count=5;break;
    case PC_SHADOW_FILTERING:toggle=&value.shadow_filtering;break;
    case PC_DOF_QUALITY:choices=dof;setting=&value.depth_of_field_scale;count=4;break;
    case PC_DISTORTION_FILTER:toggle=&value.distortion_filter;break;
    case PC_SUPERSAMPLING:toggle=&value.supersampling;break;
    case PC_ANISOTROPIC_FILTERING:
        count=6;index=value.anisotropic_filtering==1?0:value.anisotropic_filtering==0?1:
            value.anisotropic_filtering_level<=2?2:value.anisotropic_filtering_level<=4?3:value.anisotropic_filtering_level<=8?4:5;break;
    }
    if(toggle)index=*toggle;
    if(setting){if(choices){auto found=std::find(choices,choices+count,*setting);index=found==choices+count?0:int(found-choices);}else index=*setting;}
    if(!change)return index;
    index=change>=100?std::clamp(change-100,0,count-1):(index+count+(change<0?-1:1))%count;
    if(toggle)*toggle=index!=0;
    if(setting)*setting=choices?choices[index]:index;
    if(field==PC_ANISOTROPIC_FILTERING){value.anisotropic_filtering=index==0?1:index==1?0:2;if(index>=2)value.anisotropic_filtering_level=1<<(index-1);}
    return store_host_settings(value);
}
}
