#ifndef CATHERINE_NATIVE_BOSS_BLOCK_COLOR_H
#define CATHERINE_NATIVE_BOSS_BLOCK_COLOR_H
#include <stdint.h>
#include <string.h>
#include <math.h>
/* BUILD ONLY. Stateless source-current RGB flow; alpha/scroll/cues unchanged. */
static uint32_t catherine_native_boss_block_color_gain(const Cpu*c,uint64_t owner,uint64_t caller,uint32_t original){
 if(caller!=0x7000195ea0ULL||original!=0x3dcccccdu||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u)||(LD8(0x7000d06360ULL)&1u))return original;
 if(!owner||LD64(owner)!=LD64(0x7000ccb200ULL)+16)return original;
 uint64_t h=LD64(0x7000cca5d8ULL),world=h?LD64(h):0,vt=LD64(0x7000ccb650ULL)+16;
 if(!world||LD64(world)!=vt)return original;uint64_t stage=LD64(world+0x668);if(!stage||LD64(stage)!=vt)return original;
 uint32_t night=LD32(stage+0x18);if(night<1||night>10||LD8(stage+0x28)||LD32(stage+0x494))return original;
 h=LD64(0x7000ccb640ULL);uint64_t task=h?LD64(h):0;if(!task||LD64(task)!=LD64(0x7000ccb638ULL)+16||LD32(task+8)!=32)return original;
 uint64_t frame=catherine_announcement_frame_clock();uint32_t db=(uint32_t)frame;if(!(frame>>32)||db>0x3dcccccdu)return original;
 float dt,gain;memcpy(&dt,&db,4);memcpy(&gain,&original,4);unsigned mx=__builtin_ia32_stmxcsr();Cpu q=*c;rt_fpcr_sync(&q);
 double step=fmin((double)dt*30.,1.);uint32_t result=original;if(step<1.){float value=(float)(-expm1(log1p(-(double)gain)*step));memcpy(&result,&value,4);}__builtin_ia32_ldmxcsr(mx);return result;
}
#endif
