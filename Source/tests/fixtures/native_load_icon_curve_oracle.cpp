/* Build-only scalar icon curve design. Actual selected guest sine functions,
   full icon u32 theta domain. Generic larger reducer remains a fatal tripwire. */
#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
struct Constant{uint64_t address,bits;unsigned size;};
static const Constant constants[]={
{0x7000cc8098ull,0x70054f6928ull,8},
{0x70059f5a88ull,0x3800000ull,4},
{0x70059f5500ull,0x7b800000ull,4},
{0x7005a134f8ull,0x3ff921fb54442d18ull,8},
{0x7005a128e8ull,0x4012d97c7f3321d2ull,8},
{0x70059f22b0ull,0xc00921fb54442d18ull,8},
{0x70059f22b8ull,0x400921fb54442d18ull,8},
{0x70059f22a0ull,0xc01921fb54442d18ull,8},
{0x70059f22a8ull,0x401921fb54442d18ull,8},
{0x7005a13110ull,0xbff921fb54442d18ull,8},
{0x7005a13348ull,0xc012d97c7f3321d2ull,8},
{0x7005a13498ull,0x3ef99342e0ee5069ull,8},
{0x7005a13088ull,0xbfdffffffd0c5e81ull,8},
{0x7005a13a80ull,0xbf56c087e80f1e27ull,8},
{0x7005a13398ull,0x3fa55553e1053a42ull,8},
{0x7005a13218ull,0x3f811110896efbb2ull,8},
{0x7005a131a8ull,0x3ec6cd878c3b46a7ull,8},
{0x7005a13740ull,0xbfc5555554cbac77ull,8},
{0x7005a12e60ull,0xbf2a00f9e2cae774ull,8},
{0x7005a13288ull,0x3fe45f306dc9c883ull,8},
{0x7005a13118ull,0x4338000000000000ull,8},
{0x7005a13680ull,0xc338000000000000ull,8},
{0x7005a13120ull,0xbff921fb50000000ull,8},
{0x7005a132f0ull,0xbe5110b4611a6263ull,8},
{0x7005c389b0ull,0x70054f74e0ull,8},
{0x7005c389b8ull,0x70054f8de8ull,8},
{0x7005c389c0ull,0x70054f7e08ull,8},
{0x7000719b24ull,0x40c90fdbull,4},
{0x700071a70cull,0x42dc0000ull,4},
{0x700071adccull,0x43328000ull,4},
{0x700071a414ull,0x42990000ull,4},
{0x700071a190ull,0x437f0000ull,4},
};
alignas(16)static unsigned char gueststack[544];
static unsigned lowest=544,highest;static unsigned stack_bad;
static void* memory(uint64_t p,unsigned n){uint64_t sp=(uintptr_t)gueststack;if(p>=sp&&p+n<=sp+sizeof gueststack){unsigned lo=p-sp,hi=lo+n;lowest=lo<lowest?lo:lowest;highest=hi>highest?hi:highest;if(lo<16||hi>528){++stack_bad;abort();}return(void*)(uintptr_t)p;}for(auto&x:constants)if(p==x.address&&n<=x.size)return(void*)&x.bits;fprintf(stderr,"UNMAPPED %llx size%u\n",(unsigned long long)p,n);abort();}
#undef LD32
#undef LD64
#undef ST32
#undef ST64
#undef FN_ENTER
#define FN_ENTER(x) ((void)0)
#define LD32(p) (*(uint32_t*)memory((p),4))
#define LD64(p) (*(uint64_t*)memory((p),8))
#define ST32(p,v) (*(uint32_t*)memory((p),4)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)memory((p),8)=(uint64_t)(v))
void f_70005c8010(Cpu*);
void f_70054f6928(Cpu*);
void f_70054f74e0(Cpu*);
void f_70054f8de8(Cpu*);
void f_70054f7e08(Cpu*);
void f_700553fef0(Cpu*);
void f_700553ff00(Cpu*);
void f_700553ff10(Cpu*);
void f_7005540140(Cpu*){fprintf(stderr,"OUTSIDE_BOUNDED_REDUCER\n");abort();}
void rt_udf(Cpu*,uint64_t){abort();}
void rt_dispatch(Cpu*c){switch(c->pc){case 0x70054f6928ull:return f_70054f6928(c);case 0x70054f74e0ull:return f_70054f74e0(c);case 0x70054f8de8ull:return f_70054f8de8(c);case 0x70054f7e08ull:return f_70054f7e08(c);default:fprintf(stderr,"UNKNOWN_DISPATCH %llx\n",(unsigned long long)c->pc);abort();}}
void f_70005c8010(Cpu *c) {
    FN_ENTER(0x70005c8010ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7000cc8000ull);
    { uint64_t ea = x16 + 0x98ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x98ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_70054f6928(Cpu *c) {
    FN_ENTER(0x70054f6928ull);
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x20ull);
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x9 = (uint32_t)(VS32(0));
    x10 = (uint32_t)(0xfdaull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x3f490000ull);
    x8 = (uint32_t)((uint32_t)x9 & 0x7fffffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6988; }
    x9 = (uint32_t)(ROR32((uint32_t)x8, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x9, 0x72ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f69c4; }
    x9 = (uint64_t)(0x70059f5000ull);
    x10 = (uint64_t)(0x70059f5000ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x800000ull));
    { uint64_t ea = x9 + 0xa88ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x10 + 0x500ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 1);
    fp_op_s(c, FOP_ADD, 2, 0, 2);
    c->v[1] = fc_sub32(&F, CC_CC) ? VS32(1) : VS32(2);
    { uint64_t ea = sp_ + 0x4ull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6988:;
    x10 = (uint32_t)(0x53d1ull);
    x9 = (uint32_t)(ROR32((uint32_t)x9, 31) & 0x1ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x407b0000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f69d8; }
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x10 = (uint32_t)(0xcbe3ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40160000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6a0c; }
    if ((uint32_t)x9 == 0) { goto L_70054f6aa0; }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x4f8ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    goto L_70054f6aec;
L_70054f69c4:;
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x30 = 0x70054f69ccull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f69d8:;
    x10 = (uint32_t)(0x31d5ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40e20000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6a30; }
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x10 = (uint32_t)(0xeddfull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40af0000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6a4c; }
    if ((uint32_t)x9 == 0) { goto L_70054f6abc; }
    x8 = (uint64_t)(0x7005a12000ull);
    { uint64_t ea = x8 + 0x8e8ull; c->v[1] = LD64(ea); }
    goto L_70054f6aa8;
L_70054f6a0c:;
    x8 = (uint64_t)(0x70059f2000ull);
    x8 = (uint64_t)(x8 + 0x2b0ull);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)x9 << 3); c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 1, 0);
