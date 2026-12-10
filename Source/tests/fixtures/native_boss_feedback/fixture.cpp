#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <array>
#include <cassert>
#include <string>
#include <fstream>
#include <thread>
#include <atomic>
#include <cmath>
#include <algorithm>
struct Region{uint64_t base;unsigned char*data;size_t n;};static std::vector<Region>regions;
struct Access{uint64_t address;size_t n;bool write;bool operator==(const Access&)const=default;};static std::vector<Access>ledger,derived_ledger;static bool suppress_ledger=false;static thread_local bool forbid_guest=false;
static std::vector<uint64_t>constant_reads;static std::vector<uint64_t>calls;static unsigned cues=0;static uint8_t legacy=0;static bool high=false,tick=true,native_enabled=false,derived=false;static uint64_t native_clock=1ULL<<32;
alignas(16)static unsigned char job[0xa0],effect[0xd0],app[0x100],player[0x400],manager[0x20],items[0x20],node[0x40],holder[8],worldholder[8],nativeworld[0x670],nativetask[0x10],nativewholder[8],nativetholder[8],settings[0x300],settingsholder[8],padchannels[0x88],display_[0x6500],stack_[0x1000],globals[0x3000],vts[0x200],constants_[20];
alignas(16)static unsigned char blockworld[0x78268],blockgrid[0x78268],blockowner[0x370],blockmesh[0x640],blockvt[0xd0],blockholder[8],blockp[0xa0],meshvector[0x18],meshitems[8],sdkmesh[0xc8];
template<class T>void put(unsigned char*p,size_t o,T x){memcpy(p+o,&x,sizeof x);}template<class T>T get(unsigned char*p,size_t o){T x;memcpy(&x,p+o,sizeof x);return x;}
void*guest(uint64_t a,size_t n,bool w){if(forbid_guest){fprintf(stderr,"FOREIGN_GUEST_ACCESS\n");abort();}for(auto&r:regions)if(a>=r.base&&a-r.base<=r.n&&n<=r.n-(a-r.base)){if(!suppress_ledger)(derived?derived_ledger:ledger).push_back({a,n,w});if(a>=0x7000719000ULL&&a<0x700071b000ULL)constant_reads.push_back(a);return r.data+a-r.base;}fprintf(stderr,"UNMAPPED %llx/%zu \n",(unsigned long long)a,n);for(auto&r:regions)if(a+0x1000>=r.base&&a<=r.base+r.n+0x1000)fprintf(stderr,"near base%llx n%zx delta%llx\n",(unsigned long long)r.base,r.n,(unsigned long long)(a-r.base));abort();}
#undef FN_ENTER
#define FN_ENTER(a) do{calls.push_back(a);if((a)==0x7000118790ULL)++cues;}while(0)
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
#define LD8(a) (*(uint8_t*)guest(a,1,false))
#define LD16(a) (*(uint16_t*)guest(a,2,false))
#define LD32(a) (*(uint32_t*)guest(a,4,false))
#define LD64(a) (*(uint64_t*)guest(a,8,false))
#define LD128(a) (*(u128*)guest(a,16,false))
#define ST8(a,v) (*(uint8_t*)guest(a,1,true)=(v))
#define ST16(a,v) (*(uint16_t*)guest(a,2,true)=(v))
#define ST32(a,v) (*(uint32_t*)guest(a,4,true)=(v))
#define ST64(a,v) (*(uint64_t*)guest(a,8,true)=(v))
#define ST128(a,v) (*(u128*)guest(a,16,true)=(v))
extern "C" int catherine_high_refresh_active(void){return high;}extern "C" int catherine_native_presentation_enabled(void){return native_enabled;}extern "C" uint64_t catherine_announcement_frame_clock(void){return native_clock;}extern "C" unsigned catherine_timing_tick(void){return tick;}
void rt_udf(Cpu*,uint64_t){abort();}
// Bounded service doubles; these are not the callback under test.
void f_7000154c30(Cpu*c){calls.push_back(0x7000154c30);c->x[0]=(uint64_t)player;}

#define UNREACHED(n) void f_##n(Cpu*){fprintf(stderr,"unexpected service " #n "\n");abort();}
UNREACHED(70002f7570) UNREACHED(70002b82d0) UNREACHED(70002df3e0) UNREACHED(700007ff60)  UNREACHED(700008b170)    
void f_700008bdb0(Cpu*c){calls.push_back(0x700008bdb0);c->x[0]=0;}
void f_700009ce90(Cpu*c){calls.push_back(0x700009ce90);assert(c->x[0]==(uint64_t)job);}
static bool color_oracle_mode=false;static uint32_t color_oracle_gain=0x3dcccccdu;
#include "actual.inc"
void color_oracle_f_70001aab80(Cpu *c) {
    FN_ENTER(0x70001aab80ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x21 = c->x[21], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xe0ull);
    { uint64_t ea = sp_ + 0x50ull; ST64(ea, VS64(12)); }
    { uint64_t ea = sp_ + 96; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 112; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 160; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 176; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 208; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0xd0ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; c->x[30] = 0x70001aabc0ull; c->x[8] = x8; c->x[19] = x19; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001ab3b8; }
    c->x[30] = 0x70001aabc8ull; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    c->x[30] = 0x70001aabd4ull; c->x[0] = x0; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001ab3b8; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x21 = (uint64_t)(0ull | x0);
    c->pc = x8; c->x[30] = 0x70001aabe8ull; c->x[8] = x8; c->x[21] = x21; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001ab3b8; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aabf4:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aac08; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aabf4; }
    goto L_70001ab3b8;
L_70001aac08:;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001aac10ull; c->x[0] = x0; c->x[8] = x8; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001ab3b8; }
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    if (((x8 >> 31) & 1) != 0) { goto L_70001ab3b8; }
    c->x[20] = (uint64_t)(0ull | x19);
    { uint64_t ea = c->x[20] + 16; uint64_t v = LD64(ea); c->x[20] = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 104; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[23] = (uint32_t)((uint32_t)x9 - (uint32_t)c->x[10]);
    c->pc = x8; c->x[30] = 0x70001aac40ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x1ull));
    if (fc_sub32(&F, CC_GT)) { goto L_70001aac80; }
    if (((x0 >> 0) & 1) != 0) { goto L_70001aac80; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aac60ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001aac78; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aac78ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001aac78:;
    x8 = (uint32_t)(0u | (uint32_t)c->x[23]);
    goto L_70001aac98;
L_70001aac80:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aac94ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    x8 = (uint32_t)(0u | 0u);
L_70001aac98:;
    { uint64_t ea = x19 + 0x70ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x21 + 0x6aull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x5cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x70ull; c->v[9] = LD32(ea); }
    { uint64_t ea = x21 + 0x40ull; c->v[8] = LD32(ea); }
    { uint64_t ea = x21 + 0x68ull; uint64_t v = LD8(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x6bull; uint64_t v = LD8(ea); c->x[27] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x69ull; uint64_t v = LD8(ea); c->x[26] = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aacccull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (((x0 >> 0) & 1) == 0) { goto L_70001aad10; }
    c->x[1] = (uint32_t)(0u | 0x100ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aace4ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001aad8c; }
    { uint64_t ea = x19 + 0x74ull; c->v[10] = LD32(ea); }
    c->x[30] = 0x70001aacf0ull; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(10), VSF32(0));
    if (fc_nz(&F, CC_PL)) { goto L_70001ab458; }
    c->x[28] = (uint32_t)(0u | 0u);
    c->x[25] = (uint32_t)(0u | 0x10ull);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
    goto L_70001aad9c;
L_70001aad10:;
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aad1cull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001aad38; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x800ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aad34ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001ab46c; }
L_70001aad38:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(8), VSF32(0));
    if (fc_nz(&F, CC_HI)) { goto L_70001aad4c; }
    { uint64_t ea = x19 + 0x68ull; c->v[8] = LD32(ea); }
L_70001aad4c:;
    c->x[28] = (uint32_t)(0u | 0x1ull);
    c->x[25] = (uint32_t)(0u | 0x6ull);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001aad9c; }
L_70001aad5c:;
    if (((c->x[25] >> 0) & 1) != 0) { goto L_70001aad6c; }
    if (((c->x[25] >> 1) & 1) != 0) { goto L_70001aadb8; }
    c->x[23] = (uint64_t)(x19 + 0x53ull);
    goto L_70001aadd4;
L_70001aad6c:;
    c->x[23] = (uint64_t)(0ull | x19);
    { uint64_t ea = c->x[23] + 83; ST8(ea, 0u); c->x[23] = ea; }
    { uint64_t ea = c->x[23] + 13; ST32(ea, 0u); }
    if ((uint32_t)c->x[27] != 0) { goto L_70001aadd4; }
    F.nz = cmp_s(c, VSF32(9), 0);
    if (fc_nz(&F, CC_NE)) { goto L_70001aadd4; }
    { uint64_t ea = x21 + 0x58ull; ST8(ea, 0u); }
    goto L_70001aadd4;
L_70001aad8c:;
    c->x[28] = (uint32_t)(0u | 0u);
    c->x[25] = (uint32_t)(0x21ull);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
L_70001aad9c:;
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aae8c; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x58ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aae94; }
    goto L_70001aae74;
L_70001aadb8:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x58ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x2bull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x53ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[23] = (uint64_t)(x19 + 0x53ull);
    { uint64_t ea = x19 + 0x60ull; ST32(ea, (uint32_t)x8); }
L_70001aadd4:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aade8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x0 >> 0) & 1) == 0) { goto L_70001aae04; }
    x9 = (uint32_t)((uint32_t)x8 - (uint32_t)c->x[27]);
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0xaf8ull; c->v[1] = LD32(ea); }
    goto L_70001aae20;
L_70001aae04:;
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)c->x[27])));
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    if (fc_sub32(&F, CC_CS)) { goto L_70001aae18; }
    c->v[1] = 0x3f000000ull;
    goto L_70001aae20;
L_70001aae18:;
    x9 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0x198ull; c->v[1] = LD32(ea); }
