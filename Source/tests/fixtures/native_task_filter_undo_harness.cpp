#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <array>
#include <vector>
#include <cassert>
struct Memory {alignas(16) unsigned char cc[0x4000],nf[0x1000],ty[0x1000],stage[0x700],effect[0xd0],app[0x100],profile[0x40],player[0x200],stack[0x4000],display[0x6600],textureholder[16],other_task[0x700];uint64_t sh,ph,ah;unsigned char blocked,legacy;}m;
static bool high=true,native=true,alternate=false,owner_present=true;static uint64_t frame_fault;static int progress_fault=-1;static float progress_value;static unsigned accesses;
static unsigned char* mem(uint64_t p){++accesses;if(p>=0x7000cc9000ull&&p<0x7000ccd000ull)return m.cc+p-0x7000cc9000ull;if(p>=0x70009f5000ull&&p<0x70009f6000ull)return m.nf+p-0x70009f5000ull;if(p>=0x7000d02000ull&&p<0x7000d03000ull)return m.ty+p-0x7000d02000ull;if(p==0x7000d06360ull)return &m.legacy;if(p==(uintptr_t)m.profile+0x4f0504)return &m.blocked;if(p<0x10000ull||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"Unmapped guest read %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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
#define LD8(p) (*(uint8_t*)mem(p))
#define LD16(p) (*(uint16_t*)mem(p))
#define LD32(p) (*(uint32_t*)mem(p))
#define LD64(p) (*(uint64_t*)mem(p))
#define LD128(p) (*(u128*)mem(p))
#define ST8(p,v) (*(uint8_t*)mem(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)mem(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)mem(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)mem(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)mem(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(x) ((void)0)
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}
extern "C" void catherine_timing_publish(uint32_t);
extern "C" unsigned catherine_timing_tick(void);
extern "C" float catherine_timing_progress(void);
extern "C" uint64_t catherine_announcement_frame_clock(void);
extern "C" uint64_t catherine_camera_render_clock(void);
static int catherine_high_refresh_active(){return high;}
extern "C" int catherine_native_presentation_enabled(){return native;}
static float helper_progress(){return progress_fault<0?catherine_timing_progress():progress_fault==0?NAN:progress_fault==1?-1.f:progress_fault==2?1.1f:progress_value;}
static uint64_t helper_frame(){return frame_fault?frame_fault:catherine_announcement_frame_clock();}
extern "C" unsigned char* harness_memory(uint64_t p){return mem(p);}
extern "C" unsigned harness_access_count(){return accesses;}
extern "C" void harness_qa_finish(void);
extern "C" float harness_progress(){return helper_progress();}
extern "C" uint64_t harness_frame(){return helper_frame();}
extern "C" uint32_t harness_shader_bits(const Cpu*,uint64_t,uint32_t);
#define catherine_timing_progress helper_progress
#define catherine_announcement_frame_clock helper_frame
#include "native_undo_filter.h"
#undef catherine_timing_progress
#undef catherine_announcement_frame_clock
#include "native_distortion_uv.h"
/* Test-only adapter for the parameter edge suite. The authored field is set by
   fixture setup; production keeps the old ST32 and calls note separately. */
static uint32_t catherine_native_undo_fog(Cpu*c,uint64_t st,uint64_t fx,uint32_t old,unsigned fresh){ST32(fx+0x40,old);catherine_native_undo_filter_note(st,fx,LD32(st+0x498),old,fresh);return harness_shader_bits(c,fx,old);}
using Call=std::array<uint64_t,16>;static std::vector<Call> ledger;
static void note(Cpu*c,unsigned id){Call a={};a[0]=id;for(unsigned i=0;i<8;++i)a[i+1]=c->x[i];for(unsigned i=0;i<4;++i)a[i+9]=(uint32_t)c->v[i];a[13]=c->x[30];a[14]=c->pc;a[15]=c->fpcr;ledger.push_back(a);}
void f_7000154c30(Cpu*c){note(c,1);c->x[0]=(uintptr_t)m.player;}
void f_700013b8b0(Cpu*c){note(c,2);}
void f_70001af1e0(Cpu*c){note(c,3);c->x[0]=alternate;}
void f_7000277ff0(Cpu*c){note(c,4);}
void f_700009c1a0(Cpu*c){note(c,5);c->x[0]=(uintptr_t)m.app;}
void f_700008b6a0(Cpu*c){note(c,6);assert(c->x[1]==3);c->x[0]=owner_present?(uintptr_t)m.effect:0;}
void rt_dispatch(Cpu*c){note(c,7);assert(c->pc==0x7000081c70ull);c->x[0]=0x7000d022b8ull;}
void f_70001e0670(Cpu*c){note(c,8);}
void f_700009dad0(Cpu*c){note(c,9);}
void f_7000238650(Cpu*c){note(c,10);ST32((uintptr_t)m.profile+0xc,19);ST32((uintptr_t)m.profile+0x18,0);}
void f_7000276c80(Cpu*c){note(c,11);}
void f_70001ae100(Cpu*c){note(c,12);}
void f_70002770d0(Cpu*c){note(c,13);}
void f_700012ecc0(Cpu*c){note(c,14);}
void rt_udf(Cpu*,uint64_t){abort();}
static std::array<unsigned char,28> packet;static unsigned drawkind,feedback_mode;static bool capture_candidate_draw;static FILE*packetfile;
void f_70002f38a0(Cpu*c){note(c,15);c->x[0]=17;}
void f_70005c8010(Cpu*c){float v;memcpy(&v,&c->v[0],4);v=sinf(v);memcpy(&c->v[0],&v,4);}
void f_70002d3170(Cpu*c){note(c,16);drawkind=1;memcpy(packet.data(),mem(c->x[0]),28);if(capture_candidate_draw&&packetfile)fwrite(packet.data(),28,1,packetfile);}
void f_70002d3990(Cpu*c){note(c,17);drawkind=8;memcpy(packet.data(),mem(c->x[0]),28);}
void f_70002d3830(Cpu*c){note(c,18);drawkind=7;memcpy(packet.data(),mem(c->x[0]),20);}
void f_original(Cpu *c) {
    FN_ENTER(0x70002340e0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x80ull);
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, c->x[23]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x70ull);
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000234104ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[21] + 0xdb8ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    if (x0 == 0) { goto L_700023412c; }
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x504ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x4f0000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700023412c; }
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_70002343ac; }
L_700023412c:;
    c->x[22] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[22] + 0x5d8ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x38ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] | 0x8000ull);
    { uint64_t ea = x9 + 0x38ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x8 + 0x578ull);
    x30 = 0x7000234154ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700013b8b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000234158ull; c->x[30] = x30; f_70001af1e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000234198; }
    { uint64_t ea = x19 + 0x494ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000234394; }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002341dc; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023425c; }
    x0 = (uint32_t)(0xbbbull);
    x30 = 0x7000234180ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000277ff0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint64_t)(0x2ull);
    x8 = (uint64_t)(x19 + 0x494ull);
    x9 = (uint64_t)((x9 & 0xffff0000ffffffffull) | 0x100000000ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, x9); }
    goto L_70002343b0;