L_70054f6a1c:;
    c->v[0] = VS64(0) ^ 0x8000000000000000ull;
    x30 = 0x70054f6a24ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6a30:;
    x8 = (uint32_t)(ROR32((uint32_t)x8, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_CC)) { goto L_70054f6a6c; }
    fp_op_s(c, FOP_SUB, 0, 0, 0);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6a4c:;
    x8 = (uint64_t)(0x70059f2000ull);
    x8 = (uint64_t)(x8 + 0x2a0ull);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)x9 << 3); c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 1, 0);
    x30 = 0x70054f6a60ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6a6c:;
    c->x[0] = (uint64_t)(sp_ + 0x8ull);
    x30 = 0x70054f6a74ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff10(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)c->x[0] & 0x3ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054f6acc; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054f6ad4; }
    if ((uint32_t)x8 != 0) { goto L_70054f6ae8; }
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    x30 = 0x70054f6a94ull; c->x[8] = x8; c->x[30] = x30; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6aa0:;
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x110ull; c->v[1] = LD64(ea); }
L_70054f6aa8:;
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    x30 = 0x70054f6ab0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6abc:;
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x348ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    goto L_70054f6aec;
L_70054f6acc:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    goto L_70054f6a1c;
L_70054f6ad4:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    x30 = 0x70054f6adcull; c->x[8] = x8; c->x[30] = x30; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6ae8:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
L_70054f6aec:;
    x30 = 0x70054f6af0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    c->v[0] = VS32(0) ^ 0x80000000u;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_70054f74e0(Cpu *c) {
    FN_ENTER(0x70054f74e0ull);
    uint64_t x8 = c->x[8], x9 = c->x[9];
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 0, 0, 0);
    x9 = (uint64_t)(0x7005a13000ull);
    c->v[1] = 0x3ff0000000000000ull;
    { uint64_t ea = x8 + 0x498ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x9 + 0x88ull; c->v[3] = LD64(ea); }
    x9 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 4, 0, 0);
    { uint64_t ea = x8 + 0xa80ull; c->v[5] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 2, 0, 2);
    { uint64_t ea = x9 + 0x398ull; c->v[6] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 3, 0, 3);
    fp_op_d(c, FOP_ADD, 2, 2, 5);
    fp_op_d(c, FOP_MUL, 5, 4, 6);
    fp_op_d(c, FOP_ADD, 1, 3, 1);
    fp_op_d(c, FOP_MUL, 3, 0, 4);
    fp_op_d(c, FOP_ADD, 1, 1, 5);
    fp_op_d(c, FOP_MUL, 0, 3, 2);
    fp_op_d(c, FOP_ADD, 0, 1, 0);
    FP_SETS(0, simd_d2s(c, VSF64(0)));
    c->x[8] = x8; c->x[9] = x9; return;
}

