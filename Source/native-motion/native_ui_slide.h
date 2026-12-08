#pragma once
#include <math.h>
#include <string.h>

extern int catherine_native_presentation_enabled(void);

// Direct continuation of v'=v+3, p'=p +/- v'. No saved poses or endpoints.
static inline int catherine_native_ui_slide_step(uint64_t owner,
                                                uint32_t boundary_bits,
                                                uint32_t delta_bits) {
 float p,v,boundary,dt;uint32_t pb=LD32(owner+0x430ull),vb=LD32(owner+0x434ull);
 memcpy(&p,&pb,4);memcpy(&v,&vb,4);memcpy(&boundary,&boundary_bits,4);memcpy(&dt,&delta_bits,4);
 if(!isfinite(p)||!isfinite(v)||!isfinite(boundary)||boundary==0||
    !isfinite(dt)||dt<0||dt>.1f)return 0;
 if(dt==0)return 1;
 const double h=((double)dt)*30.,distance=((double)v)*h+1.5*h*(h+1.);
 const double next=((double)p)+(boundary<0?-distance:distance);
 p=(float)(boundary<0?fmax(next,boundary):fmin(next,boundary));
 v=(float)(((double)v)+3.*h);
 if(!isfinite(p)||!isfinite(v))return 0;
 memcpy(&pb,&p,4);memcpy(&vb,&v,4);ST32(owner+0x430ull,pb);ST32(owner+0x434ull,vb);return 1;
}
