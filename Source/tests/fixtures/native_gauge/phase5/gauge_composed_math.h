#ifndef CATHERINE_GAUGE_COMPOSED_MATH_H
#define CATHERINE_GAUGE_COMPOSED_MATH_H
#include <math.h>
void f_70002f3a50(Cpu*);
/* Build-only phase5 normal-branch math prototype, not a production owner API. */
typedef struct {
 uint32_t used_normal, target_normal, damping24, current_impulse, source_angle;
 uint32_t initialized, phase, flag10, mode6, source_fpcr;
 uint32_t damping_segment, used_counter, ramp_threshold, ramp_amplitude, post_normal;
 uint32_t damping20, ramp_threshold20, ramp_amplitude20;
} NeedleOperands;
static uint32_t needle_bits(float x){uint32_t b;memcpy(&b,&x,4);return b;}
static float needle_float(uint32_t b){float x;memcpy(&x,&b,4);return x;}
static uint32_t needle_angle(Cpu*c,uint32_t normalized,uint32_t impulse,uint32_t damp){
 c->v[0]=normalized;c->v[1]=impulse;fp_op_s(c,FOP_ADD,0,0,1);
 c->v[1]=0xbf000000u;fp_op_s(c,FOP_ADD,0,0,1);
 c->v[1]=0x3f490fdbu;fp_op_s(c,FOP_MUL,0,0,1);
 c->v[1]=damp;fp_op_s(c,FOP_SUB,0,0,1);
 float a=VSF32(0);
 if(needle_float(damp)>0.f){if(a>needle_float(0x3ec90fdbu))return 0x3ec90fdbu;if(a<needle_float(0xbec90fdbu))return 0xbec90fdbu;}
 return VS32(0);
}
typedef struct { uint32_t angle, damping20, damping24, used_normal, applied; } NeedleVisual;
static uint32_t needle_curve_inner(const Cpu*source,const NeedleOperands*in,float p,unsigned native_enabled,NeedleVisual*out){
 if(out)*out=(NeedleVisual){in->source_angle,in->damping20,in->damping24,in->used_normal,0};
 // Disabled/unknown producer returns before touching CPU or host FP policy.
 if(!native_enabled||!in->initialized||in->phase!=5||in->flag10||in->mode6)return in->source_angle;
 if(in->damping_segment<1||in->damping_segment>2)return in->source_angle;
 if(in->damping_segment==1&&(!in->ramp_threshold||in->used_counter>=in->ramp_threshold))return in->source_angle;
 if(in->source_fpcr||source->fpcr)return in->source_angle;
 if(!isfinite(p)||p<0.f||p>=1.f)return in->source_angle;
 if(p==0.f)return in->source_angle;
 float n=needle_float(in->used_normal),target=needle_float(in->target_normal),d=needle_float(in->damping24),impulse=needle_float(in->current_impulse);
 if(!isfinite(n)||!isfinite(target)||!isfinite(d)||!isfinite(impulse)||n<0.f||n>1.f||target<0.f||target>1.f)return in->source_angle;
 unsigned mx=__builtin_ia32_stmxcsr();Cpu c=*source;rt_fpcr_sync(&c);
 // Exact Source anchor, including last-bounce pre-snap normal, is mandatory.
 if(needle_angle(&c,in->used_normal,in->current_impulse,in->damping24)!=in->source_angle){__builtin_ia32_ldmxcsr(mx);return in->source_angle;}
 if(!isfinite(needle_float(in->damping20))||!isfinite(needle_float(in->ramp_amplitude20))){__builtin_ia32_ldmxcsr(mx);return in->source_angle;}
 float retention=(float)pow(.75,(double)p);
 c.v[0]=in->used_normal;c.v[1]=in->target_normal;fp_op_s(&c,FOP_SUB,1,1,0);
 c.v[2]=needle_bits(1.f-retention);fp_op_s(&c,FOP_MUL,1,1,2);fp_op_s(&c,FOP_ADD,0,0,1);uint32_t norm=(uint32_t)c.v[0];
 uint32_t damp;
 if(in->damping_segment==2){c.v[0]=in->damping24;c.v[1]=needle_bits(retention);fp_op_s(&c,FOP_MUL,0,0,1);damp=(uint32_t)c.v[0];}
 else {
  float amp=needle_float(in->ramp_amplitude);
  if(!isfinite(amp)){__builtin_ia32_ldmxcsr(mx);return in->source_angle;}
  c.v[0]=needle_bits((float)in->used_counter+p);c.v[1]=needle_bits((float)in->ramp_threshold);fp_op_s(&c,FOP_DIV,0,0,1);c.v[1]=in->ramp_amplitude;fp_op_s(&c,FOP_MUL,0,0,1);damp=(uint32_t)c.v[0];
 }
 uint32_t damp20;
 if(!in->ramp_threshold20){__builtin_ia32_ldmxcsr(mx);return in->source_angle;}
 if(in->used_counter>=in->ramp_threshold20){c.v[0]=in->damping20;c.v[1]=needle_bits(retention);fp_op_s(&c,FOP_MUL,0,0,1);damp20=(uint32_t)c.v[0];}
 else {c.v[0]=needle_bits((float)in->used_counter+p);c.v[1]=needle_bits((float)in->ramp_threshold20);fp_op_s(&c,FOP_DIV,0,0,1);c.v[1]=in->ramp_amplitude20;fp_op_s(&c,FOP_MUL,0,0,1);damp20=(uint32_t)c.v[0];}
 // Finite bounce activation remains an authored discrete event. Never blend keys.
 uint32_t result=needle_angle(&c,norm,in->current_impulse,damp);
 if(out)*out=(NeedleVisual){result,damp20,damp,norm,1};
 __builtin_ia32_ldmxcsr(mx);return result;
}