void f_70054f8de8(Cpu *c) {
    FN_ENTER(0x70054f8de8ull);
    uint64_t x8 = c->x[8], x9 = c->x[9];
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 1, 0, 0);
    x9 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x218ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x9 + 0x1a8ull; c->v[4] = LD64(ea); }
    { uint64_t ea = x8 + 0x740ull; c->v[3] = LD64(ea); }
    x8 = (uint64_t)(0x7005a12000ull);
    fp_op_d(c, FOP_MUL, 2, 1, 2);
    fp_op_d(c, FOP_MUL, 5, 1, 1);
    fp_op_d(c, FOP_MUL, 6, 1, 4);
    { uint64_t ea = x8 + 0xe60ull; c->v[4] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 2, 2, 3);
    fp_op_d(c, FOP_MUL, 3, 1, 0);
    fp_op_d(c, FOP_ADD, 1, 6, 4);
    fp_op_d(c, FOP_MUL, 2, 3, 2);
    fp_op_d(c, FOP_MUL, 3, 3, 5);
    fp_op_d(c, FOP_ADD, 0, 2, 0);
    fp_op_d(c, FOP_MUL, 2, 3, 1);
    fp_op_d(c, FOP_ADD, 0, 2, 0);
    FP_SETS(0, simd_d2s(c, VSF64(0)));
    c->x[8] = x8; c->x[9] = x9; return;
}

void f_70054f7e08(Cpu *c) {
    FN_ENTER(0x70054f7e08ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x30ull);
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x20 = (uint32_t)(VS32(0));
    x19 = (uint64_t)(0ull | x0);
    x9 = (uint32_t)(0xfdaull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x4dc90000ull);
    x8 = (uint32_t)((uint32_t)x20 & 0x7fffffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f7e84; }
    x8 = (uint64_t)(0x7005a13000ull);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    { uint64_t ea = x8 + 0x288ull; c->v[1] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x118ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 1, 0, 1);
    fp_op_d(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x8 + 0x680ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x8 + 0x120ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x2f0ull; c->v[3] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 2, 1, 2);
    x0 = (uint32_t)(toint_d(c, VSF64(1), 3, 0, 32, 0));
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    fp_op_d(c, FOP_MUL, 2, 1, 3);
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    goto L_70054f7ed8;
L_70054f7e84:;
    x9 = (uint32_t)(ROR32((uint32_t)x8, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x9, 0xffull));
    if (fc_sub32(&F, CC_CC)) { goto L_70054f7ea0; }
    fp_op_s(c, FOP_SUB, 0, 0, 0);
    x0 = (uint32_t)(0u | 0u);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    goto L_70054f7ed8;
L_70054f7ea0:;
    c->x[2] = (uint32_t)((uint32_t)x9 - 0x96ull);
    x0 = (uint64_t)(sp_ + 0x8ull);
    x8 = (uint32_t)((uint32_t)x8 - ((uint32_t)c->x[2] << 23));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->v[0] = (uint32_t)x8;
    c->x[4] = (uint32_t)(0u | 0u);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, VS64(0)); }
    c->x[30] = 0x70054f7ec8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; f_7005540140(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = sp_ + 0x0ull; c->v[0] = LD64(ea); }
    if (((x20 >> 31) & 1) == 0) { goto L_70054f7ed8; }
    c->v[0] = VS64(0) ^ 0x8000000000000000ull;
    x0 = (uint32_t)(0u - (uint32_t)x0);
