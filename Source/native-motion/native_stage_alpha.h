#pragma once
#include "cpu.h"
#include <stdint.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
uint64_t catherine_announcement_frame_clock(void);
float catherine_timing_progress(void);
int catherine_high_refresh_active(void);
int catherine_native_presentation_enabled(void);
typedef struct {uint64_t frame,serial;uint32_t age,progress_bits,native_argument,qualified,applied,reason;} CatherineNativeAlphaDecision;
void catherine_native_stage_alpha_reset(void);
void catherine_native_stage_alpha_begin(const Cpu*,uint64_t,uint64_t,uint32_t,unsigned);
void catherine_native_stage_alpha_end(void);
void catherine_native_stage_alpha_alloc(uint64_t,uint64_t);
void catherine_native_stage_alpha_tag(uint64_t,uint64_t,uint64_t);
uint32_t catherine_native_stage_alpha_bits(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t,CatherineNativeAlphaDecision*);
#ifdef CATHERINE_NATIVE_STAGE_ALPHA_IMPLEMENTATION
#include "simd.h"
/* Current producer parameters and allocation identities only. No rendered values. */
typedef struct {uint64_t frame,generation,serial,world,stage,task,counter,fpcr;uint32_t age,stage_id,argument;} CatherineNativeAlphaContext;
typedef struct {CatherineNativeAlphaContext c;uint64_t batch,quad,allocation,vertices[4];} CatherineNativeAlphaTag;
static struct {uint64_t frame,generation,serial,allocation,last_batch,last_quad,last_allocation;unsigned active,blocked,count;CatherineNativeAlphaContext c;CatherineNativeAlphaTag tags[32];} catherine_native_alpha;
static uint64_t catherine_native_alpha_sync(void){
 const uint64_t frame=catherine_announcement_frame_clock();
 if(frame!=catherine_native_alpha.frame){catherine_native_alpha.frame=frame;catherine_native_alpha.active=0;catherine_native_alpha.blocked=0;catherine_native_alpha.count=0;catherine_native_alpha.last_allocation=0;memset(catherine_native_alpha.tags,0,sizeof catherine_native_alpha.tags);}
 return frame;
}
void catherine_native_stage_alpha_reset(void){
 ++catherine_native_alpha.generation;if(!catherine_native_alpha.generation)++catherine_native_alpha.generation;
 catherine_native_alpha.active=0;catherine_native_alpha.blocked=0;catherine_native_alpha.count=0;catherine_native_alpha.last_allocation=0;memset(catherine_native_alpha.tags,0,sizeof catherine_native_alpha.tags);
}
static int catherine_native_alpha_roots(uint64_t*w,uint64_t*s,uint64_t*t){
 const uint64_t wh=LD64(0x7000cca5d8ull),world=wh?LD64(wh):0;if(!world)return 0;
 const uint64_t type=LD64(0x7000ccb650ull)+0x10;
 if(LD64(world)!=type)return 0; /* WORLD_TYPE_FENCE */
 const uint64_t stage=LD64(world+0x668);if(!stage)return 0;
 if(LD64(stage)!=type)return 0; /* STAGE_TYPE_FENCE */
 const uint64_t th=LD64(0x7000ccb640ull),task=th?LD64(th):0;if(!task)return 0;
 if(LD64(task)!=LD64(0x7000ccb638ull)+0x10)return 0; /* TASK_TYPE_FENCE */
 *w=world;*s=stage;*t=task;return 1;
}
static int catherine_native_alpha_live(const CatherineNativeAlphaContext*c){
 if(c->frame!=catherine_announcement_frame_clock()||c->generation!=catherine_native_alpha.generation)return 0;
 uint64_t w,s,t;if(!catherine_native_alpha_roots(&w,&s,&t))return 0;
 const uint64_t counter=LD64(0x7000cc9900ull);
 return w==c->world&&s==c->stage&&t==c->task&&counter==c->counter&&counter&&LD32(counter)==c->age&&
 LD32(t+8)==10&&LD32(s+0x18)==c->stage_id&&LD8(s+0x28)==0&&LD32(s+0x494)==0;
}
static int catherine_native_alpha_clock(uint64_t frame){
 const uint32_t dt=(uint32_t)frame;
 return(frame>>32)&&dt<=0x3dcccccdu; /* +0 and positive finite <=.1; rejects sign bit */
}
void catherine_native_stage_alpha_begin(const Cpu*c,uint64_t caller,uint64_t counter,uint32_t argument,unsigned ordinary){
 const uint64_t frame=catherine_native_alpha_sync();
 if(catherine_native_alpha.active){catherine_native_alpha.blocked=1;catherine_native_alpha.count=0;memset(catherine_native_alpha.tags,0,sizeof catherine_native_alpha.tags);catherine_native_alpha.active=0;return;}
 if(catherine_native_alpha.blocked||caller!=0x70002219c4ull||!ordinary||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u))return;
 if((LD8(0x7000d06360ull)&1u)||!catherine_native_alpha_clock(frame)||argument>255)return;
 const uint32_t age=counter?LD32(counter):0;if((uint32_t)(age-1u)>=19u)return; /* age0 and20 original */
 uint64_t w,s,t;if(!catherine_native_alpha_roots(&w,&s,&t))return;
 const uint32_t id=LD32(s+0x18);if((uint32_t)(id-1u)>=10u)return;
 CatherineNativeAlphaContext ctx={0};ctx.frame=frame;ctx.generation=catherine_native_alpha.generation;ctx.world=w;ctx.stage=s;ctx.task=t;ctx.counter=counter;ctx.fpcr=c->fpcr;ctx.age=age;ctx.stage_id=id;ctx.argument=argument;
 if(!catherine_native_alpha_live(&ctx))return;
 ctx.serial=++catherine_native_alpha.serial;if(!ctx.serial)ctx.serial=++catherine_native_alpha.serial;
 catherine_native_alpha.last_allocation=0;catherine_native_alpha.c=ctx;catherine_native_alpha.active=1;
}
void catherine_native_stage_alpha_end(void){catherine_native_alpha_sync();catherine_native_alpha.active=0;}
void catherine_native_stage_alpha_alloc(uint64_t batch,uint64_t quad){
 catherine_native_alpha_sync();
 if(catherine_native_alpha.count)for(unsigned i=0;i<32;++i)if(catherine_native_alpha.tags[i].quad==quad){memset(&catherine_native_alpha.tags[i],0,sizeof catherine_native_alpha.tags[i]);if(catherine_native_alpha.count)--catherine_native_alpha.count;}
 catherine_native_alpha.last_allocation=0;
 if(!catherine_native_alpha.active||catherine_native_alpha.blocked)return;
 uint64_t serial=++catherine_native_alpha.allocation;if(!serial)serial=++catherine_native_alpha.allocation;
 catherine_native_alpha.last_batch=batch;catherine_native_alpha.last_quad=quad;catherine_native_alpha.last_allocation=serial;
}
void catherine_native_stage_alpha_tag(uint64_t batch,uint64_t quad,uint64_t caller){
 catherine_native_alpha_sync();
 if(caller!=0x700005490cull||!catherine_native_alpha.active||catherine_native_alpha.blocked||!batch||!quad||!catherine_native_alpha.last_allocation||batch!=catherine_native_alpha.last_batch||quad!=catherine_native_alpha.last_quad)return;
 if(!catherine_native_alpha_live(&catherine_native_alpha.c)||LD32(quad+0x10)!=4||LD64(quad+0x18))return;
 CatherineNativeAlphaTag tag={0};tag.c=catherine_native_alpha.c;tag.batch=batch;tag.quad=quad;tag.allocation=catherine_native_alpha.last_allocation;
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;++k){if(!link)return;tag.vertices[k]=LD64(link+0x18);if(!tag.vertices[k])return;for(unsigned j=0;j<k;++j)if(tag.vertices[j]==tag.vertices[k])return;link=LD64(link+0x30);}
 if(link)return; /* EXACT_FOUR_TAIL tag */
 for(unsigned i=0;i<32;++i)if(!catherine_native_alpha.tags[i].quad){catherine_native_alpha.tags[i]=tag;++catherine_native_alpha.count;catherine_native_alpha.last_allocation=0;return;}
 catherine_native_alpha.blocked=1;catherine_native_alpha.count=0;memset(catherine_native_alpha.tags,0,sizeof catherine_native_alpha.tags);
}
/* Private execution of the real scalar Source operations. Caller Cpu and host
   MXCSR remain untouched, including scratch decode rejection paths. */