static uint32_t needle_curve(const Cpu*s,const NeedleOperands*i,float p,unsigned on,NeedleVisual*out){unsigned mx=_mm_getcsr();uint32_t result=needle_curve_inner(s,i,p,on,out);_mm_setcsr(mx);return result;}

static void source_board(Cpu*c,uint64_t x19){Flags F={0};uint64_t x0=0,x1=0,x8=0,x9=0,x30=0;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x64ull; c->v[8] = LD32(ea); }
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    fp_op_s(c, FOP_SUB, 2, 8, 0);
    { uint64_t ea = x19 + 0x24ull; ST32(ea, VS32(1)); }
    VW(vu32, 1, 1, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    x9 = (uint32_t)(0xaaa1ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    c->v[7] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), vsplat_s(VREG(vf32, 2), 0, 1), (vf32){});
    c->v[1] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    VW(vu64, 1, 1, VREG(vu64, 0) & VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 1) | 0x3f0000003f000000ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 2, SHUF(VREG(vu32, 2), VREG(vu32, 2), 0, 0, 0, 0));
    VW(vu32, 1, 0, vtoint_s(c, VREG(vf32, 0), 3, 0, 0));
    VW(vu64, 1, 7, VREG(vu64, 0) & VREG(vu64, 7));
    VW(vf32, 1, 1, vfromint_s(c, VREG(vu32, 0), 0, 0));
    c->x[10] = (uint64_t)(0x7000cc9000ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x650ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(c->sp + 0x20ull);
    x1 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 1), (vf32){});
    x8 = (uint64_t)(c->sp + 0x0ull);
    x0 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x9);
    x9 = (uint32_t)(0xffdfull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x9);
    x9 = (uint32_t)(0xc1a0ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3f7f0000ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    c->v[5] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    VW(vu32, 1, 7, VREG(vu32, 7) + VREG(vu32, 6));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 16), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu64, 1, 3, VREG(vu64, 0) & VREG(vu64, 6));
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    c->v[16] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 4), (vf32){});
    VW(vu32, 1, 3, (vu32)(VREG(vs32, 3) == 0));
    VW(vu64, 1, 5, VREG(vu64, 7) & VREG(vu64, 6));
    VW(vu64, 1, 0, VREG(vu64, 0) & VREG(vu64, 16));
    VW(vu32, 1, 4, (vu32)(VREG(vs32, 5) == 0));
    VW(vu64, 1, 3, (VREG(vu64, 3) & VREG(vu64, 1)) | (~VREG(vu64, 3) & VREG(vu64, 2)));
    VW(vu32, 1, 0, (vu32)(VREG(vs32, 0) == 0));
    VW(vu64, 1, 7, VREG(vu64, 7) & VREG(vu64, 16));
    VW(vu32, 1, 7, (vu32)(VREG(vs32, 7) == 0));
    VW(vu32, 1, 6, VREG(vu32, 3) ^ 0x80000000u);
    VW(vu64, 1, 4, (VREG(vu64, 4) & VREG(vu64, 1)) | (~VREG(vu64, 4) & VREG(vu64, 2)));
    VW(vu32, 1, 1, VREG(vu32, 4) ^ 0x80000000u);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x9);
    x9 = (uint32_t)(0xaa3eull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3d320000ull);
    VW(vu64, 1, 0, (VREG(vu64, 0) & VREG(vu64, 3)) | (~VREG(vu64, 0) & VREG(vu64, 6)));
    c->v[6] = 0u;
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x9);
    x9 = (uint64_t)(0x7000783000ull);
    VW(vu64, 1, 7, (VREG(vu64, 7) & VREG(vu64, 4)) | (~VREG(vu64, 7) & VREG(vu64, 1)));
    VW(vu32, 1, 2, VREG(vu32, 0) ^ 0x80000000u);
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[6])[0];
    VW(vu8, 1, 1, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[7])[1] = ((sa32 *)&c->v[6])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[1])[1] = ((sa32 *)&c->v[6])[0];
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[6])[0];
    { uint64_t ea = x9 + 0x940ull; c->v[6] = LD128(ea); }
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    c->v[1] = 0x0ull;
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[2])[0];
    x9 = (uint64_t)(0x700078a000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 7), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 7), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 7), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 5), VREG(vf32, 1), (vf32){});
    { uint64_t ea = x9 + 0xbd0ull; c->v[5] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    x9 = (uint64_t)(0x700078b000ull);
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    { uint64_t ea = x9 + 0x320ull; c->v[3] = LD128(ea); }
    x9 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x9 + 0x1a0ull; c->v[5] = LD128(ea); }
    x9 = (uint64_t)(0x700078a000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 4), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 3), vsplat_s(VREG(vf32, 2), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 5), vsplat_s(VREG(vf32, 4), 1, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 5), vsplat_s(VREG(vf32, 2), 1, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 5), vsplat_s(VREG(vf32, 0), 1, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 6), VREG(vf32, 1), (vf32){});
    { uint64_t ea = x9 + 0xbe0ull; c->v[6] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 7, VREG(vf32, 16), VREG(vf32, 7), (vf32){});
    x9 = (uint64_t)(c->x[10] + 0x10ull);
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 5), VREG(vf32, 3), (vf32){});
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x9); }
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 6), vsplat_s(VREG(vf32, 2), 2, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 6), vsplat_s(VREG(vf32, 0), 2, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 6), vsplat_s(VREG(vf32, 4), 2, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 4), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    { uint64_t ea = c->sp + 48; ST128(ea, c->v[1]); ST128(ea + 16, c->v[2]); }
    { uint64_t ea = c->sp + 0x50ull; ST128(ea, c->v[0]); }
    x30 = 0x700006f84cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xa8ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xa0ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xe8ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xe0ull; ST64(ea, x8); }
}

