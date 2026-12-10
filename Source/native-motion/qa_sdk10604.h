/* Build-only SDK10604 completed observer. Observation only, no native policy dependency. */
#ifndef CATHERINE_QA_SDK10604_H
#define CATHERINE_QA_SDK10604_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#ifndef SDKQA_READ
#include "C:/catherine/recomp/Source/platform/host_memory.h"
#define SDKQA_READ(a,p,n) catherine_host_read((const void*)(uintptr_t)(a),(p),(n))
#endif
#ifndef SDKQA_ENV
#define SDKQA_ENV() getenv("CATHERINE_QA_SDK10604")
#endif
#ifdef __cplusplus
extern "C" {
#endif
uint64_t catherine_announcement_frame_clock(void);
/* All scalar bit patterns remain opaque. No host floating point is executed. */
typedef struct {uint64_t actor,model,parent,controller,evaluator,resource,root,material,mesh,world,stage;} SdkQaIdentity;
typedef struct {
 uint64_t sequence,frame,caller,generation,call,allocation,command,payload;
 SdkQaIdentity identity;
 uint64_t destinations[4];
 uint32_t kind,dt_bits,fpcr,parent_flags,slot,size,flags,parts;
 unsigned char matrix[64],written[64],pre[1748],post[1748];
 unsigned char reserved[256];
} SdkQaRecord;
_Static_assert(sizeof(SdkQaRecord)==4096,"SDK QA4096 wire");
extern volatile uint64_t qa_sdk10604_epoch,qa_sdk10604_count,qa_sdk10604_faults;
extern SdkQaRecord qa_sdk10604_records[8192];

typedef struct {uint64_t sequence,frame,caller,arg0,arg1,bound_frame,generation,actor;uint32_t kind,reason,dt_bits,fpcr;unsigned char reserved[16];} SdkQaEntry;
_Static_assert(sizeof(SdkQaEntry)==96,"SDK ENTRY96");
extern volatile uint64_t qa_sdk10604_entry_epoch,qa_sdk10604_entry_count;
extern SdkQaEntry qa_sdk10604_entries[8192];
/* Diagnostic only: counters exact; last context per bounded host thread. */
typedef struct {uint64_t epoch,frame,thread_token,site,arg0,arg1,total,reserved;} SdkQaFaultContext;
_Static_assert(sizeof(SdkQaFaultContext)==64,"SDK fault context64");
extern volatile uint64_t qa_sdk10604_fault_sites[128],qa_sdk10604_fault_threads;
extern SdkQaFaultContext qa_sdk10604_fault_contexts[64];
extern volatile uint64_t qa_sdk10604_serial_waits,qa_sdk10604_serial_fatal;
/* Diagnostic only. Existing fault104 remains fatal to capture coverage. */
typedef struct {uint64_t sequence,frame,caller,src,dst,serial,generation;uint32_t validity,reason;unsigned char expected[64],source[64],destination[64];} SdkQaCopyFailure;
_Static_assert(sizeof(SdkQaCopyFailure)==256,"SDK copy failure256");
extern volatile uint64_t qa_sdk10604_copy_failure_epoch,qa_sdk10604_copy_failure_count;
extern SdkQaCopyFailure qa_sdk10604_copy_failures[32];


void sdkqa_entry(const Cpu*,unsigned,uint64_t,uint64_t,uint32_t);
void sdkqa_job_construct(const Cpu*,uint64_t);
void sdkqa_job_copy(const Cpu*,uint64_t,uint64_t);
void sdkqa_job_requeue(const Cpu*,uint64_t,uint64_t);
void sdkqa_barrier_copy(const Cpu*,uint64_t);
void sdkqa_deferred_begin(const Cpu*,uint64_t);
void sdkqa_deferred_material(const Cpu*,uint64_t,uint64_t,uint32_t);
void sdkqa_deferred_end(void);

void sdkqa_bind(const Cpu*,uint64_t);
void sdkqa_retire(uint64_t);
void sdkqa_update_begin(const Cpu*,uint64_t,uint64_t,uint32_t);
void sdkqa_update_end(const Cpu*);
void sdkqa_resource_operand(uint64_t,uint64_t,unsigned,uint32_t);
void sdkqa_material(const Cpu*,uint64_t,uint64_t);
void sdkqa_draw_begin(uint64_t);
void sdkqa_draw_end(void);
void sdkqa_alloc(uint64_t,uint32_t);
void sdkqa_uv_begin(uint64_t,uint32_t,uint64_t);
void sdkqa_command(const Cpu*,uint64_t,uint64_t);
void sdkqa_execute_begin(uint64_t,uint64_t);
void sdkqa_consume_begin(const Cpu*,uint32_t,uint64_t);
void sdkqa_uniform_part(unsigned,uint64_t,const void*);
void sdkqa_consume_end(void);
#ifdef __cplusplus
}
#endif
#ifdef CATHERINE_QA_SDK10604_IMPLEMENTATION
__attribute__((used)) volatile uint64_t qa_sdk10604_epoch=0,qa_sdk10604_count=0,qa_sdk10604_faults=0;
__attribute__((used)) SdkQaRecord qa_sdk10604_records[8192];
static void sdkqa_jobs_clear(void);
static void sdkqa_bind_entry(const Cpu*,uint64_t,uint32_t);
static unsigned sdkqa_lock_word;
static SdkQaIdentity sdkqa_bound;
static uint64_t sdkqa_generation,sdkqa_bound_frame,sdkqa_serial,sdkqa_allocation;
typedef struct {uint64_t base,size,serial,payload,generation;SdkQaIdentity identity;uint32_t slot;unsigned char matrix[64];} SdkQaCommand;
static SdkQaCommand sdkqa_commands[4096];
static _Thread_local SdkQaRecord sdkqa_update,sdkqa_consume;
static _Thread_local uint64_t sdkqa_execute_command;
static _Thread_local uint64_t sdkqa_uv;
static _Thread_local uint64_t sdkqa_draw,sdkqa_last_base,sdkqa_last_size,sdkqa_last_serial;
static int sdkqa_enabled(void){static unsigned state;unsigned v=__atomic_load_n(&state,__ATOMIC_ACQUIRE);if(!v){const char*p=SDKQA_ENV();unsigned expected=0,next=(p&&p[0]=='1'&&p[1]==0)?3:2;__atomic_compare_exchange_n(&state,&expected,next,0,__ATOMIC_RELEASE,__ATOMIC_RELAXED);v=__atomic_load_n(&state,__ATOMIC_ACQUIRE);}return v==3&&!__atomic_load_n(&qa_sdk10604_serial_fatal,__ATOMIC_ACQUIRE);}
__attribute__((used)) volatile uint64_t qa_sdk10604_fault_sites[128],qa_sdk10604_fault_threads;
__attribute__((used)) SdkQaFaultContext qa_sdk10604_fault_contexts[64];
static _Thread_local uint64_t sdkqa_fault_thread=UINT64_MAX;
static void sdkqa_fault(unsigned site,uint64_t a,uint64_t b){
 uint64_t total=__atomic_fetch_add(&qa_sdk10604_faults,1,__ATOMIC_RELAXED)+1;
 if(site<128)__atomic_fetch_add(&qa_sdk10604_fault_sites[site],1,__ATOMIC_RELAXED);
 if(sdkqa_fault_thread==UINT64_MAX)sdkqa_fault_thread=__atomic_fetch_add(&qa_sdk10604_fault_threads,1,__ATOMIC_RELAXED);
 if(sdkqa_fault_thread>=64)return;
 SdkQaFaultContext*r=&qa_sdk10604_fault_contexts[sdkqa_fault_thread];
 __atomic_fetch_add(&r->epoch,1,__ATOMIC_ACQ_REL);
 r->frame=catherine_announcement_frame_clock();r->thread_token=(uint64_t)(uintptr_t)&sdkqa_fault_thread;r->site=site;r->arg0=a;r->arg1=b;r->total=total;r->reserved=0;
 __atomic_fetch_add(&r->epoch,1,__ATOMIC_RELEASE);
}
/* Optional serialized diagnostic capture; production SDK math and default trylock are unchanged. */
__attribute__((used)) volatile uint64_t qa_sdk10604_serial_waits,qa_sdk10604_serial_fatal;
#ifndef SDKQA_SERIAL_ENV
#define SDKQA_SERIAL_ENV() getenv("CATHERINE_QA_SDK10604_SERIAL")
#endif
#ifndef SDKQA_SERIAL_TIMEOUT_MS
#define SDKQA_SERIAL_TIMEOUT_MS 250u
#endif
#ifdef _WIN32
#include <windows.h>
static uint64_t sdkqa_serial_now_ms(void){return GetTickCount64();}
static void sdkqa_serial_yield(void){SwitchToThread();}
#else
#include <time.h>
#include <sched.h>
static uint64_t sdkqa_serial_now_ms(void){struct timespec t;
#ifdef CLOCK_MONOTONIC
 if(clock_gettime(CLOCK_MONOTONIC,&t))return UINT64_MAX;
#else
 if(timespec_get(&t,TIME_UTC)!=TIME_UTC)return UINT64_MAX;
#endif
 return (uint64_t)t.tv_sec*1000u+(uint64_t)t.tv_nsec/1000000u;
}
static void sdkqa_serial_yield(void){sched_yield();}
#endif
#ifndef SDKQA_SERIAL_NOW_MS
#define SDKQA_SERIAL_NOW_MS() sdkqa_serial_now_ms()
#endif
#ifndef SDKQA_SERIAL_YIELD
#define SDKQA_SERIAL_YIELD() sdkqa_serial_yield()
#endif
static int sdkqa_serial_enabled(void){
 if(!sdkqa_enabled())return 0;
 static unsigned state;unsigned v=__atomic_load_n(&state,__ATOMIC_ACQUIRE);
 if(!v){const char*p=SDKQA_SERIAL_ENV();unsigned expected=0,next=(p&&p[0]=='1'&&p[1]==0)?3:2;__atomic_compare_exchange_n(&state,&expected,next,0,__ATOMIC_RELEASE,__ATOMIC_RELAXED);v=__atomic_load_n(&state,__ATOMIC_ACQUIRE);}
 return v==3;
}
static int sdkqa_lock_at(unsigned site,uint64_t a,uint64_t b){
 if(!sdkqa_enabled())return 0;
 if(!__atomic_exchange_n(&sdkqa_lock_word,1,__ATOMIC_ACQUIRE))return 1;
 if(!sdkqa_serial_enabled()){sdkqa_fault(site,a,b);return 0;}
 __atomic_fetch_add(&qa_sdk10604_serial_waits,1,__ATOMIC_RELAXED);
 uint64_t begin=SDKQA_SERIAL_NOW_MS(),last=begin;
 if(begin==UINT64_MAX){sdkqa_fault(120,a,b);__atomic_store_n(&qa_sdk10604_serial_fatal,1,__ATOMIC_RELEASE);return 0;}
 for(;;){
  if(__atomic_load_n(&qa_sdk10604_serial_fatal,__ATOMIC_ACQUIRE))return 0;
  uint64_t now=SDKQA_SERIAL_NOW_MS();
  if(now==UINT64_MAX||now<last||now-begin>=SDKQA_SERIAL_TIMEOUT_MS){
   sdkqa_fault(120,a,b);__atomic_store_n(&qa_sdk10604_serial_fatal,1,__ATOMIC_RELEASE);return 0;
  }
  last=now;
  if(!__atomic_load_n(&sdkqa_lock_word,__ATOMIC_RELAXED)&&!__atomic_exchange_n(&sdkqa_lock_word,1,__ATOMIC_ACQUIRE)){
   uint64_t acquired=SDKQA_SERIAL_NOW_MS();
   if(acquired==UINT64_MAX||acquired<last||acquired-begin>=SDKQA_SERIAL_TIMEOUT_MS){
    sdkqa_fault(120,a,b);__atomic_store_n(&qa_sdk10604_serial_fatal,1,__ATOMIC_RELEASE);__atomic_store_n(&sdkqa_lock_word,0,__ATOMIC_RELEASE);return 0;
   }
   return 1;
  }
  SDKQA_SERIAL_YIELD();
 }
}
static void sdkqa_unlock(void){__atomic_store_n(&sdkqa_lock_word,0,__ATOMIC_RELEASE);}
static int sdkqa_read(uint64_t p,void*out,size_t n){return p>=0x10000 && p<=0x7fffffffffffULL-n && SDKQA_READ(p,out,n);}
static uint64_t sdkqa_q(uint64_t p){uint64_t v=0;sdkqa_read(p,&v,8);return v;}
static uint32_t sdkqa_u(uint64_t p){uint32_t v=0;sdkqa_read(p,&v,4);return v;}
static int sdkqa_vec(uint64_t v,unsigned minimum,unsigned bound,uint64_t*buf){uint32_t h[4];uint64_t b;if(!sdkqa_read(v,h,16)||h[1]!=8||h[2]<minimum||h[2]>h[0]||h[0]>bound||!sdkqa_read(v+16,&b,8)||!b)return 0;*buf=b;return 1;}
static int sdkqa_identity(uint64_t actor,SdkQaIdentity*out){
 SdkQaIdentity a={0};uint64_t holder,vt,buf;uint32_t floor[2];unsigned char mode;
 /* Never touch actor+20 on the wrong type, nor world+668 on the wrong world. */
 if(sdkqa_q(actor)!=0x7000ac2738ULL)return 0;
 holder=sdkqa_q(0x7000cca5d8ULL);a.world=sdkqa_q(holder);vt=sdkqa_q(0x7000ccb650ULL)+16;
 if(!a.world||sdkqa_q(a.world)!=vt)return 0;a.stage=sdkqa_q(a.world+0x668);
 if(!a.stage||sdkqa_q(a.stage)!=vt||!sdkqa_read(a.stage+0x18,floor,8)||floor[0]!=6||floor[1]!=4||!sdkqa_read(a.stage+0x28,&mode,1)||mode)return 0;
 a.actor=actor;a.model=sdkqa_q(actor+0x20);if(!a.model)return 0;
 a.parent=sdkqa_q(a.model+0x468);if(!a.parent||sdkqa_u(a.parent)!=2)return 0;
 a.root=sdkqa_q(a.parent+0x28);if(!a.root||sdkqa_u(a.root)!=3)return 0;
 a.controller=sdkqa_q(a.parent+0x70);if(!a.controller)return 0;a.evaluator=sdkqa_q(a.controller+8);if(!a.evaluator)return 0;
 a.resource=sdkqa_q(a.parent+0x110);if(!a.resource)return 0;
 if(!sdkqa_vec(sdkqa_q(a.parent+0x40),5,128,&buf))return 0;a.material=sdkqa_q(buf+32);if(!a.material)return 0;
 if(!sdkqa_vec(sdkqa_q(a.parent+0x38),30,2048,&buf))return 0;a.mesh=sdkqa_q(buf+29*8);
 if(!a.mesh||sdkqa_u(a.mesh)!=4||sdkqa_q(a.mesh+0x60)!=a.material)return 0;
 *out=a;return 1;
}
static int sdkqa_current(SdkQaIdentity*out){uint64_t frame=catherine_announcement_frame_clock();SdkQaIdentity a;
 if(!sdkqa_bound.actor||frame>>32!=sdkqa_bound_frame>>32||!sdkqa_identity(sdkqa_bound.actor,&a)||memcmp(&a,&sdkqa_bound,sizeof a))return 0;*out=a;return 1;}
static void sdkqa_emit(SdkQaRecord*r){uint64_t n=__atomic_load_n(&qa_sdk10604_count,__ATOMIC_RELAXED);r->sequence=n+1;__atomic_fetch_add(&qa_sdk10604_epoch,1,__ATOMIC_ACQ_REL);qa_sdk10604_records[n%8192]=*r;__atomic_store_n(&qa_sdk10604_count,n+1,__ATOMIC_RELAXED);__atomic_fetch_add(&qa_sdk10604_epoch,1,__ATOMIC_RELEASE);}
static void sdkqa_clear(void){memset(&sdkqa_bound,0,sizeof sdkqa_bound);memset(sdkqa_commands,0,sizeof sdkqa_commands);++sdkqa_generation;sdkqa_jobs_clear();}
void sdkqa_bind(const Cpu*c,uint64_t actor){if(!sdkqa_enabled())return;SdkQaIdentity a;if(!sdkqa_lock_at(1,actor,0))return;
 if(!sdkqa_identity(actor,&a)){sdkqa_bind_entry(c,actor,0);/* Other actors do not erase the selected owner's current binding. */sdkqa_unlock();return;}
 if(memcmp(&a,&sdkqa_bound,sizeof a)){sdkqa_clear();sdkqa_bound=a;}sdkqa_bound_frame=catherine_announcement_frame_clock();sdkqa_bind_entry(c,actor,1);sdkqa_unlock();(void)c;}