L_70001aae20:;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x9 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->v[0] = VS32(0) & ~0x80000000u;
    c->v[2] = 0x3f800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(2));
    { uint64_t ea = x19 + 0x60ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 0, 9);
    x9 = (uint32_t)((uint32_t)c->x[27] + (uint32_t)x9);
    c->x[27] = (uint32_t)((fc_nz(&F, CC_MI)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x198ull; c->v[3] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(9));
    c->v[4] = 0x3f000000ull;
    c->v[3] = fc_nz(&F, CC_LT) ? VS32(4) : VS32(3);
    fp_op_s(c, FOP_MUL, 1, 1, 3);
    c->v[3] = VS32(1) & ~0x80000000u;
    F.nz = cmp_s(c, VSF32(3), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_70001aae88; }
    VW(vu64, 1, 9, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aae94; }
L_70001aae74:;
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001ab020; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x28ull; ST8(ea, (uint32_t)x8); }
    goto L_70001ab040;
L_70001aae88:;
    fp_op_s(c, FOP_ADD, 9, 9, 1);
L_70001aae8c:;
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001aae74; }
L_70001aae94:;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001aae9cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700008bdb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    c->x[23] = (uint64_t)(0ull | x0);
    if (x0 == 0) { goto L_70001aaed4; }
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[23]);
    c->pc = x8; c->x[30] = 0x70001aaeb4ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001aaed0; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x658ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aaec0:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aaed4; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aaec0; }
L_70001aaed0:;
    c->x[23] = (uint64_t)(0ull | 0ull);
L_70001aaed4:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 64; ST64(ea, x8); ST64(ea + 8, 0ull); }
    { uint64_t ea = c->x[22] + 0x358ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001aaf84; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[22] + 0x350ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    c->x[1] = (uint64_t)(sp_ + 0x20ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    c->x[30] = 0x70001aaf08ull; c->x[0] = x0; c->x[8] = x8; f_700008b170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = sp_ + 0x30ull; c->v[0] = LD128(ea); }
    c->v[1] = 0u;
    x8 = (uint64_t)(0x7000cc9000ull);
    ((sa32 *)&c->v[0])[3] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x8 + 0xc30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint64_t)(sp_ + 0x40ull);
    x0 = (uint64_t)(0ull | c->x[23]);
    c->x[3] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, (uint32_t)x8); }
    c->x[30] = 0x70001aaf44ull; c->x[0] = x0; c->x[8] = x8; f_700007ff60(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = sp_ + 0x48ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x69cull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8 + 0xeccull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0x6a0ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = sp_ + 0x48ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x4cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8 + 0xbbcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, VS32(0)); }
L_70001aaf84:;
    { uint64_t ea = sp_ + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x38ull; ST64(ea, x8); }
    if (((c->x[25] >> 2) & 1) != 0) { goto L_70001aafd0; }
    if (((c->x[25] >> 3) & 1) == 0) { goto L_70001aafe0; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x28ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x41200000ull);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, (uint32_t)x8); }
    if (((c->x[25] >> 4) & 1) == 0) { goto L_70001aafe4; }
L_70001aafa8:;
    F.nz = cmp_s(c, VSF32(8), 0);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, 0u); }
    if (fc_nz(&F, CC_NE)) { goto L_70001aafe8; }
    { uint64_t ea = x21 + 0x28ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xffffeeffull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x18ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)c->x[28] != 0) { goto L_70001aafec; }
    goto L_70001ab430;
L_70001aafd0:;
    F.nz = cmp_s(c, VSF32(8), 0);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, 0u); }
    if (fc_nz(&F, CC_NE)) { goto L_70001aafe0; }
    { uint64_t ea = x21 + 0x28ull; ST8(ea, 0u); }
L_70001aafe0:;
    if (((c->x[25] >> 4) & 1) != 0) { goto L_70001aafa8; }
L_70001aafe4:;
    if (((c->x[25] >> 5) & 1) != 0) { goto L_70001ab3e4; }
L_70001aafe8:;
    if ((uint32_t)c->x[28] == 0) { goto L_70001ab430; }
L_70001aafec:;
    { uint64_t ea = x19 + 0x68ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 0, 8);
L_70001aaff4:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[2] = LD32(ea); }
L_70001aaffc:;
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x89cull; c->v[3] = LD32(ea); }
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    c->v[2] = VS32(1) & ~0x80000000u;
    fp_op_s(c, FOP_ADD, 1, 8, 1);
    F.nz = cmp_s(c, VSF32(2), VSF32(3));
    c->v[8] = fc_nz(&F, CC_MI) ? VS32(0) : VS32(1);
    if ((uint32_t)x8 == 0) { goto L_70001ab038; }
L_70001ab020:;
    { uint64_t ea = sp_ + 0x5cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[24] = (uint32_t)(((uint32_t)c->x[24] & 0xffff0000ull) | ((((uint32_t)c->x[24] & 0xffff00ffull) | (ROR32((uint32_t)c->x[26], 24) & 0xff00ull)) & 0xffffull));
    c->x[24] = (uint32_t)(((uint32_t)c->x[24] & 0xff000000ull) | ((((uint32_t)c->x[24] & 0xff00ffffull) | (ROR32((uint32_t)x8, 16) & 0xff0000ull)) & 0xffffffull));
    c->x[24] = (uint32_t)(((uint32_t)c->x[24] & 0x0ull) | ((((uint32_t)c->x[24] & 0xffffffull) | (ROR32((uint32_t)c->x[27], 8) & 0xff000000ull)) & 0xffffffffull));
    { uint64_t ea = x21 + 0x68ull; ST32(ea, (uint32_t)c->x[24]); }
    { uint64_t ea = x21 + 0x70ull; ST32(ea, VS32(9)); }
L_70001ab038:;
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001ab044; }
L_70001ab040:;
    { uint64_t ea = x21 + 0x40ull; ST32(ea, VS32(8)); }
L_70001ab044:;
    { uint64_t ea = x19 + 0x6cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    if (fc_sub32(&F, CC_LE)) { goto L_70001ab114; }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x6cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_70001ab11c; }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u) && !catherine_timing_tick())
        goto L_70001ab11c;
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x98ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab07cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001ab11c; }
    { uint64_t ea = x19 + 0x98ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0xffffffffffff8889ull);
    x9 = (uint64_t)((x9 & 0xffffffff0000ffffull) | 0x88880000ull);
    x9 = (uint64_t)(0ull + x8 * x9);
    x9 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    c->x[10] = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x9 >> 31) & 1)) & 0xe0000000ull) | (ROR32((uint32_t)x9, 3) & 0x1fffffffull));
    x9 = (uint32_t)((uint32_t)c->x[10] + ((uint32_t)x9 >> 31));
    x9 = (uint32_t)((uint32_t)x9 - ((uint32_t)x9 << 4));
    (void)(fadd32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_add32(&F, CC_NE)) { goto L_70001ab0c8; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    c->v[2] = 0x3f000000ull;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab0c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_7000118790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_70001ab0c8:;
    x9 = (uint32_t)(0x8889ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x88880000ull);
    x9 = (uint64_t)(0ull + (uint64_t)((int64_t)(int32_t)(uint32_t)x8 * (int64_t)(int32_t)(uint32_t)x9));
    x9 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    c->x[10] = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x9 >> 31) & 1)) & 0xe0000000ull) | (ROR32((uint32_t)x9, 3) & 0x1fffffffull));
    x9 = (uint32_t)((uint32_t)c->x[10] + ((uint32_t)x9 >> 31));
    x9 = (uint32_t)((uint32_t)x9 - ((uint32_t)x9 << 4));
    x8 = (uint32_t)((uint32_t)x8 + (uint32_t)x9);
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab11c; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[2] = LD32(ea); }
    c->v[1] = 0u;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab110ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_7000118790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    goto L_70001ab11c;
L_70001ab114:;
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x98ull; ST32(ea, (uint32_t)x8); }
L_70001ab11c:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab130ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001ab3b8; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x5c0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001ab3b8; }
    c->x[24] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x164ull; uint64_t v = LD32(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x168ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[24] + 0xc90ull; uint64_t v = LD64(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001ab19c; }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x8 = (uint64_t)(sp_ + 0x20ull);
    c->x[1] = (uint64_t)(x8 + 0x8ull);
    c->x[2] = (uint64_t)(x8 + 0xcull);
    c->x[3] = (uint64_t)(x8 + 0x10ull);
    c->x[30] = 0x70001ab19cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_70001b50a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001ab19c:;
    { uint64_t ea = x19 + 0x7cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x8, 0x9ull));
    if (fc_add32(&F, CC_LT)) { goto L_70001ab3b8; }
    c->x[25] = (uint32_t)(0u - (uint32_t)x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[12] = LD32(ea); }
    c->v[12]=color_oracle_gain;
    c->v[9] = 0x40a00000ull;
    c->v[10] = 0xbe000000ull;
    c->v[11] = 0x3f800000ull;
    c->v[8] = 0u;
    c->x[26] = (uint32_t)((uint32_t)c->x[20] - 0x3ull);
    c->x[27] = (uint32_t)(0x8260ull);
    c->x[27] = (uint32_t)((c->x[27] & 0xffffffff0000ffffull) | 0x70000ull);
L_70001ab1d0:;
    { uint64_t ea = sp_ + 0x2cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x19 = (uint32_t)((uint32_t)c->x[23] - (uint32_t)c->x[25]);
    (void)(fsub32(&F, (uint32_t)x19, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001ab3ac; }
    c->x[28] = (uint32_t)(0u | 0u);
L_70001ab1e4:;
    c->x[20] = (uint32_t)((uint32_t)c->x[26] + (uint32_t)c->x[28]);
    (void)(fsub32(&F, (uint32_t)c->x[25], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70001ab2a8; }
    x21 = (uint32_t)(0u | 0u);
L_70001ab1f4:;
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[27]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[4] = (uint64_t)(sp_ + 0x40ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST8(ea, 0u); }
    c->x[30] = 0x70001ab214ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; f_70001b4f50(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) == 0) { goto L_70001ab298; }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    if (x8 == 0) { goto L_70001ab298; }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001ab298; }
    c->x[30] = 0x70001ab234ull; c->x[0] = x0; c->x[8] = x8; f_7000089120(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_SUB, 3, 11, 0);
    fp_op_s(c, FOP_MUL, 3, 3, 12);
    fp_op_s(c, FOP_ADD, 0, 3, 0);
    { uint64_t ea = x0 + 0x10ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x0 + 0x14ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_SUB, 0, 8, 1);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = sp_ + 0xcull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_SUB, 0, 8, 2);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xecull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | 0x20000000ull);
    { uint64_t ea = x8 + 0xecull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab298ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700015cc70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001ab298:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x21, 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab1f4; }
    goto L_70001ab3a0;
