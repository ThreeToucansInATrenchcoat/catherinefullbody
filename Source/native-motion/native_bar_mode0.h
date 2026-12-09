#ifndef CATHERINE_NATIVE_BAR_MODE0_H
#define CATHERINE_NATIVE_BAR_MODE0_H
#include "cpu.h"
#include <stdint.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
int catherine_high_refresh_active(void);
int catherine_native_presentation_enabled(void);
uint64_t catherine_announcement_frame_clock(void);
float catherine_timing_progress(void);
unsigned catherine_timing_tick(void);
void catherine_native_bar_begin(const Cpu*,uint64_t);
void catherine_native_bar_scalar(uint32_t,uint32_t);
void catherine_native_bar_creator(uint64_t);
void catherine_native_bar_end(void);
void catherine_native_bar_retire(void);
void catherine_native_bar_alloc(uint64_t,uint64_t);
void catherine_native_bar_tag(uint64_t,uint64_t,uint64_t,const uint32_t*);
uint32_t catherine_native_bar_bits(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t);
#ifdef CATHERINE_NATIVE_BAR_MODE0_IMPLEMENTATION
#include "simd.h"
#include <immintrin.h>
/* Host-owned Source parameters and exact allocation identities only. No QA
   storage, rendered colors, poses or impure native-scope sampler is used. */