void sdkqa_retire(uint64_t parent){if(!sdkqa_enabled())return;if(!sdkqa_lock_at(2,parent,0))return;if(parent==sdkqa_bound.parent)sdkqa_clear();sdkqa_unlock();}
void sdkqa_update_begin(const Cpu*c,uint64_t parent,uint64_t controller,uint32_t dt){if(!sdkqa_enabled())return;memset(&sdkqa_update,0,sizeof sdkqa_update);if(!sdkqa_lock_at(3,parent,controller))return;SdkQaIdentity a;
 if(sdkqa_current(&a)&&a.parent==parent&&a.controller==controller){SdkQaRecord r={0};r.kind=1;r.size=1;r.identity=a;r.frame=catherine_announcement_frame_clock();r.generation=sdkqa_generation;r.call=++sdkqa_serial;r.dt_bits=dt;r.fpcr=(uint32_t)c->fpcr;r.parent_flags=sdkqa_u(parent+0x20);r.caller=0x70002e451cULL;
 if(sdkqa_read(controller,r.pre,0x2d0)&&sdkqa_read(a.evaluator,r.pre+0x2d0,0x404))sdkqa_update=r;else sdkqa_fault(97,0,0);}sdkqa_unlock();}

/* Kind1 reserved256: 32 Epre resource indices x {valid:u8, flags:u8, zero:u16, duration:u32}.
   Every value comes from an ORIGINAL load; no observer resource dereference. */