L_70001ab2a8:;
    x21 = (uint32_t)(0u | 0u);
L_70001ab2ac:;
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[27]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[4] = (uint64_t)(sp_ + 0x40ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST8(ea, 0u); }
    c->x[30] = 0x70001ab2ccull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; f_70001b4f50(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) == 0) { goto L_70001ab394; }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    if (x8 == 0) { goto L_70001ab394; }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001ab394; }
    c->x[30] = 0x70001ab2ecull; c->x[0] = x0; c->x[8] = x8; f_7000089120(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 16; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 16; ST32(ea, (uint32_t)x9); ST32(ea + 4, (uint32_t)c->x[10]); }
    c->x[30] = 0x70001ab300ull; c->x[8] = x8; c->x[9] = x9; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    { uint64_t ea = sp_ + 0x8ull; c->v[1] = LD32(ea); }
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x8 = (uint32_t)((uint32_t)x21 + (uint32_t)x8);
    x9 = (uint32_t)((uint32_t)x8 + 0x7ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    x9 = (uint32_t)((uint32_t)x9 & 0xfffffff8ull);
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)x9);
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_SUB, 2, 11, 1);
    fp_op_s(c, FOP_MUL, 2, 2, 12);
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 0xcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 0, 10);
    fp_op_s(c, FOP_ADD, 0, 3, 11);
    fp_op_s(c, FOP_SUB, 2, 0, 1);
    fp_op_s(c, FOP_MUL, 3, 2, 12);
    fp_op_s(c, FOP_ADD, 1, 1, 3);
    { uint64_t ea = sp_ + 0xcull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 0x10ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xecull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | 0x20000000ull);
    { uint64_t ea = x8 + 0xecull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab394ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700015cc70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001ab394:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x21, 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab2ac; }
L_70001ab3a0:;
    c->x[28] = (uint32_t)((uint32_t)c->x[28] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[28], 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab1e4; }
L_70001ab3ac:;
    (void)(fsub32(&F, (uint32_t)c->x[25], 0x9ull));
    c->x[25] = (uint32_t)((uint32_t)c->x[25] + 0x1ull);
    if (fc_sub32(&F, CC_LT)) { goto L_70001ab1d0; }
L_70001ab3b8:;
    { uint64_t ea = sp_ + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x50ull; c->v[12] = LD64(ea); }
    { uint64_t ea = sp_ + 96; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xe0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; c->sp = sp_; return;
L_70001ab3e4:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x100ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab3f8ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001ab41c; }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x100ull);
    { uint64_t ea = x19 + 0x18ull; ST32(ea, (uint32_t)x8); }
    c->x[30] = 0x70001ab40cull; c->x[8] = x8; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x74ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x74ull; ST32(ea, VS32(0)); }
L_70001ab41c:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x28ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x41a00000ull);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)c->x[28] != 0) { goto L_70001aafec; }
L_70001ab430:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab444ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x68ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 0, 8);
    if (((x0 >> 0) & 1) == 0) { goto L_70001ab48c; }
    c->v[2] = 0x3f000000ull;
    goto L_70001aaffc;
L_70001ab458:;
    c->x[25] = (uint32_t)(0u | 0u);
    c->x[28] = (uint32_t)(0u | 0u);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
    goto L_70001aad9c;
L_70001ab46c:;
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x2ull));
    x8 = (uint32_t)(0u | 0x6ull);
    x9 = (uint32_t)(0x9ull);
    c->x[28] = (uint32_t)(0u | 0u);
    c->x[25] = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
    goto L_70001aad9c;
L_70001ab48c:;
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_GE)) { goto L_70001aaff4; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x198ull; c->v[2] = LD32(ea); }
    goto L_70001aaffc;
}
#include "native_boss_feedback_split.candidate.h"
#include "native_boss_block_color.candidate.h"
#include "native_boss_feedback_qa.candidate.h"
extern "C" CatherineBossFeedbackSplit fixture_context(unsigned);
extern "C" void fixture_set_context(unsigned,const CatherineBossFeedbackSplit*);
extern "C" void fixture_clear_all(void);
extern "C" uint64_t fixture_generation(void),fixture_thread_count(void),fixture_owner_thread(void);
extern "C" void fixture_reset_admission(void);
extern "C" uint64_t fixture_fatal(void);
extern "C" void fixture_set_atomic(unsigned,uint64_t);
extern "C" int catherine_native_walk_sample(void){fprintf(stderr,"IMPURE_POLICY_SAMPLER\n");abort();}
extern "C" float catherine_timing_progress(void){return 0;}
extern "C" void*harness_bf_memory(uint64_t a,size_t n){return guest(a,n,false);}
static float fixture_float(uint32_t b){float f;memcpy(&f,&b,4);return f;}
static uint32_t fixture_bf_current(const Cpu*c,uint64_t o,uint64_t e,uint64_t lr,uint32_t value){derived=true;uint32_t r=catherine_native_boss_feedback_current_bits(c,o,e,lr,value);derived=false;return r;}
static void fixture_bf_note(const Cpu*c,uint64_t o,uint64_t e,uint64_t lr,uint32_t cur,uint32_t tgt,uint32_t gain,uint32_t value){derived=true;catherine_native_boss_feedback_note(c,o,e,lr,cur,tgt,gain,value);derived=false;}
static uint32_t fixture_bf_shader(const Cpu*c,unsigned*qualified=0){derived=true;uint32_t r=catherine_native_boss_feedback_shader_bits(c,(uint64_t)effect,get<uint32_t>(effect,0x40),qualified);derived=false;return r;}
static uint32_t fixture_bf_color_gain(const Cpu*c,uint64_t owner,uint64_t caller,uint32_t old){derived=true;uint32_t result=qa_boss_color_gain(c,owner,caller,old);derived=false;return result;}
static void fixture_qa_bf_note(const Cpu*c,uint64_t o,uint64_t e,uint64_t caller,uint32_t cur,uint32_t target,uint32_t gain,uint32_t authored){derived=true;qa_boss_feedback_note(c,o,e,caller,cur,target,gain,authored);derived=false;}
static void fixture_qa_bf_packet(const Cpu*c,uint64_t effect,uint64_t packet){derived=true;qa_boss_feedback_packet(c,effect,packet);derived=false;}
static void fixture_qa_color_sink(const Cpu*c,uint64_t owner,uint64_t model,uint64_t args,uint64_t caller,uint32_t dirty){derived=true;qa_boss_color_sink(c,owner,model,args,caller,dirty);derived=false;}

#include "70001aa850.candidate.c"
#include "70001aa8b0.candidate.c"
#include "70001aa930.candidate.c"
#include "70001aaa60.candidate.c"
#include "70001aab80.candidate.c"

#include "native_task_filter_qa.h"
#include "native_distortion_uv.h"
static uint32_t fixture_bf_consumer_bits(const Cpu*c,uint64_t e,uint32_t old){derived=true;uint32_t v=qa_boss_feedback_shader_operand(c,e,old);derived=false;return v;}
static std::array<unsigned char,28> fog_packet;static unsigned fog_packets;
void f_70002d3170(Cpu*c){calls.push_back(0x70002d3170);memcpy(fog_packet.data(),guest(c->x[0],28,false),28);++fog_packets;}
UNREACHED(70002f38a0) UNREACHED(70005c8010) UNREACHED(70002d3990) UNREACHED(70002d3830)
#include "700008c0a0.original.c"
#include "700008c0a0.candidate.c"

