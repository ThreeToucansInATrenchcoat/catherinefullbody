#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <array>
struct Memory {alignas(16) unsigned char cc[0x7000],constants[8192],stage[0x700],task[0x40],app[0x100],display[0x7000],fx[0xd0],fx0[0x60],fx2[0x60],batch[0xc0],quad[0x40],links[4][0x40],vertices[4][0x50],list[0x40],renderer[0x1600],stack[0x4000],out[6][1024],desc[88],packet[64],indices[72],submitted[288],saved[16],base[8];uint64_t worldh,taskh,vt0[8],vt2[8],vbase;uint32_t formats[256],counter,alloc,submits;unsigned char legacy;unsigned char d[0x1000],lounge[0x100],bar_ref[16],bar_job[0x168],window_flag,alt_flag;uint64_t lounge_holder,last_node;unsigned primitive_cursor;uint64_t batch_pool[192],texture_cache[256],batch_cache[256];uint32_t pool_age,pool_index;unsigned char batch_flag;unsigned char extra_quads[2][0x40],extra_lists[2][0x40],extra_links[2][4][0x40],extra_vertices[2][4][0x50];}m;
static std::vector<uint64_t> memory_trace,write_trace;static unsigned accesses;static bool high;static unsigned options;
static unsigned char tiny_world[8],tiny_stage[8],tiny_task[8];static bool tiny_full[3];
alignas(16) static unsigned char load_payload[0x30],load_job[0x168],load_ref[16],load_texture[16];static uint64_t load_vt[4],load_backend=0x70054f6928ull;
extern "C" unsigned char* alpha_memory(uint64_t p){++accesses;memory_trace.push_back(p);if(p>=0x7000d00000ull&&p<0x7000d01000ull)return m.d+p-0x7000d00000ull;if(p==0x70009f51e0ull)return &m.alt_flag;if(p==0x7000cc8098ull)return(unsigned char*)&load_backend;const uint64_t bases[3]={0x51000000,0x52000000,0x53000000};unsigned char*backing[3]={tiny_world,tiny_stage,tiny_task};const char*names[3]={"world","stage","task"};for(unsigned k=0;k<3;++k)if(p>=bases[k]&&p<bases[k]+0x800){if(tiny_full[k]&&p-bases[k]<(k==2?sizeof m.task:sizeof m.stage))return (k==2?m.task:m.stage)+p-bases[k];if(p-bases[k]>=8){fprintf(stderr,"TRIPWIRE %s +0x%llx exceeds8-byte allocation\n",names[k],(unsigned long long)(p-bases[k]));fflush(stderr);abort();}return backing[k]+p-bases[k];}if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return m.cc+p-0x7000cc9000ull;if(p>=0x7000719000ull&&p<0x700071b000ull)return m.constants+p-0x7000719000ull;if(p==0x7000d06360ull)return &m.legacy;if(p<0x10000||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
static unsigned char* write_memory(uint64_t p){write_trace.push_back(p);return alpha_memory(p); }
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
#define ST8(p,v) (*(uint8_t*)write_memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)write_memory(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)write_memory(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)write_memory(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)write_memory(p)=(u128)(v))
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
void rt_dispatch(Cpu*c){note(c,1);if(c->pc==load_backend){float f;memcpy(&f,&c->v[0],4);f=f*.01f;memcpy(&c->v[0],&f,4);return;}if(c->pc==0x6001)c->x[0]=LD8(c->x[0]+0x28);else if(c->pc==0x6002)ST8(c->x[0]+0x28,c->x[1]);else abort();}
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
void f_700029b2e0(Cpu*c){note(c,9);assert(c->x[1]==1||c->x[1]==4);if(c->x[1]==1){assert(m.primitive_cursor<3);unsigned k=m.primitive_cursor++;c->x[0]=k?(uintptr_t)m.extra_lists[k-1]:(uintptr_t)m.list;}else{assert(m.primitive_cursor>0);unsigned k=m.primitive_cursor-1;c->x[0]=k?(uintptr_t)m.extra_links[k-1][0]:(uintptr_t)m.links[0];}}
void f_700029ae50(Cpu*c){note(c,19);if(m.last_node)ST64(m.last_node+0x30,c->x[1]);else ST64(c->x[0]+8,c->x[1]);m.last_node=c->x[1];}
void f_7000308600(Cpu*c){note(c,10);c->x[0]=(uintptr_t)m.renderer;}
void f_70002d8db0(Cpu*c){note(c,11);assert(m.alloc<6&&c->x[1]<=1024);c->x[0]=(uintptr_t)m.out[m.alloc++];}
void f_70002ea590(Cpu*c){note(c,12);}

void f_70002ef4f0(Cpu*c){note(c,13);}void f_70002ef8c0(Cpu*c){note(c,14);}void f_70002eb850(Cpu*c){note(c,15);}
void f_70002fd9a0(Cpu*c){note(c,16);memcpy(alpha_memory(c->x[0]),alpha_memory(c->x[1]),c->x[2]);}
void f_700032b2dc(Cpu*c){note(c,17);ST64(c->x[1],0);}
void f_70002eb020(Cpu*c){note(c,18);memcpy(m.packet,alpha_memory(c->x[1]),64);uint64_t desc=LD64(c->x[1]);memcpy(m.desc,alpha_memory(desc),88);assert(LD64(desc+0x18)==16&&LD64(desc+0x20)<=288&&LD32(desc+0x48)<=36);memcpy(m.submitted,alpha_memory(m.vbase+LD64(desc+0x10)),LD64(desc+0x20));memcpy(m.indices,alpha_memory(m.vbase+LD64(desc+0x38)),2*LD32(desc+0x48));++m.submits;}
#include "qa_load_icon.candidate.h"
void f_700009eeb0(Cpu*c){note(c,30);c->x[0]=(uintptr_t)load_payload;}
void f_700009dad0(Cpu*c){note(c,31);}
void f_70002f0240(Cpu*c){note(c,32);c->x[0]=(uintptr_t)load_texture;}
void f_7000305b30(Cpu*c){note(c,33);c->x[0]=64;}
void f_7000305b40(Cpu*c){note(c,34);c->x[0]=64;}


#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_alpha_disabled
#include "native_load_icon.h"
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled
#include "qa_bar_msgwindow.h"
void f_700009bed0(Cpu*c){note(c,50);c->x[0]=(uintptr_t)m.display;}
void f_70002f08a0(Cpu*c){note(c,51);}


extern "C" int harness_bar_policy(void);
#define catherine_native_presentation_enabled harness_bar_policy
#define catherine_high_refresh_active harness_high
#include "native_bar_mode0.h"
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled

