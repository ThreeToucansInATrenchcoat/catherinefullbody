#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <array>
#include <vector>
#include <cassert>
alignas(16) static unsigned char cc[0x7000],constants[0x1000],display[0x6600],ctx[0x1600],frames[4][0x60],texrefs[4][0x10],pipelines[4][0x28],descriptors[4][0x140],allocation[0x60],uniformbytes[40],stackbytes[0x2000],input[28],dummy[0x30],cmd[0x100];
static unsigned padding_reads=0;
static unsigned char* memory(uint64_t p,unsigned bytes=0){if(p>=(uintptr_t)input&&p<(uintptr_t)input+28&&p+bytes>(uintptr_t)input+25)++padding_reads;if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return cc+p-0x7000cc9000ull;if(p>=0x7000719000ull&&p<0x700071a000ull)return constants+p-0x7000719000ull;if(p<0x10000ull||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped renderer %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#undef ST128
#define LD8(p) (*(uint8_t*)memory(p,1))
#define LD16(p) (*(uint16_t*)memory(p,2))
#define LD32(p) (*(uint32_t*)memory(p,4))
#define LD64(p) (*(uint64_t*)memory(p,8))
#define LD128(p) (*(u128*)memory(p,16))
#define ST8(p,v) (*(uint8_t*)memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)memory(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)memory(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)memory(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)memory(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(p) ((void)0)
using Event=std::array<uint64_t,9>;static std::vector<Event> ledger;
static void note(Cpu*c,unsigned n){Event e={};e[0]=n;for(unsigned i=0;i<8;++i)e[i+1]=c->x[i];ledger.push_back(e);}
void f_700032b968(Cpu*c){note(c,1);}
void f_7000305b30(Cpu*c){c->x[0]=1280;}
void f_7000305b40(Cpu*c){c->x[0]=720;}
void f_7000311410(Cpu*c){note(c,2);}
void f_7000311560(Cpu*c){note(c,3);}
void f_7000314570(Cpu*c){note(c,4);}
void f_7000311610(Cpu*c){note(c,5);}
void f_7000311720(Cpu*c){note(c,6);}
void f_700030f660(Cpu*c){assert(c->x[1]==40);c->x[0]=0;}
void f_700032b2dc(Cpu*c){assert(c->x[1]>=(uintptr_t)stackbytes&&c->x[1]<(uintptr_t)stackbytes+sizeof stackbytes);ST64(c->x[1],0x12340000ull);}
void f_700032c2cc(Cpu*c){note(c,7);}
void f_7000314240(Cpu*c){note(c,8);}
void f_700032c40c(Cpu*c){assert(c->x[2]==4&&c->x[4]==40);note(c,9);}
void rt_udf(Cpu*,uint64_t){abort();}
void f_7000302990(Cpu *c) {
    FN_ENTER(0x7000302990ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x70ull);
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    c->x[22] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[22] + 0x498ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    x8 = (uint32_t)(0x6530ull);
    { uint64_t ea = c->x[22] + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xaaabull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0xaaaa0000ull);
    c->x[10] = (uint32_t)(0x64b0ull);
    c->x[10] = (uint64_t)(c->x[22] + c->x[10]);
    { uint64_t ea = c->x[10] + (x8 << 3); uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    c->x[12] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x9 = (uint64_t)(0ull + (uint64_t)(uint32_t)c->x[12] * (uint64_t)(uint32_t)x9);
    x9 = (uint64_t)(ROR64(x9, 33) & 0x7fffffffull);
    x9 = (uint32_t)((uint32_t)x9 + ((uint32_t)x9 << 1));
    c->x[23] = (uint32_t)((uint32_t)c->x[12] - (uint32_t)x9);
    c->x[24] = (uint64_t)(c->x[10] + ((uint64_t)(uint32_t)c->x[23] << 3));
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x6528ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = c->x[22] + 0x5ca0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x8 = (uint64_t)(c->x[21] + 0x8ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(c->x[11] + 0x8ull);
    (void)(fsub64(&F, c->x[11], 0x0ull));
    c->x[3] = (uint64_t)((fc_sub64(&F, CC_EQ)) ? 0ull : (uint64_t)(x8));
    c->x[2] = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x7000302a1cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700032b968(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000302a28ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000302a38ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x3f800000ull;
    c->v[0] = 0u;
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[3] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000302a58ull; c->x[0] = x0; c->x[30] = x30; f_7000311410(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000302a98; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000302aa4; }
    { uint64_t ea = x19 + 0x17ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000302a98; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000302a7cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000311560(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0xd98ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0x1520ull);
    c->x[10] = (uint64_t)(x9 + c->x[10]);
    c->x[11] = (uint32_t)(0x1518ull);
    goto L_7000302aec;
L_7000302a98:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000302aa0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000311560(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000302ad4;
L_7000302aa4:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000302aacull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000311560(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x8 + 0xd98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1218ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000302ac0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000314570(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000302ac8ull; c->x[0] = x0; c->x[30] = x30; f_7000311560(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000302ad4ull; c->x[0] = x0; c->x[30] = x30; f_7000311610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000302ad4:;
    x9 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0xd98ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0x14b0ull);
    c->x[10] = (uint64_t)(x9 + c->x[10]);
    c->x[11] = (uint32_t)(0x13b0ull);
L_7000302aec:;
    x9 = (uint64_t)(x9 + c->x[11]);
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    x8 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x9 : (uint64_t)(c->x[10]));
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000302b08ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000311720(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x6570ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0x28ull);
    { uint64_t ea = sp_ + 0; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    x30 = 0x7000302b18ull; c->x[0] = x0; c->x[30] = x30; f_700030f660(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x6570ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[26] = (uint64_t)(x8 + x0);
    { uint64_t ea = c->x[25] + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[21] = (uint64_t)(0ull | x0);
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000302b34ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[25] + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(9, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000302b44ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 1, 9);
    x8 = (uint64_t)(0x7000719000ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = c->x[26] + 0x0ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x19 + 0x8ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 1, 0);
    { uint64_t ea = c->x[26] + 0x4ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x19 + 0xcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 1, 9);
    { uint64_t ea = c->x[26] + 0x8ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x19 + 0xcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 1, 0);
    { uint64_t ea = x8 + 0x6b0ull; c->v[1] = LD32(ea); }
    { uint64_t ea = c->x[26] + 0xcull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x14ull; c->v[0] = LD8(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = c->x[26] + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x15ull; c->v[0] = LD8(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = c->x[26] + 0x14ull; ST32(ea, VS32(3)); }
    { uint64_t ea = x19 + 0x16ull; c->v[0] = LD8(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = c->x[26] + 0x18ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x17ull; c->v[0] = LD8(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    c->v[1] = 0x3f000000ull;
    { uint64_t ea = c->x[26] + 0x1cull; ST32(ea, VS32(3)); }
    { uint64_t ea = x19 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 8);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = c->x[26] + 0x20ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x4ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 8);
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = c->x[26] + 0x24ull; ST32(ea, VS32(3)); }
    { uint64_t ea = c->x[22] + 0x6570ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000302bf0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700032b2dc(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x5ca0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + c->x[21]);
    c->x[1] = (uint32_t)(0u | 0x80ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    x30 = 0x7000302c08ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700032c2cc(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[25] + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->x[4] = (uint32_t)(0u | 0x2ull);
    c->x[5] = (uint32_t)(0u | 0x2ull);
    x0 = (uint32_t)(0u | 0u);
    c->x[6] = (uint32_t)(0u | 0u);
    x30 = 0x7000302c2cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000314240(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000302c5c; }
    { uint64_t ea = c->x[22] + 0x6528ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    x0 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->x[4] = (uint32_t)(0u | 0x2ull);
    c->x[5] = (uint32_t)(0u | 0x2ull);
    c->x[6] = (uint32_t)(0u | 0u);
    x30 = 0x7000302c5cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000314240(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000302c5c:;
    { uint64_t ea = c->x[22] + 0x5ca0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x128ull; uint64_t v = LD32(ea); c->x[1] = (uint64_t)(v); }
    c->x[4] = (uint32_t)(0x28ull);
    c->x[2] = (uint32_t)(0u | 0x4ull);
    c->x[3] = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x7000302c74ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700032c40c(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000302c7cull; c->x[0] = x0; c->x[30] = x30; f_7000314570(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x6520ull; ST64(ea, x8); }
    x8 = (uint32_t)(0x6530ull);
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = c->x[22] + x8; ST32(ea, (uint32_t)c->x[23]); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x70ull);
    c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000302cacull);
}


template<class T>static void put(unsigned char*p,unsigned off,T v){memcpy(p+off,&v,sizeof v);}
static float f(const unsigned char*p){float v;memcpy(&v,p,4);return v;}
static void setup(){memset(cc,0,sizeof cc);memset(display,0,sizeof display);memset(ctx,0,sizeof ctx);memset(uniformbytes,0xcd,sizeof uniformbytes);memset(stackbytes,0xcd,sizeof stackbytes);put(cc,0x498,(uintptr_t)display);put(cc,0x5d98,(uintptr_t)ctx);put(constants,0x6b0,0x3b808081u);put(display,0x5ca0,(uintptr_t)cmd);put(display,0x6570,(uintptr_t)allocation);put(allocation,0x50,(uintptr_t)uniformbytes);put(ctx,0x1218,(uintptr_t)dummy);put(dummy,0x20,(uint64_t)0x8888);
 for(unsigned i=0;i<4;++i){put(frames[i],0x50,(uintptr_t)texrefs[i]);put(texrefs[i],8,(uint64_t)(0x9000+i));put(pipelines[i],0x20,(uintptr_t)descriptors[i]);put(descriptors[i],0x128,100u+i);}
 for(unsigned i=0;i<3;++i)put(display,0x64b0+i*8,(uintptr_t)frames[i]);put(display,0x6528,(uintptr_t)frames[3]);put(ctx,0x13b0,(uintptr_t)pipelines[0]);put(ctx,0x14b0,(uintptr_t)pipelines[1]);put(ctx,0x1518,(uintptr_t)pipelines[2]);put(ctx,0x1520,(uintptr_t)pipelines[3]);ledger.clear();}
struct Output{std::array<unsigned char,40>uniform;std::vector<Event>events;Cpu cpu;};
static Output consume(){setup();Cpu c={};c.x[0]=(uintptr_t)input;c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);rt_fpcr_sync(&c);f_7000302990(&c);Output o={};memcpy(o.uniform.data(),uniformbytes,40);o.events=ledger;o.cpu=c;return o;}
static unsigned samples=0,uniform_bad=0,padding_bad=0,byte24_controls=0;
static void validate(const Output&o){float expected[10]={f(input+8)/1280.f,f(input+8)/720.f,f(input+12)/1280.f,f(input+12)/720.f,0,0,0,0,(f(input)+1)*.5f,(f(input+4)+1)*.5f};for(unsigned i=0;i<4;++i)expected[4+i]=(float)input[20+i]*(1.f/255);if(memcmp(expected,o.uniform.data(),40)){++uniform_bad;if(uniform_bad<4){fprintf(stderr,"uniform mismatch radius%.9g\n",f(input+8));for(unsigned i=0;i<10;++i)fprintf(stderr,"%u got%.9g want%.9g\n",i,f(o.uniform.data()+4*i),expected[i]);}}++samples;}
int main(int argc,char**argv){assert(argc==2);FILE*in=fopen(argv[1],"rb");assert(in);while(fread(input,28,1,in)==1){auto base=consume();validate(base);for(unsigned pattern:{0u,0x12u,0xa5u,0xffu}){input[25]=pattern;input[26]=pattern^0x55;input[27]=pattern^0xaa;auto changed=consume();if(changed.uniform!=base.uniform||changed.events!=base.events||memcmp(&changed.cpu,&base.cpu,sizeof(Cpu)))++padding_bad;}}
 fclose(in);
 // Byte24 is semantic: state/uniform location and second texture binding differ.
 memset(input,0,sizeof input);put(input,4,-2.f);put(input,8,3.f);put(input,12,1.f);put(input,16,1u);put(input,20,0xffffffffu);input[24]=0;auto zero=consume();validate(zero);input[24]=1;auto one=consume();validate(one);assert(zero.uniform==one.uniform);if(zero.events==one.events)++padding_bad;else ++byte24_controls;
 printf("{\"packets\":%u,\"uniform_mismatches\":%u,\"padding_controls_mismatches\":%u,\"padding_bytes_read\":%u,\"byte24_discriminating_controls\":%u}\n",samples,uniform_bad,padding_bad,padding_reads,byte24_controls);return uniform_bad||padding_bad||padding_reads||byte24_controls!=1?2:0;
}