L_7000234198:;
    x30 = 0x700023419cull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x70002341a8ull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70002343b0; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70002341bcull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70002343b0; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70002341c8:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000234238; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70002341c8; }
    goto L_70002343b0;
L_70002341dc:;
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x9, 0x12ull));
    { uint64_t ea = x19 + 0x498ull; ST32(ea, (uint32_t)x8); }
    if (fc_sub32(&F, CC_GT)) { goto L_7000234264; }
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023425c; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x8ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    x30 = 0x700023421cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001e0670(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x8ull);
    x30 = 0x7000234224ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000234234ull; c->x[0] = x0; c->x[30] = x30; f_7000238650(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700023425c;
L_7000234238:;
    { uint64_t ea = x19 + 0x494ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000234270; }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000234390; }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023425c; }
    c->x[23] = (uint64_t)(x19 + 0x498ull);
    goto L_70002342b4;
L_700023425c:;
    x0 = (uint32_t)(0u | 0u);
    goto L_70002343b0;
L_7000234264:;
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x494ull; ST32(ea, (uint32_t)x8); }
    goto L_7000234394;
L_7000234270:;
    { uint64_t ea = c->x[20] + 0x28ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0ull | 0xc000000000000000ull);
    x0 = (uint32_t)(0xbbbull);
    { uint64_t ea = c->x[20] + 0x38ull; ST64(ea, x8); }
    x30 = 0x7000234284ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000277ff0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(x19 + 0x494ull);
    x9 = (uint32_t)(0u | 0x2ull);
    x0 = (uint32_t)(0u | 0xcull);
    c->x[23] = (uint64_t)(x19 + 0x498ull);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, x9); }
    x30 = 0x700023429cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000276c80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0xdull);
    x30 = 0x70002342a4ull; c->x[0] = x0; c->x[30] = x30; f_7000276c80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0xeull);
    x30 = 0x70002342acull; c->x[0] = x0; c->x[30] = x30; f_7000276c80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x10ull);
    x30 = 0x70002342b4ull; c->x[0] = x0; c->x[30] = x30; f_7000276c80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70002342b4:;
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    /* Story undo envelope only: held renders still rebuild the owned effect sample. */
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() && (uint32_t)(LD32(x19+0x18ull)-1u)<10u &&
        LD8(x19+0x28ull)==0u && (uint32_t)(x9-1u)<19u) {
        x8=(uint32_t)x9;
        goto L_7000234348;
    }
    x8 = (uint32_t)((uint32_t)x9 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x9, 0x12ull));
    { uint64_t ea = c->x[23] + 0x0ull; ST32(ea, (uint32_t)x8); }
    if (fc_sub32(&F, CC_GT)) { goto L_7000234388; }
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000234348; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0x3f000000ull;
    x0 = (uint64_t)(sp_ + 0x28ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 40; ST64(ea, x8); ST64(ea + 8, 0ull); }
    x8 = (uint64_t)(0ull | 0x3f80000000000000ull);
    { uint64_t ea = sp_ + 0x38ull; ST64(ea, x8); }
    x30 = 0x70002342f8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ae100(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x18ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x18ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    x30 = 0x700023431cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e0670(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x18ull);
    x30 = 0x7000234324ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0xea67ull);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000234330ull; c->x[0] = x0; c->x[30] = x30; f_70002770d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000234340ull; c->x[0] = x0; c->x[30] = x30; f_7000238650(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000234344ull; c->x[30] = x30; f_700012ecc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_7000234348:;
    x9 = (uint32_t)((uint32_t)x8 - 0x5ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    c->v[1] = 0xc1700000ull;
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    c->v[2] = 0x40a00000ull;
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    c->v[0] = fc_sub32(&F, CC_GT) ? VS32(0) : VS32(1);
    c->v[1] = 0x40400000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->x[20] + 0x40ull; ST32(ea, VS32(0)); }
    goto L_70002343b0;
L_7000234388:;
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x494ull; ST32(ea, (uint32_t)x8); }
L_7000234390:;
    { uint64_t ea = c->x[20] + 0x28ull; ST8(ea, 0u); }