alignas(16)static unsigned char render_globals[0x1000],render_context[0x180],render_allocator[0x40],render_command[0x50],render_input[16];static unsigned render_submissions=0;
void f_700032ab30(Cpu*c){calls.push_back(0x700032ab30);assert(c->x[0]==(uint64_t)(render_allocator+0x18)&&c->x[1]==0x50);c->x[0]=(uint64_t)render_command;}
void f_70002eb020(Cpu*c){calls.push_back(0x70002eb020);assert(c->x[0]==3&&c->x[1]==(uint64_t)render_command);++render_submissions;}
void rt_dispatch(Cpu*c){switch(c->pc){case 0x70001bf970:f_70001bf970(c);return;case 0x70001bf9d0:f_70001bf9d0(c);return;case 0x700003e360:f_700003e360(c);return;case 0x700003e370:f_700003e370(c);return;case 0x700003e480:f_700003e480(c);return;case 0x700008c440:f_700008c440(c);return;case 0x700008c450:f_700008c450(c);return;default:fprintf(stderr,"unknown dispatch %llx lr%llx x0%llx\n",(unsigned long long)c->pc,(unsigned long long)c->x[30],(unsigned long long)c->x[0]);abort();}}
static void hex(unsigned char*p,const char*s){for(size_t i=0;i<strlen(s)/2;++i){unsigned x;assert(sscanf(s+2*i,"%2x",&x)==1);p[i]=x;}}
static uint32_t fpcr_seed=0;static uint64_t caller_seed=0x7000195ea0;
static Cpu cpu(){Cpu c={};c.fpcr=fpcr_seed;c.sp=(uint64_t)(stack_+sizeof stack_);c.x[0]=(uint64_t)job;c.x[30]=caller_seed;rt_fpcr_sync(&c);return c;}
static void reset(){regions.clear();for(auto r:{Region{(uint64_t)job,job,sizeof job},{(uint64_t)effect,effect,sizeof effect},{(uint64_t)app,app,sizeof app},{(uint64_t)player,player,sizeof player},{(uint64_t)manager,manager,sizeof manager},{(uint64_t)items,items,sizeof items},{(uint64_t)node,node,sizeof node},{(uint64_t)holder,holder,sizeof holder},{(uint64_t)worldholder,worldholder,sizeof worldholder},{(uint64_t)stack_,stack_,sizeof stack_},{(uint64_t)vts,vts,sizeof vts}}){memset(r.data,0,r.n);regions.push_back(r);}for(auto r:{Region{(uint64_t)nativeworld,nativeworld,sizeof nativeworld},{(uint64_t)nativetask,nativetask,sizeof nativetask},{(uint64_t)nativewholder,nativewholder,sizeof nativewholder},{(uint64_t)nativetholder,nativetholder,sizeof nativetholder}}){memset(r.data,0,r.n);regions.push_back(r);}for(auto r:{Region{(uint64_t)settings,settings,sizeof settings},{(uint64_t)settingsholder,settingsholder,sizeof settingsholder},{(uint64_t)padchannels,padchannels,sizeof padchannels}}){memset(r.data,0,r.n);regions.push_back(r);}memset(display_,0,sizeof display_);regions.push_back({(uint64_t)display_,display_,sizeof display_});memset(globals,0,sizeof globals);regions.push_back({0x7000cc9000,globals,sizeof globals});for(unsigned i=0;i<5;++i){static const uint64_t addresses[]={0x7000719c50,0x700071a198,0x700071a89c,0x700071a954,0x700071a190};regions.push_back({addresses[i],constants_+4*i,4});}regions.push_back({0x7000d06360,&legacy,1});put(vts,0x18,0x700003e370ULL);put(vts,0x20,0x700003e360ULL);put(vts,0x30,0x700003e480ULL);put(vts,0x80,0x700008c440ULL);put(vts,0x98,0x700008c450ULL);put(job,0,(uint64_t)vts);put(job,0x10,(uint64_t)vts);put(effect,0,0x70009f5b38ULL);regions.push_back({0x70009f5b38,vts+0x80,0x80});put(globals,0x2200,(uint64_t)vts-16);put(globals,0x2650,0x7000ad96d0ULL);put(globals,0x2638,0x7000abcd00ULL);put(nativeworld,0,0x7000ad96e0ULL);put(nativeworld,0x668,(uint64_t)nativeworld);put(nativeworld,0x18,2u);put(nativetask,0,0x7000abcd10ULL);put(nativetask,8,32u);put(nativewholder,0,(uint64_t)nativeworld);put(nativetholder,0,(uint64_t)nativetask);put(globals,0x15d8,(uint64_t)nativewholder);put(globals,0x2640,(uint64_t)nativetholder);put(globals,0xf80,0x7000abcd80ULL);put(app,0,0x7000abcd90ULL);put(app,0x30,(uint64_t)manager);put(manager,0x10,(uint64_t)items);put(items,8,(uint64_t)node);put(node,0x18,(uint64_t)effect);put(holder,0,(uint64_t)app);put(globals,0xf98,(uint64_t)holder);put(globals,0xf10,(uint64_t)worldholder);put(globals,0x498,(uint64_t)display_);put(display_,0x6480,1280u);put(display_,0x6484,720u);put(settingsholder,0,(uint64_t)settings);put(globals,0xf60,(uint64_t)settingsholder);put(globals,0x1c00,(uint64_t)padchannels);put(globals,0xa60,0x7000d022b8ULL);put(globals,0x1d10,(uint64_t)worldholder);put(effect,0x28,(uint8_t)1);cues=0;ledger.clear();calls.clear();derived_ledger.clear();catherine_native_boss_feedback_reset((uint64_t)job);qa_boss_feedback_reset((uint64_t)job);}
static void qa_flush();
static void draw_pair();
static unsigned cases=0;
static void configure(const char*raw,float current,const char*steps){reset();hex(job,raw);put(job,0,(uint64_t)vts);put(job,0x10,(uint64_t)vts);hex(app+0x68,steps);put(effect,0x40,current);}
static void profile(const char*raw,const char*steps,unsigned fps,bool native,bool candidate=false){
 configure(raw,0,steps);put(job,0x6c,1u);put(job,0x98,0u);high=native;native_enabled=native;legacy=0;
 unsigned first_target=0,override_off=0;float maxerr=0;
 for(unsigned i=0;i<fps;++i){tick=!native||i==0||((uint64_t)i*30/fps)!=((uint64_t)(i-1)*30/fps);Cpu c=cpu();float dt=1.f/fps;uint32_t db;memcpy(&db,&dt,4);native_clock=((uint64_t)(i+1)<<32)|db;if(candidate)new_f_70001aab80(&c);else f_70001aab80(&c);if(!first_target&&get<float>(effect,0x40)==10.f)first_target=i+1;draw_pair();if(!override_off&&!get<uint8_t>(effect,0x28))override_off=i+1;}
 if(candidate){unsigned ideal=(unsigned)(24.*fps/30.)+1;assert(first_target>=ideal&&first_target<=ideal+1);}
 assert(get<uint32_t>(job,0x98)==30);assert(cues==4);printf("profile fps%u native%u age%u cues%u target_at_call%u override_off%u candidate%u\n",fps,native,get<uint32_t>(job,0x98),cues,first_target,override_off,candidate);high=false;native_enabled=false;
}

static void one(const char*name,const char*raw,float current,float expected,const char*steps){configure(raw,current,steps);Cpu c=cpu();auto mx=__builtin_ia32_stmxcsr();f_70001aab80(&c);float actual=get<float>(effect,0x40);if(memcmp(&actual,&expected,4)){fprintf(stderr,"%s actual%.9g expected%.9g\n",name,actual,expected);abort();}assert(c.sp==(uint64_t)(stack_+sizeof stack_));printf("%s %.9g cues%u reads%zu\n",name,actual,cues,ledger.size());++cases;(void)mx;}

static void draw_pair();
static std::vector<std::vector<unsigned char>> snapshot(){std::vector<std::vector<unsigned char>> v;for(auto&r:regions)v.emplace_back(r.data,r.data+r.n);return v;}
static void restore(const std::vector<std::vector<unsigned char>>&v){for(size_t i=0;i<regions.size();++i)memcpy(regions[i].data,v[i].data(),regions[i].n);}
static unsigned comparisons=0,native_changes=0;

static unsigned draw_checks=0,changed_packets=0,no_draw_checks=0;
static FILE*packet_trace;
static void draw_pair(){
 auto before=snapshot();Cpu a=cpu();a.x[0]=(uint64_t)effect;unsigned startmx=__builtin_ia32_stmxcsr();ledger.clear();calls.clear();derived_ledger.clear();fog_packets=0;old_f_700008c0a0(&a);auto oldmem=snapshot();auto l=ledger;auto cc=calls;auto oldpacket=fog_packet;unsigned count=fog_packets,mx=__builtin_ia32_stmxcsr();restore(before);Cpu b=cpu();b.x[0]=(uint64_t)effect;__builtin_ia32_ldmxcsr(startmx);ledger.clear();calls.clear();derived_ledger.clear();fog_packets=0;new_f_700008c0a0(&b);
 assert(!memcmp(&a,&b,sizeof a));assert(l==ledger);assert(cc==calls);assert(count==fog_packets);assert(mx==__builtin_ia32_stmxcsr());
 uint64_t operand=(uint64_t)(stack_+sizeof stack_)-0x90+8;
 for(size_t i=0;i<regions.size();++i)for(size_t k=0;k<regions[i].n;++k){uint64_t address=regions[i].base+k;if(address>=operand&&address<operand+4)continue;assert(regions[i].data[k]==oldmem[i][k]);}
 if(count){
  assert(count==1);for(unsigned i=0;i<25;++i)if(i<8||i>=12)assert(oldpacket[i]==fog_packet[i]);Cpu c=cpu();uint32_t expected=fixture_bf_shader(&c),actual=0;memcpy(&actual,fog_packet.data()+8,4);assert(actual==expected);
  if(memcmp(oldpacket.data()+8,fog_packet.data()+8,4))++changed_packets;
  if(packet_trace)assert(fwrite(fog_packet.data(),28,1,packet_trace)==1);
 }else ++no_draw_checks;
 qa_flush();++draw_checks;
}

static void paired_call(bool allow40){
 auto before=snapshot();uint32_t golden_input=get<uint32_t>(effect,0x40);unsigned initial_cues=cues;
 if(allow40&&high&&native_enabled&&!legacy&&!(fpcr_seed&0xc00000u)&&get<uint8_t>(effect,0x28)&&!get<uint8_t>(effect,0x58)){
  auto z=fixture_context(0);uint32_t db=(uint32_t)native_clock;
  if(z.valid&&z.post_bits==golden_input&&z.target==get<uint32_t>(job,0x68)&&db<=0x3dcccccdu){
   double elapsed=z.elapsed;if((uint32_t)(native_clock>>32)!=z.epoch)elapsed+=std::min((double)fixture_float(db)*30.,1.);unsigned n=(unsigned)floor(elapsed);
   put(effect,0x40,z.initial);bool saved_high=high;high=false;
   for(unsigned k=0;k<n;++k){Cpu ref=cpu();f_70001aab80(&ref);}golden_input=get<uint32_t>(effect,0x40);high=saved_high;restore(before);cues=initial_cues;
  }
 }
 Cpu c=cpu();c.v[5]=0x12345678;c.x[7]=0x9988;auto start=c;unsigned startmx=__builtin_ia32_stmxcsr();ledger.clear();calls.clear();derived_ledger.clear();put(effect,0x40,golden_input);
 if(color_oracle_mode)color_oracle_f_70001aab80(&c);else f_70001aab80(&c);auto oldmem=snapshot();auto oldledger=ledger;auto oldcalls=calls;unsigned oldcues=cues;unsigned mx=__builtin_ia32_stmxcsr();restore(before);cues=initial_cues;ledger.clear();calls.clear();derived_ledger.clear();Cpu n=start;__builtin_ia32_ldmxcsr(startmx);new_f_70001aab80(&n);
 assert(!memcmp(&c,&n,sizeof c));assert(oldledger==ledger);assert(oldcalls==calls);assert(oldcues==cues);assert(mx==__builtin_ia32_stmxcsr());
 for(size_t i=0;i<regions.size();++i)for(size_t k=0;k<regions[i].n;++k){uint64_t a=regions[i].base+k;assert(regions[i].data[k]==oldmem[i][k]);}
 uint32_t source_bits=get<uint32_t>(effect,0x40);unsigned qualified=0;uint32_t shader=fixture_bf_shader(&n,&qualified);if(shader!=source_bits){assert(allow40&&qualified);++native_changes;}if((!high||!native_enabled)&&(!getenv("CATHERINE_QA_NATIVE_BOSS_FEEDBACK")||strcmp(getenv("CATHERINE_QA_NATIVE_BOSS_FEEDBACK"),"1")))assert(derived_ledger.empty());++comparisons;draw_pair();
}
static void matrix(const char*raw,const char*steps,float initial=0){
 for(bool enabled:{false,true})for(bool h:{false,true})for(unsigned mode:{0u,0x400000u,0x800000u,0xc00000u,0x1000000u,0x2000000u,0x3000000u}){
  configure(raw,initial,steps);fpcr_seed=mode;native_enabled=enabled;high=h;legacy=0;native_clock=(1ULL<<32)|0x3c888889;Cpu dummy=cpu();(void)dummy;
  // Existing Source FPCR variants remain per-call exact when unsupported; use global seed below.
  for(unsigned i=0;i<8;++i){native_clock=((uint64_t)(i+1)<<32)|0x3c888889;paired_call(h&&enabled&&!(mode&0xc00000u));}
 }
 fpcr_seed=0;
 for(uint32_t dt:{0u,0x80000000u,0x7fc00000u,0x7f800000u,0xbf800000u,0x3dcccccdu,0x3dccccceu}){
  configure(raw,initial,steps);native_enabled=true;high=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);
  native_clock=(2ULL<<32)|dt;paired_call(dt==0||dt==0x3dcccccdu);
 }
 high=false;native_enabled=false;
}