typedef struct { uint32_t a0[4],e0[4],angle; } NeedleBoardOutput;
static bool needle_board_curve(const Cpu*source,const NeedleOperands*in,float p,unsigned on,NeedleBoardOutput*out){
 NeedleVisual v={0};needle_curve(source,in,p,on,&v);if(!v.applied)return false;
 _Alignas(16) unsigned char owner_[0x180]={0},stack_[0x1000]={0};uint64_t owner=(uintptr_t)owner_;CATHERINE_GAUGE_PRIVATE_BEGIN(owner,sizeof owner_);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)stack_,sizeof stack_);
 unsigned mx=__builtin_ia32_stmxcsr();Cpu private_cpu=*source;rt_fpcr_sync(&private_cpu);private_cpu.sp=(uintptr_t)stack_+sizeof stack_-0x100;private_cpu.v[0]=v.damping20;private_cpu.v[1]=v.damping24;
 source_board(&private_cpu,owner);memcpy(out->a0,owner_+0xa0,16);memcpy(out->e0,owner_+0xe0,16);out->angle=v.angle;
 __builtin_ia32_ldmxcsr(mx);CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();return true;
}

void gauge_private_legacy(Cpu *c) {
    uint64_t x0 = c->x[0], x8 = c->x[8];
    x8 = (uint64_t)(0x7000d06000ull);
    { uint64_t ea = x8 + 0x360ull; uint64_t v = LD8(ea); x0 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; return;
    c->x[0] = x0; c->x[8] = x8; rt_udf(c, 0x70000f632cull);
}

static void gauge_D_actual(Cpu*c,uint64_t x19,uint64_t sp_,float index,bool native_fraction){Flags F={0};uint64_t x0=0,x1=0,x8=0,x30=0;
    { uint64_t ea = x19 + 0x3cull; c->v[0] = LD32(ea); }
    if(native_fraction)FP_SETS(9,index);else { FP_SETS(9, fromint_s(c, VS32(0), 32, 0, 0)); }
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[3]); }
    x30 = 0x7000070328ull; c->x[8] = x8; c->x[30] = x30; gauge_private_legacy(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc6cull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc80ull; c->v[1] = LD32(ea); }
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(1) : VS32(0);
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    x30 = 0x7000070348ull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0xbfc00000ull;
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = x8 + 0xd48ull; c->v[1] = LD32(ea); }
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    fp_op_s(c, FOP_MUL, 0, 3, 1);
    { uint64_t ea = sp_ + 0x0ull; c->v[2] = LD128(ea); }
    fp_op_s(c, FOP_ADD, 0, 2, 0);
    VW(vu32, 1, 1, (vu32){} + (uint32_t)x8);
    c->v[2] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    VW(vu32, 1, 0, SHUF(VREG(vu32, 0), VREG(vu32, 0), 0, 0, 0, 0));
    VW(vu64, 1, 2, VREG(vu64, 1) & VREG(vu64, 2));
    VW(vu64, 1, 2, VREG(vu64, 2) | 0x3f0000003f000000ull);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    VW(vu32, 1, 1, vtoint_s(c, VREG(vf32, 1), 3, 0, 0));
    VW(vf32, 1, 2, vfromint_s(c, VREG(vu32, 1), 0, 0));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 0), VREG(vf32, 0), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xffdfull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xaaa1ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x700078f000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    c->v[4] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    VW(vu64, 1, 6, VREG(vu64, 1) & VREG(vu64, 6));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    c->v[5] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, VREG(vu32, 6) + VREG(vu32, 5));
    VW(vu64, 1, 6, VREG(vu64, 1) & VREG(vu64, 5));
    VW(vu64, 1, 5, VREG(vu64, 3) & VREG(vu64, 5));
    VW(vu32, 1, 6, (vu32)(VREG(vs32, 6) == 0));
    VW(vu32, 1, 5, (vu32)(VREG(vs32, 5) == 0));
    VW(vu64, 1, 6, (VREG(vu64, 6) & VREG(vu64, 0)) | (~VREG(vu64, 6) & VREG(vu64, 2)));
    VW(vu64, 1, 5, (VREG(vu64, 5) & VREG(vu64, 0)) | (~VREG(vu64, 5) & VREG(vu64, 2)));
    c->v[0] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    VW(vu64, 1, 1, VREG(vu64, 1) & VREG(vu64, 0));
    VW(vu64, 1, 0, VREG(vu64, 3) & VREG(vu64, 0));
    { uint64_t ea = x8 + 0x1a0ull; c->v[3] = LD128(ea); }
    VW(vu32, 1, 1, (vu32)(VREG(vs32, 1) == 0));
    VW(vu32, 1, 2, VREG(vu32, 6) ^ 0x80000000u);
    VW(vu32, 1, 0, (vu32)(VREG(vs32, 0) == 0));
    VW(vu64, 1, 1, (VREG(vu64, 1) & VREG(vu64, 6)) | (~VREG(vu64, 1) & VREG(vu64, 2)));
    VW(vu32, 1, 2, VREG(vu32, 5) ^ 0x80000000u);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu32, 0, 7, SHUF(VREG(vu32, 1), VREG(vu32, 1), 0, 0, 0, 0));
    VW(vu64, 1, 0, (VREG(vu64, 0) & VREG(vu64, 5)) | (~VREG(vu64, 0) & VREG(vu64, 2)));
    VW(vu32, 0, 5, SHUF(VREG(vu32, 1), VREG(vu32, 1), 2, 2, 2, 2));
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 4), VREG(vf32, 0), (vf32){});
    VW(vu32, 1, 4, VREG(vu32, 1) ^ 0x80000000u);
    ((sa32 *)&c->v[5])[0] = ((sa32 *)&c->v[0])[0];
    VW(vu8, 0, 6, SHUF(VREG(vu8, 4), VREG(vu8, 1), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 1, 6, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 1), VREG(vu8, 4), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa32 *)&c->v[6])[1] = ((sa32 *)&c->v[0])[1];
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[7])[0];
    ((sa32 *)&c->v[7])[0] = ((sa32 *)&c->v[0])[0];
    goto L_7000070630;
