#ifndef CATHERINE_NATIVE_GAUGE_CURVE_H
#define CATHERINE_NATIVE_GAUGE_CURVE_H
#include "cpu.h"
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif
void catherine_native_gauge_reset(void);
void catherine_native_gauge_clip(const Cpu*);
void catherine_native_gauge_D_prepare(const Cpu*,uint64_t,uint64_t);
u128 catherine_native_gauge_rotation_bits(const Cpu*,uint64_t,u128);
void catherine_native_gauge_begin(const Cpu*,uint64_t);
void catherine_native_gauge_curve(const Cpu*,uint64_t);
void catherine_native_gauge_prepare(const Cpu*,uint64_t,unsigned);
void catherine_native_gauge_needle_begin(const Cpu*,uint64_t,uint32_t);
void catherine_native_gauge_capture_normal(const Cpu*,uint64_t,uint32_t);
void catherine_native_gauge_capture_impulse(const Cpu*,uint64_t,uint32_t);
void catherine_native_gauge_needle_commit(const Cpu*,uint64_t);
u128 catherine_native_gauge_bits(const Cpu*,uint64_t,u128);
#ifdef CATHERINE_NATIVE_GAUGE_IMPLEMENTATION
#include "simd.h"
#include <immintrin.h>
int catherine_high_refresh_active(void);int catherine_native_presentation_enabled(void);
uint64_t catherine_announcement_frame_clock(void);float catherine_timing_progress(void);unsigned catherine_timing_tick(void);
void f_70005c8010(Cpu*);void f_70005c8020(Cpu*);
#ifndef CATHERINE_GAUGE_PRIVATE_BEGIN
#define CATHERINE_GAUGE_PRIVATE_BEGIN(p,n) ((void)0)
#define CATHERINE_GAUGE_PRIVATE_END() ((void)0)
#endif
typedef struct {uint32_t phase,counter,duration,direction,depth_bits;float progress;} GaugeCurveInput;
typedef struct {uint32_t role0[3],role1[3];} GaugeCurveOutput;
static void gauge_entrance(Cpu*c,uint64_t x19,float index,bool native_fraction){
Flags F={0};uint64_t x0=0,x1=0,x8=0,x9=0,x30=0;
L_700006fbd4:;
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006fbe8; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x65cull; c->v[0] = LD32(ea); }
    goto L_700006fc04;
L_700006fbe8:;
    { uint64_t ea = x19 + 60; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000719000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    if(native_fraction){FP_SETS(0,index);}else{FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));}
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
L_700006fc04:;
    x30 = 0x700006fc08ull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 9, 0, 1);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    x30 = 0x700006fc1cull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x3f800000ull;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x8bcull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_SUB, 0, 8, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x8 + 0x8bcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    fp_op_s(c, FOP_ADD, 10, 0, 1);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[21] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700006fc50ull; c->x[8] = x8; c->x[30] = x30; f_70005c8020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf88ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700079f000ull);
    x8 = (uint64_t)(x8 + 0x930ull);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)c->x[21] << 2); c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); x8 = (uint64_t)(b); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    { uint64_t ea = x19 + 0x88ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0xc8ull; ST32(ea, (uint32_t)x9); }
    fp_op_s(c, FOP_ADD, 0, 2, 0);
    { uint64_t ea = x19 + 0x80ull; ST32(ea, VS32(10)); }
    { uint64_t ea = x19 + 0xc0ull; ST32(ea, VS32(10)); }
    { uint64_t ea = x19 + 0x84ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0xc4ull; ST32(ea, VS32(0)); }

}

static void gauge_exit(Cpu*c,uint64_t x19,float index,bool native_fraction){
Flags F={0};uint64_t x0=0,x1=0,x8=0,x9=0,x30=0;
    { uint64_t ea = x19 + 60; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000719000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = x8 + 0xf70ull; c->v[8] = LD32(ea); }
    if(native_fraction){FP_SETS(0,index);}else{FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));}
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x30 = 0x700006f1e0ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c8020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    fp_op_s(c, FOP_MUL, 8, 0, 8);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700006f1ecull; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x3f800000ull;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x3f4ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x8 + 0x8bcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    fp_op_s(c, FOP_MUL, 3, 0, 9);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    fp_op_s(c, FOP_SUB, 10, 1, 3);
    c->x[21] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700006f220ull; c->x[8] = x8; c->x[30] = x30; f_70005c8020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700079f000ull);
    x8 = (uint64_t)(x8 + 0x930ull);
    fp_op_s(c, FOP_MUL, 3, 0, 9);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)c->x[21] << 2); c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x88ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xc8ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 3, 1);
    { uint64_t ea = x19 + 128; ST32(ea, VS32(10)); ST32(ea + 4, VS32(0)); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    { uint64_t ea = x19 + 192; ST32(ea, VS32(10)); ST32(ea + 4, VS32(0)); }


}