static unsigned lifecycle_checks=0;
static void lifecycle(const char*raw,const char*steps){
 for(unsigned kind:{0u,1u,2u,3u}){
  configure(raw,0,steps);high=true;native_enabled=true;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);assert(fixture_context(0).valid);
  auto before=snapshot();auto base=cpu();ledger.clear();calls.clear();Cpu c=base;if(kind==0)f_70001aa850(&c);else if(kind==1)f_70001aaa60(&c);else if(kind==2)f_70001aa8b0(&c);else f_70001aa930(&c);auto expected=snapshot();auto l=ledger;auto cc=calls;restore(before);ledger.clear();calls.clear();Cpu n=base;if(kind==0)new_f_70001aa850(&n);else if(kind==1)new_f_70001aaa60(&n);else if(kind==2)new_f_70001aa8b0(&n);else new_f_70001aa930(&n);
  assert(!memcmp(&c,&n,sizeof c));assert(expected==snapshot());assert(l==ledger);assert(cc==calls);assert(!fixture_context(0).valid);++lifecycle_checks;
 }
 high=false;native_enabled=false;
}


static void decay_profile(const char*raw,const char*steps,unsigned fps,bool candidate){
 configure(raw,10,steps);native_enabled=candidate;high=fps>30;legacy=0;unsigned off=0,firstlow=0;
 for(unsigned i=0;i<fps;++i){tick=fps==30||i==0||((uint64_t)i*30/fps)!=((uint64_t)(i-1)*30/fps);float dt=1.f/fps;uint32_t db;memcpy(&db,&dt,4);native_clock=((uint64_t)(i+1)<<32)|db;Cpu c=cpu();if(candidate)new_f_70001aab80(&c);else f_70001aab80(&c);if(!firstlow&&get<float>(effect,0x40)<=.1f)firstlow=i+1;draw_pair();if(!off&&!get<uint8_t>(effect,0x28))off=i+1;}
 if(candidate)assert(fabs((off-1.)/fps-.7)<=1./fps+1e-9);
 printf("decay fps%u candidate%u first_low%u override_off%u off_time%.9f final%.9g\n",fps,candidate,firstlow,off,(off-1.)/fps,get<float>(effect,0x40));high=false;native_enabled=false;
}


static unsigned control_checks=0;
static void controls(const char*raw,const char*steps){
 configure(raw,0,steps);high=true;native_enabled=true;legacy=0;fpcr_seed=0;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);Cpu c=cpu();unsigned admission=0;uint32_t first=fixture_bf_shader(&c,&admission);assert(admission&&first==get<uint32_t>(effect,0x40));++control_checks;
 native_clock=(2ULL<<32)|0x3c888889;paired_call(true);uint32_t moving=fixture_bf_shader(&c,&admission);assert(admission&&moving!=get<uint32_t>(effect,0x40));auto saved=snapshot();Cpu savedcpu=c;unsigned mx=__builtin_ia32_stmxcsr();assert(fixture_bf_shader(&c)==moving&&snapshot()==saved&&!memcmp(&c,&savedcpu,sizeof c)&&mx==__builtin_ia32_stmxcsr());++control_checks;
 native_clock=(3ULL<<32);paired_call(true);assert(fixture_bf_shader(&c,&admission)==moving&&admission);++control_checks;
 native_clock=(4ULL<<32)|0x3c888889;assert(fixture_bf_shader(&c,&admission)==moving&&admission);++control_checks; // producer stopped: hold coordinate, not a rendered sample
 native_clock=(5ULL<<32)|0x3c888889;paired_call(true);assert(get<float>(effect,0x40)==3.599999904632568359375f);++control_checks;
 uint32_t same=fixture_bf_shader(&c);paired_call(true);assert(fixture_bf_shader(&c)==same);++control_checks; // duplicate same-epoch doesn't advance coordinate
 native_clock=(100ULL<<32)|0x3c888889;paired_call(true);assert(fixture_context(0).elapsed<2.);++control_checks; // no missed-frame catchup
 put(effect,0x40,7.f);assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&!admission);++control_checks;
 native_clock=(101ULL<<32)|0x3c888889;paired_call(true);assert(get<float>(effect,0x40)==7.599999904632568359375f);assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&admission);++control_checks;
 put(effect,0x40,8.f);assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&!admission);++control_checks; // later otherwriter remains untouched
 native_clock=(102ULL<<32)|0x3c888889;paired_call(true); // re-anchor from actual foreign value
 put(job,8,1u);put(job,0x18,0x400u);native_clock=(103ULL<<32)|0x3c888889;paired_call(false);assert(fixture_context(0).valid&&fixture_context(0).mode==2);++control_checks;
 native_clock=(104ULL<<32)|0x3c888889;paired_call(true);assert(fixture_bf_shader(&c,&admission)!=get<uint32_t>(effect,0x40)&&admission);++control_checks;
 // Unported flags/gain transition: source and shader revert fully, not guessed.
 put(job,0x18,0x800u);native_clock=(105ULL<<32)|0x3c888889;paired_call(false);assert(!fixture_context(0).valid);assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&!admission);++control_checks;
 // Actual publisher never emits epoch0, including wrap; unpublished clock must not qualify.
 configure(raw,0,steps);native_clock=0x3c888889;paired_call(false);assert(!fixture_context(0).valid);assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&!admission);++control_checks;
 // Real lifecycle reset is checked separately; frame rewind fails closed.
 configure(raw,0,steps);native_clock=(100ULL<<32)|0x3c888889;paired_call(true);native_clock=(99ULL<<32)|0x3c888889;paired_call(false);assert(!fixture_context(0).valid);assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&!admission);++control_checks;
 configure(raw,0,steps);native_clock=(0xffffffffULL<<32)|0x3c888889;paired_call(true);native_clock=(1ULL<<32)|0x3c888889;paired_call(true);assert(fixture_context(0).epoch==1&&fixture_context(0).elapsed>0);++control_checks;
 high=false;native_enabled=false;
}


static unsigned fence_checks=0;
static void fences(const char*raw,const char*steps){
 for(unsigned kind=0;kind<5;++kind){
  configure(raw,0,steps);high=true;native_enabled=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);Cpu c=cpu();
  unsigned char*obj=kind==0?job:kind==1?effect:kind==2?nativeworld:kind==3?nativetask:display_;
  if(kind==4){memset(display_,0,8);put(nativeworld,0x668,(uint64_t)display_);regions.push_back({(uint64_t)display_,display_,8});obj=display_;}
  for(auto&r:regions)if(r.base==(uint64_t)obj)r.n=8;put(obj,0,0ULL);derived=true;uint32_t value=catherine_native_boss_feedback_current_bits(&c,(uint64_t)job,(uint64_t)effect,0x7000195ea0,0x40000000u);derived=false;assert(value==0x40000000u);++fence_checks;
 }
 // Unknown caller and legacy are exact actual callback fallbacks, not stubs.
 configure(raw,0,steps);high=true;native_enabled=true;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);caller_seed=0x7000195ea4;native_clock=(2ULL<<32)|0x3c888889;paired_call(false);caller_seed=0x7000195ea0;++fence_checks;
 configure(raw,0,steps);high=true;native_enabled=true;legacy=1;native_clock=(1ULL<<32)|0x3c888889;paired_call(false);native_clock=(2ULL<<32)|0x3c888889;paired_call(false);legacy=0;++fence_checks;
 configure(raw,0,steps);high=true;native_enabled=true;CatherineBossFeedbackSplit fake={};fake.valid=1;
 for(unsigned i=0;i<32;++i){fake.owner=0x10000000+i;fixture_set_context(i,&fake);}native_clock=(1ULL<<32)|0x3c888889;paired_call(false);for(unsigned i=0;i<32;++i)assert(fixture_context(i).owner==0x10000000+i);fixture_clear_all();++fence_checks;
 configure(raw,0,steps);high=true;native_enabled=true;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);auto twin=fixture_context(0);twin.owner+=0x100;fixture_set_context(1,&twin);Cpu c=cpu();unsigned admission=99;assert(fixture_bf_shader(&c,&admission)==get<uint32_t>(effect,0x40)&&!admission);fixture_clear_all();++fence_checks;
 high=false;native_enabled=false;
}