void sdkqa_resource_operand(uint64_t slot,uint64_t resource,unsigned part,uint32_t bits){
 if(!sdkqa_enabled()||sdkqa_update.kind!=1)return;
 uint64_t evaluator=sdkqa_update.identity.evaluator,delta=slot-evaluator;
 unsigned bad=(slot<evaluator||delta>=0x400u||(delta&31u)||(part!=1u&&part!=2u));
 uint64_t expected=0;unsigned char *entry=0;
 if(!bad){bad=1;for(unsigned i=0;i<32;++i){memcpy(&expected,sdkqa_update.pre+0x2d0+i*32u+8,8);if(resource&&expected==resource){entry=sdkqa_update.reserved+i*8u;bad=0;break;}}}
 if(!bad&&part==1u){bad=bits>255u||((entry[0]&1u)&&entry[1]!=(unsigned char)bits);if(!bad){entry[0]|=1u;entry[1]=(unsigned char)bits;}}
 else if(!bad){uint32_t old=0;memcpy(&old,entry+4,4);bad=!(entry[0]&1u)||!(entry[1]&2u)||((entry[0]&2u)&&old!=bits);if(!bad){entry[0]|=2u;memcpy(entry+4,&bits,4);}}
 if(bad&&sdkqa_lock_at(21,slot,resource)){sdkqa_fault(122,slot,resource);sdkqa_unlock();}
}

