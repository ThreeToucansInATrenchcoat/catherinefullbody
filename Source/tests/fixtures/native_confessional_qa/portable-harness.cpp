#include "cpu.h"
#include "qa_bar_msgwindow.h"
#include "native_confessional_model_a.h"
#define catherine_high_refresh_active fixture_native_bar_disabled
#define catherine_native_presentation_enabled fixture_native_bar_disabled
#include "native_bar_mode0.h"
#undef catherine_native_presentation_enabled
#undef catherine_high_refresh_active

#include "native_load_icon.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <array>
struct Memory {alignas(16) unsigned char cc[0x7000],constants[8192],stage[0x700],task[0x40],app[0x100],display[0x7000],fx[0xd0],fx0[0x60],fx2[0x60],batch[0xc0],quad[0x40],links[4][0x40],vertices[4][0x40],list[0x40],renderer[0x1600],stack[0x4000],out[6][1024],desc[88],packet[64],indices[12],submitted[64],saved[16],base[8];uint64_t worldh,taskh,vt0[8],vt2[8],vbase;uint32_t formats[256],counter,alloc,submits;unsigned char legacy;;alignas(16)unsigned char land[0x8430],models[2][0x5a60],nodes[2][0x30],payloads[2][0x80],mat[128],apptable[0x2000],rng[0x1f30];unsigned char resource_dir[0x200],resource_table[0x400];uint64_t landh;float lookup[1024];}m;
struct ReadonlyWindow{uint64_t address;unsigned char bytes[16];};
static const ReadonlyWindow readonly_windows[]={
{0x70007195acull,{0x00,0x00,0xaf,0x43,0x00,0x00,0x2c,0x42,0x00,0x00,0xf2,0x42,0x9a,0x99,0x19,0x3e}},
{0x7000719814ull,{0x00,0x00,0x62,0x44,0x00,0x00,0x00,0x80,0x00,0xc0,0x84,0x44,0xb8,0x1e,0x85,0xbe}},
{0x7000719b24ull,{0xdb,0x0f,0xc9,0x40,0x00,0x40,0x15,0x44,0x66,0xa6,0xa9,0xc3,0x01,0x00,0xa0,0x40}},
{0x7000719d48ull,{0x35,0xfa,0x8e,0x3c,0x33,0x33,0x33,0x3f,0x00,0x00,0xde,0x42,0x00,0x00,0x52,0x43}},
{0x7000719ea4ull,{0x00,0x00,0x87,0x44,0x00,0x40,0x20,0x44,0x00,0x00,0x24,0x42,0x00,0x00,0xd2,0x43}},
{0x700071a190ull,{0x00,0x00,0x7f,0x43,0x00,0x00,0xfc,0x42,0xcd,0xcc,0x4c,0x3d,0x00,0x80,0x9a,0x43}},
{0x700071a198ull,{0xcd,0xcc,0x4c,0x3d,0x00,0x80,0x9a,0x43,0x00,0x00,0x2b,0x43,0x00,0x80,0xa9,0x43}},
{0x700071a270ull,{0x00,0x00,0xf0,0x44,0x00,0x00,0xc8,0xc3,0x9a,0x99,0x99,0xbe,0x00,0x20,0x3b,0x44}},
{0x700071aa0cull,{0x00,0x00,0xb4,0x42,0x00,0x00,0x8a,0x43,0x00,0x00,0xae,0x42,0x00,0x80,0x1f,0x44}},
{0x700071aa38ull,{0xdb,0x0f,0xc9,0xc0,0x00,0x80,0x4d,0x43,0xef,0xee,0x6e,0x3e,0x00,0x80,0x59,0xc4}},
{0x700071aaf4ull,{0x00,0x00,0x7a,0x43,0x00,0x00,0x72,0x43,0x00,0x00,0x40,0x43,0x00,0x00,0x74,0x43}},
{0x700071abc0ull,{0x00,0x00,0xc8,0x42,0x00,0x80,0xa1,0x43,0x00,0x00,0x10,0x43,0x00,0x00,0x41,0x43}},
{0x70007822f0ull,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x3f,0x00,0x00,0x00,0x00}},
{0x70007b465cull,{0x00,0x00,0xc0,0x3f,0x66,0x66,0xa6,0x3f,0x00,0x00,0x80,0x3f,0x9a,0x99,0x99,0x3f}},
{0x70007b469cull,{0x00,0x00,0x00,0x00,0x00,0x00,0xa0,0xc1,0x00,0x00,0x20,0x41,0x00,0x00,0xa0,0xc0}},
};
struct K{uint64_t address,bits;unsigned size;};static const K extra_constants[]={
{0x7000cc8098ull,0x00000070054f6928ull,8},
{0x70059f5a88ull,0x03800000ull,4},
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
{0x7005c389b0ull,0x00000070054f74e0ull,8},
{0x7005c389b8ull,0x00000070054f8de8ull,8},
{0x7005c389c0ull,0x00000070054f7e08ull,8},
};
static uint64_t conf_tiny_base;static unsigned conf_tiny_reads;static unsigned accesses;static bool high;static unsigned options;
static unsigned char tiny_world[8],tiny_stage[8],tiny_task[8];static bool tiny_full[3];
extern "C" unsigned char* alpha_memory(uint64_t p){++accesses;if(conf_tiny_base&&p>=conf_tiny_base&&p<conf_tiny_base+0x1000){if(p-conf_tiny_base>=8){++conf_tiny_reads;fprintf(stderr,"CONF_TINY_TRIPWIRE +%llx\n",(unsigned long long)(p-conf_tiny_base));abort();}}for(auto&k:readonly_windows)if(p==k.address)return(unsigned char*)k.bytes;for(auto&k:extra_constants)if(p==k.address)return(unsigned char*)&k.bits;const uint64_t bases[3]={0x51000000,0x52000000,0x53000000};unsigned char*backing[3]={tiny_world,tiny_stage,tiny_task};const char*names[3]={"world","stage","task"};for(unsigned k=0;k<3;++k)if(p>=bases[k]&&p<bases[k]+0x800){if(tiny_full[k]&&p-bases[k]<(k==2?sizeof m.task:sizeof m.stage))return (k==2?m.task:m.stage)+p-bases[k];if(p-bases[k]>=8){fprintf(stderr,"TRIPWIRE %s +0x%llx exceeds8-byte allocation\n",names[k],(unsigned long long)(p-bases[k]));fflush(stderr);abort();}return backing[k]+p-bases[k];}if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return m.cc+p-0x7000cc9000ull;if(p==0x7000d06360ull)return &m.legacy;if(p<0x10000||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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
#define LD8(p) (*(uint8_t*)alpha_memory(p))
#define LD16(p) (*(uint16_t*)alpha_memory(p))
#define LD32(p) (*(uint32_t*)alpha_memory(p))
#define LD64(p) (*(uint64_t*)alpha_memory(p))
#define LD128(p) (*(u128*)alpha_memory(p))
#define ST8(p,v) (*(uint8_t*)alpha_memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)alpha_memory(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)alpha_memory(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)alpha_memory(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)alpha_memory(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(x) ((void)0)
extern "C" int harness_high(){return high;}
extern "C" int harness_native(){return 1;}
extern "C" void catherine_timing_publish(uint32_t);
extern "C" unsigned catherine_timing_tick(void);
extern "C" float catherine_timing_progress(void);
extern "C" uint64_t catherine_announcement_frame_clock(void);
static int catherine_high_refresh_active(){return high;}
#include "qa_stage_alpha.h"

#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_alpha_disabled
#include "native_stage_alpha.h"
#include "qa_native_stage_alpha.h"
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled

static unsigned bits(float f){unsigned v;memcpy(&v,&f,4);return v;}
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
using Call=std::array<uint64_t,10>;static std::vector<Call>ledger;
static void note(Cpu*c,unsigned id){Call r={};r[0]=id;for(unsigned i=0;i<8;++i)r[i+1]=c->x[i];r[9]=c->x[30];ledger.push_back(r);}
void rt_udf(Cpu*,uint64_t){abort();}
void f_70054f6928(Cpu*);void f_70054f74e0(Cpu*);void f_70054f8de8(Cpu*);void f_70054f7e08(Cpu*);
void rt_dispatch(Cpu*c){note(c,1);if(c->pc==0x70054f6928ull)return f_70054f6928(c);if(c->pc==0x70054f74e0ull)return f_70054f74e0(c);if(c->pc==0x70054f8de8ull)return f_70054f8de8(c);if(c->pc==0x70054f7e08ull)return f_70054f7e08(c);if(c->pc==0x6001)c->x[0]=LD8(c->x[0]+0x28);else if(c->pc==0x6002)ST8(c->x[0]+0x28,c->x[1]);else if(c->pc==0x6003){}else if(c->pc==0x6004){assert(c->x[30]==0x70000d0654ull||c->x[30]==0x70000d06c0ull||c->x[30]==0x70000d0728ull);c->x[0]=c->x[30]==0x70000d06c0ull?(uintptr_t)m.models[0]:c->x[30]==0x70000d0728ull?(uintptr_t)m.models[1]:(uintptr_t)m.fx;}else abort();}
void f_700009d780(Cpu*c){note(c,2);c->x[0]=3;}
void f_70000f6320(Cpu*c){note(c,3);c->x[0]=0;}
void f_700009c1a0(Cpu*c){note(c,4);c->x[0]=(uintptr_t)m.app;}
void f_700008b6a0(Cpu*c){note(c,5);c->x[0]=c->x[1]==0?(uintptr_t)m.fx0:c->x[1]==2?(uintptr_t)m.fx2:c->x[1]==3?(uintptr_t)m.fx:0;}
void f_7000061620(Cpu*c){note(c,6);c->x[0]=(uintptr_t)m.fx0;}
void f_700008c7d0(Cpu*c){note(c,7);}
void catherine_native_task_filter_note(uint64_t,uint32_t,uint32_t,uint64_t,unsigned){}
void f_700007b270(Cpu*c){note(c,8);c->x[0]=(uintptr_t)m.batch;}
void f_700029b2e0(Cpu*c){note(c,9);assert(c->x[1]==1||c->x[1]==4);c->x[0]=c->x[1]==1?(uintptr_t)m.list:(uintptr_t)m.links[0];}
void f_700029ae50(Cpu*c){note(c,19);ST64(c->x[0]+8,c->x[1]);}
void f_7000308600(Cpu*c){note(c,10);c->x[0]=(uintptr_t)m.renderer;}
void f_70002d8db0(Cpu*c){note(c,11);assert(m.alloc<6&&c->x[1]<=1024);c->x[0]=(uintptr_t)m.out[m.alloc++];}
void f_70002ea590(Cpu*c){note(c,12);}
void f_70002de4c0(Cpu*){abort();}void f_70002de360(Cpu*){abort();}
void f_70002ef4f0(Cpu*c){note(c,13);}void f_70002ef8c0(Cpu*c){note(c,14);}void f_70002eb850(Cpu*c){note(c,15);}
void f_70002fd9a0(Cpu*c){note(c,16);memcpy(alpha_memory(c->x[0]),alpha_memory(c->x[1]),c->x[2]);}
void f_700032b2dc(Cpu*c){note(c,17);ST64(c->x[1],0);}
void f_70002eb020(Cpu*c){note(c,18);memcpy(m.packet,alpha_memory(c->x[1]),64);uint64_t desc=LD64(c->x[1]);memcpy(m.desc,alpha_memory(desc),88);assert(LD64(desc+0x18)==16&&LD64(desc+0x20)==64&&LD32(desc+0x48)==6);memcpy(m.submitted,alpha_memory(m.vbase+LD64(desc+0x10)),64);memcpy(m.indices,alpha_memory(m.vbase+LD64(desc+0x38)),12);++m.submits;}

#include "qa_confessional.h"
extern "C" unsigned char* conf_memory(uint64_t p){return alpha_memory(p);}
void f_70000d0740(Cpu*c){note(c,40);}
void f_70005c8290(Cpu*c){note(c,41);float f;memcpy(&f,&c->v[0],4);f=sqrtf(f);c->v[0]=0;memcpy(&c->v[0],&f,4);}
void f_7005540140(Cpu*){abort();}
extern "C" void catherine_qa_load_icon_alloc(uint64_t,uint64_t);
void f_700553fef0(Cpu*);
void f_700553ff00(Cpu*);
void f_700553ff10(Cpu*);
/* CONFESSIONAL_ACTUAL_f_70005c8010 */

/* CONFESSIONAL_ACTUAL_f_70054f6928 */

/* CONFESSIONAL_ACTUAL_f_70054f74e0 */

/* CONFESSIONAL_ACTUAL_f_70054f8de8 */

/* CONFESSIONAL_ACTUAL_f_70054f7e08 */

/* CONFESSIONAL_ACTUAL_f_700553fef0 */

/* CONFESSIONAL_ACTUAL_f_700553ff00 */

/* CONFESSIONAL_ACTUAL_f_700553ff10 */

static std::vector<uint32_t>rng_outputs;
/* CONFESSIONAL_ACTUAL_actual_rng */

void f_70002f38a0(Cpu*c){actual_rng(c);rng_outputs.push_back((uint32_t)c->x[0]);}

/* CONFESSIONAL_ACTUAL_f_7000083fb0 */

/* CONFESSIONAL_ACTUAL_f_70000844d0 */

/* CONFESSIONAL_ACTUAL_f_7000084450 */

/* CONFESSIONAL_ACTUAL_f_7000084200 */

/* CONFESSIONAL_ACTUAL_f_70000d03a0 */

void old_70000d1530(Cpu*);
void old_70000d08d0(Cpu*);
void old_700007b8c0(Cpu*);
/* CONFESSIONAL_ACTUAL_old_70000d1530 */

/* CONFESSIONAL_ACTUAL_old_70000d08d0 */

/* CONFESSIONAL_ACTUAL_old_700007b8c0 */

void new_70000d1530(Cpu*);
void new_70000d08d0(Cpu*);
void new_700007b8c0(Cpu*);
/* CONFESSIONAL_ACTUAL_new_70000d1530 */

/* CONFESSIONAL_ACTUAL_new_70000d08d0 */

/* CONFESSIONAL_ACTUAL_new_700007b8c0 */

/* CONFESSIONAL_ACTUAL_new_constructor */


static void reset_base(unsigned age,float opacity,int pipeline){memset(&m,0,sizeof m);memset(m.stack,0xcd,sizeof m.stack);m.worldh=(uintptr_t)m.stage;m.taskh=(uintptr_t)m.task;
 put(m.cc,0x15d8,(uintptr_t)&m.worldh);put(m.cc,0x2640,(uintptr_t)&m.taskh);put(m.cc,0x2650,(uint64_t)0x7000ad96d0ull);put(m.cc,0x2638,(uint64_t)0x7000ad96a8ull);put(m.stage,0,(uint64_t)0x7000ad96e0ull);put(m.stage,0x668,(uintptr_t)m.stage);put(m.stage,0x18,2u);put(m.task,0,(uint64_t)0x7000ad96b8ull);put(m.task,8,10u);
 put(m.cc,0x900,(uintptr_t)&m.counter);m.counter=age;put(m.cc,0x498,(uintptr_t)m.display);put(m.display,0x6480,1280u);put(m.display,0x6484,720u);put(m.app,0x30,(uintptr_t)m.fx);put(m.cc,0x488,(uintptr_t)&m.worldh);m.vbase=(uintptr_t)m.out[0];put(m.display,0x6210,(uintptr_t)&m.vbase);put(m.cc,0x5f60,(uintptr_t)m.formats);
 put(m.fx0,0,(uintptr_t)m.vt0);put(m.fx2,0,(uintptr_t)m.vt2);m.vt0[4]=m.vt2[4]=0x6002;m.vt0[5]=m.vt2[5]=0x6001;m.fx0[0x28]=m.fx2[0x28]=1;
 for(unsigned i=0;i<7;++i)put(m.cc,0x908+8*i,(uintptr_t)(m.saved+i));put(m.cc,0x938,(uintptr_t)m.base);put(m.cc,0x940,(uintptr_t)(m.base+4));put(m.base,0,-30.f);put(m.cc,0x5d98,(uintptr_t)m.renderer);
 const unsigned cs[][2]={{0xea4,0x44870000},{0x1190,0x437f0000},{0x1270,0x44f00000},{0x1590,0x4b7fffff},{0x1950,0x42200000}};for(auto&v:cs)put(m.constants,v[0],v[1]);
 put(m.cc,0xe58,(uintptr_t)&m.vbase);put(m.cc,0xe40,(uintptr_t)&m.vbase);put(m.batch,0x28,(uintptr_t)m.list);put(m.list,0x18,(uintptr_t)m.quad);put(m.batch,0x50,opacity);put(m.batch,0xb0,pipeline?0u:~0u);put(m.quad,8,(uintptr_t)m.links[0]);put(m.quad,0x10,4u);put(m.quad,0x24,6u);
 for(unsigned i=0;i<4;++i){put(m.links[i],0x18,(uintptr_t)m.vertices[i]);put(m.links[i],0x30,i==3?0ull:(uint64_t)(uintptr_t)m.links[i+1]);}
}
static Cpu initial(uint64_t lr,unsigned fp){Cpu c={};for(unsigned i=0;i<31;++i)c.x[i]=0x12340000+i;for(unsigned i=0;i<32;++i)c.v[i]=((u128)(0x56780000+i)<<64)|(0x123456780000ull+i);c.sp=(uintptr_t)(m.stack+sizeof m.stack);c.x[30]=lr;c.fpcr=fp;return c;}


static uint64_t C(){return(uintptr_t)m.land+0x30;}static uint64_t P(){return C()+0x300;}static uint64_t H(){return P()+0x38;}
static void setup(unsigned index=0){reset_base(0,1,0);put(m.cc,0x1408,(uintptr_t)&m.landh);m.landh=(uintptr_t)m.land;put(m.cc,0x1310,0x70009f7f60ull);put(m.cc,0x1308,0x70009f7e40ull);ST64(C(),0x70009f7f70ull);ST64(P(),0x70009f7e50ull);ST64(C()+0x878,P());put(m.cc,0x5d98,(uintptr_t)m.rng);for(unsigned i=0;i<4;++i)put(m.rng,0x1f20+4*i,1u+i);
 Cpu c=initial(0,0);c.x[0]=H();rng_outputs.clear();new_constructor(&c);assert(rng_outputs.size()==130);rng_outputs.clear();
 ST8(H()+0x19,1);ST8(H()+0x1a,1);for(unsigned b=0;b<2;++b){ST64(H()+8+8*b,(uintptr_t)m.models[b]);put(m.models[b],0x5a48,(uintptr_t)m.nodes[b]);put(m.models[b],0xc,index*4);put(m.nodes[b],0x10,(uintptr_t)m.payloads[b]);for(unsigned i=0;i<16;++i)put(m.payloads[b],i*4,50.f);}
 for(unsigned i=0;i<1024;++i)m.lookup[i]=100.f;for(unsigned off:{0x360,0x368,0x370})put(m.cc,off,(uintptr_t)m.lookup);put(m.app,0x40,(uintptr_t)m.apptable);for(unsigned i=0;i<sizeof m.apptable/8;++i)put(m.apptable,i*8,(uintptr_t)m.mat);for(unsigned i=0;i<16;++i)put(m.mat,i*4,i%5==0?1.f:0.f);put(m.app,0x64,1.f/30);put(m.app,0x68,1.f/30);put(m.app,0x70,1.f/30);put(m.cc,0x5c0,(uintptr_t)m.saved);m.alloc=0;}

static unsigned cases,cpubad,membad,ledgerbad,rngbad,readoffbad,mxbad;static uint64_t cursor,step_rows,draw_rows;static FILE*wire;
static uint32_t expected_alpha(uint32_t color,uint32_t fp){Cpu q={};q.fpcr=fp;rt_fpcr_sync(&q);q.v[0]=bits(fromint_s(&q,color&255,32,1,0));q.v[1]=0x437f0000u;fp_op_s(&q,FOP_DIV,0,0,1);return(uint32_t)q.v[0];}
static void drain(){assert(!(qa_confessional_epoch&1)&&!qa_confessional_faults);uint64_t end=qa_confessional_sequence;assert(end-cursor<=4096);for(uint64_t n=cursor+1;n<=end;++n){auto&r=qa_confessional_records[n&4095];assert(r.sequence==n&&r.frame&&r.generation&&r.scope_flags==1&&r.bank<2&&r.index<64);if(r.kind==0){++step_rows;assert(!r.quad&&!r.vertex[0]&&r.serial);assert(rng_outputs.size()==128&&r.rng==rng_outputs[r.bank*64+r.index]);assert(r.post==LD32(r.h+(r.bank?0x224:0x1c)+4*r.index)&&r.color==LD32(r.h+(r.bank?0x324:0x11c)+4*r.index));}else{++draw_rows;assert(r.kind==1&&r.quad&&r.serial);for(unsigned k=0;k<4;++k){assert(r.vertex[k]&&r.alpha[k]==expected_alpha(r.color,r.fpcr));}}assert(fwrite(&r,sizeof r,1,wire)==1);}cursor=end;}
static void pair(unsigned index,unsigned fp,bool h,float seconds,unsigned flags=0,bool fresh=true){high=h;catherine_timing_publish(bits(seconds));if(fresh)setup(index);else m.alloc=0;if(flags&1){ST8(H()+0x19,0);ST8(H()+0x1a,0);}if(flags&2)m.legacy=1;Memory before=m;Cpu a=initial(0x70000cc5b8ull,fp);a.x[0]=H();rt_fpcr_sync(&a);unsigned mx=__builtin_ia32_stmxcsr();ledger.clear();rng_outputs.clear();unsigned begin=accesses;old_70000d1530(&a);unsigned oldreads=accesses-begin;Memory expected=m;auto calls=ledger;auto rng=rng_outputs;unsigned wantmx=__builtin_ia32_stmxcsr();
 m=before;Cpu b=initial(0x70000cc5b8ull,fp);b.x[0]=H();rt_fpcr_sync(&b);__builtin_ia32_ldmxcsr(mx);ledger.clear();rng_outputs.clear();begin=accesses;qa_cf_scope(P(),C());new_70000d1530(&b);qa_cf_end();unsigned newreads=accesses-begin;++cases;cpubad+=memcmp(&a,&b,sizeof a)!=0;membad+=memcmp(&m,&expected,sizeof m)!=0;ledgerbad+=ledger!=calls;rngbad+=rng_outputs!=rng;mxbad+=__builtin_ia32_stmxcsr()!=wantmx;const char*env=getenv("CATHERINE_QA_CONFESSIONAL");if(!env||strcmp(env,"1"))readoffbad+=newreads!=oldreads;const bool authored=!high||m.legacy||catherine_timing_tick();assert(rng.size()==(authored?128:0));drain();}

static void arm(){qa_cf_scope(P(),C());qa_cf_producer(H(),0x70000cc5b8ull);qa_cf_draw(H()+0x324,(uintptr_t)m.models[1]);qa_cf_palette(H()+0x324,LD32(H()+0x324));qa_cf_quad(0x70000d14a4ull,(uintptr_t)m.quad);}
static unsigned controls;
static void guard_controls(){const char*e=getenv("CATHERINE_QA_CONFESSIONAL");if(!e||strcmp(e,"1"))return;
 for(unsigned k=0;k<10;++k){pair(0,0,false,1.f/30);uint64_t seq=qa_confessional_sequence;Cpu c=initial(0,0);arm();uint64_t saved=0;
  if(k==0){saved=LD64(C());ST64(C(),1);conf_tiny_base=C();}
  if(k==1){saved=LD64(P());ST64(P(),1);conf_tiny_base=P();}
  if(k==2)qa_cf_retire(P());
  if(k==3){saved=LD64(H()+8);ST64(H()+8,0x1234);}
  if(k==4)ST32((uintptr_t)m.quad+0x10,3);
  if(k==5)put(m.links[1],0x18,(uintptr_t)m.vertices[0]);
  if(k==6)put(m.links[3],0x30,(uintptr_t)m.links[0]);
  if(k==7){catherine_timing_publish(bits(.001f));}
  if(k==8){qa_cf_quad(0x1234,(uintptr_t)m.quad);}
  if(k==9){Cpu q=initial(0,0);q.x[0]=H();new_constructor(&q);ST64(H()+8,(uintptr_t)m.models[0]);ST64(H()+16,(uintptr_t)m.models[1]);qa_cf_scope(P(),C());}
  qa_cf_created(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,0x70000d14a4ull);assert(qa_confessional_sequence==seq);conf_tiny_base=0;if(k==0)ST64(C(),saved);if(k==1)ST64(P(),saved);if(k==3)ST64(H()+8,saved);qa_cf_end();++controls;
 }
}
static unsigned ctor_cases;
static void ctor_pairs(){for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u}){setup();Memory before=m;Cpu a=initial(0x1234,fp);a.x[0]=H();rt_fpcr_sync(&a);rng_outputs.clear();f_70000d03a0(&a);Memory want=m;auto rng=rng_outputs;m=before;Cpu b=initial(0x1234,fp);b.x[0]=H();rt_fpcr_sync(&b);rng_outputs.clear();new_constructor(&b);assert(!memcmp(&a,&b,sizeof a)&&!memcmp(&m,&want,sizeof m)&&rng==rng_outputs&&rng.size()==130);++ctor_cases;}}