extern "C" void fixture_pub_timing_publish(uint32_t);
extern "C" void fixture_pub_set_epoch(uint32_t);
extern "C" uint64_t fixture_pub_announcement_frame_clock(void);
extern "C" unsigned fixture_pub_timing_tick(void);
static unsigned publisher_samples=0,publisher_checks=0;
extern "C" int fixture_pub_high(void){return high;}
extern "C" int fixture_pub_native(void){++publisher_samples;return native_enabled;}
static void publish_frame(uint32_t bits){fixture_pub_timing_publish(bits);native_clock=fixture_pub_announcement_frame_clock();tick=fixture_pub_timing_tick();}
static void publisher_profiles(const char*raw,const char*steps){
 for(unsigned fps:{30u,60u,120u,240u,1000u}){
  configure(raw,0,steps);put(job,0x6c,1u);put(job,0x98,0u);high=fps>30;native_enabled=true;legacy=0;
  publish_frame(0x7fc00000u);unsigned samples=publisher_samples,ticks=0,target_at=0;float dt=1.f/fps;uint32_t bits;memcpy(&bits,&dt,4);
  for(unsigned i=0;i<fps;++i){publish_frame(bits);ticks+=tick;paired_call(high);if(!target_at&&get<float>(effect,0x40)==10.f)target_at=i+1;}
  assert(publisher_samples-samples==fps&&ticks==30&&get<uint32_t>(job,0x98)==30&&cues==4);
  assert(target_at&&fabs((target_at-1.)/fps-.8)<=1./fps+1e-8);++publisher_checks;
  printf("actual_publisher fps%u ticks%u cues%u target%u samples%u\n",fps,ticks,cues,target_at,publisher_samples-samples);
 }
 configure(raw,0,steps);high=true;native_enabled=true;publish_frame(0x7fc00000u);publish_frame(0x3c888889u);paired_call(true);publish_frame(0x3c888889u);paired_call(true);Cpu c=cpu();unsigned q=0;uint32_t before=fixture_bf_shader(&c,&q);assert(q);double elapsed=fixture_context(0).elapsed;
 for(unsigned i=0;i<20;++i){publish_frame(0);paired_call(true);assert(fixture_context(0).elapsed==elapsed&&fixture_bf_shader(&c,&q)==before&&q);}publish_frame(0x3c888889u);paired_call(true);assert(fixture_context(0).elapsed>elapsed);++publisher_checks;
 fixture_pub_set_epoch(0xffffffffu);publish_frame(0x3c888889u);assert((uint32_t)(native_clock>>32)==1);++publisher_checks;
 high=false;native_enabled=false;
}
static unsigned analytic_checks=0;
static void analytic(const char*raw,const char*steps){
 // Integer endpoints come from the complete original callback, not a scalar mirror.
 configure(raw,0,steps);high=false;native_enabled=false;std::vector<uint32_t> endpoints;
 for(unsigned i=0;i<26;++i){Cpu c=cpu();f_70001aab80(&c);endpoints.push_back(get<uint32_t>(effect,0x40));}
 configure(raw,0,steps);high=true;native_enabled=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);Cpu c=cpu();auto basecontext=fixture_context(0);
 for(unsigned n=0;n<24;++n)for(double p:{0.,.001,.1,.25,.5,.75,.9,.999}){
  auto context=basecontext;context.elapsed=n+p;context.post_bits=endpoints[n];fixture_set_context(0,&context);put(effect,0x40,endpoints[n]);unsigned qualified=0;
  uint32_t got=fixture_bf_shader(&c,&qualified);assert(qualified);float a=fixture_float(endpoints[n]),b=fixture_float(endpoints[n+1]);
  long double gain=(long double)fixture_float(0x3e4ccccdu);volatile float w=(float)((1.L-powl(1.L-gain,(long double)p))/gain);volatile float delta=b-a;volatile float term=delta*w;volatile float expected=a+term;uint32_t eb;float ev=expected;memcpy(&eb,&ev,4);
  assert(got>=eb-1u&&got<=eb+1u);if(!p)assert(got==endpoints[n]);++analytic_checks;
 }
 fixture_clear_all();high=false;native_enabled=false;
}
static unsigned thread_checks=0;
static void threads(const char*raw,const char*steps){
 configure(raw,0,steps);high=true;native_enabled=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);assert(fixture_owner_thread());uint64_t generation=fixture_generation();std::vector<std::thread> workers;
 for(unsigned i=0;i<32;++i)workers.emplace_back([&]{forbid_guest=true;Cpu c={};for(unsigned j=0;j<1000;++j){assert(catherine_native_boss_feedback_current_bits(&c,(uint64_t)job,(uint64_t)effect,0x7000195ea0,0x40000000)==0x40000000);catherine_native_boss_feedback_note(&c,(uint64_t)job,(uint64_t)effect,0x7000195ea0,0,0x41200000,0x3e4ccccd,0x40000000);unsigned admitted=99;assert(catherine_native_boss_feedback_shader_bits(&c,(uint64_t)effect,0x40000000,&admitted)==0x40000000&&!admitted);catherine_native_boss_feedback_reset((uint64_t)job);}});
 for(auto&t:workers)t.join();assert(fixture_generation()==generation+32000);Cpu c=cpu();unsigned q=99;assert(fixture_bf_shader(&c,&q)==get<uint32_t>(effect,0x40)&&!q);++thread_checks;
 fixture_reset_admission();configure(raw,0,steps);put(effect,0x40,2.f);suppress_ledger=true;workers.clear();std::atomic<unsigned> ready{0};std::atomic<bool> go{false};
 for(unsigned i=0;i<8;++i)workers.emplace_back([&]{++ready;while(!go.load())std::this_thread::yield();Cpu x={};catherine_native_boss_feedback_note(&x,(uint64_t)job,(uint64_t)effect,0x7000195ea0,0,0x41200000,0x3e4ccccd,0x40000000);});while(ready.load()!=8)std::this_thread::yield();go=true;for(auto&t:workers)t.join();suppress_ledger=false;assert(fixture_owner_thread()&&fixture_context(0).valid);q=99;assert(fixture_bf_shader(&c,&q)==get<uint32_t>(effect,0x40)&&!q);++thread_checks;
 // Saturation must not wrap identifiers or lifetime invalidation generations.
 fixture_reset_admission();configure(raw,0,steps);uint64_t saved_next=fixture_thread_count();fixture_set_atomic(0,UINT64_MAX);
 std::thread exhausted([&]{Cpu x={};catherine_native_boss_feedback_note(&x,(uint64_t)job,(uint64_t)effect,0x7000195ea0,0,0x41200000,0x3e4ccccd,0x40000000);});exhausted.join();assert(fixture_fatal()&&!fixture_owner_thread());fixture_set_atomic(0,saved_next);++thread_checks;
 fixture_reset_admission();configure(raw,0,steps);native_clock=(1ULL<<32)|0x3c888889;paired_call(true);fixture_set_atomic(1,UINT64_MAX);
 std::thread exhausted_generation([&]{forbid_guest=true;catherine_native_boss_feedback_reset((uint64_t)job);});exhausted_generation.join();assert(fixture_fatal());q=99;derived_ledger.clear();assert(fixture_bf_shader(&c,&q)==get<uint32_t>(effect,0x40)&&!q&&derived_ledger.empty());++thread_checks;
 fixture_reset_admission();configure(raw,0,steps);high=false;native_enabled=false;
}

