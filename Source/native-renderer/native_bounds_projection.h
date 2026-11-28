#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "simd.h"
static inline int native_bounds_mode(void){
    static _Thread_local int mode=-1;
    if(mode<0){const char* e=getenv("CATHERINE_NATIVE_BOUNDS");mode=e?atoi(e):0;}
    return mode;
}
static _Thread_local Cpu native_bounds_expected;
static inline int native_bounds_range(vu32 bits,uint32_t low,uint32_t high){
    const vu32 mag=bits&0x7fffffffu;
    return !__builtin_reduce_or((mag!=0)&((mag<low)|(mag>high)));
}
static inline void native_bounds_count(int stage,int verified){
    static _Thread_local uint64_t counts[2],compared[2];
    ++counts[stage];compared[stage]+=verified!=0;
    if(counts[stage]==1||(counts[stage]&1048575)==0)
        fprintf(stderr,"Native bounds stage %d: accepted %llu verified %llu\n",stage,(unsigned long long)counts[stage],(unsigned long long)compared[stage]);
}
static inline void native_bounds_compare(const Cpu* c){
    if(memcmp(c,&native_bounds_expected,sizeof *c)){fprintf(stderr,"Native bounds projection register mismatch\n");abort();}
}
// Each input is zero or [2^-16,2^16]. Products are multiples of 2^-78,
// and the four-term sum is bounded by 2^34: no intermediate can underflow,
// overflow or produce a NaN. Guest loads/stores remain in their original order.
static inline int native_bounds_transform(Cpu* c,int mode,unsigned point,unsigned r0,unsigned r1,unsigned r2,unsigned r3,unsigned destination){
#pragma clang fp contract(off)
    if(!mode||mode==4||(c->fpcr&FPCR_RM))return 0;
    const unsigned slots[5]={point,r0,r1,r2,r3};
    for(unsigned k=0;k<5;++k)if(!native_bounds_range(*(const vu32*)&c->v[slots[k]],0x37800000u,0x47800000u))return 0;
    Cpu* target=c;if(mode==2){native_bounds_expected=*c;target=&native_bounds_expected;}
    const vf32 p=*(const vf32*)&target->v[point];
    const vf32 a=*(const vf32*)&target->v[r0],b=*(const vf32*)&target->v[r1];
    const vf32 d=*(const vf32*)&target->v[r2],e=*(const vf32*)&target->v[r3];
    const vf32 p0=a*vsplat_s(p,0,1),p1=b*vsplat_s(p,1,1),p2=d*vsplat_s(p,2,1),p3=e*vsplat_s(p,3,1);
    const vf32 sum0=p0+p2,sum1=p1+p3;
    target->v[r0]=(u128)sum0;target->v[r1]=(u128)p1;target->v[r2]=(u128)p2;target->v[point]=(u128)sum1;target->v[destination]=(u128)(sum0+sum1);
    native_bounds_count(0,mode==2);return mode==2?2:1;
}
// W is normal and bounded away from zero. Its ARM estimate is built from the
// same integer table, then the original two FMA refinements execute in order.
// Output magnitudes stay normal (or exact zero), even after the final divide.
static inline int native_bounds_reciprocal(Cpu* c,int mode,unsigned wreg,unsigned estimate,unsigned correction,unsigned projected,unsigned destination){
#pragma clang fp contract(off)
    if(!mode||mode==3||(c->fpcr&FPCR_RM))return 0;
    const uint32_t bits=(uint32_t)c->v[wreg],mag=bits&0x7fffffffu;
    if(mag<0x2f800000u||mag>0x4f800000u||!native_bounds_range(*(const vu32*)&c->v[projected],0x18800000u,0x51000000u))return 0;
    Cpu* target=c;if(mode==2){native_bounds_expected=*c;target=&native_bounds_expected;}
    const uint32_t exponent=mag>>23;
    const uint32_t inverse_bits=(bits&0x80000000u)|((253u-exponent)<<23)|(((uint32_t)simd_recip_tab[(bits>>15)&255])<<15);
    const vu32 inverse_words={inverse_bits,inverse_bits,inverse_bits,inverse_bits};
    const vf32 inverse=(vf32)inverse_words,w=*(const vf32*)&target->v[wreg],two={2,2,2,2};
    const vf32 factor=__builtin_elementwise_fma(-inverse,w,two);
    const vf32 refined=inverse*factor;
    const vf32 second=__builtin_elementwise_fma(-refined,w,two);
    const vf32 reciprocal=second*refined;
    target->v[estimate]=(u128)refined;target->v[correction]=(u128)factor;target->v[wreg]=(u128)reciprocal;
    target->v[destination]=(u128)(*(const vf32*)&target->v[projected]*reciprocal);
    native_bounds_count(1,mode==2);return mode==2?2:1;
}