void f_7000058690(Cpu*c){abort();}
void f_70000592e0(Cpu*c){abort();}
void f_700007e450(Cpu*c){abort();}
void f_700008bdb0(Cpu*c){abort();}
void f_700008c900(Cpu*c){abort();}
void f_700009a380(Cpu*c){abort();}
void f_700009a990(Cpu*c){abort();}
void f_700009bed0(Cpu*c){abort();}
void f_700009ceb0(Cpu*c){abort();}
void f_700009ced0(Cpu*c){abort();}
void f_70000a3a60(Cpu*c){abort();}
void f_70000a3f60(Cpu*c){abort();}
void f_70000a4a70(Cpu*c){abort();}
void f_70000a5340(Cpu*c){abort();}
void f_70000a5350(Cpu*c){abort();}
void f_70000c8e00(Cpu*c){abort();}
void f_70000c8f70(Cpu*c){abort();}
void f_70000cc5e0(Cpu*c){abort();}
void f_70000cf460(Cpu*c){abort();}
void f_70000cf580(Cpu*c){abort();}
void f_70000d0540(Cpu*c){abort();}
void f_70000d05c0(Cpu*c){abort();}
void f_70000d17e0(Cpu*c){abort();}
void f_70000d1800(Cpu*c){abort();}
void f_70000d1810(Cpu*c){abort();}
void f_70000d7290(Cpu*c){note(c,50);c->x[0]=(uintptr_t)m.land+0x30;}
void f_70000dada0(Cpu*c){abort();}
void f_70000db8a0(Cpu*c){abort();}
void f_70000dc070(Cpu*c){abort();}
void f_70000dc0f0(Cpu*c){abort();}
void f_7000118790(Cpu*c){abort();}
void f_70002770d0(Cpu*c){abort();}
void f_7000277ff0(Cpu*c){abort();}
void f_7000278720(Cpu*c){abort();}
/* CONFESSIONAL_ACTUAL_old_parent */

