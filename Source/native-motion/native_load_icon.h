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
void f_70005c8010(Cpu*);
typedef struct{uint64_t frame,serial;uint32_t used_age,stored_age,progress_bits,qualified,applied,reason;}CatherineNativeLoadIconDecision;
void catherine_native_load_icon_begin(const Cpu*,uint64_t,uint64_t,uint32_t,uint32_t,uint32_t);
void catherine_native_load_icon_argument(uint32_t,uint32_t);
void catherine_native_load_icon_end(void);
void catherine_native_load_icon_retire(uint64_t);
void catherine_native_load_icon_alloc(uint64_t,uint64_t);
void catherine_native_load_icon_tag(uint64_t,uint64_t,uint64_t);
uint32_t catherine_native_load_icon_bits(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t,CatherineNativeLoadIconDecision*);
#ifdef CATHERINE_NATIVE_LOAD_ICON_IMPLEMENTATION
#include "simd.h"
#include <immintrin.h>
/* Current Source parameters and exact allocation identities only. No rendered
   alpha/vertices/pose history is saved; every return is evaluated anew. */
typedef struct{uint64_t frame,generation,serial,job,payload,texture,fpcr;uint32_t loaded,used,stored,fromint,argument;}CatherineNativeLoadIconContext;
typedef struct{CatherineNativeLoadIconContext c;uint64_t batch,quad,allocation,vertices[4];}CatherineNativeLoadIconTag;
static struct{uint64_t frame,generation,serial,allocation,last_batch,last_quad,last_allocation;unsigned active,blocked,count;CatherineNativeLoadIconContext c;CatherineNativeLoadIconTag tags[32];}catherine_native_load_icon;
static uint64_t catherine_native_load_icon_sync(void){
 uint64_t f=catherine_announcement_frame_clock();if(f!=catherine_native_load_icon.frame){catherine_native_load_icon.frame=f;catherine_native_load_icon.active=0;catherine_native_load_icon.blocked=0;catherine_native_load_icon.count=0;catherine_native_load_icon.last_allocation=0;memset(catherine_native_load_icon.tags,0,sizeof catherine_native_load_icon.tags);}return f;
}
static int catherine_native_load_icon_clock(uint64_t frame){uint32_t dt=(uint32_t)frame;return(frame>>32)&&dt<=0x3dcccccdu; /* +0 valid; negative/nonfinite invalid */}
static int catherine_native_load_icon_backend(void){return LD64(0x7000cc8098ull)==0x70054f6928ull&&LD64(0x7005c389b0ull)==0x70054f74e0ull&&LD64(0x7005c389b8ull)==0x70054f8de8ull&&LD64(0x7005c389c0ull)==0x70054f7e08ull&&LD32(0x7000719b24ull)==0x40c90fdbu&&LD32(0x700071a70cull)==0x42dc0000u&&LD32(0x700071adccull)==0x43328000u&&LD32(0x700071a414ull)==0x42990000u&&LD32(0x700071a190ull)==0x437f0000u;}
static int catherine_native_load_icon_live(const CatherineNativeLoadIconContext*s){
 if(s->frame!=catherine_announcement_frame_clock()||s->generation!=catherine_native_load_icon.generation||!s->job||!s->payload)return 0;
 if(LD64(s->job)!=LD64(0x7000cc9fe8ull)+0x10)return 0; /* JOB_TYPE */
 if(LD64(s->job+0x150)!=0x70000737d0ull||LD64(s->job+0x160)!=0x7000073940ull||LD64(s->job+0x10)!=s->payload)return 0;
 if(LD64(s->payload)!=0x70009f53c0ull)return 0; /* PAYLOAD_TYPE */
 return LD32(s->payload+8)==2&&LD64(s->payload+0x20)==s->texture&&LD32(s->payload+0x28)==s->stored&&catherine_native_load_icon_backend();
}
void catherine_native_load_icon_retire(uint64_t payload){
 if(!catherine_native_load_icon.active&&!catherine_native_load_icon.count)return;
 catherine_native_load_icon_sync();if(catherine_native_load_icon.c.payload==payload)catherine_native_load_icon.active=0;
 for(unsigned i=0;i<32;++i)if(catherine_native_load_icon.tags[i].quad&&catherine_native_load_icon.tags[i].c.payload==payload){memset(&catherine_native_load_icon.tags[i],0,sizeof catherine_native_load_icon.tags[i]);--catherine_native_load_icon.count;}
 ++catherine_native_load_icon.generation;if(!catherine_native_load_icon.generation)++catherine_native_load_icon.generation;
}
void catherine_native_load_icon_begin(const Cpu*c,uint64_t handle,uint64_t payload,uint32_t loaded,uint32_t used,uint32_t fromint){
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u))return;
 const uint64_t frame=catherine_native_load_icon_sync();if(catherine_native_load_icon.blocked||!catherine_native_load_icon_clock(frame)||(LD8(0x7000d06360ull)&1u))return;
 if(catherine_native_load_icon.active){catherine_native_load_icon.blocked=1;catherine_native_load_icon.active=0;catherine_native_load_icon.count=0;memset(catherine_native_load_icon.tags,0,sizeof catherine_native_load_icon.tags);return;}
 if(!handle||!payload||LD64(handle)!=LD64(0x7000cc9058ull)+0x10)return; /* HANDLE_TYPE */
 const uint64_t job=LD64(handle+8);if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+0x10)return; /* JOB_TYPE */
 if(LD64(job+0x150)!=0x70000737d0ull||LD64(job+0x160)!=0x7000073940ull||LD64(job+0x10)!=payload)return;
 if(LD64(payload)!=0x70009f53c0ull)return; /* PAYLOAD_TYPE */
 if(LD32(payload+8)!=2||LD32(payload+0x28)!=loaded)return;
 CatherineNativeLoadIconContext s={0};s.frame=frame;s.generation=catherine_native_load_icon.generation;s.job=job;s.payload=payload;s.texture=LD64(payload+0x20);s.fpcr=c->fpcr;s.loaded=loaded;s.used=used;s.stored=loaded;s.fromint=fromint;
 if(!s.texture||!catherine_native_load_icon_live(&s))return;
 s.serial=++catherine_native_load_icon.serial;if(!s.serial)s.serial=++catherine_native_load_icon.serial;catherine_native_load_icon.c=s;catherine_native_load_icon.active=1;
}
void catherine_native_load_icon_argument(uint32_t argument,uint32_t stored){
 if(!catherine_native_load_icon.active)return;catherine_native_load_icon_sync();if(!catherine_native_load_icon.active)return;
 CatherineNativeLoadIconContext*s=&catherine_native_load_icon.c;
 if((uint32_t)(stored-s->loaded)>1u||s->used!=(stored!=s->loaded?s->loaded:(s->loaded?s->loaded-1u:0u))){catherine_native_load_icon.active=0;return;}
 s->argument=argument;s->stored=stored;
}
void catherine_native_load_icon_end(void){if(catherine_native_load_icon.active){catherine_native_load_icon_sync();catherine_native_load_icon.active=0;}}
void catherine_native_load_icon_alloc(uint64_t batch,uint64_t quad){
 if(!catherine_native_load_icon.active&&!catherine_native_load_icon.count)return;catherine_native_load_icon_sync();
 if(catherine_native_load_icon.count)for(unsigned i=0;i<32;++i)if(catherine_native_load_icon.tags[i].quad==quad){memset(&catherine_native_load_icon.tags[i],0,sizeof catherine_native_load_icon.tags[i]);--catherine_native_load_icon.count;}
 catherine_native_load_icon.last_batch=batch;catherine_native_load_icon.last_quad=quad;catherine_native_load_icon.last_allocation=++catherine_native_load_icon.allocation;if(!catherine_native_load_icon.last_allocation)catherine_native_load_icon.last_allocation=++catherine_native_load_icon.allocation;
}
void catherine_native_load_icon_tag(uint64_t batch,uint64_t quad,uint64_t caller){
 if(!catherine_native_load_icon.active&&!catherine_native_load_icon.count)return;catherine_native_load_icon_sync();
 if(catherine_native_load_icon.count)for(unsigned i=0;i<32;++i)if(catherine_native_load_icon.tags[i].quad==quad){memset(&catherine_native_load_icon.tags[i],0,sizeof catherine_native_load_icon.tags[i]);--catherine_native_load_icon.count;}
 if(!catherine_native_load_icon.active||catherine_native_load_icon.blocked||caller!=0x7000073908ull||!batch||!quad||!catherine_native_load_icon.c.stored||!catherine_native_load_icon.last_allocation||batch!=catherine_native_load_icon.last_batch||quad!=catherine_native_load_icon.last_quad||!catherine_native_load_icon_live(&catherine_native_load_icon.c)||LD32(quad+0x10)!=4||LD64(quad+0x18)||LD64(batch+0x48)!=catherine_native_load_icon.c.texture)return;
 CatherineNativeLoadIconTag t={0};t.c=catherine_native_load_icon.c;t.batch=batch;t.quad=quad;t.allocation=catherine_native_load_icon.last_allocation;
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;++k){if(!link)return;t.vertices[k]=LD64(link+0x18);if(!t.vertices[k])return;for(unsigned j=0;j<k;++j)if(t.vertices[j]==t.vertices[k])return;link=LD64(link+0x30);}if(link)return;
 for(unsigned i=0;i<32;++i)if(!catherine_native_load_icon.tags[i].quad){catherine_native_load_icon.tags[i]=t;++catherine_native_load_icon.count;return;}
 catherine_native_load_icon.blocked=1;catherine_native_load_icon.count=0;memset(catherine_native_load_icon.tags,0,sizeof catherine_native_load_icon.tags);
}
static uint32_t catherine_native_load_icon_curve(Cpu*c,uint32_t used,uint32_t progress){
 FP_SETS(0,fromint_s(c,used,32,1,0));if(progress){c->v[1]=progress;fp_op_s(c,FOP_ADD,0,0,1);}
 c->v[1]=0x40c90fdbu;fp_op_s(c,FOP_MUL,0,0,1);c->v[1]=0x42dc0000u;fp_op_s(c,FOP_DIV,0,0,1);
 /* theta(UINT32_MAX+1)==0x4d69f686 < fast reducer limit0x4dc90fda.
    Actual selected guest trampoline/kernel use at most80B reserved stack. */
 f_70005c8010(c);c->v[0]=VS32(0)&0x7fffffffu;c->v[1]=0x43328000u;fp_op_s(c,FOP_MUL,3,0,1);c->v[1]=0x42990000u;fp_op_s(c,FOP_ADD,0,3,1);return 0xffffff00u|(uint32_t)toint_s(c,VSF32(0),3,0,32,1);
}
static uint32_t catherine_native_load_icon_decode(Cpu*c,uint32_t arg){FP_SETS(0,fromint_s(c,arg&255u,32,1,0));c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);return VS32(0);}
static uint32_t catherine_native_load_icon_math(const Cpu*cpu,const CatherineNativeLoadIconContext*s,uint32_t progress,uint32_t raw,uint32_t opacity,uint32_t original,CatherineNativeLoadIconDecision*d){
 const unsigned host=_mm_getcsr();Cpu scratch=*cpu;Cpu*c=&scratch;_Alignas(16) unsigned char stack[256];c->sp=(uint64_t)(uintptr_t)(stack+sizeof stack);rt_fpcr_sync(c);
 FP_SETS(0,fromint_s(c,s->used,32,1,0));if(VS32(0)!=s->fromint){if(d)d->reason=10;_mm_setcsr(host);return original;}
 const uint32_t argument=catherine_native_load_icon_curve(c,s->used,0);
 if(argument!=s->argument||catherine_native_load_icon_decode(c,argument)!=raw){if(d)d->reason=11;_mm_setcsr(host);return original;}
 c->v[1]=opacity;fp_op_s(c,FOP_MUL,1,0,1);c->v[0]=0x437f0000u;fp_op_s(c,FOP_MUL,1,1,0);
 if((original&255u)!=((uint32_t)toint_s(c,VSF32(1),3,0,32,0)&255u)){if(d)d->reason=13;_mm_setcsr(host);return original;} /* ORIGINAL_PACKED_ALPHA_FENCE */
 if(d)d->qualified=1;
 if(!progress){if(d)d->reason=12;_mm_setcsr(host);return original;}
 const uint32_t native_argument=catherine_native_load_icon_curve(c,s->used,progress);catherine_native_load_icon_decode(c,native_argument);c->v[1]=opacity;fp_op_s(c,FOP_MUL,1,0,1);c->v[0]=0x437f0000u;fp_op_s(c,FOP_MUL,1,1,0);
 const uint32_t result=(original&0xffffff00u)|((uint32_t)toint_s(c,VSF32(1),3,0,32,0)&255u);if(d){d->applied=1;d->reason=0;}_mm_setcsr(host);return result;
}
uint32_t catherine_native_load_icon_bits(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t raw,uint32_t opacity,uint32_t original,CatherineNativeLoadIconDecision*d){
 if(d)memset(d,0,sizeof *d);
 /* Empty and unmatched host context returns before flags, policy or guest reads. */
 if(!catherine_native_load_icon.active&&!catherine_native_load_icon.count){if(d)d->reason=2;return original;}
 const uint64_t frame=catherine_native_load_icon_sync();if(catherine_native_load_icon.blocked||!catherine_native_load_icon.count){if(d)d->reason=2;return original;}
 unsigned matched=0;for(unsigned i=0;i<32;++i)matched|=catherine_native_load_icon.tags[i].batch==batch&&catherine_native_load_icon.tags[i].quad==quad;
 if(!matched){if(d)d->reason=9;return original;}
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()){if(d)d->reason=1;return original;}
 if(!catherine_native_load_icon_clock(frame)||(LD8(0x7000d06360ull)&1u)){if(d)d->reason=3;return original;}
 uint32_t progress;const float p=catherine_timing_progress();memcpy(&progress,&p,4);if(progress>0x3f800000u){if(d)d->reason=4;return original;}
 if(c->x[30]!=0x700008488cull||ordinal>=4||!vertex){if(d)d->reason=5;return original;}
 for(unsigned i=0;i<32;++i){const CatherineNativeLoadIconTag*t=&catherine_native_load_icon.tags[i];if(t->batch!=batch||t->quad!=quad)continue;
 if(d){d->frame=frame;d->serial=t->c.serial;d->used_age=t->c.used;d->stored_age=t->c.stored;d->progress_bits=progress;}
 if(c->fpcr!=t->c.fpcr||(c->fpcr&0xc00000u)||!catherine_native_load_icon_live(&t->c)){if(d)d->reason=6;return original;}
 if(LD32(quad+0x10)!=4||LD64(quad+0x18)||LD64(batch+0x48)!=t->c.texture||opacity<0x00800000u||opacity>0x3f800000u||LD32(batch+0x50)!=opacity){if(d)d->reason=7;return original;}
 if(vertex!=t->vertices[ordinal]){if(d)d->reason=8;return original;}
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;++k){if(!link||LD64(link+0x18)!=t->vertices[k]){if(d)d->reason=8;return original;}if(LD32(t->vertices[k]+0x34)!=raw){if(d)d->reason=14;return original;}link=LD64(link+0x30);}if(link){if(d)d->reason=8;return original;}
 return catherine_native_load_icon_math(c,&t->c,progress,raw,opacity,original,d);
 }
 if(d)d->reason=9;return original;
}
#endif
#ifdef __cplusplus
}
#endif
