#pragma once
#include "native_bone_palette.h"

static inline int native_node_local_mode(void) {
    static _Thread_local int mode=-1;
    if(mode<0){const char* e=getenv("CATHERINE_NATIVE_NODE_LOCAL");mode=e?atoi(e):0;}
    return mode;
}
// q/scale inputs are zero or in [2^-17,2^32]. Quadratic quaternion
// terms are multiples of 2^-80, and scaled terms of 2^-120. No normal
// result can underflow or overflow; original operand/rounding order stays.
static inline int native_node_magnitude(vu32 bits) {
    const vu32 mag=bits&0x7fffffffu;
    return !__builtin_reduce_or((mag!=0)&((mag<0x37000000u)|(mag>0x4f800000u)));
}
static inline int native_node_local_admitted(Cpu* c) {
    return !(c->fpcr&((uint64_t)3<<22))&&native_node_magnitude(VREG(vu32,3));
}
static inline uint64_t native_node_local(Cpu* c,uint64_t x0) {
#pragma clang fp contract(off)
    uint64_t x8;
    VW(vf32,1,4, (VREG(vf32, 3))+(VREG(vf32, 3)));
    VW(vu8, 1, 5, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 5), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 4), VREG(vu8, 4), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 0, 6, SHUF(VREG(vu8, 6), VREG(vu8, 6), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 17, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 0, 17, SHUF(VREG(vu8, 17), VREG(vu8, 17), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[17])[0];
    c->v[16] = 0x3f800000ull;
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 17, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[1])[1] = ((sa32 *)&c->v[16])[0];
    VW(vu8, 1, 16, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vf32,1,18, (VREG(vf32, 5))*(VREG(vf32, 7)));
    c->v[2] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    VW(vu8, 0, 17, SHUF(VREG(vu8, 17), VREG(vu8, 17), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    VW(vu32, 1, 6, SHUF(VREG(vu32, 4), VREG(vu32, 16), 0, 4, 1, 5));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 16), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vf32,1,5, (VREG(vf32, 4))*(VREG(vf32, 5)));
    VW(vf32,1,7, (VREG(vf32, 7))*(vsplat_s(VREG(vf32, 3), 3, 1)));
    VW(vf32,1,2, (VREG(vf32, 2))-(VREG(vf32, 18)));
    VW(vu32, 1, 18, SHUF(VREG(vu32, 3), VREG(vu32, 17), 0, 4, 1, 5));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 18), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vf32,1,3, (VREG(vf32, 6))*(vsplat_s(VREG(vf32, 3), 3, 1)));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 16), VREG(vu8, 17), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vf32,1,3, (VREG(vf32, 5))-(VREG(vf32, 3)));
    VW(vf32,1,4, (VREG(vf32, 4))*(VREG(vf32, 16)));
    VW(vu64, 1, 5, VREG(vu64, 3) | VREG(vu64, 3));
    VW(vf32,1,6, (VREG(vf32, 16))*(VREG(vf32, 6)));
    VW(vf32,1,7, (VREG(vf32, 4))+(VREG(vf32, 7)));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vf32,1,2, (VREG(vf32, 2))-(VREG(vf32, 6)));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[5])[0] = ((sa32 *)&c->v[7])[0];
    VW(vu64, 1, 16, VREG(vu64, 2) | VREG(vu64, 2));
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[1])[0];
    ((sa32 *)&c->v[16])[0] = ((sa32 *)&c->v[3])[0];
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu64, 1, 6, VREG(vu64, 7) | VREG(vu64, 7));
    ((sa32 *)&c->v[6])[0] = ((sa32 *)&c->v[2])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = x0 + 0xc0ull; c->v[3] = LD128(ea); }
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[2])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[16])[1] = ((sa64 *)&c->v[2])[0];
    c->v[2] = 0u;
    ((sa32 *)&c->v[5])[3] = ((sa32 *)&c->v[2])[0];
    ((sa32 *)&c->v[6])[3] = ((sa32 *)&c->v[2])[0];
    ((sa32 *)&c->v[16])[3] = ((sa32 *)&c->v[2])[0];
    if(native_node_magnitude(VREG(vu32,3))) {
    VW(vf32,1,2, (VREG(vf32, 5))*(vsplat_s(VREG(vf32, 3), 2, 1)));
    VW(vf32,1,5, (VREG(vf32, 6))*(vsplat_s(VREG(vf32, 3), 0, 1)));
    VW(vf32,1,3, (VREG(vf32, 16))*(vsplat_s(VREG(vf32, 3), 1, 1)));
    } else {
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 5), vsplat_s(VREG(vf32, 3), 2, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 6), vsplat_s(VREG(vf32, 3), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 16), vsplat_s(VREG(vf32, 3), 1, 1), (vf32){});
    }
    return x8;
}
static inline Cpu* native_node_oracle_begin(const Cpu* c) {
    static _Thread_local Cpu expected;
    expected=*c;return &expected;
}
static inline void native_node_observed(int admitted,int verified) {
    static _Thread_local uint64_t accepted=0,compared=0,fallback=0;
    if(!admitted){++fallback;return;}++accepted;compared+=verified!=0;
    if((accepted&65535)==0)fprintf(stderr,"Native node local: accepted %llu verified %llu fallback %llu\n",(unsigned long long)accepted,(unsigned long long)compared,(unsigned long long)fallback);
}
static inline void native_node_compare(const Cpu* actual,const Cpu* expected,uint64_t parent,uint64_t expected_parent) {
    if(parent!=expected_parent||memcmp(actual,expected,sizeof(Cpu))) {
        for(unsigned k=0;k<sizeof(Cpu);++k)if(((const unsigned char*)actual)[k]!=((const unsigned char*)expected)[k]) {
            fprintf(stderr,"Native local transform differs from translated register byte %u\n",k);break;
        }
        abort();
    }
    native_node_observed(1,1);
}