/* CONFESSIONAL_ACTUAL_new_parent */



static void parent_pairs(){unsigned count=0;for(unsigned fps:{30,60,120,240,1000})for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u}){
 high=true;catherine_timing_publish(bits(1.f/fps));setup(15);ST32(P()+8,28);Memory before=m;Cpu a=initial(0x1234,fp);a.x[0]=P();a.x[1]=C();rt_fpcr_sync(&a);unsigned mx=__builtin_ia32_stmxcsr();ledger.clear();rng_outputs.clear();unsigned begin=accesses;old_parent(&a);unsigned reads=accesses-begin;Memory want=m;auto calls=ledger;auto rng=rng_outputs;unsigned wantmx=__builtin_ia32_stmxcsr();
 m=before;Cpu b=initial(0x1234,fp);b.x[0]=P();b.x[1]=C();rt_fpcr_sync(&b);__builtin_ia32_ldmxcsr(mx);ledger.clear();rng_outputs.clear();begin=accesses;new_parent(&b);assert(!memcmp(&a,&b,sizeof a)&&!memcmp(&m,&want,sizeof m)&&calls==ledger&&rng==rng_outputs&&__builtin_ia32_stmxcsr()==wantmx);const char*e=getenv("CATHERINE_QA_CONFESSIONAL");if(!e||strcmp(e,"1"))assert(accesses-begin==reads);drain();++count;
 }fprintf(stderr,"actual parent tail path %u CPU/memory/order/RNG/MXCSR exact\n",count);}