L_7000070630:;
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    c->v[0] = 0x0ull;
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[7])[0];
    x8 = (uint64_t)(sp_ + 0xd0ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    x1 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    x0 = (uint64_t)(0ull | c->x[20]);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    { uint64_t ea = sp_ + 224; ST128(ea, c->v[0]); ST128(ea + 16, c->v[1]); }
    { uint64_t ea = sp_ + 0x100ull; ST128(ea, c->v[2]); }
    x30 = 0x7000070664ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
}

typedef struct{uint32_t initialized,phase,ownerD,counter,source_angle,legacy_mode;float progress;} GaugeDInput;
static bool gauge_D_curve_inner(const Cpu*source,const GaugeDInput*in,uint32_t out[4]){
 if(!in->initialized||in->phase<4||in->phase>6||in->ownerD!=1||in->legacy_mode!=0||in->counter>0x1000000u||source->fpcr)return false;
 unsigned mx=__builtin_ia32_stmxcsr();
 if(!isfinite(in->progress)||in->progress<0||in->progress>=1||!isfinite(needle_float(in->source_angle)))return false;
 _Alignas(16)unsigned char owner[0x180]={0},stack[0x1000]={0},q[16]={0};CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)owner,sizeof owner);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)stack,sizeof stack);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)q,sizeof q);
 ST32((uintptr_t)owner+0x3c,in->counter);Cpu c=*source;rt_fpcr_sync(&c);c.sp=(uintptr_t)stack+0x700;c.x[20]=(uintptr_t)q;c.v[3]=in->source_angle^0x80000000u;
 gauge_D_actual(&c,(uintptr_t)owner,c.sp,(float)in->counter+in->progress,in->progress!=0);memcpy(out,q,16);
 CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();_mm_setcsr(mx);return true;
}

