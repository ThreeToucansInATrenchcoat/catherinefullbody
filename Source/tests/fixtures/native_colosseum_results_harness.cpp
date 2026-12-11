#include "cpu.h"
#include "simd.h"
#include <array>
#include <vector>
#include <cstring>
#include <cassert>
#include <cstdio>
#include <cstdlib>
alignas(16) static unsigned char owner[0xb900],frontend[0x6a40],world[0x700],stage[0x800],task[64],app[0x80],stack[0x1000],vtable[0x80];
static uint64_t frontptr=(uintptr_t)frontend,frontholder=(uintptr_t)&frontptr,worldptr=(uintptr_t)world,worldholder=(uintptr_t)&worldptr,taskptr=(uintptr_t)task,taskholder=(uintptr_t)&taskptr;
static bool high=false,tick=true;static unsigned char legacy=0;
static uint32_t delta=0x3d088889u,one=0x3f800000u,zero=0,table[23];
static uint64_t empty_result_resources=0;
static unsigned base_visits=0,resource_polls=0,outros=0;
static unsigned char* mem(uint64_t p){
 if(p==0x7000ccb3b0ull)return(unsigned char*)&frontholder;
 if(p==0x7000cca5d8ull)return(unsigned char*)&worldholder;
 if(p==0x7000ccb640ull)return(unsigned char*)&taskholder;
 if(p==0x7000d06360ull)return&legacy;
 if(p==0x70031cc1e8ull)return(unsigned char*)&delta;
 if(p==0x7003187f70ull)return(unsigned char*)&empty_result_resources;
 if(p>=0x7000ad4cb0ull&&p<0x7000ad4d30ull)return vtable+p-0x7000ad4cb0ull;
 if(p>=0x70007cccd4ull&&p<0x70007ccd30ull)return(unsigned char*)table+p-0x70007cccd4ull;
 if(p==0x7000719968ull||p==0x7000719714ull)return(unsigned char*)&one;
 if(p==0x700071a954ull||p==0x7000719c50ull)return(unsigned char*)&zero;
 if(p<65536||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}
 return(unsigned char*)(uintptr_t)p;
}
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
#define FN_ENTER(a) ((void)0)
static int catherine_high_refresh_active(){return high;}
static unsigned catherine_timing_tick(){return tick;}
#include "app_elapsed.h"
#include "native_colosseum_results_clock.h"
void rt_udf(Cpu*,uint64_t){abort();}
void f_700020a020(Cpu*);
void rt_dispatch(Cpu*c){assert(c->pc==0x700020a020ull);++base_visits;f_700020a020(c);}
/* STUBS */
/* RESOURCE */
/* ORIGINAL */
/* CANDIDATE */
static void reset(unsigned phase=4){
 memset(owner,0,sizeof owner);memset(frontend,0,sizeof frontend);memset(world,0,sizeof world);memset(stage,0,sizeof stage);memset(task,0,sizeof task);memset(app,0,sizeof app);memset(stack,0,sizeof stack);memset(vtable,0,sizeof vtable);
 high=false;tick=true;legacy=0;delta=0x3d088889;base_visits=resource_polls=outros=0;
 ST64((uintptr_t)owner,0x7000ad4cb0ull);ST32((uintptr_t)owner+0x1c,phase);ST32((uintptr_t)owner+0x20,1);ST64((uintptr_t)owner+0xb8e8,0x12345678);
 ST64((uintptr_t)frontend+0x6a28,(uintptr_t)owner);ST64((uintptr_t)world,0x7000ad96e0ull);ST64((uintptr_t)world+0x668,(uintptr_t)stage);ST64((uintptr_t)stage,0x7000ad96e0ull);ST32((uintptr_t)stage+0x18,501);ST32((uintptr_t)stage+0x1c,1);ST64((uintptr_t)task,0x7000ad96b8ull);ST32((uintptr_t)task+8,56);
 ST64((uintptr_t)vtable+0x58,0x700020a020ull);ST32((uintptr_t)app+0x64,0x3d088889);
 for(auto&v:table)v=uint32_t(0x7000205690ull-0x70007cccd4ull);
 table[3]=uint32_t(0x700020558cull-0x70007cccd4ull);table[4]=uint32_t(0x7000204c00ull-0x70007cccd4ull);table[5]=uint32_t(0x70002057a4ull-0x70007cccd4ull);table[20]=uint32_t(0x700020503cull-0x70007cccd4ull);table[21]=uint32_t(0x7000205694ull-0x70007cccd4ull);
}
static Cpu run(bool original){Cpu c={};c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=(uintptr_t)owner;rt_fpcr_sync(&c);(original?original_204890:candidate_204890)(&c);assert(c.sp==(uintptr_t)(stack+sizeof stack));return c;}
int main(){unsigned tests=0;
 /* Full callback and Cpu are unchanged on authored/fallback paths. */
 for(bool h:{false,true})for(bool l:{false,true})for(unsigned phase:{3u,4u,5u,20u}){
  reset(phase);high=h;legacy=l;auto a=run(true);std::array<unsigned char,sizeof owner>o;memcpy(o.data(),owner,sizeof owner);auto bv=base_visits,rp=resource_polls,ot=outros;
  reset(phase);high=h;legacy=l;auto b=run(false);assert(!memcmp(&a,&b,sizeof a));assert(!memcmp(o.data(),owner,sizeof owner));assert(bv==base_visits&&rp==resource_polls&&ot==outros);++tests;
 }
 /* Original float32 accumulation requires91 authored visits, at each rate. */
 for(unsigned ratio:{1u,2u,4u,8u})for(unsigned floor=1;floor<=11;++floor){
  reset();high=ratio>1;ST32((uintptr_t)stage+0x1c,floor);float step=1.f/(30.f*ratio);memcpy(&delta,&step,4);
  for(unsigned frame=1;frame<=91*ratio;++frame){tick=frame%ratio==0;auto before=LD32((uintptr_t)owner+0x2c);run(false);assert(base_visits==frame&&resource_polls==frame);if(!tick)assert(LD32((uintptr_t)owner+0x2c)==before);assert(LD32((uintptr_t)owner+0x1c)==(frame==91*ratio?5u:4u));}
  assert(outros==13);++tests;
 }
 /* Ready widget/scene handoffs do not advance on a held logical visit. */
 for(unsigned phase:{3u,5u,20u}){reset(phase);high=true;tick=false;ST32((uintptr_t)owner+0x20,0x80000001u);run(false);assert(LD32((uintptr_t)owner+0x1c)==phase);assert(base_visits==1&&resource_polls==1);tick=true;run(false);assert(LD32((uintptr_t)owner+0x1c)!=phase);++tests;}
 /* Typed owners, stage/floor, active tasks, named phases and fallback flags. */
 for(unsigned kind=0;kind<16;++kind){reset();high=true;switch(kind){case 0:break;case 1:high=false;break;case 2:legacy=1;break;case 3:ST64((uintptr_t)owner,0);break;case 4:ST64((uintptr_t)frontend+0x6a28,0);break;case 5:ST64((uintptr_t)world,0);break;case 6:ST64((uintptr_t)stage,0);break;case 7:ST32((uintptr_t)stage+0x18,301);break;case 8:ST32((uintptr_t)stage+0x1c,0);break;case 9:ST32((uintptr_t)stage+0x1c,12);break;case 10:ST64((uintptr_t)task,0);break;case 11:ST32((uintptr_t)task+8,33);break;case 12:ST32((uintptr_t)task+8,32);break;case 13:ST32((uintptr_t)owner+0x1c,6);break;case 14:ST32((uintptr_t)owner+0x1c,21);break;case 15:ST32((uintptr_t)owner+0x1c,22);break;}assert(catherine_colosseum_results_authored((uintptr_t)owner)==(kind==0));++tests;}
 printf("{\"passed\":true,\"actual_callback_cases\":%u,\"resource_services_per_render\":true,\"authored_wait_ticks\":91}\n",tests);
}