static void gauge_matrix_argument(Cpu*c,uint64_t pose){uint64_t x1=0;
    { uint64_t ea = pose; c->v[0] = LD128(ea); }
    c->v[1] = VS32(0) ^ 0x80000000u;
    c->v[2] = 0u;
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 128; c->v[1] = LD128(ea); }
    VW(vu8, 1, 7, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[2])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 4, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    ((sa64 *)&c->v[2])[1] = ((sa64 *)&c->v[3])[0];
    VW(vu8, 1, 3, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 17, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 16, SHUF(VREG(vu32, 1), VREG(vu32, 7), 0, 4, 1, 5));
    VW(vu32, 1, 6, SHUF(VREG(vu32, 0), VREG(vu32, 3), 0, 4, 1, 5));
    VW(vu8, 0, 17, SHUF(VREG(vu8, 17), VREG(vu8, 17), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[17])[0];
    SV_FOP_S(FOP_MUL, 1, 17, VREG(vf32, 0), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 6), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 16), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 6), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 17), VREG(vf32, 3), (vf32){});
    x1 = (uint64_t)(c->x[29] - 0x70ull);
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    VW(vu8, 1, 7, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 0), VREG(vf32, 5), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 4), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 4), VREG(vu8, 4), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 3), VREG(vu32, 4), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    c->x[2] = (uint32_t)(0u | 0x1ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 5), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[16])[0];
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 3), VREG(vu8, 4), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 6), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    { uint64_t ea = c->x[29] - 96; c->v[1] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    { uint64_t ea = c->x[29] - 96; ST128(ea, c->v[0]); }

}
static int gauge_curve(const Cpu*source,const GaugeCurveInput*in,GaugeCurveOutput*out){
 if((in->phase!=4&&in->phase!=6)||!in->duration||in->duration>0x7fffffffu||in->counter>=in->duration||in->direction>1||source->fpcr)return 0;
 uint32_t pb;memcpy(&pb,&in->progress,4);if(pb>=0x3f800000u)return 0;
 _Alignas(16)unsigned char local[0x180]={0},private_stack[0x1000]={0};uint64_t a=(uintptr_t)local;
 CATHERINE_GAUGE_PRIVATE_BEGIN(a,sizeof local);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)private_stack,sizeof private_stack);
 ST32(a+0x38,in->depth_bits);ST32(a+0x3c,in->counter);ST32(a+0x40,in->duration);ST8(a+0xd,in->direction);
 Cpu copy=*source;Cpu*c=&copy;c->sp=(uintptr_t)private_stack+sizeof private_stack-0x100;unsigned mx=_mm_getcsr();rt_fpcr_sync(c);
 FP_SETS(0,fromint_s(c,in->counter,32,0,0));c->v[1]=pb;fp_op_s(c,FOP_ADD,0,0,1);float index=VSF32(0);
 if(in->phase==4)gauge_entrance(c,a,index,1);else gauge_exit(c,a,index,1);
 for(unsigned k=0;k<3;k++){out->role0[k]=LD32(a+0x80+4*k);out->role1[k]=LD32(a+0xc0+4*k);}
 _mm_setcsr(mx);CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();return 1;
}