L_7000234394:;
    { uint64_t ea = x19 + 0x494ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 & 0xffff7fffull);
    { uint64_t ea = x8 + 0x38ull; ST32(ea, (uint32_t)x9); }
L_70002343ac:;
    x0 = (uint32_t)(0u | 0x1ull);
L_70002343b0:;
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x40ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x80ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002343c8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002343ccull);
}

/* CURRENT_UNDO_CALLBACK */


void f_draw_original(Cpu *c) {
    FN_ENTER(0x700008c0a0ull);
    Flags F = {0};
    uint32_t native_distortion_app_step=0; int native_distortion_reset=0, native_distortion_present=0; float native_distortion_values[3];
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x90ull);
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 80; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x80ull);
    { uint64_t ea = x0 + 0x40ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x0 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    F.nz = cmp_s(c, VSF32(0), 0);
    x19 = (uint64_t)(0ull | x0);
    if (fc_nz(&F, CC_GT)) F.nz = nz_sub32((uint32_t)x8, 0x0ull); else F.nz = 0x40000000ull;
    if (fc_nz(&F, CC_NE)) { goto L_700008c2d4; }
    c->x[20] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[20] + 0xf10ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700008c30c; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700008c30c; }
    x8 = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = x8 + 0x2dcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x70ull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    if (fc_nz(&F, CC_EQ)) { goto L_700008c124; }
    native_distortion_reset=1;
    x8 = (uint64_t)(0x7000d02000ull);
    x8 = (uint64_t)(x8 + 0x2dcull);
    c->x[9] = (uint64_t)(0x70009f5000ull);
    c->x[10] = (uint32_t)(0u | 0x3f000000ull);
    { uint64_t ea = x8 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[9] + 0xc38ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, VS32(0)); }
L_700008c124:;
    x30 = 0x700008c128ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    native_distortion_app_step=VS32(0);
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700008c1fc; }
    x8 = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
    c->v[9] = 0x3f800000ull;
    /* Retain effect setup/output per-render; phase and random retargets use authored time. */
    if (!(!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) || catherine_timing_tick())) { goto L_700008c1fc; }
    { uint64_t ea = x8 + 0x2e4ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    F.nz = cmp_s(c, VSF32(1), VSF32(9));
    { uint64_t ea = x8 + 0x2e4ull; ST32(ea, VS32(1)); }
    if (fc_nz(&F, CC_LE)) { goto L_700008c1a8; }
    x21 = (uint64_t)(0x7000d02000ull);
    x21 = (uint64_t)(x21 + 0x2e4ull);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700008c178ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[10] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 10);
    { uint64_t ea = x21 + 0x4ull; ST32(ea, VS32(0)); }
    x30 = 0x700008c194ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 10);
    { uint64_t ea = x21 + 0x8ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
L_700008c1a8:;
    x8 = (uint64_t)(0x70009f5000ull);
    { uint64_t ea = x8 + 0xc38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(0), VSF32(9));
    { uint64_t ea = x8 + 0xc38ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LE)) { goto L_700008c1fc; }
    x21 = (uint64_t)(0x70009f5000ull);
    x21 = (uint64_t)(x21 + 0xc38ull);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700008c1d0ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    { uint64_t ea = x21 + 0x4ull; ST32(ea, VS32(0)); }
    x30 = 0x700008c1ecull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    { uint64_t ea = x21 + 0x8ull; ST32(ea, VS32(0)); }
