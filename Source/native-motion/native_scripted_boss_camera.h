#ifndef CATHERINE_NATIVE_SCRIPTED_BOSS_CAMERA_H
#define CATHERINE_NATIVE_SCRIPTED_BOSS_CAMERA_H
#include <stdint.h>
#include <string.h>
#include <math.h>
/* BUILD-ONLY prototype. Authored filter state; current-parameter render flow.
 * The cache stores identity, parameter fingerprints and clocks, never outputs. */
typedef struct {
 uint64_t owner,model,stage,generation,frame,target;
 uint32_t before[7],desired[7],base[4],multiplier,mode,valid;
 uint32_t render[7],logical_update,render_valid,fraction;
} CatherineScriptedCameraFrame;
#ifdef __cplusplus
extern "C" {
#endif
int catherine_high_refresh_active(void);
int catherine_native_presentation_enabled(void);
uint64_t catherine_announcement_frame_clock(void);
float catherine_timing_progress(void);
unsigned catherine_timing_tick(void);
void catherine_scripted_boss_camera_reset(uint64_t);
unsigned catherine_scripted_boss_camera_begin(const Cpu*,uint64_t,uint32_t,uint64_t,const uint32_t*,const uint32_t*,uint32_t,CatherineScriptedCameraFrame*);
unsigned catherine_scripted_boss_camera_finish(const Cpu*,CatherineScriptedCameraFrame*);
uint64_t catherine_scripted_boss_camera_generation(void);
unsigned catherine_scripted_boss_camera_hold_completion(const Cpu*,uint64_t);
#ifdef __cplusplus
}
#endif
#ifdef CATHERINE_SCRIPTED_BOSS_CAMERA_IMPLEMENTATION
typedef struct {uint64_t owner,model,stage,generation,target;uint32_t parameters[13],epoch,tick_epoch,born_epoch,armed,valid;} ScriptCameraEvent;
static ScriptCameraEvent sc_events[16];
static uint64_t sc_owner_thread,sc_next_thread,sc_lifetime,sc_seen_lifetime,sc_fatal;
static _Thread_local uint64_t sc_thread;
static uint64_t sc_token(void){
 if(sc_thread)return sc_thread;uint64_t n=__atomic_load_n(&sc_next_thread,__ATOMIC_RELAXED);
 for(;;){if(n==UINT64_MAX){__atomic_store_n(&sc_fatal,1,__ATOMIC_RELEASE);return 0;}if(__atomic_compare_exchange_n(&sc_next_thread,&n,n+1,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED)){sc_thread=n+1;return sc_thread;}}
}
static int sc_foreign(void){uint64_t owner=__atomic_load_n(&sc_owner_thread,__ATOMIC_ACQUIRE);return __atomic_load_n(&sc_fatal,__ATOMIC_ACQUIRE)||(owner&&owner!=sc_token());}
static int sc_claim(void){
 if(sc_foreign())return 0;uint64_t token=sc_token(),zero=0;if(!token)return 0;
 __atomic_compare_exchange_n(&sc_owner_thread,&zero,token,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
 if(__atomic_load_n(&sc_owner_thread,__ATOMIC_ACQUIRE)!=token)return 0;
 uint64_t life=__atomic_load_n(&sc_lifetime,__ATOMIC_ACQUIRE);if(life!=sc_seen_lifetime){memset(sc_events,0,sizeof sc_events);sc_seen_lifetime=life;}return 1;
}
void catherine_scripted_boss_camera_reset(uint64_t owner){
 if(!__atomic_load_n(&sc_owner_thread,__ATOMIC_ACQUIRE))return;
 if(!sc_foreign()){for(unsigned i=0;i<16;++i)if(sc_events[i].owner==owner)sc_events[i].valid=0;return;}
 uint64_t n=__atomic_load_n(&sc_lifetime,__ATOMIC_RELAXED);
 for(;;){if(n==UINT64_MAX){__atomic_store_n(&sc_fatal,1,__ATOMIC_RELEASE);return;}if(__atomic_compare_exchange_n(&sc_lifetime,&n,n+1,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))return;}
}
static unsigned sc_refuse(uint64_t owner){
 if(sc_thread&&__atomic_load_n(&sc_owner_thread,__ATOMIC_ACQUIRE)==sc_thread)for(unsigned i=0;i<16;++i)if(sc_events[i].owner==owner)sc_events[i].valid=0;
 return 0;
}
static float sc_float(uint32_t b){float x;memcpy(&x,&b,4);return x;}
/* All pointers passed here have already passed exact type fences. A non-Class13
 * key is a host profile/action token, never a guest target pointer. */
/* Finite main-campaign branch0 classification from selected VT128 dispatches.
 * Inputs and recurrence remain actual196850 operands, not inferred poses. */
static int sc_branch0_key(uint64_t owner,uint64_t vt,uint32_t night,uint32_t floor,uint32_t action,uint64_t*key){
 static const struct {uint64_t vt;uint32_t kind,night,floor,last_action;} profiles[]={
  {0x7000ac2220ull,3,4,2,9},
  {0x7000ac23d8ull,1,2,3,8},
  {0x7000ac2588ull,2,3,3,9},
  {0x7000ac2738ull,4,6,4,9},
  {0x7000ac28e8ull,5,5,3,9},
  {0x7000ac2a98ull,6,8,1,9},
  {0x7000ac2c48ull,7,7,5,5},
  {0x7000ac2e20ull,8,9,5,5},
  {0x7000ac2fd0ull,9,9,6,5},
  {0x7000ac34e0ull,13,10,4,8},
 };
 if(LD32(owner+0x1a8)!=0)return 0;
 for(unsigned i=0;i<sizeof profiles/sizeof profiles[0];++i){
  if(vt!=profiles[i].vt)continue;
  if(LD32(owner+0x148)!=profiles[i].kind||night!=profiles[i].night||
     (floor!=profiles[i].floor&&!(profiles[i].kind==6&&floor==2))||action<2||action>profiles[i].last_action)return 0;
  /* Original Class13 Goal phases retain their pointer key; only phase5 uses generic0. */
  if(profiles[i].kind==13&&action==8&&LD32(owner+0x6b0)!=5)return 0;
  *key=0xc000000000000000ull|((uint64_t)profiles[i].kind<<48)|((uint64_t)night<<32)|((uint64_t)floor<<24)|((uint64_t)action<<8);return 1;
 }
 return 0;
}
static int sc_nonzero_key(uint64_t owner,uint64_t vt,uint32_t night,uint32_t floor,uint32_t action,uint64_t*key){
 uint32_t kind=0,expected_night=0,expected_floor=0;
 if(vt==0x7000ac2220ull){kind=3u;expected_night=4u;expected_floor=2u;}
 if(vt==0x7000ac23d8ull){kind=1u;expected_night=2u;expected_floor=3u;}
 if(vt==0x7000ac2588ull){kind=2u;expected_night=3u;expected_floor=3u;}
 if(vt==0x7000ac2738ull){kind=4u;expected_night=6u;expected_floor=4u;}
 if(vt==0x7000ac28e8ull){kind=5u;expected_night=5u;expected_floor=3u;}
 if(vt==0x7000ac2a98ull){kind=6u;expected_night=8u;expected_floor=1u;}
 if(vt==0x7000ac2c48ull){kind=7u;expected_night=7u;expected_floor=5u;}
 if(vt==0x7000ac2e20ull){kind=8u;expected_night=9u;expected_floor=5u;}
 if(vt==0x7000ac2fd0ull){kind=9u;expected_night=9u;expected_floor=6u;}
 if(!kind||night!=expected_night||(floor!=expected_floor&&!(kind==6&&floor==2u)))return 0;
 if(LD32(owner+0x148)!=kind)return 0;
 uint32_t branch=LD32(owner+0x1a8);unsigned maximum=0;
 if(kind==3u)maximum=9u;
 if(kind==1u)maximum=8u;
 if(kind==2u)maximum=9u;
 if(kind==4u)maximum=9u;
 if(kind==5u)maximum=9u;
 if(kind==6u)maximum=9u;
 if(kind==7u)maximum=5u;
 if(kind==8u)maximum=5u;
 if(kind==9u)maximum=5u;
 if(action<2u||action>maximum)return 0;
 unsigned allowed=(branch==1u&&kind!=7u)||(branch==13u&&(kind==7u||kind==8u||kind==9u));
 if(!allowed)return 0;
 *key=0xc000000000000000ull|((uint64_t)kind<<48)|((uint64_t)night<<32)|((uint64_t)floor<<24)|((uint64_t)action<<8)|branch;return 1;
}
static int sc_legacy_key(uint64_t owner,uint64_t vt,uint32_t night,uint32_t floor,uint32_t action,uint64_t*key){
 if(vt==0x7000ac34e0ull){
  if(night!=10||floor!=4||action!=8)return 0;
  uint32_t phase=LD32(owner+0x6b0);if(phase!=1&&phase!=3&&phase!=4)return 0;
  *key=LD64(owner+0x6b8);return *key!=0;
 }
 uint32_t kind=vt==0x7000ac2e20ull?8:vt==0x7000ac2fd0ull?9:0;
 if(!kind||LD32(owner+0x148)!=kind||night!=9||floor!=(kind==8?5u:6u))return 0;
 uint32_t phase;
 if(action==3){phase=LD32(owner+0x508);if(phase<(kind==8?1u:2u)||phase>3)return 0;}
 else if(action==4){
  phase=LD32(owner+(kind==8?0x540:0x510));
  uint32_t branch=LD32(owner+0x1a8);
  if(branch==1u){if(phase<(kind==8?1u:2u)||phase>(kind==8?2u:3u))return 0;}
  else if(branch==13u){if(phase<(kind==8?3u:4u)||phase>(kind==8?4u:5u))return 0;}
  else return 0;
  *key=0x8000000000000000ull|((uint64_t)kind<<32)|(4ull<<8)|branch;return 1;
 }
 else if(action==5){phase=LD32(owner+(kind==8?0x610:0x5e0));if(phase<2||phase>3)return 0;}
 else return 0;
 *key=0x8000000000000000ull|((uint64_t)kind<<32)|action;return 1;
}
static int sc_profile_key(uint64_t owner,uint64_t vt,uint64_t stage,uint64_t*key){
 if(!stage||LD64(stage)!=0x7000ad96e0ull)return 0;
 uint64_t h=LD64(0x7000cca5d8ull),world=h?LD64(h):0;
 if(!world||LD64(world)!=0x7000ad96e0ull||LD64(world+0x668)!=stage)return 0;
 uint32_t action=LD32(owner+0x19c),night=LD32(stage+0x18),floor=LD32(stage+0x1c);
 if(sc_legacy_key(owner,vt,night,floor,action,key))return 1;
 if(sc_branch0_key(owner,vt,night,floor,action,key))return 1;
 return sc_nonzero_key(owner,vt,night,floor,action,key);
}

unsigned catherine_scripted_boss_camera_begin(const Cpu*c,uint64_t owner,uint32_t flags,uint64_t generation,const uint32_t*eye,const uint32_t*target,uint32_t multiplier,CatherineScriptedCameraFrame*f){
 memset(f,0,sizeof*f);
 if(!(flags&32u)||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||c->fpcr||sc_foreign()){return sc_refuse(owner);}
 if(LD8(0x7000d06360ull)&1u)return sc_refuse(owner);
 if(!owner)return sc_refuse(owner);uint64_t vt=LD64(owner);
 if(vt!=0x7000ac2220ull&&vt!=0x7000ac23d8ull&&vt!=0x7000ac2588ull&&vt!=0x7000ac2738ull&&vt!=0x7000ac28e8ull&&vt!=0x7000ac2a98ull&&vt!=0x7000ac2c48ull&&vt!=0x7000ac2e20ull&&vt!=0x7000ac2fd0ull&&vt!=0x7000ac34e0ull)return sc_refuse(owner);
 if(LD32(owner+0x190)!=1||LD32(owner+0x194)!=1)return sc_refuse(owner);
 uint64_t target_object=0;
 uint64_t model=LD64(owner+0x20);if(!model||LD64(model)!=0x70009f5a10ull)return sc_refuse(owner);
 uint64_t h=LD64(0x7000cca5d8ull),world=h?LD64(h):0;if(!world||LD64(world)!=0x7000ad96e0ull)return sc_refuse(owner);
 uint64_t stage=LD64(world+0x668);if(!stage||LD64(stage)!=0x7000ad96e0ull)return sc_refuse(owner);
 if(LD8(stage+0x28)||LD32(stage+0x494)||!sc_profile_key(owner,vt,stage,&target_object))return sc_refuse(owner);
 uint64_t frame=catherine_announcement_frame_clock();uint32_t db=(uint32_t)frame;float dt=sc_float(db),p=catherine_timing_progress();
 if(!generation||!(frame>>32)||!isfinite(dt)||dt<0.f||dt>.1f||LD32(0x70031cc1e8ull)!=db||!isfinite(p)||p<0.f||p>=1.f)return sc_refuse(owner);
 if(!isfinite(sc_float(multiplier))||!(sc_float(multiplier)>0.f))return sc_refuse(owner);
 for(unsigned i=0;i<7;++i){uint32_t v=LD32(owner+(i<4?0x360+4*i:0x380+4*(i-4)));uint32_t d=i<4?eye[i]:target[i-4];if(!isfinite(sc_float(v))||!isfinite(sc_float(d)))return sc_refuse(owner);f->before[i]=v;f->desired[i]=d;}
 if(!sc_claim())return sc_refuse(owner);
 f->owner=owner;f->target=target_object;f->model=model;f->stage=stage;f->generation=generation;f->frame=frame;f->mode=LD32(owner+0x1a4);f->multiplier=multiplier;f->valid=1;return 1;
}
static uint32_t sc_step(Cpu*q,uint32_t current,uint32_t target,uint32_t base,uint32_t multiplier){
 q->v[0]=current;q->v[1]=target;q->v[2]=base;q->v[3]=multiplier;
 fp_op_s(q,FOP_SUB,1,1,0);fp_op_s(q,FOP_MUL,1,1,2);fp_op_s(q,FOP_MUL,1,1,3);fp_op_s(q,FOP_ADD,0,0,1);return(uint32_t)q->v[0];
}
static void sc_evaluate(const Cpu*c,const uint32_t*current,const uint32_t*desired,const uint32_t*base,uint32_t multiplier,float p,uint32_t*out){
 unsigned mx=__builtin_ia32_stmxcsr();Cpu q=*c;rt_fpcr_sync(&q);
 for(unsigned i=0;i<7;++i){uint32_t cur=current[i];out[i]=cur;if(p==0.f)continue;
  uint32_t b=base[i<4?0:(i==4?1:(i==5?2:3))];uint32_t next=sc_step(&q,cur,desired[i],b,multiplier);
  q.v[0]=b;q.v[1]=multiplier;fp_op_s(&q,FOP_MUL,0,0,1);float gain=sc_float((uint32_t)q.v[0]);
  float w=(float)(-expm1(log1p(-(double)gain)*(double)p)/(double)gain);uint32_t wb;memcpy(&wb,&w,4);
  q.v[0]=cur;q.v[1]=next;q.v[2]=wb;fp_op_s(&q,FOP_SUB,1,1,0);fp_op_s(&q,FOP_MUL,1,1,2);fp_op_s(&q,FOP_ADD,0,0,1);out[i]=(uint32_t)q.v[0];
 }
 __builtin_ia32_ldmxcsr(mx);
}
unsigned catherine_scripted_boss_camera_finish(const Cpu*c,CatherineScriptedCameraFrame*f){
 if(!f->valid)return 0;
 if(sc_foreign()||catherine_announcement_frame_clock()!=f->frame||catherine_scripted_boss_camera_generation()!=f->generation||__atomic_load_n(&sc_lifetime,__ATOMIC_ACQUIRE)!=sc_seen_lifetime)return sc_refuse(f->owner);
 const uint32_t epoch=(uint32_t)(f->frame>>32);uint32_t parameters[13];
 memcpy(parameters,f->desired,28);memcpy(parameters+7,f->base,16);parameters[11]=f->multiplier;parameters[12]=f->mode;
 uint64_t vt=LD64(f->owner),key=0;
 if((vt!=0x7000ac2220ull&&vt!=0x7000ac23d8ull&&vt!=0x7000ac2588ull&&vt!=0x7000ac2738ull&&vt!=0x7000ac28e8ull&&vt!=0x7000ac2a98ull&&vt!=0x7000ac2c48ull&&vt!=0x7000ac2e20ull&&vt!=0x7000ac2fd0ull&&vt!=0x7000ac34e0ull)||LD64(f->owner+0x20)!=f->model||LD64(f->model)!=0x70009f5a10ull)return sc_refuse(f->owner);
 if(!sc_profile_key(f->owner,vt,f->stage,&key)||key!=f->target)return sc_refuse(f->owner);
 for(unsigned i=0;i<4;++i){float b=sc_float(f->base[i]),m=sc_float(f->multiplier);double g=(double)b*(double)m;if(!isfinite(b)||!(g>=0x1p-126&&g<1.-0x1p-24))return sc_refuse(f->owner);}
 ScriptCameraEvent*e=0,*free_slot=0;
 for(unsigned i=0;i<16;++i){if(!sc_events[i].valid){if(!free_slot)free_slot=&sc_events[i];continue;}if(sc_events[i].owner==f->owner){e=&sc_events[i];break;}}
 /* Proven Class8/action3 follows the current actor transform (Source1a8==1).
  * Its desired values are current inputs, not a new lifetime on every render. */
 if(e&&((vt==0x7000ac2e20ull&&f->target==(0x8000000000000000ull|(8ull<<32)|3ull))||
    ((vt==0x7000ac2e20ull||vt==0x7000ac2fd0ull)&&
     f->target==(0x8000000000000000ull|((uint64_t)(vt==0x7000ac2e20ull?8u:9u)<<32)|(4ull<<8)|(LD32(f->owner+0x1a8ull)))))&&
    e->target==f->target&&e->model==f->model&&e->stage==f->stage&&e->generation==f->generation&&
    !memcmp(e->parameters+7,parameters+7,6*sizeof(uint32_t))&&
    (epoch==e->epoch||epoch-e->epoch==1u||(e->epoch==0xffffffffu&&epoch==1u))&&
    (LD32(f->owner+0x1a8ull)==1u||((f->target&0xff00ull)==0x400ull&&LD32(f->owner+0x1a8ull)==13u)))memcpy(e->parameters,parameters,7*sizeof(uint32_t));
 if(e&&(f->target&0xc000000000000000ull)==0xc000000000000000ull&&
    e->target==f->target&&e->model==f->model&&e->stage==f->stage&&e->generation==f->generation&&
    !memcmp(e->parameters+7,parameters+7,6*sizeof(uint32_t))&&
    (epoch==e->epoch||epoch-e->epoch==1u||(e->epoch==0xffffffffu&&epoch==1u)))memcpy(e->parameters,parameters,7*sizeof(uint32_t));
 if(e&&(e->target!=f->target||e->model!=f->model||e->stage!=f->stage||e->generation!=f->generation||memcmp(e->parameters,parameters,sizeof parameters)||(epoch!=e->epoch&&epoch-e->epoch!=1u&&!(e->epoch==0xffffffffu&&epoch==1u)))){e->valid=0;free_slot=e;e=0;}
 if(!e){if(!free_slot)return sc_refuse(f->owner);e=free_slot;memset(e,0,sizeof*e);e->owner=f->owner;e->target=f->target;e->model=f->model;e->stage=f->stage;e->generation=f->generation;memcpy(e->parameters,parameters,sizeof parameters);e->born_epoch=epoch;e->valid=1;}
 for(unsigned i=0;i<7;++i){uint32_t v=LD32(f->owner+(i<4?0x360+4*i:0x380+4*(i-4)));if(!isfinite(sc_float(v))){e->valid=0;return sc_refuse(f->owner);}}
 unsigned logical=catherine_timing_tick()&&e->tick_epoch!=epoch;
 if(logical){e->tick_epoch=epoch;e->armed=1;}else for(unsigned i=0;i<7;++i)ST32(f->owner+(i<4?0x360+4*i:0x380+4*(i-4)),f->before[i]);
 f->logical_update=logical;e->epoch=epoch;
 float p=(e->armed&&e->born_epoch!=epoch)?catherine_timing_progress():0.f;memcpy(&f->fraction,&p,4);
 uint32_t current[7];for(unsigned i=0;i<7;++i)current[i]=LD32(f->owner+(i<4?0x360+4*i:0x380+4*(i-4)));
 sc_evaluate(c,current,f->desired,f->base,f->multiplier,p,f->render);f->render_valid=1;return 1;
}
unsigned catherine_scripted_boss_camera_hold_completion(const Cpu*c,uint64_t owner){
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||c->fpcr||sc_foreign())return 0;
 if(!sc_thread||__atomic_load_n(&sc_owner_thread,__ATOMIC_ACQUIRE)!=sc_thread)return 0;
 uint64_t generation=catherine_scripted_boss_camera_generation();if(!generation)return 0;
 ScriptCameraEvent*e=0;for(unsigned i=0;i<16;++i)if(sc_events[i].valid&&sc_events[i].owner==owner&&sc_events[i].generation==generation){e=&sc_events[i];break;}
 if(!e||!owner||LD64(owner)!=0x7000ac34e0ull||LD64(owner+0x20)!=e->model||LD64(e->model)!=0x70009f5a10ull)return 0;
 if(__atomic_load_n(&sc_lifetime,__ATOMIC_ACQUIRE)!=sc_seen_lifetime)return 0;
 uint64_t h=LD64(0x7000cca5d8ull),world=h?LD64(h):0;if(!world||LD64(world)!=0x7000ad96e0ull)return 0;
 uint64_t stage=LD64(world+0x668);if(!stage||stage!=e->stage||LD64(stage)!=0x7000ad96e0ull)return 0;
 if(LD32(stage+0x18)!=10||LD32(stage+0x1c)!=4||LD8(stage+0x28)||LD32(stage+0x494))return 0;
 if(!(LD32(owner+0x10)&32u)||LD64(owner+0x6b8)!=e->target||(LD8(0x7000d06360ull)&1u)||LD32(owner+0x190)!=1||LD32(owner+0x194)!=1||LD32(owner+0x19c)!=8||LD32(owner+0x6b0)!=1)return 0;
 uint64_t frame=catherine_announcement_frame_clock();uint32_t epoch=(uint32_t)(frame>>32),db=(uint32_t)frame;float dt=sc_float(db);
 if(!epoch||!isfinite(dt)||dt<0.f||dt>.1f||LD32(0x70031cc1e8ull)!=db||(epoch!=e->epoch&&epoch-e->epoch!=1u&&!(e->epoch==0xffffffffu&&epoch==1u)))return 0;
 return !catherine_timing_tick();
}

#endif
#endif
