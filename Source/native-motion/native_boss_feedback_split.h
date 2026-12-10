#ifndef CATHERINE_NATIVE_BOSS_FEEDBACK_SPLIT_H
#define CATHERINE_NATIVE_BOSS_FEEDBACK_SPLIT_H
/* BUILD ONLY. Closed observed .2 radius modes; other modes remain original.
 * Logical current is authored; only the actual shader operand is continuous. */
#include <stdint.h>
#include <string.h>
#include <math.h>
int catherine_high_refresh_active(void);
int catherine_native_presentation_enabled(void);
uint64_t catherine_announcement_frame_clock(void);
typedef struct {
 uint64_t owner,effect,world,stage,task,base_pair;
 uint32_t epoch,read_epoch,note_epoch,mode,initial,target,gain,post_bits,valid,read_valid,read_logical,blocked,blocked_epoch;
 double elapsed;
} CatherineBossFeedbackSplit;
typedef char CatherineBossFeedbackSplitSize[(sizeof(CatherineBossFeedbackSplit)==112)?1:-1];
#ifdef __cplusplus
extern "C" {
#endif
void catherine_native_boss_feedback_reset(uint64_t);
uint32_t catherine_native_boss_feedback_current_bits(const Cpu*,uint64_t,uint64_t,uint64_t,uint32_t);
void catherine_native_boss_feedback_note(const Cpu*,uint64_t,uint64_t,uint64_t,uint32_t,uint32_t,uint32_t,uint32_t);
uint32_t catherine_native_boss_feedback_shader_bits(const Cpu*,uint64_t,uint32_t,unsigned*);
static inline uint32_t catherine_native_boss_feedback_shader_operand(const Cpu*c,uint64_t e,uint32_t value){return catherine_native_boss_feedback_shader_bits(c,e,value,0);}
#ifdef __cplusplus
}
#endif
#ifdef CATHERINE_BOSS_FEEDBACK_IMPLEMENTATION
static CatherineBossFeedbackSplit catherine_boss_feedback[32];
static uint64_t bf_owner_thread,bf_next_thread,bf_lifetime_generation,bf_fatal,bf_seen_generation;
static _Thread_local uint64_t bf_tls_thread;
static uint64_t bf_token(void){
 if(bf_tls_thread)return bf_tls_thread;uint64_t value=__atomic_load_n(&bf_next_thread,__ATOMIC_RELAXED);
 for(;;){if(value==UINT64_MAX){__atomic_store_n(&bf_fatal,1,__ATOMIC_RELEASE);return 0;}uint64_t next=value+1;if(__atomic_compare_exchange_n(&bf_next_thread,&value,next,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED)){bf_tls_thread=next;return next;}}
}
static int bf_owner_entry(void){
 uint64_t owner=__atomic_load_n(&bf_owner_thread,__ATOMIC_ACQUIRE);if(!owner||__atomic_load_n(&bf_fatal,__ATOMIC_ACQUIRE)||owner!=bf_token())return 0;
 uint64_t generation=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE);if(generation!=bf_seen_generation){memset(catherine_boss_feedback,0,sizeof catherine_boss_feedback);bf_seen_generation=generation;}return 1;
}
static int bf_claim(void){
 if(__atomic_load_n(&bf_fatal,__ATOMIC_ACQUIRE))return 0;uint64_t token=bf_token();if(!token)return 0;uint64_t expected=0;
 __atomic_compare_exchange_n(&bf_owner_thread,&expected,token,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);return bf_owner_entry();
}
static int bf_foreign(void){uint64_t owner=__atomic_load_n(&bf_owner_thread,__ATOMIC_ACQUIRE);return __atomic_load_n(&bf_fatal,__ATOMIC_ACQUIRE)||(owner&&owner!=bf_token());}
static float bf_float(uint32_t b){float x;memcpy(&x,&b,4);return x;}
void catherine_native_boss_feedback_reset(uint64_t owner){
 if(!__atomic_load_n(&bf_owner_thread,__ATOMIC_ACQUIRE))return;
 if(bf_owner_entry()){for(unsigned i=0;i<32;++i)if(catherine_boss_feedback[i].owner==owner)memset(&catherine_boss_feedback[i],0,sizeof catherine_boss_feedback[i]);return;}
 uint64_t generation=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_RELAXED);for(;;){if(generation==UINT64_MAX){__atomic_store_n(&bf_fatal,1,__ATOMIC_RELEASE);return;}if(__atomic_compare_exchange_n(&bf_lifetime_generation,&generation,generation+1,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))return;}
}
static int bf_enabled(const Cpu*c){return catherine_high_refresh_active()&&catherine_native_presentation_enabled()&&!(LD8(0x7000d06360ULL)&1)&&!(c->fpcr&0xc00000U);}
static uint32_t bf_step(Cpu*q,uint32_t cur,uint32_t target,uint32_t gain){
 q->v[8]=cur;q->v[0]=target;q->v[2]=gain;fp_op_s(q,FOP_SUB,1,0,8);fp_op_s(q,FOP_MUL,1,1,2);
 uint32_t magnitude=(uint32_t)q->v[1]&0x7fffffffU;fp_op_s(q,FOP_ADD,1,8,1);
 return bf_float(magnitude)<bf_float(0x3c23d70aU)?target:(uint32_t)q->v[1];
}
static uint32_t bf_logical(Cpu*q,const CatherineBossFeedbackSplit*s,unsigned n){uint32_t v=s->initial;for(unsigned i=0;i<n&&v!=s->target;++i)v=bf_step(q,v,s->target,s->gain);return v;}
static uint32_t bf_visual(Cpu*q,const CatherineBossFeedbackSplit*s){
 unsigned n=(unsigned)floor(s->elapsed);uint32_t base=bf_logical(q,s,n+1);double p=s->elapsed-floor(s->elapsed);
 if(!p||base==s->target)return base;uint32_t next=bf_step(q,base,s->target,s->gain);
 double gain=bf_float(s->gain);float w=(float)(-expm1(log1p(-gain)*p)/gain);uint32_t wb;memcpy(&wb,&w,4);
 q->v[0]=base;q->v[1]=next;q->v[2]=wb;fp_op_s(q,FOP_SUB,1,1,0);fp_op_s(q,FOP_MUL,1,1,2);fp_op_s(q,FOP_ADD,0,0,1);return(uint32_t)q->v[0];
}
typedef struct{uint64_t world,stage,task;uint32_t mode,epoch,dt,target;} BfScope;
static int bf_scope(uint64_t owner,uint64_t effect,BfScope*out){
 if(!owner||LD64(owner)!=LD64(0x7000ccb200ULL)+16||!effect||LD64(effect)!=0x70009f5b38ULL)return 0;
 uint64_t h=LD64(0x7000cca5d8ULL),world=h?LD64(h):0,vt=LD64(0x7000ccb650ULL)+16;
 if(!world||LD64(world)!=vt)return 0;uint64_t stage=LD64(world+0x668);
 if(!stage||LD64(stage)!=vt)return 0;uint32_t night=LD32(stage+0x18);
 if(night<1||night>10||LD8(stage+0x28)||LD32(stage+0x494))return 0;
 h=LD64(0x7000ccb640ULL);uint64_t task=h?LD64(h):0;
 if(!task||LD64(task)!=LD64(0x7000ccb638ULL)+16||LD32(task+8)!=32)return 0;
 uint32_t flags=LD32(owner+8),phase=LD32(owner+0x18),metric=LD32(owner+0x70),mode=0;
 if(flags==3&&phase==0&&metric==1)mode=1;else if(flags==1&&phase==0x400&&metric==0)mode=2;else if((phase&~0xc00u)==0x1100u&&((flags==1&&metric==0)||(flags==3&&metric==1)))mode=3;
 if(!mode||!LD8(effect+0x28)||LD8(effect+0x58))return 0;
 uint32_t desired=mode==1?0x41200000u:0;
 if(mode==3){uint64_t ah=LD64(0x7000cc9f98ULL),app=ah?LD64(ah):0;if(!app||LD64(app)!=LD64(0x7000cc9f80ULL)+16)return 0;
  uint32_t deadline=LD32(owner+0x74),now=LD32(app+0x6c),da=deadline&0x7fffffffu,na=now&0x7fffffffu;
  if(da>=0x7f800000u||na>=0x7f800000u||(da&&da<0x800000u)||(na&&na<0x800000u))return 0;
  desired=bf_float(deadline)<bf_float(now)?0:LD32(owner+0x68);if(desired!=0&&desired!=0x41a00000u)return 0;
 }

 uint64_t frame=catherine_announcement_frame_clock();uint32_t db=(uint32_t)frame;if(!(frame>>32)||db>0x3dcccccdU)return 0;
 *out=(BfScope){world,stage,task,mode,(uint32_t)(frame>>32),db,desired};return 1;
}
static CatherineBossFeedbackSplit*bf_find(uint64_t owner){for(unsigned i=0;i<32;++i)if(catherine_boss_feedback[i].valid&&catherine_boss_feedback[i].owner==owner)return&catherine_boss_feedback[i];return 0;}
static int bf_same(const CatherineBossFeedbackSplit*s,const BfScope*b,uint64_t effect){return s->effect==effect&&s->world==b->world&&s->stage==b->stage&&s->task==b->task&&s->mode==b->mode&&s->target==b->target;}
uint32_t catherine_native_boss_feedback_current_bits(const Cpu*c,uint64_t owner,uint64_t effect,uint64_t caller,uint32_t original){
 if(caller!=0x7000195ea0ULL||!bf_owner_entry()||!bf_enabled(c))return original;
 uint64_t lifetime=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE);
 CatherineBossFeedbackSplit*s=bf_find(owner);if(!s)return original;BfScope b;
 if(!bf_scope(owner,effect,&b)||!bf_same(s,&b,effect)||original!=s->post_bits||LD32(owner+0x68)!=s->target){s->valid=0;return original;}
 if(((uint32_t)(b.epoch-s->epoch))&0x80000000U){s->valid=0;s->blocked=1;s->blocked_epoch=b.epoch;return original;}
 unsigned mx=__builtin_ia32_stmxcsr();Cpu q=*c;rt_fpcr_sync(&q);
 if(b.epoch!=s->epoch){s->epoch=b.epoch;s->elapsed+=fmin((double)bf_float(b.dt)*30.,1.);if(s->elapsed>256)s->elapsed=256;}
 uint32_t result=bf_logical(&q,s,(unsigned)floor(s->elapsed));__builtin_ia32_ldmxcsr(mx);
 if(lifetime!=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE))return original;
 s->read_epoch=b.epoch;s->read_valid=1;s->read_logical=result;return result;
}
void catherine_native_boss_feedback_note(const Cpu*c,uint64_t owner,uint64_t effect,uint64_t caller,uint32_t current,uint32_t target,uint32_t gain,uint32_t authored){
 if(caller!=0x7000195ea0ULL||bf_foreign()||!bf_enabled(c))return;BfScope b;CatherineBossFeedbackSplit*s=bf_owner_entry()?bf_find(owner):0;
 if(!bf_scope(owner,effect,&b)||current>0x42000000U||gain!=(b.mode==3?0x3f000000u:((b.mode==1&&current>0x41200000u)?0x3d4ccccdu:0x3e4ccccdu))||target!=b.target){if(s)s->valid=0;return;}
 if(!bf_claim())return;s=bf_find(owner);uint64_t lifetime=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE);
 for(unsigned i=0;i<32;++i)if(catherine_boss_feedback[i].owner==owner&&catherine_boss_feedback[i].blocked&&catherine_boss_feedback[i].blocked_epoch==b.epoch)return;
 unsigned mx=__builtin_ia32_stmxcsr();Cpu q=*c;rt_fpcr_sync(&q);unsigned exact=bf_step(&q,current,target,gain)==authored;__builtin_ia32_ldmxcsr(mx);if(!exact){if(s)s->valid=0;return;}
 if(lifetime!=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE))return;
 int reset=!s||!bf_same(s,&b,effect)||s->target!=target||s->gain!=gain||!s->read_valid||s->read_epoch!=b.epoch||s->read_logical!=current;
 if(reset){if(!s)for(unsigned i=0;i<32;++i)if(!catherine_boss_feedback[i].valid){s=&catherine_boss_feedback[i];break;}if(!s)return;memset(s,0,sizeof*s);s->owner=owner;s->effect=effect;s->world=b.world;s->stage=b.stage;s->task=b.task;s->mode=b.mode;s->epoch=b.epoch;s->initial=current;s->target=target;s->gain=gain;s->valid=1;}
 s->post_bits=authored;s->note_epoch=b.epoch;s->base_pair=LD64(effect+0x38);s->read_valid=0;
}
uint32_t catherine_native_boss_feedback_shader_bits(const Cpu*c,uint64_t effect,uint32_t original,unsigned*qualified){
 if(qualified)*qualified=0;if(!bf_owner_entry()||!bf_enabled(c))return original;uint64_t lifetime=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE);CatherineBossFeedbackSplit*s=0;
 for(unsigned i=0;i<32;++i)if(catherine_boss_feedback[i].valid&&catherine_boss_feedback[i].effect==effect){if(s)return original;s=&catherine_boss_feedback[i];}if(!s)return original;
 BfScope b;if(!bf_scope(s->owner,effect,&b)||!bf_same(s,&b,effect)||(((uint32_t)(b.epoch-s->note_epoch))&0x80000000U)||LD32(s->owner+0x68)!=s->target||LD32(effect+0x40)!=s->post_bits||original!=s->post_bits||LD64(effect+0x38)!=s->base_pair)return original;
 unsigned mx=__builtin_ia32_stmxcsr();Cpu q=*c;rt_fpcr_sync(&q);uint32_t result=bf_visual(&q,s);__builtin_ia32_ldmxcsr(mx);if(lifetime!=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE))return original;if(qualified)*qualified=1;return result;
}
#endif
#endif