static uint32_t catherine_native_alpha_decode(Cpu*c,uint32_t argument){
 FP_SETS(0,fromint_s(c,argument,32,1,0));c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);return VS32(0);
}
static uint32_t catherine_native_alpha_pack(Cpu*c,uint32_t alpha,uint32_t opacity){
 c->v[4]=alpha;c->v[5]=opacity;c->v[0]=0x437f0000u;fp_op_s(c,FOP_MUL,1,4,5);fp_op_s(c,FOP_MUL,1,1,0);return(uint32_t)toint_s(c,VSF32(1),3,0,32,0)&255u;
}
static uint32_t catherine_native_alpha_math(const Cpu*cpu,uint32_t age,uint32_t progress,uint32_t original_argument,uint32_t raw_alpha,uint32_t opacity,uint32_t original_word,CatherineNativeAlphaDecision*d){
 const unsigned host=_mm_getcsr();Cpu scratch=*cpu;Cpu*c=&scratch;rt_fpcr_sync(c);
 FP_SETS(0,fromint_s(c,age,32,0,0));c->v[1]=0x41a00000u;fp_op_s(c,FOP_DIV,0,0,1);c->v[1]=0x437f0000u;fp_op_s(c,FOP_MUL,0,0,1);
 const uint32_t authored=(uint32_t)toint_s(c,VSF32(0),3,0,32,1)&255u;
 if(original_argument!=authored){if(d)d->reason=12;_mm_setcsr(host);return original_word;} /* SOURCE_ARGUMENT_FENCE */
 const uint32_t expected=catherine_native_alpha_decode(c,original_argument);
 if(raw_alpha!=expected){if(d)d->reason=4;_mm_setcsr(host);return original_word;}
 if((original_word&255u)!=catherine_native_alpha_pack(c,expected,opacity)){if(d)d->reason=11;_mm_setcsr(host);return original_word;}
 if(d)d->qualified=1;
 if(progress==0){if(d)d->reason=10;_mm_setcsr(host);return original_word;}
 FP_SETS(0,fromint_s(c,age,32,0,0));c->v[1]=progress;fp_op_s(c,FOP_ADD,0,0,1);c->v[1]=0x41a00000u;fp_op_s(c,FOP_DIV,0,0,1);c->v[1]=0x437f0000u;fp_op_s(c,FOP_MUL,0,0,1);
 const uint32_t argument=(uint32_t)toint_s(c,VSF32(0),3,0,32,1)&255u;
 const uint32_t alpha=catherine_native_alpha_decode(c,argument);const uint32_t packed=catherine_native_alpha_pack(c,alpha,opacity);
 if(d){d->native_argument=argument;d->applied=1;d->reason=0;}
 _mm_setcsr(host);return(original_word&0xffffff00u)|packed;
}
uint32_t catherine_native_stage_alpha_bits(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t original_word,uint32_t raw_alpha,uint32_t opacity,CatherineNativeAlphaDecision*d){
 if(d)memset(d,0,sizeof *d);
 if(!catherine_native_alpha.count){if(d)d->reason=1;return original_word;}
 const uint64_t frame=catherine_native_alpha_sync();
 if(catherine_native_alpha.blocked||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)){if(d)d->reason=2;return original_word;}
 if(!catherine_native_alpha_clock(frame)){if(d)d->reason=8;return original_word;}
 uint32_t progress;const float p=catherine_timing_progress();memcpy(&progress,&p,4);if(progress>0x3f800000u){if(d)d->reason=9;return original_word;}
 if(c->x[30]!=0x70000849d4ull||ordinal>=4||!vertex){if(d)d->reason=7;return original_word;}
 for(unsigned i=0;i<32;++i){const CatherineNativeAlphaTag*t=&catherine_native_alpha.tags[i];if(t->batch!=batch||t->quad!=quad)continue;
 if(d){d->frame=frame;d->serial=t->c.serial;d->age=t->c.age;d->progress_bits=progress;}
 if((c->fpcr&0xc00000u)||c->fpcr!=t->c.fpcr){if(d)d->reason=6;return original_word;}
 if(!catherine_native_alpha_live(&t->c)||LD32(quad+0x10)!=4||LD64(quad+0x18)){if(d)d->reason=3;return original_word;}
 if(opacity<0x00800000u||opacity>0x3f800000u){if(d)d->reason=5;return original_word;}
 if(vertex!=t->vertices[ordinal]){if(d)d->reason=7;return original_word;}
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;++k){if(!link||LD64(link+0x18)!=t->vertices[k]){if(d)d->reason=7;return original_word;}link=LD64(link+0x30);}
 if(link){if(d)d->reason=7;return original_word;} /* EXACT_FOUR_TAIL consumer */
 return catherine_native_alpha_math(c,t->c.age,progress,t->c.argument,raw_alpha,opacity,original_word,d);
 }
 if(d)d->reason=1;return original_word;
}
#endif
#ifdef __cplusplus
}
#endif

