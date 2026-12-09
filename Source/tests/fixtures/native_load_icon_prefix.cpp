#include "cpu.h"
#include "qa_bar_msgwindow.h"
#define catherine_high_refresh_active fixture_native_bar_disabled
#define catherine_native_presentation_enabled fixture_native_bar_disabled
#include "native_bar_mode0.h"
#undef catherine_native_presentation_enabled
#undef catherine_high_refresh_active

#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <array>
struct Memory {alignas(16) unsigned char cc[0x7000],constants[8192],stage[0x700],task[0x40],app[0x100],display[0x7000],fx[0xd0],fx0[0x60],fx2[0x60],batch[0xc0],quad[0x40],links[4][0x40],vertices[4][0x50],list[0x40],renderer[0x1600],stack[0x4000],out[6][1024],desc[88],packet[64],indices[12],submitted[288],saved[16],base[8];uint64_t worldh,taskh,vt0[8],vt2[8],vbase;uint32_t formats[256],counter,alloc,submits;unsigned char legacy;uint64_t batch_pool[192],texture_cache[256],batch_cache[256];uint32_t pool_age,pool_index;unsigned char batch_flag;unsigned char extra_quads[2][0x40],extra_lists[2][0x40],extra_links[2][4][0x40],extra_vertices[2][4][0x50];}m;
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