static unsigned color_sink_checks=0;
static void color_render_sink(){
 auto regions_before=regions.size();for(auto r:{Region{0x7000cce000ULL,render_globals,sizeof render_globals},Region{(uint64_t)render_context,render_context,sizeof render_context},Region{(uint64_t)render_allocator,render_allocator,sizeof render_allocator},Region{(uint64_t)render_command,render_command,sizeof render_command},Region{(uint64_t)render_input,render_input,sizeof render_input}}){memset(r.data,0,r.n);regions.push_back(r);}
 put(render_globals,0xd98,(uint64_t)render_context);put(render_context,0x48,(uint64_t)render_allocator);Cpu c=cpu();c.x[0]=get<uint32_t>(sdkmesh,0xc0);c.x[1]=(uint64_t)render_input;f_70002f75a0(&c);
 unsigned old=render_submissions;c=cpu();c.x[0]=3;c.x[1]=(uint64_t)render_input;f_70002eac00(&c);assert(render_submissions==old+1&&get<uint64_t>(render_command,0x18)==0x70002eac80&&get<uint64_t>(render_command,8)==(uint64_t)(render_command+0x40));assert(!memcmp(render_command+0x40,render_input,16));
 c=cpu();c.x[0]=3;c.x[1]=get<uint64_t>(render_command,8);f_70002eac80(&c);assert(!memcmp(display_+0x5e40,render_input,16)&&(get<uint32_t>(display_,0x60e0)&0x10));
 uint32_t packed=get<uint32_t>(sdkmesh,0xc0);for(unsigned i=0;i<4;++i){volatile float byte=(float)((packed>>(24-8*i))&255u);volatile float expected=byte/255.f;assert(get<float>(display_,0x5e40+4*i)==expected);}++color_sink_checks;regions.resize(regions_before);
}
static unsigned block_checks=0;
static void block_setup(unsigned branch){
 for(auto r:{Region{(uint64_t)blockworld,blockworld,sizeof blockworld},Region{(uint64_t)blockgrid,blockgrid,sizeof blockgrid},Region{(uint64_t)blockowner,blockowner,sizeof blockowner},Region{(uint64_t)blockmesh,blockmesh,sizeof blockmesh},Region{(uint64_t)blockvt,blockvt,sizeof blockvt},Region{(uint64_t)blockholder,blockholder,sizeof blockholder},Region{(uint64_t)blockp,blockp,sizeof blockp},Region{(uint64_t)meshvector,meshvector,sizeof meshvector},Region{(uint64_t)meshitems,meshitems,sizeof meshitems},Region{(uint64_t)sdkmesh,sdkmesh,sizeof sdkmesh}}){memset(r.data,0,r.n);regions.push_back(r);}
 put(worldholder,0,(uint64_t)player);put(player,0x164,branch?2u:0u);put(player,0x168,3u);put(blockholder,0,(uint64_t)blockworld);put(globals,0x1c90,(uint64_t)blockholder);put(blockworld,0x78260,(uint64_t)blockgrid);
 put(job,0x78,branch?0u:1u);put(job,0x7c,branch?0xffffffffu:0u);uint64_t active=(uint64_t)blockgrid+0x38+(branch?0x2800:0);
 ST8(active+0x10,1);ST64(active+0x18,(uint64_t)blockowner);put(blockowner,0,0x7000ac0c40ULL);regions.push_back({0x7000ac0c40ULL,blockvt,sizeof blockvt});put(blockowner,0x20,(uint64_t)blockmesh);put(blockvt,0xc0,0x70001bf9d0ULL);put(blockvt,0xb8,0x70001bf970ULL);put(blockmesh,0,(uint64_t)0x70009f5a10ULL);put(blockmesh,0x468,(uint64_t)blockp);put(blockp,0x40,(uint64_t)meshvector);put(meshvector,8,1u);put(meshvector,0x10,(uint64_t)meshitems);put(meshitems,0,(uint64_t)sdkmesh);
 for(unsigned i=0;i<4;++i){put(blockmesh,0x628+4*i,.2f*(i+1));put(blockowner,0x1a8+4*i,.2f*(i+1));}
}
static void block_tests(const char*raw,const char*steps){
 for(unsigned branch:{0u,1u})for(unsigned fps:{30u,60u,120u,240u,1000u}){
  configure(raw,0,steps);block_setup(branch);high=fps>30;native_enabled=true;legacy=0;unsigned writes=0;
  for(unsigned i=0;i<fps/2;++i){float dt=1.f/fps;uint32_t b;memcpy(&b,&dt,4);long double h=std::min((long double)dt*30,1.L);float expected=high?(float)(1.L-powl(1.L-(long double)fixture_float(0x3dcccccdu),h)):fixture_float(0x3dcccccdu);memcpy(&color_oracle_gain,&expected,4);color_oracle_mode=true;native_clock=((uint64_t)(i+1)<<32)|b;tick=i==0||((uint64_t)i*30/fps)!=((uint64_t)(i-1)*30/fps);paired_call(high);color_render_sink();writes+=std::count(calls.begin(),calls.end(),0x20000002);}
  assert(get<uint32_t>(blockowner,0xec)&0x20000000u);assert(get<float>(blockmesh,0x628)>.2f);assert(get<float>(blockmesh,0x634)==.8f);assert((get<uint32_t>(sdkmesh,0xc0)&255)==204);assert(get<uint32_t>(blockp,0x20)&0x40000);++block_checks;
  printf("active_block branch%u fps%u RGBA%.9g,%.9g,%.9g,%.9g\n",branch,fps,get<float>(blockmesh,0x628),get<float>(blockmesh,0x62c),get<float>(blockmesh,0x630),get<float>(blockmesh,0x634));
 }
 color_oracle_mode=false;high=false;native_enabled=false;
}
static unsigned color_extra_checks=0;
static void set_color_oracle(uint32_t dt){long double h=std::min((long double)fixture_float(dt)*30,1.L);float g=high&&native_enabled&&!legacy&&!(fpcr_seed&0xc00000u)&&dt<=0x3dcccccdu?(float)(1.L-powl(1.L-(long double)fixture_float(0x3dcccccdu),h)):fixture_float(0x3dcccccdu);memcpy(&color_oracle_gain,&g,4);color_oracle_mode=true;}
static void color_controls(const char*raw,const char*steps){
 for(unsigned branch:{0u,1u})for(float red:{0.f,.4f,1.f})for(float alpha:{0.f,.8f,1.f}){
  configure(raw,0,steps);block_setup(branch);for(unsigned i=0;i<4;++i){float value=i==0?red:i==3?alpha:.25f*i;put(blockmesh,0x628+4*i,value);put(blockowner,0x1a8+4*i,value);}put(blockp,0x20,alpha<1.f?0x40000u:0u);high=true;native_enabled=true;legacy=0;
  for(unsigned i=0;i<6;++i){native_clock=((uint64_t)(i+1)<<32)|0x3c888889u;tick=i%2==0;set_color_oracle(0x3c888889u);paired_call(true);color_render_sink();assert(get<float>(blockmesh,0x634)==alpha);assert((get<uint32_t>(blockp,0x20)&0x40000u)==(alpha<1.f?0x40000u:0));}++color_extra_checks;
 }
 configure(raw,0,steps);block_setup(0);high=true;native_enabled=true;legacy=0;publish_frame(0x7fc00000u);double elapsed=0;unsigned i=0;
 while(elapsed<.5){float dt=(float)std::min(.5-elapsed,(double)(i%4==0?.004f:i%4==1?.023f:i%4==2?.011f:.027f));uint32_t bits;memcpy(&bits,&dt,4);publish_frame(bits);set_color_oracle(bits);paired_call(true);elapsed+=dt;++i;}
 float expected=(float)(1.L-.8L*powl(1.L-(long double)fixture_float(0x3dcccccdu),(long double)elapsed*30));assert(fabs(get<float>(blockmesh,0x628)-expected)<2e-6);++color_extra_checks;
 for(float dt:{.04f,.063f,.1f}){configure(raw,0,steps);block_setup(0);high=true;native_enabled=true;legacy=0;uint32_t db;memcpy(&db,&dt,4);native_clock=(2ULL<<32)|db;set_color_oracle(db);paired_call(true);color_render_sink();float result=get<float>(blockmesh,0x628);assert(fabs(result-.28f)<1e-7);Cpu cc=cpu();assert(fixture_bf_color_gain(&cc,(uint64_t)job,0x7000195ea0,0x3dcccccdu)==0x3dcccccdu);++color_extra_checks;}
 // Actual zero publisher interval holds current colors; original dirty bit remains set.
 auto held=snapshot();uint32_t color=get<uint32_t>(sdkmesh,0xc0);float red=get<float>(blockmesh,0x628);publish_frame(0);set_color_oracle(0);paired_call(true);assert(get<uint32_t>(sdkmesh,0xc0)==color&&get<float>(blockmesh,0x628)==red);++color_extra_checks;
 for(uint32_t dt:{0xbf800000u,0x7fc00000u,0x7f800000u,0x3dccccceu}){configure(raw,0,steps);block_setup(0);native_clock=(2ULL<<32)|dt;set_color_oracle(dt);paired_call(false);++color_extra_checks;}
 for(unsigned variant=0;variant<4;++variant){configure(raw,0,steps);block_setup(0);high=true;native_enabled=true;legacy=0;fpcr_seed=0;caller_seed=0x7000195ea0;native_clock=(2ULL<<32)|0x3c888889u;if(variant==0)high=false;if(variant==1)native_enabled=false;if(variant==2)legacy=1;if(variant==3)fpcr_seed=0x400000u;set_color_oracle(0x3c888889u);paired_call(false);++color_extra_checks;}
 fpcr_seed=0;legacy=0;caller_seed=0x7000195ea0;color_oracle_mode=false;high=false;native_enabled=false;
}
static unsigned color_fence_checks=0;
static void color_fences(const char*raw,const char*steps){
 for(unsigned kind=0;kind<5;++kind){configure(raw,0,steps);high=true;native_enabled=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889u;unsigned char*obj=kind==0?job:kind==1?nativeworld:kind==2?nativetask:display_;if(kind>=3){memset(display_,0,8);put(nativeworld,0x668,(uint64_t)display_);regions.push_back({(uint64_t)display_,display_,8});}for(auto&r:regions)if(r.base==(uint64_t)obj)r.n=8;put(obj,0,0ULL);Cpu c=cpu();assert(fixture_bf_color_gain(&c,(uint64_t)job,0x7000195ea0,0x3dcccccdu)==0x3dcccccdu);++color_fence_checks;}
 configure(raw,0,steps);high=true;native_enabled=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889u;Cpu c=cpu();auto before=snapshot();auto original=c;unsigned mx=__builtin_ia32_stmxcsr();uint32_t expected=fixture_bf_color_gain(&c,(uint64_t)job,0x7000195ea0,0x3dcccccdu);assert(expected!=0x3dcccccdu&&!memcmp(&c,&original,sizeof c)&&snapshot()==before&&__builtin_ia32_stmxcsr()==mx);++color_fence_checks;
 assert(fixture_bf_color_gain(&c,(uint64_t)job,0x7000195ea4,0x3dcccccdu)==0x3dcccccdu);++color_fence_checks;native_clock=0x3c888889u;assert(fixture_bf_color_gain(&c,(uint64_t)job,0x7000195ea0,0x3dcccccdu)==0x3dcccccdu);++color_fence_checks;
 native_clock=(1ULL<<32)|0x3c888889u;for(auto&r:regions)if(r.base==(uint64_t)effect)r.n=8;put(effect,0,0ULL);assert(fixture_bf_color_gain(&c,(uint64_t)job,0x7000195ea0,0x3dcccccdu)==expected);++color_fence_checks;
 high=false;native_enabled=false;
}
static void qa_color_fences(const char*raw,const char*steps){
 configure(raw,0,steps);block_setup(0);high=true;native_enabled=true;legacy=0;native_clock=(9ULL<<32)|0x3c888889u;Cpu c=cpu();fixture_bf_color_gain(&c,(uint64_t)job,0x7000195ea0,0x3dcccccdu);
 for(auto&r:regions)if(r.base==(uint64_t)display_)r.n=8;put(display_,0,0ULL);
 bool on=getenv("CATHERINE_QA_NATIVE_BOSS_FEEDBACK")&&!strcmp(getenv("CATHERINE_QA_NATIVE_BOSS_FEEDBACK"),"1");
 size_t n=derived_ledger.size();fixture_qa_color_sink(&c,(uint64_t)display_,(uint64_t)blockmesh,(uint64_t)stack_+8,0x70001ab298,0x20000000);assert(derived_ledger.size()-n==(on?1u:0u));
 n=derived_ledger.size();fixture_qa_color_sink(&c,(uint64_t)blockowner,(uint64_t)display_,(uint64_t)stack_+8,0x70001ab298,0x20000000);assert(derived_ledger.size()-n==(on?2u:0u));
 native_clock+=(1ULL<<32);n=derived_ledger.size();fixture_qa_color_sink(&c,(uint64_t)blockowner,(uint64_t)blockmesh,(uint64_t)stack_+8,0x70001ab298,0x20000000);assert(derived_ledger.size()==n);
 qa_boss_feedback_reset((uint64_t)job);n=derived_ledger.size();fixture_qa_color_sink(&c,(uint64_t)blockowner,(uint64_t)blockmesh,(uint64_t)stack_+8,0x70001ab298,0x20000000);assert(derived_ledger.size()==n);qa_flush();high=false;native_enabled=false;
}
static unsigned extra_gain_checks=0,timed_checks=0,extra_analytic_checks=0;
static void extra_gain(const char*raw,const char*steps,float initial,float target,unsigned authored_intervals){
 unsigned baseline=0;
 for(unsigned fps:{30u,60u,120u,240u,1000u}){
  configure(raw,initial,steps);put(job,0x98,0u);put(job,0x6c,1u);high=fps>30;native_enabled=true;legacy=0;unsigned at=0;
  for(unsigned i=0;i<fps*3;++i){float dt=1.f/fps;uint32_t bits;memcpy(&bits,&dt,4);native_clock=((uint64_t)(i+1)<<32)|bits;tick=i==0||((uint64_t)i*30/fps)!=((uint64_t)(i-1)*30/fps);paired_call(high);if(!at&&get<float>(effect,0x40)==target)at=i+1;}
  assert(at&&fabs((at-1.)/fps-authored_intervals/30.)<=1./fps+1e-8);if(fps==30)baseline=at;assert(get<uint32_t>(job,0x98)==90);++extra_gain_checks;
  printf("extra_gain initial%.9g target%.9g fps%u targetcall%u time%.9f age%u\n",initial,target,fps,at,(at-1.)/fps,get<uint32_t>(job,0x98));
 }
 high=false;native_enabled=false;
}
static void timed_controls(const char*raw,const char*steps){
 configure(raw,.09223371744155884f,steps);high=true;native_enabled=true;legacy=0;float now=get<float>(app,0x6c);put(job,0x74,now+1.f);native_clock=(1ULL<<32)|0x3c888889;paired_call(true);assert(fixture_context(0).target==0x41a00000u);
 native_clock=(2ULL<<32)|0x3c888889;paired_call(true);assert(fixture_context(0).elapsed>0);
 float deadline=get<float>(job,0x74);put(app,0x6c,deadline);native_clock=(3ULL<<32)|0x3c888889;paired_call(true);assert(fixture_context(0).target==0x41a00000u);++timed_checks;
 uint32_t prior=get<uint32_t>(effect,0x40);put(app,0x6c,nextafterf(deadline,INFINITY));native_clock=(4ULL<<32)|0x3c888889;paired_call(false);assert(fixture_context(0).target==0&&fixture_context(0).initial==prior&&fixture_context(0).gain==0x3f000000u);++timed_checks;
 native_clock=(5ULL<<32)|0x3c888889;paired_call(true);++timed_checks;
 for(uint32_t bad:{0x7fc00000u,0x7f800000u,1u}){configure(raw,.09223371744155884f,steps);native_clock=(1ULL<<32)|0x3c888889;paired_call(true);put(app,0x6c,bad);Cpu c=cpu();derived=true;uint32_t got=catherine_native_boss_feedback_current_bits(&c,(uint64_t)job,(uint64_t)effect,0x7000195ea0,get<uint32_t>(effect,0x40));derived=false;assert(got==get<uint32_t>(effect,0x40)&&!fixture_context(0).valid);++timed_checks;}
 configure(raw,.09223371744155884f,steps);native_clock=(1ULL<<32)|0x3c888889;paired_call(true);for(auto&r:regions)if(r.base==(uint64_t)app)r.n=8;put(app,0,0ULL);Cpu c=cpu();derived=true;catherine_native_boss_feedback_current_bits(&c,(uint64_t)job,(uint64_t)effect,0x7000195ea0,get<uint32_t>(effect,0x40));derived=false;assert(!fixture_context(0).valid);++timed_checks;
 high=false;native_enabled=false;
}
static void extra_analytic(const char*raw,const char*steps,float initial,unsigned duration){
 configure(raw,initial,steps);high=false;native_enabled=false;std::vector<uint32_t>endpoints;for(unsigned i=0;i<duration+2;++i){Cpu c=cpu();f_70001aab80(&c);endpoints.push_back(get<uint32_t>(effect,0x40));}
 configure(raw,initial,steps);high=true;native_enabled=true;legacy=0;native_clock=(1ULL<<32)|0x3c888889;paired_call(true);Cpu c=cpu();auto basecontext=fixture_context(0);assert(basecontext.valid);
 for(unsigned n=0;n<duration;++n)for(double p:{0.,.001,.1,.5,.9,.999}){auto context=basecontext;context.elapsed=n+p;context.post_bits=endpoints[n];fixture_set_context(0,&context);put(effect,0x40,endpoints[n]);unsigned qualified=0;uint32_t got=fixture_bf_shader(&c,&qualified);assert(qualified);float a=fixture_float(endpoints[n]),b=fixture_float(endpoints[n+1]);long double gain=(long double)fixture_float(basecontext.gain);volatile float w=(float)((1.L-powl(1.L-gain,(long double)p))/gain);volatile float delta=b-a;volatile float term=delta*w;volatile float expected=a+term;uint32_t eb;float ev=expected;memcpy(&eb,&ev,4);assert(got>=eb-1u&&got<=eb+1u);if(!p)assert(got==endpoints[n]);++extra_analytic_checks;}
 fixture_clear_all();high=false;native_enabled=false;
}
static uint64_t qa_cursor=0;static FILE*qa_trace=0;
static void qa_flush(){uint64_t seq=qa_boss_feedback_sequence;assert(!(qa_boss_feedback_epoch&1)&&!qa_boss_feedback_faults&&seq>=qa_cursor&&seq-qa_cursor<=4096);while(qa_cursor<seq){auto row=qa_boss_feedback_samples[(++qa_cursor)%4096];assert(row.sequence==qa_cursor);if(qa_trace)assert(fwrite(&row,sizeof row,1,qa_trace)==1);}}
int main(int argc,char**argv){assert(argc==2);std::ifstream f(argv[1],std::ios::binary);f.read((char*)constants_,sizeof constants_);assert(f.gcount()==sizeof constants_);packet_trace=fopen("packets.bin","wb");assert(packet_trace);qa_trace=fopen("decision-packets.bin","wb");assert(qa_trace);
#include "cases.inc"
 profile("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",30,false);
 profile("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",60,true);
 profile("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",60,true,true);
 profile("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",120,true,true);
profile("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",240,true,true);
profile("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",1000,true,true);
 matrix("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 lifecycle("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 decay_profile("6044ac0070000000010000000b000000e81b9300700000000004000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000000000000000000000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d2228c5418988083d",30,false);
decay_profile("6044ac0070000000010000000b000000e81b9300700000000004000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000000000000000000000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d2228c5418988083d",60,true);
decay_profile("6044ac0070000000010000000b000000e81b9300700000000004000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000000000000000000000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d2228c5418988083d",120,true);
decay_profile("6044ac0070000000010000000b000000e81b9300700000000004000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000000000000000000000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d2228c5418988083d",240,true);
decay_profile("6044ac0070000000010000000b000000e81b9300700000000004000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000000000000000000000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d2228c5418988083d",1000,true);
 matrix("6044ac0070000000010000000b000000e81b9300700000000004000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000000000000000000000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d2228c5418988083d",10.0f);
matrix("6044ac0070000000010000000b000000e81b9300700000000015000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000a04100000000000000004eb0cd4101000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d61d2c9418988083d",0.09223371744155884f);
 controls("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 fences("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 threads("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 publisher_profiles("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 analytic("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 block_tests("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 color_controls("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 color_fences("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 qa_color_fences("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d");
 extra_gain("6044ac0070000000010000000b000000e81b9300700000000015000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000a04100000000000000004eb0cd4101000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d61d2c9418988083d",0.09223371744155884f,20.f,10);
 extra_gain("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",20.f,10.f,77);
 timed_controls("6044ac0070000000010000000b000000e81b9300700000000015000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000a04100000000000000004eb0cd4101000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d61d2c9418988083d");
 extra_analytic("6044ac0070000000010000000b000000e81b9300700000000015000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000a04100000000000000004eb0cd4101000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d61d2c9418988083d",0.09223371744155884f,11);
 extra_analytic("6044ac0070000000030000000b000000e81b9300700000000000000064656669e05b9f00700000001e2328e6100000001000003f265c0f3d0000c040000000000000000066e6af44e05b9f00700000001e232800700000001000003f265c0f3d00000000000000000000204100000000010000007000000001000000000000000000000000000000000000000000803f0000803f0000803fffffffff","8988083d49f5ad418988083d",20.f,78);
 qa_flush();fclose(qa_trace);fclose(packet_trace);FILE*qr=fopen("qa-count.json","w");assert(qr);fprintf(qr,"{\"records\":%llu,\"faults\":%llu,\"epoch\":%llu}\n",(unsigned long long)qa_cursor,(unsigned long long)qa_boss_feedback_faults,(unsigned long long)qa_boss_feedback_epoch);fclose(qr);
 std::sort(constant_reads.begin(),constant_reads.end());constant_reads.erase(std::unique(constant_reads.begin(),constant_reads.end()),constant_reads.end());FILE* cf=fopen("constant-reads.txt","w");assert(cf);for(auto a:constant_reads)fprintf(cf,"%llx\n",(unsigned long long)a);fclose(cf);
 printf("PASS actual_full_callback_cases%u comparisons%u native_changes%u lifecycle%u controls%u draw%u changed_packets%u no_draw%u fences%u threads%u publisher%u analytic%u blocks%u color_controls%u color_fences%u color_sink%u\n",cases,comparisons,native_changes,lifecycle_checks,control_checks,draw_checks,changed_packets,no_draw_checks,fence_checks,thread_checks,publisher_checks,analytic_checks,block_checks,color_extra_checks,color_fence_checks,color_sink_checks);
}