L_70054f7ed8:;
    { uint64_t ea = x19 + 0x0ull; ST64(ea, VS64(0)); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x30ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; rt_udf(c, 0x70054f7eecull);
}

void f_700553fef0(Cpu *c) {
    FN_ENTER(0x700553fef0ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9b0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9b0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_700553ff00(Cpu *c) {
    FN_ENTER(0x700553ff00ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9b8ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9b8ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_700553ff10(Cpu *c) {
    FN_ENTER(0x700553ff10ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9c0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9c0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}


#include <immintrin.h>
static uint32_t bits(float v){uint32_t b;memcpy(&b,&v,4);return b;}
struct Curve{uint32_t theta,sine,argument,decoded,word;};
/* Extracted Source737d0 scalar instructions, with only parameter/local slots
   replacing original object fields. No authored object/counter stores here. */
static Curve curve(Cpu*c,uint32_t used,uint32_t progress,uint32_t opacity){
 FP_SETS(0,fromint_s(c,used,32,1,0));
 if(progress){c->v[1]=progress;fp_op_s(c,FOP_ADD,0,0,1);}
 c->v[1]=LD32(0x7000719b24ull);fp_op_s(c,FOP_MUL,0,0,1);
 c->v[1]=LD32(0x700071a70cull);fp_op_s(c,FOP_DIV,0,0,1);Curve out={};out.theta=VS32(0);
 f_70005c8010(c);out.sine=VS32(0);
 c->v[1]=LD32(0x700071adccull);c->v[0]=VS32(0)&~0x80000000u;fp_op_s(c,FOP_MUL,3,0,1);
 c->v[1]=LD32(0x700071a414ull);fp_op_s(c,FOP_ADD,0,3,1);
 out.argument=0xffffff00u|(uint32_t)toint_s(c,VSF32(0),3,0,32,1);
 /* Actual7b4b0/84450 decode order; actual84560 batch opacity and pack order. */
 FP_SETS(0,fromint_s(c,out.argument&255u,32,1,0));c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);out.decoded=VS32(0);
 c->v[1]=opacity;fp_op_s(c,FOP_MUL,1,0,1);c->v[0]=0x437f0000u;fp_op_s(c,FOP_MUL,1,1,0);
 out.word=(out.argument&0xffffff00u)|((uint32_t)toint_s(c,VSF32(1),3,0,32,0)&255u);return out;
}
static Curve private_curve(const Cpu*caller,uint32_t used,uint32_t progress,uint32_t opacity){
 const unsigned mxcsr=_mm_getcsr();Cpu scratch=*caller;Cpu*c=&scratch;memset(gueststack,0xcd,sizeof gueststack);c->sp=(uintptr_t)(gueststack+528);rt_fpcr_sync(c);Curve result=curve(c,used,progress,opacity);_mm_setcsr(mxcsr);
 for(unsigned i=0;i<16;++i)assert(gueststack[i]==0xcd&&gueststack[528+i]==0xcd);return result;
}

int main(){uint32_t age,p,opacity,fpcr;while(scanf("%x%x%x%x",&age,&p,&opacity,&fpcr)==4){Cpu c={};c.fpcr=fpcr;Curve a=private_curve(&c,age,0,opacity),b=private_curve(&c,age,p,opacity);printf("%08x %08x %08x %08x %08x %08x %08x %08x\n",a.argument,a.decoded,a.word,b.theta,b.sine,b.argument,b.decoded,b.word);}}