L_700008c1fc:;
    native_distortion_present=catherine_native_distortion_values(c,x19,native_distortion_app_step,native_distortion_reset,native_distortion_values);
    x21 = (uint64_t)(0x7000d02000ull);
    x21 = (uint64_t)(x21 + 0x2e0ull);
    c->x[22] = (uint64_t)(0x70009f5000ull);
    c->x[22] = (uint64_t)(c->x[22] + 0xc38ull);
    { uint64_t ea = x21 + 0; u128 a = LD32(ea), b = LD32(ea + 4); if(native_distortion_present)b=catherine_distortion_bits(native_distortion_values[1]); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = x19 + 116; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 9, 1, 3);
    { uint64_t ea = c->x[22] + 0x0ull; c->v[1] = LD32(ea); if(native_distortion_present)c->v[1]=catherine_distortion_bits(native_distortion_values[2]); }
    fp_op_s(c, FOP_MUL, 10, 3, 1);
    fp_op_s(c, FOP_DIV, 1, 9, 3);
    c->v[4] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 1, 1, 4);
    fp_op_s(c, FOP_DIV, 3, 10, 3);
    fp_op_s(c, FOP_ADD, 3, 3, 4);
    fp_op_s(c, FOP_ADD, 1, 1, 1);
    fp_op_s(c, FOP_MUL, 1, 1, 1);
    c->v[4] = 0x3f800000ull;
    /* Output the retained UV phase on intermediate renders. */
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) || catherine_timing_tick()) fp_op_s(c, FOP_ADD, 0, 2, 0);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, VS32(0)); }
    /* Re-read the post-authored phase base; presentation changes only v0. */
    if (native_distortion_present && catherine_native_distortion_values(c,x19,native_distortion_app_step,native_distortion_reset,native_distortion_values))
        c->v[0]=catherine_distortion_bits(native_distortion_values[0]);
    fp_op_s(c, FOP_SUB, 11, 4, 1);
    fp_op_s(c, FOP_ADD, 1, 3, 3);
    fp_op_s(c, FOP_MUL, 6, 1, 1);
    { uint64_t ea = x19 + 0x6bull; c->v[1] = LD8(ea); }
    fp_op_s(c, FOP_SUB, 12, 4, 6);
    FP_SETS(13, fromint_s(c, VS32(1), 32, 1, 0));
    x30 = 0x700008c264ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_MUL, 0, 8, 0);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x21 + 8; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[11] = (uint64_t)(a); c->x[12] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x68ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x69ull; uint64_t v = LD8(ea); c->x[9] = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 0, 13);
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_MIN, 1, 0, 1);
    c->v[0] = 0u;
    { uint64_t ea = x19 + 0x6aull; uint64_t v = LD8(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 8; ST32(ea, (uint32_t)c->x[11]); ST32(ea + 4, (uint32_t)c->x[12]); }
    c->x[12] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 0; ST32(ea, VS32(9)); ST32(ea + 4, VS32(11)); }
    { uint64_t ea = c->x[22] + 4; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[13] = (uint64_t)(a); c->x[14] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; ST32(ea, VS32(10)); ST32(ea + 4, VS32(12)); }
    { uint64_t ea = sp_ + 24; ST32(ea, (uint32_t)c->x[13]); ST32(ea + 4, (uint32_t)c->x[14]); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(0) : VS32(1);
    x8 = (uint32_t)(((uint32_t)x8 & 0xffff0000ull) | ((((uint32_t)x8 & 0xffff00ffull) | (ROR32((uint32_t)c->x[9], 24) & 0xff00ull)) & 0xffffull));
    c->x[11] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x8 = (uint32_t)(((uint32_t)x8 & 0xff000000ull) | ((((uint32_t)x8 & 0xff00ffffull) | (ROR32((uint32_t)c->x[10], 16) & 0xff0000ull)) & 0xffffffull));
    x8 = (uint32_t)(((uint32_t)x8 & 0x0ull) | ((((uint32_t)x8 & 0xffffffull) | (ROR32((uint32_t)c->x[11], 8) & 0xff000000ull)) & 0xffffffffull));
    { uint64_t ea = sp_ + 32; ST32(ea, (uint32_t)c->x[12]); ST32(ea + 4, (uint32_t)x8); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x28ull; ST64(ea, x8); }
    catherine_native_distortion_observe(x19,native_distortion_app_step,native_distortion_present,sp_);
    x30 = 0x700008c2d0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002d3990(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700008c374;
L_700008c2d4:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x4ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x3f800000ull);
    x8 = (uint64_t)((x8 & 0xffff0000ffffffffull) | 0x100000000ull);
    { uint64_t ea = sp_ + 12; ST64(ea, x8); }
    x8 = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x18ull; ST8(ea, 0u); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700008c308ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002d3170(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700008c374;
L_700008c30c:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x498ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)(0x6480ull);
    { uint64_t ea = x8 + c->x[9]; c->v[0] = LD32(ea); }
    c->x[9] = (uint32_t)(0x6484ull);
    { uint64_t ea = x8 + c->x[9]; c->v[1] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    if ((uint32_t)x8 == 0) { goto L_700008c344; }
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x19 + 0x9cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_700008c368;
L_700008c344:;
    { uint64_t ea = x19 + 0xb0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700008c374; }
    { uint64_t ea = x19 + 0xb8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700008c35c; }
    if ((uint32_t)x8 != 0) { goto L_700008c374; }
L_700008c35c:;
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x19 + 0xb4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_700008c368:;
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700008c374ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002d3830(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700008c374:;
    { uint64_t ea = sp_ + 80; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x90ull);
    c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c394ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c398ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c39cull);
}

#include "native_boss_feedback_split.h"
#include "qa_native_boss_feedback.h"
/* CURRENT_UNDO_DRAW */


static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static float getf(unsigned char*p){float f;memcpy(&f,p,4);return f;}
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
static unsigned radius_zero_kept_type0=0;static unsigned cases=0,logicalbad=0,cpu_bad=0,ledgerbad=0,visualbad=0,freshvisual=0,retired_bad=0,expected_controls=0;
struct Oracle {bool valid;uintptr_t stage,effect;uint64_t rgba;unsigned id,age,epoch;float p;}oracle;
static void reset(){memset(&m,0,sizeof m);memset(m.stack,0xcd,sizeof m.stack);m.sh=(uintptr_t)m.stage;m.ph=(uintptr_t)m.profile;m.ah=(uintptr_t)m.app;put(m.cc,0xf10,(uintptr_t)m.textureholder);put(m.cc,0x498,(uintptr_t)m.display);put(m.display,0x6480,1280u);put(m.display,0x6484,720u);put(m.cc,0x15d8,(uintptr_t)&m.sh);put(m.cc,0x1db8,(uintptr_t)&m.ph);put(m.cc,0xf98,(uintptr_t)&m.ah);put(m.cc,0xa60,(uint64_t)0x7000d022b8ull);put(m.cc,0x2650,(uint64_t)0x7000ad96d0ull);put(m.stage,0,(uint64_t)0x7000ad96e0ull);put(m.stage,0x668,(uintptr_t)m.stage);put(m.stage,0x18,2u);put(m.stage,0x494,1u);put(m.stage,0xf8,(uintptr_t)m.player);put(m.effect,0,(uint64_t)0x70009f5b38ull);put(m.effect,0x40,5.f);put(m.nf,0xb38,(uint64_t)0x7000081c70ull);put(m.nf,0xb88,(uint64_t)0x700008c0a0ull);put(m.nf,0xc00,(uint64_t)0x7000081c70ull);put(m.app,0x30,(uintptr_t)m.effect);put(m.app,0x64,1.f/30);put(m.app,0x68,1.f/30);put(m.app,0x70,1.f/30);put(m.profile,0x18,1u);owner_present=true;alternate=false;native=true;frame_fault=0;progress_fault=-1;catherine_native_undo_filter_state={};oracle={};high=false;catherine_timing_publish(bits(1.f/30));high=true;}
static Cpu initial(unsigned fpcr){Cpu c={};for(unsigned i=0;i<31;++i)c.x[i]=0x12340000u+i;for(unsigned i=0;i<32;++i)c.v[i]=((u128)(0x121234340000ull+i)<<64)|(0x565678780000ull+i);c.x[0]=(uintptr_t)m.stage;c.sp=(uintptr_t)(m.stack+sizeof m.stack);c.fpcr=fpcr;return c;}
static void test(float dt,unsigned fpcr=0,bool expect_native=true,const char*label="frame"){
 catherine_timing_publish(bits(dt));if((uint32_t)catherine_camera_render_clock()!=0)++retired_bad;
 const unsigned previous_mode=LD32((uintptr_t)m.stage+0x494);Memory input=m;Cpu a=initial(fpcr);ledger.clear();accesses=0;rt_fpcr_sync(&a);f_original(&a);unsigned old_access=accesses;Memory authored=m;auto expectedledger=ledger;
 m=input;Cpu b=initial(fpcr);ledger.clear();accesses=0;rt_fpcr_sync(&b);f_candidate(&b);unsigned new_access=accesses;Memory actual=m; if(input.blocked&&(LD32((uintptr_t)input.player+0x18c)&0x80000000u)&&old_access!=new_access){fprintf(stderr,"early return extra dereferences\n");++logicalbad;}
 if(memcmp(&a,&b,sizeof a)){++cpu_bad;if(cpu_bad<4)fprintf(stderr,"CPU %s\n",label);}
 if(expectedledger!=ledger){++ledgerbad;if(ledgerbad<4)fprintf(stderr,"ledger %s\n",label);}
 if(memcmp(&actual,&authored,sizeof actual)){++logicalbad;if(logicalbad<4)fprintf(stderr,"memory %s\n",label);}
 uint32_t oldbits=LD32((uintptr_t)authored.effect+0x40),want=oldbits;unsigned age=LD32((uintptr_t)m.stage+0x498),mode=LD32((uintptr_t)m.stage+0x494);float p=helper_progress();const unsigned epoch=(unsigned)(helper_frame()>>32);const uint64_t rgba=LD64((uintptr_t)m.effect+0x38);
 const bool active=expect_native&&high&&native&&!m.legacy&&!(fpcr&0xc00000)&&mode==2&&age>=1&&age<=19&&!alternate&&owner_present&&m.effect[0x28]&&LD32((uintptr_t)m.stage+0x18)>=1&&LD32((uintptr_t)m.stage+0x18)<=10&&!m.stage[0x28]&&LD64((uintptr_t)m.effect)==0x70009f5b38ull&&LD64((uintptr_t)m.stage)==0x7000ad96e0ull&&std::isfinite(p)&&p>=0&&p<=1;
 // Explicit policy oracle on current authored coordinate; source-ordered f32 formula.
 if(active){bool same=previous_mode!=1&&oracle.valid&&oracle.age==age&&oracle.rgba==rgba&&oracle.id==LD32((uintptr_t)m.stage+0x18)&&epoch>=oracle.epoch;
  float step=getf(m.app+((m.app[0x10]&1)?0x70:0x68));bool freeze=!std::isfinite(dt)||dt<=0||dt>.1f||!std::isfinite(step)||step<=0||(m.app[0x11]&4);
  if(freeze)p=same?oracle.p:0;else if(same&&p<oracle.p)p=oracle.p;
  oracle={true,(uintptr_t)m.stage,(uintptr_t)m.effect,rgba,LD32((uintptr_t)m.stage+0x18),age,epoch,p};
  if(p>0){float x=(float)age+p;if(x>20)x=20;float v;if(x<5){v=x/5;v=v*3;}else{v=x-5;v=v/-15;v=1+v;v=v*3;}want=bits(v);}
 }else oracle.valid=false;
 /* Actual current type3 callbacks: the final field remains authored, while
     only packet+8 may differ. Original branch predicates are untouched. */
 if(feedback_mode){
  if(feedback_mode==1)put(m.effect,0x40,1.2345f);
  if(feedback_mode==2)put(m.effect,0x40,0.f);
  if(feedback_mode==3)put(m.effect,0x40,-1.f);
  if(feedback_mode==4)put(m.effect,0x38,.25f);
  if(feedback_mode==5)put(m.stage,0x494,0u);
  if(feedback_mode==6)m.sh=0;
  if(feedback_mode==7)put(m.stage,0x498,age+1u);
  if(feedback_mode==8)m.effect[0x28]=0;
  if(feedback_mode==9){m.sh=(uintptr_t)m.other_task;put(m.other_task,0x668,(uintptr_t)m.stage);}
  want=LD32((uintptr_t)m.effect+0x40);oracle.valid=false;
 }
 Memory predraw=m;Cpu da=initial(fpcr);da.x[0]=(uintptr_t)m.effect;ledger.clear();drawkind=0;packet.fill(0);capture_candidate_draw=false;rt_fpcr_sync(&da);f_draw_original(&da);Memory draw_old=m;auto oldpacket=packet;unsigned oldkind=drawkind;auto drawledger=ledger;
 m=predraw;Cpu db=initial(fpcr);db.x[0]=(uintptr_t)m.effect;ledger.clear();drawkind=0;packet.fill(0);capture_candidate_draw=true;rt_fpcr_sync(&db);f_draw_candidate(&db);capture_candidate_draw=false;Memory draw_new=m;
 if(memcmp(&da,&db,sizeof da))++cpu_bad;if(drawledger!=ledger)++ledgerbad;
 if(oldkind!=drawkind)++logicalbad;
 if(oldkind==1){
  for(unsigned k=0;k<25;++k)if((k<8||k>=12)&&oldpacket[k]!=packet[k])++logicalbad;
  if(packet[24]!=0)++logicalbad;
  /* The sole shader operand is ephemeral packet memory, never effect+40. */
  const unsigned off=sizeof(m.stack)-0x90+8;memcpy(draw_new.stack+off,draw_old.stack+off,4);
 }else want=LD32((uintptr_t)m.effect+0x40);
 if(memcmp(&draw_old,&draw_new,sizeof draw_old)){++logicalbad;if(logicalbad<4)fprintf(stderr,"draw memory %s\n",label);}
 const uint32_t got=drawkind==1?([&](){uint32_t v;memcpy(&v,packet.data()+8,4);return v;})():LD32((uintptr_t)m.effect+0x40);
if(got!=want){++visualbad;if(visualbad<8)fprintf(stderr,"visual %s case%u mode%u age%u p%.9g dt%.9g got%08x want%08x\n",label,cases,mode,age,p,dt,got,want);}
 if(oldkind==1){uint32_t reference_radius;memcpy(&reference_radius,oldpacket.data()+8,4);freshvisual+=got!=reference_radius;if(got==0&&LD32((uintptr_t)m.effect+0x40)>0)++radius_zero_kept_type0;}++cases;
}

static unsigned edge_cases=0,edge_bad=0;
static float original_scalar(unsigned age){float a=(float)age;float f;if(age<=4)f=a/5;else{f=a-5;f=f/-15;f=1+f;}return f*3;}
static void edge(unsigned age,float p,unsigned fp){
 reset();put(m.stage,0x494,2u);put(m.stage,0x498,age);m.effect[0x28]=1;Cpu c=initial(fp),before=c;rt_fpcr_sync(&c);progress_fault=3;progress_value=p;catherine_timing_publish(bits(1.f/60));const uint32_t old=bits(original_scalar(age));
 const uint32_t got=catherine_native_undo_fog(&c,(uintptr_t)m.stage,(uintptr_t)m.effect,old,1);float value;memcpy(&value,&got,4);
 const double x=double(age)+double(p),analytic=x<=5?.6*x:4.-.2*x;
 if((p==0&&got!=old)||fabs(double(value)-analytic)>5e-7||memcmp(&c,&before,sizeof c)){++edge_bad;if(edge_bad<5)fprintf(stderr,"edge age%u p%.9g got%.9g analytic%.12g\n",age,p,value,analytic);}
 ++edge_cases;
}
static void cached_edges(){
 reset();put(m.stage,0x494,2u);put(m.stage,0x498,3u);m.effect[0x28]=1;Cpu c=initial(0);rt_fpcr_sync(&c);progress_fault=3;progress_value=.75f;
 auto eval=[&](unsigned fresh,float d){catherine_timing_publish(bits(d));++edge_cases;return catherine_native_undo_fog(&c,(uintptr_t)m.stage,(uintptr_t)m.effect,bits(original_scalar(3)),fresh);};
 uint32_t held=eval(1,.001f);if(held!=bits(2.25f))++edge_bad;
 put(m.app,0x68,0.f);for(unsigned i=0;i<7;++i){progress_value=.01f;if(eval(0,.001f)!=held)++edge_bad;}
 put(m.app,0x68,1.f/30);progress_value=.1f;if(eval(0,.001f)!=held)++edge_bad;
 progress_value=.9f;held=eval(0,.001f);m.app[0x11]=4;progress_value=.1f;if(eval(0,.001f)!=held)++edge_bad;m.app[0x11]=0;
 for(float d:{0.f,-.001f,NAN,.2f})if(eval(0,d)!=held)++edge_bad;
 progress_value=.1f;uint32_t fresh=eval(1,.001f);if(fresh==held)++edge_bad;
 // Invalid progress/optout returns exact authored value, with no Cpu mutation.
 for(int bad=0;bad<3;++bad){progress_fault=bad;if(eval(0,.001f)!=bits(original_scalar(3)))++edge_bad;}
 progress_fault=3;progress_value=.9f;held=eval(1,.001f);put(m.stage,0x18,4u);progress_value=.1f;if(eval(0,.001f)==held)++edge_bad;
 // Epoch rewind is a producer-lifetime reset, not saved output replay.
 progress_value=.9f;held=eval(1,.001f);frame_fault=(1ull<<32)|bits(.001f);progress_value=.1f;if(eval(0,.001f)==held)++edge_bad;frame_fault=0;
 // Explicit owner/effect replacement resets the same-age parameter coordinate.
 progress_value=.9f;held=eval(1,.001f);alignas(16) unsigned char stage2[0x700],effect2[0xd0];memcpy(stage2,m.stage,sizeof stage2);memcpy(effect2,m.effect,sizeof effect2);m.sh=(uintptr_t)stage2;put(stage2,0x668,(uintptr_t)stage2);progress_value=.1f;catherine_timing_publish(bits(.001f));
 if(catherine_native_undo_fog(&c,(uintptr_t)stage2,(uintptr_t)effect2,bits(original_scalar(3)),0)==held)++edge_bad;++edge_cases;
 // A same-age note from a later callback keeps the prior within-age coordinate.
 reset();put(m.stage,0x494,2u);put(m.stage,0x498,3u);m.effect[0x28]=1;progress_fault=3;progress_value=.8f;held=eval(1,.001f);progress_value=.1f;if(eval(0,.001f)!=held)++edge_bad;
 // Observed cancellation cannot be resurrected by a stale note.
 put(m.stage,0x494,0u);uint32_t old=bits(original_scalar(3));if(harness_shader_bits(&c,(uintptr_t)m.effect,old)!=old)++edge_bad;++edge_cases;
 put(m.stage,0x494,2u);if(harness_shader_bits(&c,(uintptr_t)m.effect,old)!=old)++edge_bad;++edge_cases;
 progress_fault=-1;
}

int main(int argc,char**argv){packetfile=fopen(argc>1?argv[1]:"shader_packets.bin","wb");assert(packetfile);
 for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u})for(unsigned rate:{30u,60u,120u,240u,1000u}){reset();high=rate>30;for(unsigned i=0;i<rate*2;++i)test(1.f/rate,fp,true,"fixed-complete");}
 for(unsigned control=0;control<9;++control){reset();if(control==0)high=false;if(control==1)m.legacy=1;if(control==2)native=false;if(control==3)put(m.stage,0x18,700u);if(control==4)m.stage[0x28]=1;if(control==5)put(m.stage,0,(uint64_t)0x1234);if(control==6)put(m.effect,0,(uint64_t)0x70009f5c00ull);if(control==7)owner_present=false;if(control==8)alternate=true;for(unsigned i=0;i<100;++i)test(1.f/60,0,control<3,"optouts");++expected_controls;}
 for(unsigned rm=1;rm<4;++rm){reset();for(unsigned i=0;i<100;++i)test(1.f/60,rm<<22,false,"directed-FPCR");}
 for(unsigned reuse=0;reuse<8;++reuse){reset();for(unsigned i=0;i<240;++i){if(i==90||i==150){put(m.stage,0x494,1u);put(m.stage,0x498,0u);put(m.profile,0x18,1u);}if(i>=30&&i<45)put(m.app,0x68,0.f);else put(m.app,0x68,1.f/30);if(i==60)m.app[0x10]=1;if(i>=60&&i<68)put(m.app,0x70,0.f);else put(m.app,0x70,1.f/30);float d=i==75?NAN:i==76?0.f:i==77?.2f:i%2?.0014f:.0006f;test(d,0,true,"uneven-pause-invalid-ABA");}}
 // Same-pointer/same-age cancellation then new event at lower publisher remainder.
 for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u})for(unsigned j=0;j<4;++j){reset();test(.03f,fp,true,"ABA-first-fraction");put(m.stage,0x494,0u);high=false;catherine_timing_publish(bits(1.f/30));high=true;put(m.stage,0x494,1u);put(m.stage,0x498,0u);test(.001f,fp,true,"ABA-fresh-event");}
 reset();m.blocked=1;put(m.player,0x18c,0x80000000u);test(1.f/60,0,false,"early-return-no-new-reads");
 for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u})for(unsigned age=1;age<=19;++age)for(float p:{0.f,std::nextafter(0.f,1.f),.000001f,std::nextafter(.5f,0.f),.5f,std::nextafter(1.f,0.f),1.f})edge(age,p,fp);
 cached_edges();
 for(unsigned mode=1;mode<=9;++mode){reset();feedback_mode=mode;test(.01f,0,true,"external-writer-current-root-guards");feedback_mode=0;}
 for(unsigned age:{4u,19u})for(float p:{0.f,.99999994f,1.f}){reset();put(m.stage,0x494,2u);put(m.stage,0x498,age);m.effect[0x28]=1;progress_fault=3;progress_value=p;test(.001f,0,true,"actual-draw-thresholds");assert(drawkind==1);assert(LD32((uintptr_t)m.effect+0x40)==bits(original_scalar(age)));}
 /* Synthetic distinct world-owner/current-stage topology guard control.
    The live baseline observed self linkage; this is not new scene evidence. */
 reset();m.sh=(uintptr_t)m.other_task;put(m.other_task,0,(uint64_t)0x7000ad96e0ull);put(m.other_task,0x668,(uintptr_t)m.stage);test(.01f,0,true,"distinct-world-owner-stage");test(.001f,0,true,"distinct-world-owner-stage-same-age");
 fclose(packetfile);harness_qa_finish();

 printf("{\"cases\":%u,\"changed_shader_operands\":%u,\"fullCPU_mismatches\":%u,\"logical_memory_mismatches\":%u,\"cue_ledger_mismatches\":%u,\"fog_oracle_mismatches\":%u,\"native_history_retirement_mismatches\":%u,\"parameter_edge_cases\":%u,\"parameter_edge_mismatches\":%u,\"radius_zero_original_branch_preserved\":%u}\n",cases,freshvisual,cpu_bad,logicalbad,ledgerbad,visualbad,retired_bad,edge_cases,edge_bad,radius_zero_kept_type0);return cpu_bad||logicalbad||ledgerbad||visualbad||retired_bad||edge_bad?2:0;
}
