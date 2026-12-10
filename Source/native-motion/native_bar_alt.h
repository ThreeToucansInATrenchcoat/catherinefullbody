#ifndef CATHERINE_NATIVE_BAR_ALT_H
#define CATHERINE_NATIVE_BAR_ALT_H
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
void catherine_native_bar_alt_begin(const Cpu*,uint64_t);
unsigned catherine_native_bar_alt_step(unsigned);
void catherine_native_bar_alt_scalar(uint32_t,uint32_t,unsigned);
void catherine_native_bar_alt_creator(uint64_t);
void catherine_native_bar_alt_end(void);
void catherine_native_bar_alt_retire(void);
void catherine_native_bar_alt_alloc(uint64_t,uint64_t);
void catherine_native_bar_alt_tag(uint64_t,uint64_t,uint64_t,const uint32_t*);
uint32_t catherine_native_bar_alt_bits(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t);
#ifdef CATHERINE_NATIVE_BAR_ALT_IMPLEMENTATION
#include "simd.h"
#include <immintrin.h>
/* Host-owned Source parameters and exact allocation identities only. No QA
   storage, rendered colors, poses or impure native-scope sampler is used. */
typedef struct {uint64_t frame,job,root,generation;uint32_t opacity,enable,mode,suppressed,fpcr,progress;uint64_t texture,rootjob,rootdata;uint32_t scope,movie_id;unsigned armed;} CatherineNativeBarAltContext;
typedef struct {CatherineNativeBarAltContext c;uint64_t batch,quad,vertices[4],allocation;uint32_t role,words[4];} CatherineNativeBarAltTag;
static struct {CatherineNativeBarAltContext interval,current;CatherineNativeBarAltTag tags[32];uint64_t frame,generation,allocation,last_batch,last_quad,last_allocation;unsigned active,blocked,called,count,begun;uint64_t movie_job,movie_rootjob,movie_rootdata,movie_texture;uint32_t movie_id;unsigned movie_seen;} catherine_native_bar_alt;
static unsigned alt_seed_kind,alt_seed_phase,alt_seed_enable;
static uint64_t alt_sentinel_frame;
static uint64_t alt_seed_handle;static uint32_t alt_seed_fpcr;static unsigned alt_seed_pending,alt_duplicate_gate;
static uint32_t catherine_native_bar_alt_float_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static int catherine_native_bar_alt_clock(uint64_t frame){return(frame>>32)&&((uint32_t)frame<=0x3dcccccdu);}
static void catherine_native_bar_alt_clear(void){memset(&catherine_native_bar_alt,0,sizeof catherine_native_bar_alt);alt_seed_handle=0;alt_seed_fpcr=0;alt_seed_pending=0;alt_duplicate_gate=0;alt_seed_kind=alt_seed_phase=alt_seed_enable=0;alt_sentinel_frame=0;}
static uint64_t catherine_native_bar_alt_sync(void){
 uint64_t frame=catherine_announcement_frame_clock();
 if(frame!=catherine_native_bar_alt.frame){
  if(catherine_native_bar_alt.frame&&((uint32_t)(frame>>32)-(uint32_t)(catherine_native_bar_alt.frame>>32))!=1u){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;}
  catherine_native_bar_alt.frame=frame;catherine_native_bar_alt.active=0;catherine_native_bar_alt.blocked=0;catherine_native_bar_alt.called=0;catherine_native_bar_alt.begun=0;catherine_native_bar_alt.count=0;catherine_native_bar_alt.last_batch=0;catherine_native_bar_alt.last_quad=0;memset(catherine_native_bar_alt.tags,0,sizeof catherine_native_bar_alt.tags);
 }return frame;
}
static int catherine_native_bar_alt_main_id(uint32_t id){switch(id){case 1:case 2:case 3:case 4:case 5:case 6:case 8:case 10:case 12:case 14:case 15:case 16:case 17:case 18:case 19:case 20:case 21:case 22:case 37:case 108:case 110:case 112:case 401:case 402:case 403:case 405:case 407:case 409:case 410:case 411:case 413:case 414:case 415:case 416:case 417:case 419:case 420:case 423:case 429:case 430:case 431:case 432:case 433:case 434:case 435:case 436:case 437:case 438:case 439:return 1;default:return 0;}}
/* Exact normal root-controller data ownership:9D0F0 allocates20,9E640 commonTask168. */
static int catherine_native_bar_alt_movie_root(uint64_t*job,uint64_t*data,uint32_t*kind){
 if(LD64(0x7000d02608ull)!=LD64(0x7000cc9058ull)+16)return 0;
 uint64_t j=LD64(0x7000d02610ull);if(!j||LD64(j)!=LD64(0x7000cc9fe8ull)+16)return 0;
 if(LD64(j+0x150)!=0x700009d210ull||LD64(j+0x160)!=0x700009d300ull)return 0;
 uint64_t d=LD64(j+0x10);if(!d)return 0;
 *job=j;*data=d;*kind=LD32(d+4);return 1;
}
static int catherine_native_bar_alt_movie_live(const CatherineNativeBarAltContext*s){
 uint64_t j,d;uint32_t kind;if(!catherine_native_bar_alt_movie_root(&j,&d,&kind)||j!=s->rootjob||d!=s->rootdata)return 0;
 const uint32_t phase=LD32(0x7000d0637cull);
 if(LD32(0x7000d06380ull)!=s->movie_id||!catherine_native_bar_alt_main_id(s->movie_id)||s->mode!=2)return 0;
 if(s->scope==1)return kind==13&&phase>=5&&phase<=7;
 return s->scope==2&&kind==2&&phase==7&&s->enable==1;
}
static int catherine_native_bar_alt_live(const CatherineNativeBarAltContext*s){
 if(s->frame!=catherine_announcement_frame_clock()||s->generation!=catherine_native_bar_alt.generation||!s->job||!s->root)return 0;
 if(LD64(s->job)!=LD64(0x7000cc9fe8ull)+16)return 0;
 if(LD64(s->job+0x150)!=0x700006c670ull||LD64(s->job+0x160)!=0x700006c810ull)return 0;
 if(s->scope){if(!catherine_native_bar_alt_movie_live(s))return 0;}
 else{const uint64_t slot=LD64(0x7000cca2c8ull);if(!slot||LD64(slot)!=s->root)return 0;
 if(LD64(s->root)!=LD64(0x7000cc9058ull)+16||LD64(s->root+0x80)!=LD64(0x7000cca128ull)+16)return 0;}
 return LD32(0x7000d00b98ull)==s->mode&&LD64(0x7000d00bb0ull)==s->texture&&LD8(0x7000d00b88ull)==s->suppressed&&LD32(0x7000d00b9cull)==s->opacity&&LD8(0x7000d00b85ull)==s->enable;
}
static int alt_sentinel_lease(uint64_t frame,uint64_t job,uint64_t rootjob,uint64_t data,uint32_t kind){
 return kind==UINT32_MAX&&catherine_native_bar_alt.movie_seen&&alt_seed_kind==13&&alt_seed_phase==7&&alt_seed_enable==1&&catherine_native_bar_alt.movie_job==job&&catherine_native_bar_alt.movie_rootjob==rootjob&&catherine_native_bar_alt.movie_rootdata==data&&catherine_native_bar_alt.movie_texture==LD64(0x7000d00bb0ull)&&catherine_native_bar_alt.movie_id==LD32(0x7000d06380ull)&&LD32(0x7000d0637cull)==7&&LD8(0x7000d00b85ull)==1&&!(LD32(data)&1u)&&LD32(data+0x10)==0&&(!alt_sentinel_frame||alt_sentinel_frame==frame);
}
static void alt_sentinel_keep(uint64_t frame){
 if(!alt_sentinel_frame)alt_sentinel_frame=frame;
 memset(&catherine_native_bar_alt.current,0,sizeof catherine_native_bar_alt.current);memset(&catherine_native_bar_alt.interval,0,sizeof catherine_native_bar_alt.interval);memset(catherine_native_bar_alt.tags,0,sizeof catherine_native_bar_alt.tags);catherine_native_bar_alt.active=0;catherine_native_bar_alt.blocked=0;catherine_native_bar_alt.begun=0;catherine_native_bar_alt.called=0;catherine_native_bar_alt.count=0;catherine_native_bar_alt.last_batch=0;catherine_native_bar_alt.last_quad=0;catherine_native_bar_alt.last_allocation=0;
}
void catherine_native_bar_alt_retire(void){catherine_native_bar_alt_clear();}
void catherine_native_bar_alt_begin(const Cpu*c,uint64_t handle){
 alt_seed_pending=0;alt_duplicate_gate=0;if(!catherine_native_bar_alt.movie_seen)alt_sentinel_frame=0;
 const unsigned high=catherine_high_refresh_active();
 if(!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u)){catherine_native_bar_alt_clear();return;}
 if(!high){
  const uint64_t sentinel=catherine_native_bar_alt.movie_seen?alt_sentinel_frame:0,frame=catherine_native_bar_alt.frame,j=catherine_native_bar_alt.movie_job,rj=catherine_native_bar_alt.movie_rootjob,rd=catherine_native_bar_alt.movie_rootdata,tex=catherine_native_bar_alt.movie_texture;const uint32_t id=catherine_native_bar_alt.movie_id,seen=catherine_native_bar_alt.movie_seen,sk=alt_seed_kind,sp=alt_seed_phase,se=alt_seed_enable;
  catherine_native_bar_alt_clear();catherine_native_bar_alt.frame=frame;catherine_native_bar_alt.movie_job=j;catherine_native_bar_alt.movie_rootjob=rj;catherine_native_bar_alt.movie_rootdata=rd;catherine_native_bar_alt.movie_texture=tex;catherine_native_bar_alt.movie_id=id;catherine_native_bar_alt.movie_seen=seen;alt_sentinel_frame=sentinel;alt_seed_kind=sk;alt_seed_phase=sp;alt_seed_enable=se;alt_seed_handle=handle;alt_seed_fpcr=c->fpcr;alt_seed_pending=1;return;
 }
 const uint64_t prior_frame=catherine_native_bar_alt.frame;const unsigned prior_handoff=!alt_sentinel_frame&&catherine_native_bar_alt.movie_seen&&alt_seed_kind==13&&alt_seed_phase==7&&alt_seed_enable==1;
 uint64_t frame=catherine_native_bar_alt_sync();
 const unsigned handoff=prior_handoff&&(prior_frame>>32)&&((uint32_t)(frame>>32)-(uint32_t)(prior_frame>>32))==2u;
 if(!catherine_native_bar_alt_clock(frame)||(LD8(0x7000d06360ull)&1u)){catherine_native_bar_alt_clear();return;}
 if(!handle||LD64(handle)!=LD64(0x7000cc9058ull)+16){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 uint64_t job=LD64(handle+8);if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+16){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 if(LD64(job+0x150)!=0x700006c670ull||LD64(job+0x160)!=0x700006c810ull){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 uint64_t slot=LD64(0x7000cca2c8ull),root=slot?LD64(slot):0;uint64_t rootjob=0,rootdata=0;uint32_t kind=0,scope=0;
 if(catherine_native_bar_alt_movie_root(&rootjob,&rootdata,&kind)&&catherine_native_bar_alt_main_id(LD32(0x7000d06380ull))&&LD32(0x7000d00b98ull)==2){
  const uint32_t phase=LD32(0x7000d0637cull);
  if(alt_sentinel_lease(frame,job,rootjob,rootdata,kind)){alt_sentinel_keep(frame);return;}
  if(alt_sentinel_frame&&kind!=2){catherine_native_bar_alt.movie_seen=0;return;}
  if(kind==13&&phase>=5&&phase<=7){scope=1;root=rootdata;}
  else if(kind==2&&phase==7&&LD8(0x7000d00b85ull)==1&&(catherine_native_bar_alt.movie_seen||handoff)&&catherine_native_bar_alt.movie_job==job&&catherine_native_bar_alt.movie_rootjob==rootjob&&catherine_native_bar_alt.movie_rootdata==rootdata&&catherine_native_bar_alt.movie_texture==LD64(0x7000d00bb0ull)&&catherine_native_bar_alt.movie_id==LD32(0x7000d06380ull)&&(!alt_sentinel_frame||((uint32_t)(frame>>32)-(uint32_t)(alt_sentinel_frame>>32))<=1u)){scope=2;root=rootdata;}
 }
 if(!scope&&(!root||LD64(root)!=LD64(0x7000cc9058ull)+16||LD64(root+0x80)!=LD64(0x7000cca128ull)+16)){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 const uint32_t opacity=LD32(0x7000d00b9cull),enable=LD8(0x7000d00b85ull),mode=LD32(0x7000d00b98ull),suppressed=LD8(0x7000d00b88ull);const uint64_t texture=LD64(0x7000d00bb0ull);if(opacity>153||enable>1||(mode!=1&&mode!=2)||suppressed>1||!texture){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 CatherineNativeBarAltContext s={0};s.frame=frame;s.job=job;s.root=root;s.generation=catherine_native_bar_alt.generation;s.opacity=opacity;s.enable=enable;s.mode=mode;s.suppressed=suppressed;s.texture=texture;s.rootjob=rootjob;s.rootdata=rootdata;s.scope=scope;s.movie_id=scope?LD32(0x7000d06380ull):0;s.fpcr=c->fpcr;
 if(scope==2){if(handoff)catherine_native_bar_alt.movie_seen=1;alt_sentinel_frame=0;}
 if(catherine_native_bar_alt.active||catherine_native_bar_alt.begun||catherine_native_bar_alt.blocked){
  const CatherineNativeBarAltContext*prior=&catherine_native_bar_alt.current;
  alt_duplicate_gate=s.scope&&prior->frame==frame&&prior->job==job&&prior->root==root&&prior->scope==scope&&prior->movie_id==s.movie_id&&prior->rootjob==rootjob&&prior->rootdata==rootdata&&prior->generation==s.generation&&prior->enable==enable&&prior->mode==mode&&prior->suppressed==suppressed&&prior->texture==texture&&prior->opacity==opacity&&prior->fpcr==s.fpcr;
  catherine_native_bar_alt.blocked=1;catherine_native_bar_alt.active=0;catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.count=0;memset(catherine_native_bar_alt.tags,0,sizeof catherine_native_bar_alt.tags);if(alt_duplicate_gate)catherine_native_bar_alt.current=s;return;
 }
 CatherineNativeBarAltContext*old=&catherine_native_bar_alt.interval;
 const int same=old->job==job&&old->root==root&&old->scope==scope&&old->movie_id==s.movie_id&&old->rootjob==rootjob&&old->rootdata==rootdata&&old->generation==s.generation&&old->enable==enable&&old->mode==mode&&old->suppressed==suppressed&&old->texture==texture&&old->opacity==opacity&&old->fpcr==s.fpcr;
 s.armed=same&&old->armed;
 const uint32_t progress=catherine_native_bar_alt_float_bits(catherine_timing_progress());if(progress>0x3f800000u){old->armed=0;return;}
 s.progress=progress;if((uint32_t)frame==0&&same)s.progress=old->progress;
 if(scope==1){catherine_native_bar_alt.movie_seen=1;catherine_native_bar_alt.movie_job=job;catherine_native_bar_alt.movie_rootjob=rootjob;catherine_native_bar_alt.movie_rootdata=rootdata;catherine_native_bar_alt.movie_texture=texture;catherine_native_bar_alt.movie_id=s.movie_id;}
 else if(scope!=2)catherine_native_bar_alt.movie_seen=0;
 catherine_native_bar_alt.current=s;catherine_native_bar_alt.begun=1;catherine_native_bar_alt.active=1;catherine_native_bar_alt.called=0;
}
unsigned catherine_native_bar_alt_step(unsigned original){
 if(alt_duplicate_gate&&catherine_native_bar_alt_live(&catherine_native_bar_alt.current))return catherine_timing_tick();
 if(!catherine_native_bar_alt.active||!catherine_native_bar_alt.current.scope)return original;
 const CatherineNativeBarAltContext*s=&catherine_native_bar_alt.current;
 if(!catherine_native_bar_alt_live(s))return original;
 return catherine_timing_tick();
}
static void alt_seed_movie(uint32_t opacity){
 const uint64_t handle=alt_seed_handle;alt_seed_pending=0;
 const uint64_t prior_frame=catherine_native_bar_alt.frame;const unsigned prior_handoff=!alt_sentinel_frame&&catherine_native_bar_alt.movie_seen&&alt_seed_kind==13&&alt_seed_phase==7&&alt_seed_enable==1;
 uint64_t frame=catherine_native_bar_alt_sync(),job=0,rootjob=0,data=0;uint32_t kind=0;
 const unsigned handoff=prior_handoff&&(prior_frame>>32)&&((uint32_t)(frame>>32)-(uint32_t)(prior_frame>>32))==2u;
 if(!catherine_native_bar_alt_clock(frame)||(LD8(0x7000d06360ull)&1u)||!handle||LD64(handle)!=LD64(0x7000cc9058ull)+16)goto reject;
 job=LD64(handle+8);if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+16||LD64(job+0x150)!=0x700006c670ull||LD64(job+0x160)!=0x700006c810ull)goto reject;
 if(!catherine_native_bar_alt_movie_root(&rootjob,&data,&kind)||!catherine_native_bar_alt_main_id(LD32(0x7000d06380ull))||LD32(0x7000d00b98ull)!=2||LD8(0x7000d00b85ull)>1||LD8(0x7000d00b88ull)>1||!LD64(0x7000d00bb0ull)||opacity>153||LD32(0x7000d00b9cull)!=opacity)goto reject;
 if(alt_sentinel_lease(frame,job,rootjob,data,kind)){alt_sentinel_keep(frame);return;}
 if(alt_sentinel_frame&&kind!=2)goto reject;
 if(kind==13){if(LD32(0x7000d0637cull)<5||LD32(0x7000d0637cull)>7)goto reject;}
 else if(kind==2&&LD32(0x7000d0637cull)==7&&LD8(0x7000d00b85ull)==1&&(catherine_native_bar_alt.movie_seen||handoff)&&catherine_native_bar_alt.movie_job==job&&catherine_native_bar_alt.movie_rootjob==rootjob&&catherine_native_bar_alt.movie_rootdata==data&&catherine_native_bar_alt.movie_texture==LD64(0x7000d00bb0ull)&&catherine_native_bar_alt.movie_id==LD32(0x7000d06380ull)&&(!alt_sentinel_frame||((uint32_t)(frame>>32)-(uint32_t)(alt_sentinel_frame>>32))<=1u)){alt_sentinel_frame=0;catherine_native_bar_alt.movie_seen=opacity!=0;alt_seed_kind=2;alt_seed_phase=7;alt_seed_enable=1;return;}
 else goto reject;
 alt_sentinel_frame=0;alt_seed_kind=13;alt_seed_phase=LD32(0x7000d0637cull);alt_seed_enable=LD8(0x7000d00b85ull);
 catherine_native_bar_alt.movie_seen=1;catherine_native_bar_alt.movie_job=job;catherine_native_bar_alt.movie_rootjob=rootjob;catherine_native_bar_alt.movie_rootdata=data;catherine_native_bar_alt.movie_texture=LD64(0x7000d00bb0ull);catherine_native_bar_alt.movie_id=LD32(0x7000d06380ull);return;
 reject:catherine_native_bar_alt.movie_seen=0;
}
void catherine_native_bar_alt_scalar(uint32_t opacity,uint32_t source_step,unsigned no_lounge){
 if(alt_seed_pending){if(no_lounge)alt_seed_movie(opacity);else alt_seed_pending=0;}
 if(alt_duplicate_gate){
  CatherineNativeBarAltContext*s=&catherine_native_bar_alt.current;const unsigned tick=catherine_timing_tick();const uint32_t expected=s->enable==0?(s->opacity+30u*tick>153?153:s->opacity+30u*tick):(s->opacity<30u*tick?0:s->opacity-30u*tick);
  s->opacity=opacity;if(source_step!=tick||opacity!=expected||!catherine_native_bar_alt_live(s)){catherine_native_bar_alt.movie_seen=0;alt_duplicate_gate=0;return;}if(s->scope==2&&opacity==0)catherine_native_bar_alt.movie_seen=0;return;
 }
 if(!catherine_native_bar_alt.active)return;catherine_native_bar_alt_sync();if(!catherine_native_bar_alt.active)return;
 CatherineNativeBarAltContext*s=&catherine_native_bar_alt.current;const unsigned tick=catherine_timing_tick();
 const uint32_t expected=s->enable==0?(s->opacity+30u*source_step>153?153:s->opacity+30u*source_step):(s->opacity<(s->mode==1?15u:30u)*source_step?0:s->opacity-(s->mode==1?15u:30u)*source_step);
 if(source_step>1||source_step!=tick||opacity!=expected){catherine_native_bar_alt.active=0;catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 s->opacity=opacity;if(!catherine_native_bar_alt_live(s)){catherine_native_bar_alt.active=0;catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.movie_seen=0;return;}
 /* A changed enable is disarmed by begin. Only the next actual authored
    update can arm its known new interval; there is no future-input promise. */
 if(source_step&&(uint32_t)s->frame!=0)s->armed=1;
 if(s->scope){alt_seed_kind=s->scope==1?13:2;alt_seed_phase=LD32(0x7000d0637cull);alt_seed_enable=s->enable;}
 catherine_native_bar_alt.interval=*s;if(s->scope==2&&opacity==0)catherine_native_bar_alt.movie_seen=0;
}
void catherine_native_bar_alt_creator(uint64_t caller){
 if(!catherine_native_bar_alt.active)return;catherine_native_bar_alt_sync();if(!catherine_native_bar_alt.active)return;
 if(catherine_native_bar_alt.called||caller!=0x700006c800ull){catherine_native_bar_alt.blocked=1;catherine_native_bar_alt.active=0;catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.count=0;memset(catherine_native_bar_alt.tags,0,sizeof catherine_native_bar_alt.tags);return;}
 ++catherine_native_bar_alt.called;
}
void catherine_native_bar_alt_end(void){if(alt_seed_pending)catherine_native_bar_alt.movie_seen=0;alt_seed_pending=0;alt_duplicate_gate=0;if(!catherine_native_bar_alt.active)return;if(catherine_native_bar_alt.called!=catherine_native_bar_alt.count||catherine_native_bar_alt.called>1){catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.count=0;memset(catherine_native_bar_alt.tags,0,sizeof catherine_native_bar_alt.tags);}catherine_native_bar_alt.active=0;}
void catherine_native_bar_alt_alloc(uint64_t batch,uint64_t quad){
 if(!catherine_native_bar_alt.active&&!catherine_native_bar_alt.count)return;
 catherine_native_bar_alt_sync();
 for(unsigned i=0;i<32;i++)if(catherine_native_bar_alt.tags[i].quad==quad){memset(&catherine_native_bar_alt.tags[i],0,sizeof catherine_native_bar_alt.tags[i]);--catherine_native_bar_alt.count;}
 catherine_native_bar_alt.last_batch=batch;catherine_native_bar_alt.last_quad=quad;catherine_native_bar_alt.last_allocation=++catherine_native_bar_alt.allocation;
 if(!catherine_native_bar_alt.last_allocation)catherine_native_bar_alt.last_allocation=++catherine_native_bar_alt.allocation;
}
void catherine_native_bar_alt_tag(uint64_t batch,uint64_t quad,uint64_t caller,const uint32_t*words){
 if(!catherine_native_bar_alt.active)return;catherine_native_bar_alt_sync();if(!catherine_native_bar_alt.active||catherine_native_bar_alt.blocked)return;
 if(!batch||!quad||batch!=catherine_native_bar_alt.last_batch||quad!=catherine_native_bar_alt.last_quad||!catherine_native_bar_alt.last_allocation||!catherine_native_bar_alt.called||catherine_native_bar_alt.called>1)return;
 if(caller!=0x700006c800ull||!catherine_native_bar_alt_live(&catherine_native_bar_alt.current))return;
 if(LD64(batch+0x48)!=catherine_native_bar_alt.current.texture||(LD32(batch+0xb0)!=UINT32_MAX&&LD32(batch+0xb0)!=0)||LD32(quad+0x10)!=4||LD64(quad+0x18)||LD32(quad+0x24)!=6)return;
 const uint32_t a=0xffffff00u|catherine_native_bar_alt.current.opacity,expected[4]={a,a,a,a};unsigned role=0;if(memcmp(words,expected,16)||catherine_native_bar_alt.current.suppressed)return;
 uint64_t vertices[4],link=LD64(quad+8);for(unsigned k=0;k<4;k++){if(!link)return;vertices[k]=LD64(link+0x18);if(!vertices[k])return;for(unsigned j=0;j<k;j++)if(vertices[k]==vertices[j])return;link=LD64(link+0x30);}if(link)return;
 for(unsigned i=0;i<32;i++)if(!catherine_native_bar_alt.tags[i].quad){CatherineNativeBarAltTag*t=&catherine_native_bar_alt.tags[i];t->c=catherine_native_bar_alt.current;t->batch=batch;t->quad=quad;t->allocation=catherine_native_bar_alt.last_allocation;t->role=role;memcpy(t->vertices,vertices,sizeof vertices);memcpy(t->words,words,16);++catherine_native_bar_alt.count;catherine_native_bar_alt.last_allocation=0;return;}
 catherine_native_bar_alt.blocked=1;catherine_native_bar_alt.interval.armed=0;catherine_native_bar_alt.count=0;memset(catherine_native_bar_alt.tags,0,sizeof catherine_native_bar_alt.tags);
}
static uint32_t catherine_native_bar_alt_reject(CatherineNativeBarAltTag*t,uint32_t original){t->c.armed=0;catherine_native_bar_alt.interval.armed=0;return original;}
static uint32_t catherine_native_bar_alt_math(const Cpu*cpu,CatherineNativeBarAltTag*t,uint32_t ordinal,uint32_t raw,uint32_t original){
 const unsigned host=_mm_getcsr();Cpu copy=*cpu;Cpu*c=&copy;rt_fpcr_sync(c);
 FP_SETS(0,fromint_s(c,t->c.opacity,32,1,0));c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);const uint32_t source=VS32(0);
 for(unsigned k=0;k<4;k++){uint32_t expected=source;if(LD32(t->vertices[k]+0x34)!=expected){_mm_setcsr(host);return catherine_native_bar_alt_reject(t,original);}}
 const uint32_t variable=1;
 const uint32_t expected=variable?source:0;if(raw!=expected){_mm_setcsr(host);return catherine_native_bar_alt_reject(t,original);}
 c->v[0]=raw;c->v[1]=0x437f0000u;fp_op_s(c,FOP_MUL,0,0,1);const uint32_t packed=(uint32_t)toint_s(c,VSF32(0),3,0,32,0);
 if((original&255u)!=packed||(original&0xffffff00u)!=0xffffff00u){_mm_setcsr(host);return catherine_native_bar_alt_reject(t,original);}
 if(!variable||!t->c.progress){_mm_setcsr(host);return original;}
 FP_SETS(0,fromint_s(c,t->c.opacity,32,1,0));c->v[1]=t->c.progress;c->v[2]=t->c.enable==0?0x41f00000u:(t->c.mode==1?0xc1700000u:0xc1f00000u);fp_op_s(c,FOP_MUL,1,1,2);fp_op_s(c,FOP_ADD,0,0,1);
 /* Integer bit ordering is valid for bounded finite nonnegative alpha. */
 if((uint32_t)VS32(0)&0x80000000u)c->v[0]=0;else if((uint32_t)VS32(0)>0x43190000u)c->v[0]=0x43190000u;
 c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);c->v[1]=0x3f800000u;fp_op_s(c,FOP_MUL,0,0,1);c->v[1]=0x437f0000u;fp_op_s(c,FOP_MUL,0,0,1);
 const uint32_t result=(original&0xffffff00u)|((uint32_t)toint_s(c,VSF32(0),3,0,32,0)&255u);_mm_setcsr(host);return result;
}
uint32_t catherine_native_bar_alt_bits(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t raw,uint32_t factor,uint32_t original){
 /* Do not move clock/policy/guest/FP access ahead of these host-only tests. */
 if(!catherine_native_bar_alt.count)return original;
 CatherineNativeBarAltTag*t=0;for(unsigned i=0;i<32;i++)if(catherine_native_bar_alt.tags[i].batch==batch&&catherine_native_bar_alt.tags[i].quad==quad){t=&catherine_native_bar_alt.tags[i];break;}
 if(!t)return original;
 if(catherine_native_bar_alt_sync()!=t->c.frame||catherine_native_bar_alt.blocked||!t->quad)return original;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(c->fpcr&0xc00000u)||c->fpcr!=t->c.fpcr||(LD8(0x7000d06360ull)&1u)){catherine_native_bar_alt.interval.armed=0;return original;}
 if(!t->c.armed)return original;
 if(!catherine_native_bar_alt_clock(t->c.frame)||!catherine_native_bar_alt_live(&t->c))return catherine_native_bar_alt_reject(t,original);
 if(c->x[30]!=0x700008488cull||ordinal>=4||vertex!=t->vertices[ordinal]||factor!=0x3f800000u)return catherine_native_bar_alt_reject(t,original);
 if(LD32(0x700071a190ull)!=0x437f0000u||LD64(batch+0x48)!=t->c.texture||(LD32(batch+0xb0)!=UINT32_MAX&&LD32(batch+0xb0)!=0)||LD32(batch+0x50)!=factor||LD32(quad+0x10)!=4||LD64(quad+0x18)||LD32(quad+0x24)!=6||c->x[26]<6||c->x[26]>65536)return catherine_native_bar_alt_reject(t,original);
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;k++){if(!link||LD64(link+0x18)!=t->vertices[k])return catherine_native_bar_alt_reject(t,original);link=LD64(link+0x30);}if(link)return catherine_native_bar_alt_reject(t,original);
 return catherine_native_bar_alt_math(c,t,ordinal,raw,original);
}
#endif
#ifdef __cplusplus
}
#endif
#endif