void sdkqa_update_end(const Cpu*c){if(!sdkqa_enabled()||!sdkqa_update.kind)return;if(!sdkqa_lock_at(4,0,0))return;SdkQaIdentity a;
 if(sdkqa_current(&a)&&!memcmp(&a,&sdkqa_update.identity,sizeof a)&&sdkqa_update.generation==sdkqa_generation&&sdkqa_read(a.controller,sdkqa_update.post,0x2d0)&&sdkqa_read(a.evaluator,sdkqa_update.post+0x2d0,0x404)){sdkqa_update.flags=1;sdkqa_emit(&sdkqa_update);}else sdkqa_fault(98,0,0);sdkqa_update.kind=0;sdkqa_unlock();(void)c;}
void sdkqa_material(const Cpu*c,uint64_t parent,uint64_t evaluator){if(!sdkqa_enabled())return;if(!sdkqa_lock_at(5,parent,evaluator))return;SdkQaIdentity a;
 if(sdkqa_current(&a)&&a.parent==parent&&a.evaluator==evaluator){SdkQaRecord r={0};r.kind=2;r.identity=a;r.frame=catherine_announcement_frame_clock();r.generation=sdkqa_generation;r.call=sdkqa_update.call;r.fpcr=(uint32_t)c->fpcr;
 uint64_t uv=sdkqa_q(a.material+0x58);if(uv&&sdkqa_read(uv,r.matrix,64)&&sdkqa_read(a.controller,r.post,0x2d0)&&sdkqa_read(evaluator,r.post+0x2d0,0x404)){r.payload=uv;r.flags=1;sdkqa_emit(&r);}else sdkqa_fault(99,0,0);}sdkqa_unlock();}
void sdkqa_draw_begin(uint64_t material){if(!sdkqa_enabled())return;sdkqa_draw=0;if(!sdkqa_lock_at(6,material,0))return;SdkQaIdentity a;
 if(sdkqa_current(&a)&&a.material==material)sdkqa_draw=material;sdkqa_unlock();}
void sdkqa_draw_end(void){if(!sdkqa_enabled())return;sdkqa_draw=0;sdkqa_uv=0;}
static int sdkqa_overlap(uint64_t a,uint64_t n,uint64_t b,uint64_t m){return n&&m&&a<b+m&&b<a+n;}
void sdkqa_alloc(uint64_t base,uint32_t size){if(!sdkqa_enabled())return;sdkqa_last_base=0;if(!sdkqa_lock_at(7,base,size))return;
 if(base>=0x10000&&size&&base<=0x7fffffffffffULL-size){uint64_t serial=++sdkqa_allocation;
 for(unsigned i=0;i<4096;++i)if(sdkqa_commands[i].base&&(sdkqa_overlap(base,size,sdkqa_commands[i].base,sdkqa_commands[i].size)||sdkqa_overlap(base,size,sdkqa_commands[i].payload,68)))memset(&sdkqa_commands[i],0,sizeof sdkqa_commands[i]);
 sdkqa_last_base=base;sdkqa_last_size=size;sdkqa_last_serial=serial;}sdkqa_unlock();}
void sdkqa_uv_begin(uint64_t matrix,uint32_t slot,uint64_t caller){if(!sdkqa_enabled())return;sdkqa_uv=0;if(!sdkqa_draw||slot||caller!=0x70002e1428ULL)return;if(!sdkqa_lock_at(8,matrix,slot))return;SdkQaIdentity a;
 if(sdkqa_current(&a)&&a.material==sdkqa_draw&&sdkqa_q(a.material+0x58)==matrix)sdkqa_uv=matrix;sdkqa_unlock();}
void sdkqa_command(const Cpu*c,uint64_t command,uint64_t caller){if(!sdkqa_enabled()||!sdkqa_draw||!sdkqa_uv||(caller!=0x70002eab88ULL&&caller!=0x70002e1428ULL))return;if(!sdkqa_lock_at(9,command,caller))return;SdkQaIdentity a;SdkQaCommand t={0};uint64_t callback,payload;uint32_t slot;
 if(!sdkqa_current(&a)||a.material!=sdkqa_draw||command!=sdkqa_last_base||(sdkqa_last_size!=0x90&&sdkqa_last_size!=0x40))goto done;
 callback=sdkqa_q(command+0x18);if(callback!=0x70002eabf0ULL)goto done;payload=sdkqa_q(command+8);if(!payload||!sdkqa_read(payload+64,&slot,4)||slot!=0)goto done;
 if(sdkqa_last_size==0x90){if(payload!=command+0x40)goto fault;}
 else {unsigned found=0;for(unsigned i=0;i<4096;++i)if(sdkqa_commands[i].base&&sdkqa_commands[i].payload==payload&&sdkqa_commands[i].size==0x90&&sdkqa_commands[i].generation==sdkqa_generation)++found;if(found!=1)goto fault;}
 if(!sdkqa_read(payload,t.matrix,64))goto fault;
 t.base=command;t.size=sdkqa_last_size;t.serial=sdkqa_last_serial;t.payload=payload;t.generation=sdkqa_generation;t.identity=a;t.slot=slot;
 for(unsigned i=0;i<4096;++i)if(!sdkqa_commands[i].base){sdkqa_commands[i]=t;SdkQaRecord r={0};r.kind=3;r.fpcr=(uint32_t)c->fpcr;r.identity=a;r.frame=catherine_announcement_frame_clock();r.generation=sdkqa_generation;r.allocation=t.serial;r.command=command;r.payload=payload;r.slot=slot;r.size=(uint32_t)t.size;r.caller=0x70002e1428ULL;memcpy(r.matrix,t.matrix,64);r.flags=1;sdkqa_emit(&r);goto done;}
 fault:sdkqa_fault(100,0,0);
 done:sdkqa_unlock();}