/* CONFESSIONAL_ACTUAL_old_70000d04c0 */

/* CONFESSIONAL_ACTUAL_new_70000d04c0 */

/* CONFESSIONAL_ACTUAL_old_70000d0540 */

/* CONFESSIONAL_ACTUAL_new_70000d0540 */

/* CONFESSIONAL_ACTUAL_old_70000d05c0 */

/* CONFESSIONAL_ACTUAL_new_70000d05c0 */



static void resource_pairs(){unsigned count=0;for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u})for(unsigned which:{0u,1u,2u})for(unsigned index:{0u,0x10000u}){
 setup();put(m.mat,0x30,(uint64_t)0x6003);put(m.mat,0x20,(uint64_t)0x6004);put(m.app,0x80,(uintptr_t)m.resource_dir);put(m.resource_dir,0x1f0,(uintptr_t)m.resource_table);put(m.resource_table,0x10,0x40u);put(m.resource_table,0x24,1u);put(m.resource_table,0x30,0x100u);for(unsigned row=0;row<2;++row)for(unsigned k=0;k<3;++k)put(m.resource_table,0x50+row*0x2c+0x10+4*k,k);for(unsigned k=0;k<3;++k)put(m.resource_table,0x130+4*k+20,0x80u);
 Memory before=m;Cpu a=initial(0x1234,fp);a.x[0]=H();a.x[1]=index;rt_fpcr_sync(&a);unsigned mx=__builtin_ia32_stmxcsr();ledger.clear();rng_outputs.clear();unsigned begin=accesses;
 if(which==0)old_70000d04c0(&a);else if(which==1)old_70000d0540(&a);else old_70000d05c0(&a);
 unsigned reads=accesses-begin;Memory want=m;auto calls=ledger;auto rng=rng_outputs;unsigned wantmx=__builtin_ia32_stmxcsr();m=before;Cpu b=initial(0x1234,fp);b.x[0]=H();b.x[1]=index;rt_fpcr_sync(&b);__builtin_ia32_ldmxcsr(mx);ledger.clear();rng_outputs.clear();begin=accesses;
 if(which==0)new_70000d04c0(&b);else if(which==1)new_70000d0540(&b);else new_70000d05c0(&b);
 assert(!memcmp(&a,&b,sizeof a)&&!memcmp(&m,&want,sizeof m)&&calls==ledger&&rng==rng_outputs&&__builtin_ia32_stmxcsr()==wantmx);assert(accesses-begin==reads);++count;
 }fprintf(stderr,"actual cleanup/rebind %u CPU/memory/order/reads/RNG/MXCSR exact\n",count);}