static bool gauge_D_curve(const Cpu*s,const GaugeDInput*i,uint32_t out[4]){unsigned mx=_mm_getcsr();bool ok=gauge_D_curve_inner(s,i,out);_mm_setcsr(mx);return ok;}

static void gauge_rotation_argument(Cpu*c,uint64_t pose){uint64_t x1=0;
    { uint64_t ea = pose; c->v[0] = LD128(ea); }
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = c->x[29] - 128; c->v[2] = LD128(ea); }
    VW(vu8, 1, 5, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 0), vsplat_s(VREG(vf32, 2), 3, 1), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 5), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 6, SHUF(VREG(vu8, 6), VREG(vu8, 6), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 4, SHUF(VREG(vu32, 2), VREG(vu32, 3), 0, 4, 1, 5));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 2), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 4), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 6, VREG(vf32, 6), VREG(vf32, 16), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 4), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu32, 1, 16, SHUF(VREG(vu32, 0), VREG(vu32, 7), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 16), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 6), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    x1 = (uint64_t)(c->x[29] - 0x90ull);
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 3), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[1];
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = c->x[29] - 128; ST128(ea, c->v[1]); }

}

static void gauge_D0_actual(Cpu*c,uint64_t sp_){Flags F={0};uint64_t x0=0,x1=0,x8=0,x30=0;
L_70000704cc:;
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    c->v[1] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    VW(vu32, 1, 0, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    VW(vu32, 1, 2, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), vsplat_s(VREG(vf32, 3), 0, 1), (vf32){});
    VW(vu32, 1, 3, SHUF(VREG(vu32, 3), VREG(vu32, 3), 0, 0, 0, 0));
    VW(vu64, 1, 1, VREG(vu64, 0) & VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 1) | 0x3f0000003f000000ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 0, vtoint_s(c, VREG(vf32, 0), 3, 0, 0));
    VW(vf32, 1, 1, vfromint_s(c, VREG(vu32, 0), 0, 0));
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 3), VREG(vf32, 2), (vf32){});
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xffdfull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xaaa1ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x700078f000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    c->v[4] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    VW(vu64, 1, 6, VREG(vu64, 0) & VREG(vu64, 6));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    c->v[5] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, VREG(vu32, 6) + VREG(vu32, 5));
    VW(vu64, 1, 6, VREG(vu64, 0) & VREG(vu64, 5));
    VW(vu64, 1, 5, VREG(vu64, 3) & VREG(vu64, 5));
    VW(vu32, 1, 6, (vu32)(VREG(vs32, 6) == 0));
    VW(vu32, 1, 5, (vu32)(VREG(vs32, 5) == 0));
    VW(vu64, 1, 6, (VREG(vu64, 6) & VREG(vu64, 1)) | (~VREG(vu64, 6) & VREG(vu64, 2)));
    VW(vu64, 1, 5, (VREG(vu64, 5) & VREG(vu64, 1)) | (~VREG(vu64, 5) & VREG(vu64, 2)));
    c->v[1] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    VW(vu64, 1, 0, VREG(vu64, 0) & VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 3) & VREG(vu64, 1));
    { uint64_t ea = x8 + 0x1a0ull; c->v[3] = LD128(ea); }
    VW(vu32, 1, 0, (vu32)(VREG(vs32, 0) == 0));
    VW(vu32, 1, 2, VREG(vu32, 6) ^ 0x80000000u);
    VW(vu32, 1, 1, (vu32)(VREG(vs32, 1) == 0));
    VW(vu64, 1, 0, (VREG(vu64, 0) & VREG(vu64, 6)) | (~VREG(vu64, 0) & VREG(vu64, 2)));
    VW(vu32, 1, 2, VREG(vu32, 5) ^ 0x80000000u);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 0, 7, SHUF(VREG(vu32, 0), VREG(vu32, 0), 0, 0, 0, 0));
    VW(vu64, 1, 1, (VREG(vu64, 1) & VREG(vu64, 5)) | (~VREG(vu64, 1) & VREG(vu64, 2)));
    VW(vu32, 0, 5, SHUF(VREG(vu32, 0), VREG(vu32, 0), 2, 2, 2, 2));
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 4), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 4, VREG(vu32, 0) ^ 0x80000000u);
    ((sa32 *)&c->v[5])[0] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 0, 6, SHUF(VREG(vu8, 4), VREG(vu8, 0), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 1, 6, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 0), VREG(vu8, 4), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa32 *)&c->v[6])[1] = ((sa32 *)&c->v[1])[1];
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[7])[0];
    ((sa32 *)&c->v[7])[0] = ((sa32 *)&c->v[1])[0];
L_7000070630:;
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    c->v[0] = 0x0ull;
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[7])[0];
    x8 = (uint64_t)(sp_ + 0xd0ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    x1 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    x0 = (uint64_t)(0ull | c->x[20]);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    { uint64_t ea = sp_ + 224; ST128(ea, c->v[0]); ST128(ea + 16, c->v[1]); }
    { uint64_t ea = sp_ + 0x100ull; ST128(ea, c->v[2]); }
    x30 = 0x7000070664ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];

}
static int gauge_D0_curve(const Cpu*source,uint32_t angle,uint32_t out[4]){
 if(source->fpcr||(angle&0x7f800000u)==0x7f800000u)return 0;
 _Alignas(16) unsigned char stack[0x1000]={0},q[16]={0};
 CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)stack,sizeof stack);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)q,sizeof q);
 unsigned mx=_mm_getcsr();Cpu c=*source;rt_fpcr_sync(&c);c.sp=(uintptr_t)stack+0x700;c.x[20]=(uintptr_t)q;c.v[3]=angle^0x80000000u;
 gauge_D0_actual(&c,c.sp);memcpy(out,q,16);_mm_setcsr(mx);
 CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();return 1;
}

#endif