void sdkqa_execute_begin(uint64_t command,uint64_t payload){if(!sdkqa_enabled())return;sdkqa_execute_command=0;if(!sdkqa_lock_at(10,command,payload))return;
 for(unsigned i=0;i<4096;++i){SdkQaCommand*t=&sdkqa_commands[i];if(t->base==command&&t->payload==payload&&t->generation==sdkqa_generation){if(sdkqa_q(command+8)==payload&&sdkqa_q(command+0x18)==0x70002eabf0ULL)sdkqa_execute_command=command;break;}}sdkqa_unlock();}
void sdkqa_consume_begin(const Cpu*c,uint32_t slot,uint64_t payload){if(!sdkqa_enabled())return;memset(&sdkqa_consume,0,sizeof sdkqa_consume);if(!sdkqa_lock_at(11,slot,payload))return;SdkQaIdentity a;
 if(slot==0&&sdkqa_execute_command&&sdkqa_current(&a)){SdkQaCommand*chosen=0;for(unsigned i=0;i<4096;++i){SdkQaCommand*t=&sdkqa_commands[i];if(t->base==sdkqa_execute_command&&t->payload==payload&&t->slot==slot&&t->generation==sdkqa_generation)chosen=t;}
 if(chosen){sdkqa_consume.kind=4;sdkqa_consume.identity=a;sdkqa_consume.frame=catherine_announcement_frame_clock();sdkqa_consume.generation=sdkqa_generation;sdkqa_consume.allocation=chosen->serial;sdkqa_consume.command=chosen->base;sdkqa_consume.payload=payload;sdkqa_consume.slot=slot;sdkqa_consume.caller=c->x[30];sdkqa_consume.fpcr=(uint32_t)c->fpcr;memcpy(sdkqa_consume.matrix,chosen->matrix,64);}}
 sdkqa_unlock();}
void sdkqa_uniform_part(unsigned index,uint64_t destination,const void*value){if(!sdkqa_enabled()||!sdkqa_consume.kind)return;if(index>=4||sdkqa_consume.parts&(1u<<index)){sdkqa_fault(101,0,0);sdkqa_consume.kind=0;return;}sdkqa_consume.destinations[index]=destination;memcpy(sdkqa_consume.written+16*index,value,16);sdkqa_consume.parts|=1u<<index;}
void sdkqa_consume_end(void){if(!sdkqa_enabled()||!sdkqa_consume.kind)return;if(!sdkqa_lock_at(12,0,0))return;SdkQaIdentity a;
 if(sdkqa_consume.parts==15&&sdkqa_current(&a)&&!memcmp(&a,&sdkqa_consume.identity,sizeof a)&&sdkqa_generation==sdkqa_consume.generation){sdkqa_consume.flags=memcmp(sdkqa_consume.matrix,sdkqa_consume.written,64)?2:1;sdkqa_emit(&sdkqa_consume);}else sdkqa_fault(102,0,0);sdkqa_consume.kind=0;sdkqa_execute_command=0;sdkqa_unlock();}

__attribute__((used)) volatile uint64_t qa_sdk10604_entry_epoch=0,qa_sdk10604_entry_count=0;
__attribute__((used)) SdkQaEntry qa_sdk10604_entries[8192];
typedef struct {uint64_t base,serial,generation,created,copied;SdkQaIdentity identity;uint32_t dt,requeues;unsigned char data[64];} SdkQaJob;
static SdkQaJob sdkqa_jobs[4096];static uint64_t sdkqa_job_serial;
static _Thread_local SdkQaJob sdkqa_job_active;static _Thread_local SdkQaRecord sdkqa_deferred_snapshot;static _Thread_local uint64_t sdkqa_deferred_entry_frame;
static void sdkqa_jobs_clear(void){memset(sdkqa_jobs,0,sizeof sdkqa_jobs);}
__attribute__((used)) volatile uint64_t qa_sdk10604_copy_failure_epoch,qa_sdk10604_copy_failure_count;
__attribute__((used)) SdkQaCopyFailure qa_sdk10604_copy_failures[32];
static void sdkqa_copy_failure(const Cpu*c,uint64_t dst,uint64_t src,const SdkQaJob*t,const unsigned char*a,const unsigned char*b,unsigned validity,unsigned reason){
 SdkQaCopyFailure r={0};r.sequence=qa_sdk10604_copy_failure_count+1;r.frame=catherine_announcement_frame_clock();r.caller=c->x[30];r.src=src;r.dst=dst;r.serial=t->serial;r.generation=t->generation;r.validity=validity;r.reason=reason;
 memcpy(r.expected,t->data,64);if(validity&1)memcpy(r.source,a,64);if(validity&2)memcpy(r.destination,b,64);
 __atomic_fetch_add(&qa_sdk10604_copy_failure_epoch,1,__ATOMIC_ACQ_REL);qa_sdk10604_copy_failures[(r.sequence-1)%32]=r;__atomic_store_n(&qa_sdk10604_copy_failure_count,r.sequence,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_sdk10604_copy_failure_epoch,1,__ATOMIC_RELEASE);
}