int main(){wire=fopen("records.bin","wb");assert(wire);
 for(unsigned fps:{30,60,120,240,1000})for(unsigned k=0;k<24;++k)for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u})pair((k%3==0)?0:(k%3==1?15:63),fp,true,1.f/fps,k%7==0?1:0);
 for(unsigned k=0;k<24;++k){pair(k%64,0,true,k%3==0?.0006f:k%3==1?.0014f:.0008f);pair(k%64,0,false,1.f/60);pair(k%64,0,true,1.f/60,2);pair(k%64,0,true,0.f);}
 for(unsigned fps:{30,60,120,240,1000}){setup(15);for(unsigned k=0;k<120;++k)pair(15,0,true,(k>=45&&k<55)?0.f:1.f/fps,0,false);}
 guard_controls();ctor_pairs();parent_pairs();resource_pairs();fclose(wire);fprintf(stderr,"controls%u ctor%u\n",controls,ctor_cases);printf("{\"cases\":%u,\"CPU\":%u,\"memory\":%u,\"ledger\":%u,\"RNG\":%u,\"MXCSR\":%u,\"off_read_mismatches\":%u,\"step_records\":%llu,\"draw_records\":%llu}\n",cases,cpubad,membad,ledgerbad,rngbad,mxbad,readoffbad,(unsigned long long)step_rows,(unsigned long long)draw_rows);return cpubad||membad||ledgerbad||rngbad||mxbad||readoffbad;}