static unsigned sampler_calls,policy_queries;static Cpu*logical_cpu;static unsigned private_dispatch;static int icon_enabled;extern "C" int harness_icon_enabled(){++policy_queries;return icon_enabled;}
static unsigned accesses;static bool high;static unsigned options;
static unsigned char tiny_world[8],tiny_stage[8],tiny_task[8];static bool tiny_full[3];
alignas(16) static unsigned char load_payload[0x30],load_job[0x168],load_ref[16],load_texture[16];static uint64_t load_vt[4],load_backend=0x70054f6928ull;
extern "C" unsigned char* alpha_memory(uint64_t p){++accesses;for(auto&k:constants)if(p==k.address&&p!=0x7000cc8098ull)return(unsigned char*)&k.bits;if(p==0x7000cc8098ull)return(unsigned char*)&load_backend;const uint64_t bases[3]={0x51000000,0x52000000,0x53000000};unsigned char*backing[3]={tiny_world,tiny_stage,tiny_task};const char*names[3]={"world","stage","task"};for(unsigned k=0;k<3;++k)if(p>=bases[k]&&p<bases[k]+0x800){if(tiny_full[k]&&p-bases[k]<(k==2?sizeof m.task:sizeof m.stage))return (k==2?m.task:m.stage)+p-bases[k];if(p-bases[k]>=8){fprintf(stderr,"TRIPWIRE %s +0x%llx exceeds8-byte allocation\n",names[k],(unsigned long long)(p-bases[k]));fflush(stderr);abort();}return backing[k]+p-bases[k];}if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return m.cc+p-0x7000cc9000ull;if(p>=0x7000719000ull&&p<0x700071b000ull)return m.constants+p-0x7000719000ull;if(p==0x7000d06360ull)return &m.legacy;if(p<0x10000||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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
extern "C" int harness_native(){++sampler_calls;return 1;}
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
void f_70054f6928(Cpu*);
void f_70054f74e0(Cpu*);
void f_70054f8de8(Cpu*);
void f_70054f7e08(Cpu*);
void f_700553fef0(Cpu*);
void f_700553ff00(Cpu*);
void f_700553ff10(Cpu*);
void f_7005540140(Cpu*);
void rt_dispatch(Cpu*c){if(c==logical_cpu)note(c,1);else ++private_dispatch;switch(c->pc){case 0x70054f6928ull:return f_70054f6928(c);case 0x70054f74e0ull:return f_70054f74e0(c);case 0x70054f8de8ull:return f_70054f8de8(c);case 0x70054f7e08ull:return f_70054f7e08(c);default:abort();}}

void f_700009d780(Cpu*c){note(c,2);c->x[0]=3;}
void f_70000f6320(Cpu*c){note(c,3);c->x[0]=0;}
void f_700009c1a0(Cpu*c){note(c,4);c->x[0]=(uintptr_t)m.app;}
void f_700008b6a0(Cpu*c){note(c,5);c->x[0]=c->x[1]==0?(uintptr_t)m.fx0:c->x[1]==2?(uintptr_t)m.fx2:c->x[1]==3?(uintptr_t)m.fx:0;}
void f_7000061620(Cpu*c){note(c,6);c->x[0]=(uintptr_t)m.fx0;}
void f_700008c7d0(Cpu*c){note(c,7);}
void catherine_native_task_filter_note(uint64_t,uint32_t,uint32_t,uint64_t,unsigned){}
void f_700007b390(Cpu*c){note(c,8);assert(c->x[0]==(uintptr_t)m.batch); }
void f_700009ce70(Cpu*){abort();}void f_7000083d40(Cpu*){abort();}void f_700029ad90(Cpu*){abort();}
void f_700009c820(Cpu*c){note(c,37);c->x[0]=0;}void f_700007d0e0(Cpu*c){note(c,38);}
void f_700029b2e0(Cpu*c){note(c,9);assert(c->x[1]==1||c->x[1]==4);c->x[0]=c->x[1]==1?(uintptr_t)m.list:(uintptr_t)m.links[0];}
void f_700029ae50(Cpu*c){note(c,19);ST64(c->x[0]+8,c->x[1]);}
void f_7000308600(Cpu*c){note(c,10);c->x[0]=(uintptr_t)m.renderer;}
void f_70002d8db0(Cpu*c){note(c,11);assert(m.alloc<6&&c->x[1]<=1024);c->x[0]=(uintptr_t)m.out[m.alloc++];}
void f_70002ea590(Cpu*c){note(c,12);}

void f_70002ef4f0(Cpu*c){note(c,13);}void f_70002ef8c0(Cpu*c){note(c,14);}void f_70002eb850(Cpu*c){note(c,15);}
void f_70002fd9a0(Cpu*c){note(c,16);memcpy(alpha_memory(c->x[0]),alpha_memory(c->x[1]),c->x[2]);}
void f_700032b2dc(Cpu*c){note(c,17);ST64(c->x[1],0);}
void f_70002eb020(Cpu*c){note(c,18);memcpy(m.packet,alpha_memory(c->x[1]),64);uint64_t desc=LD64(c->x[1]);memcpy(m.desc,alpha_memory(desc),88);assert(LD64(desc+0x18)==24&&LD64(desc+0x20)==(getenv("LOAD_ICON_BATCH_POSITION")?288:96)&&LD32(desc+0x48)==(getenv("LOAD_ICON_BATCH_POSITION")?18:6));memcpy(m.submitted,alpha_memory(m.vbase+LD64(desc+0x10)),LD64(desc+0x20));memcpy(m.indices,alpha_memory(m.vbase+LD64(desc+0x38)),12);++m.submits;}
#include "qa_load_icon.candidate.h"
void f_700009eeb0(Cpu*c){note(c,30);c->x[0]=(uintptr_t)load_payload;}
void f_700009dad0(Cpu*c){note(c,31);}
void f_70002f0240(Cpu*c){note(c,32);c->x[0]=(uintptr_t)load_texture;}
void f_7000305b30(Cpu*c){note(c,33);c->x[0]=64;}
void f_7000305b40(Cpu*c){note(c,34);c->x[0]=64;}


#include "native_load_icon.h"
#include "qa_native_load_icon.h"
extern "C" uint32_t harness_real_icon_bits_qa(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t,CatherineNativeLoadIconDecision*);
static FILE*icon_trace;static unsigned icon_rows,icon_applied,icon_qualified,icon_changed;
static Cpu last_pack_cpu;static uint64_t last_batch,last_quad,last_vertex;static uint32_t last_ordinal,last_raw,last_opacity,last_original;static CatherineNativeLoadIconDecision last_decision;
extern "C" uint32_t catherine_native_load_icon_bits_qa(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t raw,uint32_t opacity,uint32_t original,CatherineNativeLoadIconDecision*output){
 CatherineNativeLoadIconDecision expected={};Cpu before=*c;Memory memory_before=m;auto ledger_before=ledger;unsigned host_before=_mm_getcsr();unsigned reads_before=accesses;uint32_t want=catherine_native_load_icon_bits(c,batch,quad,ordinal,vertex,raw,opacity,original,&expected);unsigned core_reads=accesses-reads_before;
 if(getenv("ICON_QA_FLOOD")&&expected.qualified){static unsigned flooded;if(!flooded++){uint64_t seq=qa_native_load_icon_sequence;unsigned reads=accesses,policy=policy_queries,samples=sampler_calls;for(unsigned i=0;i<10000;++i){CatherineNativeLoadIconDecision no={};assert(harness_real_icon_bits_qa(c,batch+8,quad,ordinal,vertex,raw,opacity,original,&no)==original&&!no.qualified&&!no.applied);}assert(qa_native_load_icon_sequence==seq&&accesses==reads&&policy_queries==policy&&sampler_calls==samples);for(unsigned i=0;i<10000;++i){CatherineNativeLoadIconDecision no={};assert(harness_real_icon_bits_qa(c,batch,quad,ordinal,vertex+8,raw,opacity,original,&no)==original&&!no.qualified);}assert(qa_native_load_icon_sequence==seq);}}
 reads_before=accesses;
 CatherineNativeLoadIconDecision d={};uint32_t result=harness_real_icon_bits_qa(c,batch,quad,ordinal,vertex,raw,opacity,original,&d);if(output)*output=d;assert(result==want&&!memcmp(&d,&expected,sizeof d)&&!memcmp(c,&before,sizeof before)&&!memcmp(&m,&memory_before,sizeof m)&&ledger==ledger_before&&_mm_getcsr()==host_before&&accesses-reads_before==core_reads);
 last_pack_cpu=*c;last_batch=batch;last_quad=quad;last_vertex=vertex;last_ordinal=ordinal;last_raw=raw;last_opacity=opacity;last_original=original;last_decision=d;
 uint32_t actual_age;memcpy(&actual_age,load_payload+0x28,4);uint32_t actual_progress=bits(catherine_timing_progress());
 uint32_t row[]={d.used_age,d.stored_age,d.progress_bits,(uint32_t)c->fpcr,raw,opacity,original,result,d.qualified,d.applied,d.reason,ordinal,actual_age,actual_progress};assert(fwrite(row,sizeof row,1,icon_trace)==1);++icon_rows;icon_applied+=d.applied;icon_qualified+=d.qualified;icon_changed+=result!=original;assert((result&0xffffff00u)==(original&0xffffff00u));if(!d.applied)assert(result==original);if(d.qualified)assert(d.stored_age==actual_age&&d.used_age==actual_age-1u&&d.progress_bits==actual_progress);return result;
}

void f_7000084650(Cpu*){abort();}
