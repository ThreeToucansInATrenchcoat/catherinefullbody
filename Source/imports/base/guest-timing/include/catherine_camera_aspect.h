#pragma once
#include "cpu.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "catherine_resolution_live.h"
#include "catherine_refresh.h"

// Only the high-level views initialized from the native window dimensions are
// registered. Independent texture and shadow cameras retain their own aspect.
static inline void catherine_window_camera_created(uint64_t view,uint64_t camera) {
    const uint64_t root=LD64(0x7000cc9498ull);
    if(root && view && camera)
        catherine_resolution_track_camera(view,camera,LD32(root+0x6480),LD32(root+0x6484));
}
static inline void catherine_window_camera_refresh(uint64_t camera) {
    const uint64_t root=LD64(0x7000cc9498ull);
    if(!root || !camera)return;
    uint64_t view=0;
    const float scale=catherine_resolution_camera_scale(camera,LD32(root+0x6480),LD32(root+0x6484),&view);
    if(catherine_ui_canvas_authored_menu()) {
        static unsigned traced=0;
        if(getenv("CATHERINE_TRACE_MENU_CAMERA") && traced++<64) {
            uint32_t bits=LD32(camera+0x19c);float aspect;memcpy(&aspect,&bits,4);
            fprintf(stderr,"[menu-camera] camera=%llx view=%llx scale=%g aspect=%g\n",
                (unsigned long long)camera,(unsigned long long)view,scale,aspect);
        }
    }
    // Authored piano/selector perspective tracks also use camera instances
    // created from animation data rather than a window-view constructor. Apply
    // the menu scene's lens here before its projection is rebuilt.
    if(view && LD64(view+0x290)!=camera) {
        catherine_resolution_forget_camera(camera);view=0;
    }
    // Scene slot zero is the native main screen scene. Cinematic camera tracks
    // (including Trisha's introductions) can replace its camera without creating
    // a window-view object. Identify the currently bound camera by ownership,
    // rather than changing every perspective camera used for texture/shadow work.
    const uint64_t scenes=LD64(0x7000cced98ull);
    const uint64_t screen_scene=scenes?LD64(scenes+0x38):0;
    const int screen_camera=screen_scene && LD64(screen_scene+0x10)==camera;
    if(!view && !screen_camera && !catherine_ui_canvas_authored_menu())return;
    const unsigned width=LD32(root+0x6480),height=LD32(root+0x6484);
    if(!width || !height)return;
    // Native scene updates can restore an authored 16:9 lens after a resize.
    // A relative correction only on the first changed frame leaves that lens
    // stretched thereafter. Screen cameras always use the current target aspect;
    // offscreen/shadow cameras remain outside this registered set.
    const float aspect=(float)width/(float)height;uint32_t bits;memcpy(&bits,&aspect,4);
    if(LD32(camera+0x19c)!=bits || (view && LD32(view+0x380)!=bits)) {
        ST32(camera+0x19c,bits);
        if(view)ST32(view+0x380,bits);
        ST32(camera+0x1a4,LD32(camera+0x1a4)|1u);
    }
}