#include "gauge_composed_math.h"
typedef struct {uint64_t owner,job,models[2],sdk[2],frame,generation;GaugeCurveInput pre;} GaugeBegin;
typedef struct {uint64_t sdk,model;uint32_t original[3],native[3],clip_original[2][3],clip_native[2][3];unsigned clip_valid[2],valid;} GaugeSink;
static struct {GaugeBegin begin,interval;GaugeSink sinks[2];uint32_t logical[6];uint64_t last_epoch;unsigned active,armed,blocked,event;} ng;
static void ng_rotation_prepare(const Cpu*,uint64_t,unsigned);
static uint64_t ng_owner_thread,ng_generation=1;static __thread unsigned char ng_tls;
static uint64_t ng_thread(void){return(uintptr_t)&ng_tls;}
void catherine_native_gauge_reset(void){__atomic_add_fetch(&ng_generation,1,__ATOMIC_ACQ_REL);}
static int ng_scope(uint64_t o,uint64_t*job,uint64_t*models,uint64_t*sdk){
 if(!o||LD64(o)!=0x70009f52a0ull)return 0;uint64_t h=LD64(0x7000cc96c8ull);if(!h||LD64(h)!=o)return 0;
 if(LD64(o+0x168)!=LD64(0x7000cc9058ull)+16)return 0;*job=LD64(o+0x170);
 if(!*job||LD64(*job)!=LD64(0x7000cc9fe8ull)+16)return 0;
 if(LD64(*job+0x150)!=0x700006eb60ull||LD64(*job+0x10)!=o)return 0;
 for(unsigned r=0;r<2;r++){models[r]=LD64(o+0x58+r*8);sdk[r]=0;if(models[r]){if(LD64(models[r])!=0x70009f5a10ull)return 0;sdk[r]=LD64(models[r]+0x4a8);}}
 return 1;
}
static int ng_same(const GaugeBegin*a,const GaugeBegin*b){return a->owner==b->owner&&a->job==b->job&&a->generation==b->generation&&a->models[0]==b->models[0]&&a->models[1]==b->models[1]&&a->sdk[0]==b->sdk[0]&&a->sdk[1]==b->sdk[1]&&a->pre.phase==b->pre.phase&&a->pre.duration==b->pre.duration&&a->pre.direction==b->pre.direction&&a->pre.depth_bits==b->pre.depth_bits;}
void catherine_native_gauge_begin(const Cpu*c,uint64_t o){
 uint64_t thread=ng_thread(),claimed=__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE);
 if(claimed&&claimed!=thread)return;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||c->fpcr||c->x[30]!=0x700006eba4ull){if(claimed==thread)ng.active=ng.armed=0;return;}
 if(!claimed){uint64_t zero=0;if(!__atomic_compare_exchange_n(&ng_owner_thread,&zero,thread,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)&&zero!=thread)return;}
 ng.active=0;ng.event=0;memset(ng.sinks,0,sizeof ng.sinks);uint64_t frame=catherine_announcement_frame_clock();uint32_t epoch=frame>>32;
 if(!epoch||(uint32_t)frame>0x3dcccccdu||(LD8(0x7000d06360ull)&1u)){ng.armed=0;return;}
 if(ng.last_epoch==epoch){ng.blocked=1;ng.armed=0;return;}
 if(ng.last_epoch&&(uint32_t)(epoch-ng.last_epoch)!=1u)ng.armed=0;ng.last_epoch=epoch;ng.blocked=0;
 GaugeBegin b;memset(&b,0,sizeof b);b.owner=o;b.frame=frame;b.generation=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE);
 if(!ng_scope(o,&b.job,b.models,b.sdk)){ng.armed=0;return;}
 b.pre.phase=LD32(o+8);b.pre.counter=LD32(o+0x3c);b.pre.duration=LD32(o+0x40);b.pre.direction=LD8(o+0xd);b.pre.depth_bits=LD32(o+0x38);b.pre.progress=catherine_timing_progress();
 uint32_t pb;memcpy(&pb,&b.pre.progress,4);
 if((b.pre.phase!=3&&b.pre.phase!=4&&b.pre.phase!=5&&b.pre.phase!=6)||(b.pre.phase!=3&&b.pre.phase!=5&&(!b.pre.duration||b.pre.duration>0x7fffffffu||b.pre.counter>=b.pre.duration))||b.pre.direction>1||pb>=0x3f800000u||(b.pre.depth_bits&0x7f800000u)==0x7f800000u){ng.armed=0;return;}
 if(!ng_same(&b,&ng.interval))ng.armed=0;ng.begin=b;ng.active=1;
}
void catherine_native_gauge_curve(const Cpu*c,uint64_t o){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread()||!ng.active||ng.blocked||o!=ng.begin.owner||c->fpcr)return;
 if(ng.begin.frame!=catherine_announcement_frame_clock()||ng.begin.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE)||!catherine_timing_tick())return;
 GaugeBegin b=ng.begin;if(!ng_scope(o,&b.job,b.models,b.sdk))return;
 b.pre.phase=LD32(o+8);b.pre.counter=LD32(o+0x3c);b.pre.duration=LD32(o+0x40);b.pre.direction=LD8(o+0xd);b.pre.depth_bits=LD32(o+0x38);
 if((b.pre.phase!=4&&b.pre.phase!=6)||!b.pre.duration||b.pre.duration>0x7fffffffu||b.pre.counter>=b.pre.duration||b.pre.direction>1)return;
 ng.begin=b;ng.event=1;
}
void catherine_native_gauge_prepare(const Cpu*c,uint64_t o,unsigned role){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread())return;
 if(!ng.active||ng.blocked||role>=2||o!=ng.begin.owner)return;GaugeBegin b=ng.begin;
 if(b.pre.phase==5){ng_rotation_prepare(c,o,role);return;}
 if(c->x[30]!=(role?0x7000070150ull:0x700006ff1cull))return;
 if(b.frame!=catherine_announcement_frame_clock()||b.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE)||LD32(o+8)!=b.pre.phase){ng.armed=0;return;}
 uint32_t counter=LD32(o+0x3c);if(ng.event&&counter==b.pre.counter+1&&catherine_timing_tick()){ng.interval=b;ng.armed=1;}
 else if(!ng.armed||!ng_same(&b,&ng.interval)||counter!=ng.interval.pre.counter+1)return;
 GaugeCurveInput current=ng.interval.pre;current.progress=b.pre.progress;uint32_t pb;memcpy(&pb,&current.progress,4);if(!pb)return;
 if(LD64(0x7000cc8098ull)!=0x70054f6928ull||LD64(0x7000cc80a0ull)!=0x70054efd38ull)return;
 GaugeCurveOutput original,native;GaugeCurveInput zero=current;zero.progress=0;
 if(!gauge_curve(c,&zero,&original)||!gauge_curve(c,&current,&native))return;
 for(unsigned r=0;r<2;r++)for(unsigned k=0;k<3;k++)if(LD32(o+(r?0xc0:0x80)+4*k)!=(r?original.role1:original.role0)[k]){ng.armed=0;return;}
 for(unsigned r=0;r<2;r++)for(unsigned k=0;k<3;k++)ng.logical[r*3+k]=LD32(o+(r?0xc0:0x80)+4*k);
 if(!b.models[role]||!b.sdk[role])return;
 _Alignas(16)unsigned char local[0x400]={0},pose[16]={0};CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)local,sizeof local);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)pose,sizeof pose);
 const uint64_t source_frame=c->x[29];unsigned host=_mm_getcsr();
 for(unsigned pass=0;pass<2;pass++){
  memcpy(local+0x200-144,(const void*)(uintptr_t)(source_frame-144),144);Cpu copy=*c;copy.x[29]=(uintptr_t)local+0x200;rt_fpcr_sync(&copy);
  memcpy(pose,pass?(role?native.role1:native.role0):(role?original.role1:original.role0),12);ST32((uintptr_t)pose+12,LD32(o+(role?0xc0:0x80)+12));
  gauge_matrix_argument(&copy,(uintptr_t)pose);memcpy(pass?ng.sinks[role].native:ng.sinks[role].original,local+0x200-112+16,12);
 }
 _mm_setcsr(host);CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();ng.sinks[role].model=b.models[role];ng.sinks[role].sdk=b.sdk[role];ng.sinks[role].valid=1;
}
u128 catherine_native_gauge_bits(const Cpu*c,uint64_t sdk,u128 original){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread())return original;
 if(!ng.active||ng.blocked||c->x[30]!=0x700008ad00ull)return original;
 unsigned matching=0;for(unsigned r=0;r<2;r++)matching|=ng.sinks[r].valid&&ng.sinks[r].sdk==sdk&&c->x[20]==ng.sinks[r].model+0x4a0;if(!matching)return original;
 if(c->fpcr||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u))return original;
 if(ng.begin.frame!=catherine_announcement_frame_clock()||ng.begin.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE))return original;
 uint64_t job,models[2],nodes[2];if(!ng_scope(ng.begin.owner,&job,models,nodes)||job!=ng.begin.job)return original;
 uint64_t o=ng.begin.owner;if(LD32(o+8)!=ng.begin.pre.phase||LD32(o+0x3c)!=ng.interval.pre.counter+1||LD32(o+0x40)!=ng.begin.pre.duration||LD8(o+0xd)!=ng.begin.pre.direction||LD32(o+0x38)!=ng.begin.pre.depth_bits)return original;
 for(unsigned r=0;r<2;r++)for(unsigned k=0;k<3;k++)if(LD32(o+(r?0xc0:0x80)+4*k)!=ng.logical[r*3+k])return original;
 for(unsigned r=0;r<2;r++){GaugeSink*t=&ng.sinks[r];if(!t->valid||t->sdk!=sdk||c->x[20]!=t->model+0x4a0||models[r]!=t->model||nodes[r]!=sdk)continue;
  /* The same frame's Model update can republish Source XYZ after 887C0.
     Keep the current-parameter tag, and permit only these actual 8ACE0 callers. */
  if(c->x[29]!=c->sp+16){t->valid=0;return original;}
  uint64_t caller=LD64(c->sp+24);
  if(caller!=0x70000889a8ull&&caller!=0x7000087d9cull){t->valid=0;return original;}
  unsigned index=caller==0x7000087d9cull;const uint32_t*expected=t->clip_valid[index]?t->clip_original[index]:t->original;const uint32_t*wanted=t->clip_valid[index]?t->clip_native[index]:t->native;
  if(memcmp(&original,expected,12)){t->valid=0;return original;}u128 result=original;memcpy(&result,wanted,12);
#ifdef CATHERINE_GAUGE_TEST_APPLIED
 CATHERINE_GAUGE_TEST_APPLIED();
#endif
 return result;}
 return original;
}

#include "gauge_needle_policy.h"
#include "gauge_clip_policy.h"

#endif
#ifdef __cplusplus
}
#endif
#endif
