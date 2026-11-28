#pragma once
#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"
#include "simd.h"

static inline int native_bone_palette_mode(void) {
    static _Thread_local int mode=-1;
    if(mode<0) {const char* e=getenv("CATHERINE_NATIVE_BONE_PALETTE");mode=e?atoi(e):0;}
    return mode;
}

// Each nonzero input lies in [2^-39,2^60]. Inputs are multiples of 2^-62;
// products and sums are multiples of 2^-124 and cannot become subnormal.
// The four-term sum is bounded by 2^122. This excludes every exceptional
// path in the translated MUL/ADD helpers without inspecting mutable memory.
static inline int native_bone_inputs(const Cpu* c,const unsigned* slots,unsigned count) {
    if(c->fpcr&((uint64_t)3<<22))return 0;
    for(unsigned k=0;k<count;++k) {
        const vu32 mag=(*(const vu32*)&c->v[slots[k]])&0x7fffffffu;
        const vu32 bad=(mag!=0)&((mag<0x2c000000u)|(mag>0x5d800000u));
        if(__builtin_reduce_or(bad))return 0;
    }
    return 1;
}

static inline vf32 native_bone_dot(vf32 b,vf32 w0,vf32 w1,vf32 w2,vf32 w3) {
#pragma clang fp contract(off)
    const vf32 p0=w0*vsplat_s(b,0,1),p1=w1*vsplat_s(b,1,1);
    const vf32 p2=w2*vsplat_s(b,2,1),p3=w3*vsplat_s(b,3,1);
    const vf32 a=p0+p2,d=p1+p3;
    return a+d;
}

static inline int native_bone_palette(Cpu* c,u128 out[4]) {
    static const unsigned slots[]={0,1,20,21,2,3,6,7};
    if(!native_bone_inputs(c,slots,8))return 0;
    const vf32 w0=VREG(vf32,2),w1=VREG(vf32,3),w2=VREG(vf32,6),w3=VREG(vf32,7);
    const vu32 r0=(vu32)native_bone_dot(VREG(vf32,0),w0,w1,w2,w3);
    const vu32 r1=(vu32)native_bone_dot(VREG(vf32,1),w0,w1,w2,w3);
    const vu32 r2=(vu32)native_bone_dot(VREG(vf32,20),w0,w1,w2,w3);
    const vu32 r3=(vu32)native_bone_dot(VREG(vf32,21),w0,w1,w2,w3);
    const vu32 lo01=SHUF(r0,r1,0,4,1,5),hi01=SHUF(r0,r1,2,6,3,7);
    const vu32 lo23=SHUF(r2,r3,0,4,1,5),hi23=SHUF(r2,r3,2,6,3,7);
    out[0]=(u128)SHUF(lo01,lo23,0,1,4,5);
    out[1]=(u128)SHUF(lo01,lo23,2,3,6,7);
    out[2]=(u128)SHUF(hi01,hi23,0,1,4,5);
    out[3]=(u128)SHUF(hi01,hi23,2,3,6,7);
    return 1;
}

static inline void native_bone_palette_observed(int admitted,int verified) {
    static _Thread_local uint64_t accepted=0,compared=0,fallback=0;
    if(!admitted){++fallback;return;}
    ++accepted;compared+=verified!=0;
    if((accepted&65535)==0)
        fprintf(stderr,"Native bone palettes: accepted %llu verified %llu fallback %llu\n",
                (unsigned long long)accepted,(unsigned long long)compared,(unsigned long long)fallback);
}

static inline void native_bone_palette_compare(uint64_t address,const u128 out[4]) {
    for(unsigned k=0;k<4;++k)if(LD128(address+16*k)!=out[k]) {
        fprintf(stderr,"Native bone palette differs from translated matrix, row %u\n",k);
        abort();
    }
    native_bone_palette_observed(1,1);
}