static void sdkqa_diag_locked(const Cpu*c,unsigned kind,unsigned reason,uint64_t arg0,uint64_t arg1,uint32_t dt){SdkQaEntry r={0};uint64_t n=__atomic_load_n(&qa_sdk10604_entry_count,__ATOMIC_RELAXED);r.sequence=n+1;r.frame=catherine_announcement_frame_clock();r.caller=c->x[30];r.arg0=arg0;r.arg1=arg1;r.bound_frame=sdkqa_bound_frame;r.generation=sdkqa_generation;r.actor=sdkqa_bound.actor;r.kind=kind;r.reason=reason;r.dt_bits=dt;r.fpcr=(uint32_t)c->fpcr;__atomic_fetch_add(&qa_sdk10604_entry_epoch,1,__ATOMIC_ACQ_REL);qa_sdk10604_entries[n%8192]=r;__atomic_store_n(&qa_sdk10604_entry_count,n+1,__ATOMIC_RELAXED);__atomic_fetch_add(&qa_sdk10604_entry_epoch,1,__ATOMIC_RELEASE);}
/* ENTRY reasons describe HOST cache freshness only; reason2 is not typed admission. No guest read. */
void sdkqa_entry(const Cpu*c,unsigned kind,uint64_t a,uint64_t b,uint32_t dt){if(!sdkqa_enabled())return;if(!sdkqa_lock_at(13,kind,a))return;uint64_t f=catherine_announcement_frame_clock();unsigned reason=!sdkqa_bound.actor?0:((f>>32)!=(sdkqa_bound_frame>>32)?1:2);sdkqa_diag_locked(c,kind,reason,a,b,dt);sdkqa_unlock();}
static void sdkqa_bind_entry(const Cpu*c,uint64_t actor,uint32_t accepted){sdkqa_diag_locked(c,3,accepted,actor,0,0);}
static SdkQaJob*sdkqa_job_find(uint64_t base){for(unsigned i=0;i<4096;++i)if(sdkqa_jobs[i].base==base&&sdkqa_jobs[i].generation==sdkqa_generation)return &sdkqa_jobs[i];return 0;}
static void sdkqa_job_invalidate(uint64_t base){for(unsigned i=0;i<4096;++i)if(sdkqa_jobs[i].base&&sdkqa_overlap(base,64,sdkqa_jobs[i].base,64))sdkqa_jobs[i].base=0;}
static void sdkqa_job_store(const SdkQaJob*tag){for(unsigned i=0;i<4096;++i)if(!sdkqa_jobs[i].base){sdkqa_jobs[i]=*tag;return;}sdkqa_fault(103,0,0);}
void sdkqa_job_construct(const Cpu*c,uint64_t base){if(!sdkqa_enabled()||c->x[30]!=0x70002e45bcULL)return;if(!sdkqa_lock_at(14,base,0))return;SdkQaIdentity a;SdkQaJob t={0};sdkqa_job_invalidate(base);if(sdkqa_current(&a)&&sdkqa_read(base,t.data,64)){uint64_t fn,p;memcpy(&fn,t.data,8);memcpy(&p,t.data+8,8);if(fn==0x7000328dc0ULL&&p==a.parent){t.base=base;t.serial=++sdkqa_job_serial;t.generation=sdkqa_generation;t.identity=a;t.created=t.copied=catherine_announcement_frame_clock();memcpy(&t.dt,t.data+16,4);sdkqa_job_store(&t);}}sdkqa_unlock();(void)c;}
/* Called AFTER actual queue/worker copies. Unknown source still invalidates overwritten destination, without reads. */
void sdkqa_job_copy(const Cpu*c,uint64_t dst,uint64_t src){if(!sdkqa_enabled())return;if(!sdkqa_lock_at(15,dst,src))return;SdkQaJob*t=sdkqa_job_find(src),copy={0};if(t)copy=*t;sdkqa_job_invalidate(dst);if(copy.base){unsigned char a[64],b[64];unsigned validity=0,reason=0;if(sdkqa_read(src,a,64)){validity=1;if(sdkqa_read(dst,b,64)){validity=3;if(memcmp(a,b,64))reason=3;else if(memcmp(a,copy.data,56))reason=4;}else reason=2;}else reason=1;if(!reason){copy.base=dst;copy.copied=catherine_announcement_frame_clock();memcpy(copy.data,b,64);sdkqa_job_store(&copy);}else{sdkqa_copy_failure(c,dst,src,&copy,a,b,validity,reason);sdkqa_fault(104,0,0);}}sdkqa_unlock();(void)c;}
/* Source2fd840 always writes its own non-SDK barrier function to this slot. */
void sdkqa_barrier_copy(const Cpu*c,uint64_t dst){if(!sdkqa_enabled()||(c->x[30]!=0x70002fd8dcULL&&c->x[30]!=0x70002fd5f4ULL))return;if(!sdkqa_lock_at(20,dst,0))return;sdkqa_job_invalidate(dst);sdkqa_unlock();}
void sdkqa_job_requeue(const Cpu*c,uint64_t dst,uint64_t payload){if(!sdkqa_enabled())return;if(!sdkqa_lock_at(16,dst,payload))return;SdkQaJob*t=sdkqa_job_find(payload-8),copy={0};if(t)copy=*t;sdkqa_job_invalidate(dst);if(copy.base){unsigned char b[64];if(sdkqa_read(dst,b,64)&&!memcmp(b,copy.data,56)){copy.base=dst;copy.copied=catherine_announcement_frame_clock();++copy.requeues;memcpy(copy.data,b,64);sdkqa_job_store(&copy);}else sdkqa_fault(105,0,0);}sdkqa_unlock();(void)c;}
void sdkqa_deferred_begin(const Cpu*c,uint64_t payload){if(!sdkqa_enabled())return;memset(&sdkqa_job_active,0,sizeof sdkqa_job_active);sdkqa_entry(c,2,payload,0,0);if(!sdkqa_lock_at(17,payload,0))return;SdkQaIdentity a;SdkQaJob*t=sdkqa_job_find(payload-8);unsigned char b[56];if(t&&sdkqa_current(&a)&&!memcmp(&a,&t->identity,sizeof a)&&sdkqa_read(payload,b,56)&&!memcmp(b,t->data+8,48)){sdkqa_job_active=*t;memcpy(sdkqa_job_active.data+8,b,56);sdkqa_deferred_entry_frame=catherine_announcement_frame_clock();memset(&sdkqa_deferred_snapshot,0,sizeof sdkqa_deferred_snapshot);if(!sdkqa_read(a.controller,sdkqa_deferred_snapshot.pre,0x2d0)||!sdkqa_read(a.evaluator,sdkqa_deferred_snapshot.pre+0x2d0,0x404)){memset(&sdkqa_job_active,0,sizeof sdkqa_job_active);sdkqa_fault(106,0,0);}}sdkqa_unlock();}
void sdkqa_deferred_material(const Cpu*c,uint64_t parent,uint64_t evaluator,uint32_t dt){if(!sdkqa_enabled()||!sdkqa_job_active.base)return;if(!sdkqa_lock_at(18,parent,evaluator))return;SdkQaIdentity a;SdkQaJob*t=&sdkqa_job_active;
 if(sdkqa_current(&a)&&a.parent==parent&&a.evaluator==evaluator&&t->generation==sdkqa_generation&&!memcmp(&a,&t->identity,sizeof a)&&dt==t->dt&&(catherine_announcement_frame_clock()>>32)==(sdkqa_deferred_entry_frame>>32)){SdkQaRecord r=sdkqa_deferred_snapshot;r.kind=5;r.frame=catherine_announcement_frame_clock();r.caller=0x7000328ea8ULL;r.identity=a;r.generation=sdkqa_generation;r.call=++sdkqa_serial;r.allocation=t->serial;r.payload=t->base+8;r.dt_bits=t->dt;r.fpcr=c->fpcr;r.flags=1;uint64_t meta[5]={t->created,t->copied,r.frame,t->base,t->requeues};memcpy(r.reserved,meta,sizeof meta);memcpy(r.reserved+40,t->data,64);memcpy(r.reserved+104,&sdkqa_deferred_entry_frame,8);if(sdkqa_read(a.controller,r.post,0x2d0)&&sdkqa_read(a.evaluator,r.post+0x2d0,0x404)&&sdkqa_read(a.material+0xf0,r.matrix,64))sdkqa_emit(&r);else sdkqa_fault(107,0,0);}else sdkqa_fault(108,0,0);sdkqa_unlock();}
void sdkqa_deferred_end(void){if(!sdkqa_enabled())return;if(!sdkqa_lock_at(19,0,0))return;if(sdkqa_job_active.base){SdkQaJob*t=sdkqa_job_find(sdkqa_job_active.base);if(t)t->base=0;}memset(&sdkqa_job_active,0,sizeof sdkqa_job_active);sdkqa_unlock();}

#endif
#endif