typedef struct {uint64_t frame,job,root,generation;uint32_t opacity,enable,fpcr,progress;unsigned armed;} CatherineNativeBarContext;
typedef struct {CatherineNativeBarContext c;uint64_t batch,quad,vertices[4],allocation;uint32_t role,words[4];} CatherineNativeBarTag;
static struct {CatherineNativeBarContext interval,current;CatherineNativeBarTag tags[32];uint64_t frame,generation,allocation,last_batch,last_quad,last_allocation;unsigned active,blocked,called,count,begun;} catherine_native_bar;
static uint32_t catherine_native_bar_float_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static int catherine_native_bar_clock(uint64_t frame){return(frame>>32)&&((uint32_t)frame<=0x3dcccccdu);}
static void catherine_native_bar_clear(void){memset(&catherine_native_bar,0,sizeof catherine_native_bar);}
static uint64_t catherine_native_bar_sync(void){
 uint64_t frame=catherine_announcement_frame_clock();
 if(frame!=catherine_native_bar.frame){
  if(catherine_native_bar.frame&&((uint32_t)(frame>>32)-(uint32_t)(catherine_native_bar.frame>>32))!=1u)catherine_native_bar.interval.armed=0;
  catherine_native_bar.frame=frame;catherine_native_bar.active=0;catherine_native_bar.blocked=0;catherine_native_bar.called=0;catherine_native_bar.begun=0;catherine_native_bar.count=0;catherine_native_bar.last_batch=0;catherine_native_bar.last_quad=0;memset(catherine_native_bar.tags,0,sizeof catherine_native_bar.tags);
 }return frame;
}
static int catherine_native_bar_live(const CatherineNativeBarContext*s){
 if(s->frame!=catherine_announcement_frame_clock()||s->generation!=catherine_native_bar.generation||!s->job||!s->root)return 0;
 if(LD64(s->job)!=LD64(0x7000cc9fe8ull)+16)return 0;
 if(LD64(s->job+0x150)!=0x700006c670ull||LD64(s->job+0x160)!=0x700006c810ull)return 0;
 const uint64_t slot=LD64(0x7000cca2c8ull);if(!slot||LD64(slot)!=s->root)return 0;
 if(LD64(s->root)!=LD64(0x7000cc9058ull)+16||LD64(s->root+0x80)!=LD64(0x7000cca128ull)+16)return 0;
 return LD32(0x7000d00b98ull)==0&&LD32(0x7000d00b9cull)==s->opacity&&LD8(0x7000d00b80ull)==s->enable;
}
void catherine_native_bar_retire(void){catherine_native_bar_clear();}
void catherine_native_bar_begin(const Cpu*c,uint64_t handle){
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u)){catherine_native_bar_clear();return;}
 uint64_t frame=catherine_native_bar_sync();
 if(!catherine_native_bar_clock(frame)||(LD8(0x7000d06360ull)&1u)){catherine_native_bar_clear();return;}
 if(catherine_native_bar.active||catherine_native_bar.begun){catherine_native_bar.blocked=1;catherine_native_bar.active=0;catherine_native_bar.interval.armed=0;catherine_native_bar.count=0;memset(catherine_native_bar.tags,0,sizeof catherine_native_bar.tags);return;}
 if(catherine_native_bar.blocked)return;
 if(!handle||LD64(handle)!=LD64(0x7000cc9058ull)+16){catherine_native_bar.interval.armed=0;return;}
 uint64_t job=LD64(handle+8);if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+16){catherine_native_bar.interval.armed=0;return;}
 if(LD64(job+0x150)!=0x700006c670ull||LD64(job+0x160)!=0x700006c810ull){catherine_native_bar.interval.armed=0;return;}
 uint64_t slot=LD64(0x7000cca2c8ull),root=slot?LD64(slot):0;
 if(!root||LD64(root)!=LD64(0x7000cc9058ull)+16||LD64(root+0x80)!=LD64(0x7000cca128ull)+16||LD32(0x7000d00b98ull)){catherine_native_bar.interval.armed=0;return;}
 const uint32_t opacity=LD32(0x7000d00b9cull),enable=LD8(0x7000d00b80ull);if(opacity>153||enable>1){catherine_native_bar.interval.armed=0;return;}
 CatherineNativeBarContext s={0};s.frame=frame;s.job=job;s.root=root;s.generation=catherine_native_bar.generation;s.opacity=opacity;s.enable=enable;s.fpcr=c->fpcr;
 CatherineNativeBarContext*old=&catherine_native_bar.interval;
 const int same=old->job==job&&old->root==root&&old->generation==s.generation&&old->enable==enable&&old->opacity==opacity&&old->fpcr==s.fpcr;
 s.armed=same&&old->armed;
 const uint32_t progress=catherine_native_bar_float_bits(catherine_timing_progress());if(progress>0x3f800000u){old->armed=0;return;}
 s.progress=progress;if((uint32_t)frame==0&&same)s.progress=old->progress;
 catherine_native_bar.current=s;catherine_native_bar.begun=1;catherine_native_bar.active=1;catherine_native_bar.called=0;
}
void catherine_native_bar_scalar(uint32_t opacity,uint32_t source_step){
 if(!catherine_native_bar.active)return;catherine_native_bar_sync();if(!catherine_native_bar.active)return;
 CatherineNativeBarContext*s=&catherine_native_bar.current;const unsigned tick=catherine_timing_tick();
 const uint32_t expected=s->enable==1?(s->opacity+15u*source_step>153?153:s->opacity+15u*source_step):(s->opacity<5u*source_step?0:s->opacity-5u*source_step);
 if(source_step>1||source_step!=tick||opacity!=expected){catherine_native_bar.active=0;catherine_native_bar.interval.armed=0;return;}
 s->opacity=opacity;if(!catherine_native_bar_live(s)){catherine_native_bar.active=0;catherine_native_bar.interval.armed=0;return;}
 /* A changed enable is disarmed by begin. Only the next actual authored
    update can arm its known new interval; there is no future-input promise. */
 if(source_step&&(uint32_t)s->frame!=0)s->armed=1;
 catherine_native_bar.interval=*s;
}
void catherine_native_bar_creator(uint64_t caller){
 if(!catherine_native_bar.active)return;catherine_native_bar_sync();if(!catherine_native_bar.active)return;
 if(catherine_native_bar.called>=2||caller!=(catherine_native_bar.called?0x700006c69cull:0x700006c518ull)){catherine_native_bar.blocked=1;catherine_native_bar.active=0;catherine_native_bar.interval.armed=0;catherine_native_bar.count=0;memset(catherine_native_bar.tags,0,sizeof catherine_native_bar.tags);return;}
 ++catherine_native_bar.called;
}
void catherine_native_bar_end(void){
 if(!catherine_native_bar.active)return;
 unsigned roles=0;uint64_t quads[2]={0,0};for(unsigned i=0;i<32;i++)if(catherine_native_bar.tags[i].quad){unsigned role=catherine_native_bar.tags[i].role;if(role<2){roles|=1u<<role;quads[role]=catherine_native_bar.tags[i].quad;}}
 if((catherine_native_bar.called!=0&&catherine_native_bar.called!=2)||catherine_native_bar.count!=catherine_native_bar.called||(catherine_native_bar.called==2&&(roles!=3||quads[0]==quads[1]))){catherine_native_bar.interval.armed=0;catherine_native_bar.count=0;memset(catherine_native_bar.tags,0,sizeof catherine_native_bar.tags);}
 catherine_native_bar.active=0;
}
void catherine_native_bar_alloc(uint64_t batch,uint64_t quad){
 if(!catherine_native_bar.active&&!catherine_native_bar.count)return;
 catherine_native_bar_sync();
 for(unsigned i=0;i<32;i++)if(catherine_native_bar.tags[i].quad==quad){memset(&catherine_native_bar.tags[i],0,sizeof catherine_native_bar.tags[i]);--catherine_native_bar.count;}
 catherine_native_bar.last_batch=batch;catherine_native_bar.last_quad=quad;catherine_native_bar.last_allocation=++catherine_native_bar.allocation;
 if(!catherine_native_bar.last_allocation)catherine_native_bar.last_allocation=++catherine_native_bar.allocation;
}
void catherine_native_bar_tag(uint64_t batch,uint64_t quad,uint64_t caller,const uint32_t*words){
 if(!catherine_native_bar.active)return;catherine_native_bar_sync();if(!catherine_native_bar.active||catherine_native_bar.blocked)return;
 if(!batch||!quad||batch!=catherine_native_bar.last_batch||quad!=catherine_native_bar.last_quad||!catherine_native_bar.last_allocation||!catherine_native_bar.called||catherine_native_bar.called>2)return;
 if(caller!=(catherine_native_bar.called==2?0x700006c69cull:0x700006c518ull)||!catherine_native_bar_live(&catherine_native_bar.current))return;
 if(LD64(batch+0x48)||LD32(batch+0xb0)!=UINT32_MAX||LD32(quad+0x10)!=4||LD64(quad+0x18)||LD32(quad+0x24)!=6)return;
 const uint32_t a=catherine_native_bar.current.opacity,expected[2][4]={{0,a,a,0},{a,0,0,a}};unsigned role=catherine_native_bar.called-1;if(memcmp(words,expected[role],16))return;
 uint64_t vertices[4],link=LD64(quad+8);for(unsigned k=0;k<4;k++){if(!link)return;vertices[k]=LD64(link+0x18);if(!vertices[k])return;for(unsigned j=0;j<k;j++)if(vertices[k]==vertices[j])return;link=LD64(link+0x30);}if(link)return;
 for(unsigned i=0;i<32;i++)if(!catherine_native_bar.tags[i].quad){CatherineNativeBarTag*t=&catherine_native_bar.tags[i];t->c=catherine_native_bar.current;t->batch=batch;t->quad=quad;t->allocation=catherine_native_bar.last_allocation;t->role=role;memcpy(t->vertices,vertices,sizeof vertices);memcpy(t->words,words,16);++catherine_native_bar.count;catherine_native_bar.last_allocation=0;return;}
 catherine_native_bar.blocked=1;catherine_native_bar.interval.armed=0;catherine_native_bar.count=0;memset(catherine_native_bar.tags,0,sizeof catherine_native_bar.tags);
}
static uint32_t catherine_native_bar_reject(CatherineNativeBarTag*t,uint32_t original){t->c.armed=0;catherine_native_bar.interval.armed=0;return original;}
static uint32_t catherine_native_bar_math(const Cpu*cpu,CatherineNativeBarTag*t,uint32_t ordinal,uint32_t raw,uint32_t original){
 const unsigned host=_mm_getcsr();Cpu copy=*cpu;Cpu*c=&copy;rt_fpcr_sync(c);
 FP_SETS(0,fromint_s(c,t->c.opacity,32,1,0));c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);const uint32_t source=VS32(0);
 for(unsigned k=0;k<4;k++){uint32_t expected=t->words[k]?source:0;if(LD32(t->vertices[k]+0x34)!=expected){_mm_setcsr(host);return catherine_native_bar_reject(t,original);}}
 const uint32_t variable=(t->role==0?(ordinal==1||ordinal==2):(ordinal==0||ordinal==3));
 const uint32_t expected=variable?source:0;if(raw!=expected){_mm_setcsr(host);return catherine_native_bar_reject(t,original);}
 c->v[0]=raw;c->v[1]=0x437f0000u;fp_op_s(c,FOP_MUL,0,0,1);const uint32_t packed=(uint32_t)toint_s(c,VSF32(0),3,0,32,0);
 if((original&255u)!=packed||(original&0xffffff00u)){_mm_setcsr(host);return catherine_native_bar_reject(t,original);}
 if(!variable||!t->c.progress){_mm_setcsr(host);return original;}
 FP_SETS(0,fromint_s(c,t->c.opacity,32,1,0));c->v[1]=t->c.progress;c->v[2]=t->c.enable==1?0x41700000u:0xc0a00000u;fp_op_s(c,FOP_MUL,1,1,2);fp_op_s(c,FOP_ADD,0,0,1);
 /* Integer bit ordering is valid for bounded finite nonnegative alpha. */
 if((uint32_t)VS32(0)&0x80000000u)c->v[0]=0;else if((uint32_t)VS32(0)>0x43190000u)c->v[0]=0x43190000u;
 c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);c->v[1]=0x3f800000u;fp_op_s(c,FOP_MUL,0,0,1);c->v[1]=0x437f0000u;fp_op_s(c,FOP_MUL,0,0,1);
 const uint32_t result=(original&0xffffff00u)|((uint32_t)toint_s(c,VSF32(0),3,0,32,0)&255u);_mm_setcsr(host);return result;
}
uint32_t catherine_native_bar_bits(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t raw,uint32_t factor,uint32_t original){
 /* Do not move clock/policy/guest/FP access ahead of these host-only tests. */
 if(!catherine_native_bar.count)return original;
 CatherineNativeBarTag*t=0;for(unsigned i=0;i<32;i++)if(catherine_native_bar.tags[i].batch==batch&&catherine_native_bar.tags[i].quad==quad){t=&catherine_native_bar.tags[i];break;}
 if(!t)return original;
 if(catherine_native_bar_sync()!=t->c.frame||catherine_native_bar.blocked||!t->quad)return original;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u)||c->fpcr!=t->c.fpcr||(LD8(0x7000d06360ull)&1u)){catherine_native_bar.interval.armed=0;return original;}
 if(!t->c.armed)return original;
 if(!catherine_native_bar_clock(t->c.frame)||!catherine_native_bar_live(&t->c))return catherine_native_bar_reject(t,original);
 if(c->x[30]!=0x70000849d4ull||ordinal>=4||vertex!=t->vertices[ordinal]||factor!=0x3f800000u)return catherine_native_bar_reject(t,original);
 if(LD32(0x700071a190ull)!=0x437f0000u||LD64(batch+0x48)||LD32(batch+0xb0)!=UINT32_MAX||LD32(batch+0x50)!=factor||LD32(quad+0x10)!=4||LD64(quad+0x18)||LD32(quad+0x24)!=6||c->x[26]<6||c->x[26]>65536)return catherine_native_bar_reject(t,original);
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;k++){if(!link||LD64(link+0x18)!=t->vertices[k])return catherine_native_bar_reject(t,original);link=LD64(link+0x30);}if(link)return catherine_native_bar_reject(t,original);
 return catherine_native_bar_math(c,t,ordinal,raw,original);
}
#endif
#ifdef __cplusplus
}
#endif
#endif
