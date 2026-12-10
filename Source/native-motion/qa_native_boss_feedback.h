#ifndef CATHERINE_NATIVE_BOSS_FEEDBACK_QA_H
#define CATHERINE_NATIVE_BOSS_FEEDBACK_QA_H
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
/* BUILD ONLY. Actual helper result + actual Source packet inputs, never GPU output. */
typedef struct{
 uint64_t sequence,frame,producer_serial,owner,effect,world,stage,task,generation,elapsed_bits,base_pair,thread;
 uint32_t kind,qualified,original,returned,current,target,gain,authored,job_flags,embedded_flags,metric,core_initial,event_age,timing_tick,core_post,fpcr,validity;
 unsigned char packet[28];
} CatherineBossFeedbackQaSample;
typedef char CatherineBossFeedbackQaSize[(sizeof(CatherineBossFeedbackQaSample)==192)?1:-1];
#ifdef __cplusplus
extern "C"{
#endif
extern volatile uint64_t qa_boss_feedback_sequence,qa_boss_feedback_epoch,qa_boss_feedback_faults;
extern CatherineBossFeedbackQaSample qa_boss_feedback_samples[4096];
void qa_boss_feedback_note(const Cpu*,uint64_t,uint64_t,uint64_t,uint32_t,uint32_t,uint32_t,uint32_t);
void qa_boss_feedback_reset(uint64_t);
uint32_t qa_boss_feedback_shader_operand(const Cpu*,uint64_t,uint32_t);
void qa_boss_feedback_packet(const Cpu*,uint64_t,uint64_t);
uint32_t qa_boss_color_gain(const Cpu*,uint64_t,uint64_t,uint32_t);
void qa_boss_color_sink(const Cpu*,uint64_t,uint64_t,uint64_t,uint64_t,uint32_t);
#ifdef __cplusplus
}
#endif
#ifdef CATHERINE_BOSS_FEEDBACK_QA_IMPLEMENTATION
/* This implementation follows the real core implementation in unit16 only.
 * It reads current parameter metadata only AFTER actual qualification. */
__attribute__((used)) volatile uint64_t qa_boss_feedback_sequence=0,qa_boss_feedback_epoch=0,qa_boss_feedback_faults=0;
__attribute__((used)) CatherineBossFeedbackQaSample qa_boss_feedback_samples[4096];
static unsigned bfqa_lock_word,bfqa_mode;
static uint64_t bfqa_serial,bfqa_next_thread;
static _Thread_local uint64_t bfqa_thread;
static uint64_t bfqa_thread_id(void){if(bfqa_thread)return bfqa_thread;uint64_t n=__atomic_load_n(&bfqa_next_thread,__ATOMIC_RELAXED);for(;;){if(n==UINT64_MAX){__atomic_fetch_add(&qa_boss_feedback_faults,1,__ATOMIC_RELAXED);return 0;}if(__atomic_compare_exchange_n(&bfqa_next_thread,&n,n+1,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED)){bfqa_thread=n+1;return bfqa_thread;}}}
typedef struct{CatherineBossFeedbackQaSample source;unsigned valid;} BfQaTag;
static BfQaTag bfqa_tags[32];
static _Thread_local CatherineBossFeedbackQaSample bfqa_pending;
static _Thread_local unsigned bfqa_pending_valid;
static _Thread_local CatherineBossFeedbackQaSample bfqa_color;
static _Thread_local unsigned bfqa_color_valid;
static int bfqa_enabled(void){unsigned mode=__atomic_load_n(&bfqa_mode,__ATOMIC_ACQUIRE);if(!mode){const char*v=getenv("CATHERINE_QA_NATIVE_BOSS_FEEDBACK");unsigned wanted=v&&v[0]=='1'&&!v[1]?2:1,expected=0;__atomic_compare_exchange_n(&bfqa_mode,&expected,wanted,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);mode=__atomic_load_n(&bfqa_mode,__ATOMIC_ACQUIRE);}return mode==2;}
static int bfqa_lock(void){unsigned expected=0;if(!__atomic_compare_exchange_n(&bfqa_lock_word,&expected,1,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED)){__atomic_fetch_add(&qa_boss_feedback_faults,1,__ATOMIC_RELAXED);return 0;}return 1;}
static void bfqa_unlock(void){__atomic_store_n(&bfqa_lock_word,0,__ATOMIC_RELEASE);}
static void bfqa_emit(CatherineBossFeedbackQaSample*row){uint64_t seq=__atomic_load_n(&qa_boss_feedback_sequence,__ATOMIC_RELAXED);if(seq==UINT64_MAX){__atomic_fetch_add(&qa_boss_feedback_faults,1,__ATOMIC_RELAXED);return;}row->validity|=0x100u;row->sequence=++seq;__atomic_fetch_add(&qa_boss_feedback_epoch,1,__ATOMIC_ACQ_REL);qa_boss_feedback_samples[seq%4096]=*row;__atomic_store_n(&qa_boss_feedback_sequence,seq,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_boss_feedback_epoch,1,__ATOMIC_RELEASE);}
void qa_boss_feedback_reset(uint64_t owner){if(!bfqa_enabled())return;if(bfqa_color_valid&&bfqa_color.owner==owner)bfqa_color_valid=0;if(bfqa_pending_valid&&bfqa_pending.owner==owner)bfqa_pending_valid=0;if(!bfqa_lock())return;for(unsigned i=0;i<32;++i)if(bfqa_tags[i].source.owner==owner)bfqa_tags[i].valid=0;bfqa_unlock();}
void qa_boss_feedback_note(const Cpu*c,uint64_t owner,uint64_t effect,uint64_t caller,uint32_t current,uint32_t target,uint32_t gain,uint32_t authored){
 if(!bfqa_enabled())return;BfScope scope;int valid=caller==0x7000195ea0ULL&&bf_scope(owner,effect,&scope);CatherineBossFeedbackQaSample row={0};
 if(valid){row.frame=catherine_announcement_frame_clock();row.owner=owner;row.effect=effect;row.world=scope.world;row.stage=scope.stage;row.task=scope.task;row.current=current;row.target=target;row.gain=gain;row.authored=authored;row.job_flags=LD32(owner+8);row.embedded_flags=LD32(owner+0x18);row.metric=LD32(owner+0x70);row.event_age=LD32(owner+0x98);row.fpcr=c->fpcr;row.timing_tick=catherine_timing_tick();row.base_pair=LD64(effect+0x38);row.validity=((uint32_t)(row.frame>>32)==scope.epoch?1u:0u);}
 if(!bfqa_lock())return;BfQaTag*tag=0;for(unsigned i=0;i<32;++i)if(bfqa_tags[i].source.effect==effect){tag=&bfqa_tags[i];break;}
 if(!valid){if(tag)tag->valid=0;bfqa_unlock();return;}
 if(!tag)for(unsigned i=0;i<32;++i)if(!bfqa_tags[i].valid){tag=&bfqa_tags[i];break;}
 if(!tag||bfqa_serial==UINT64_MAX){__atomic_fetch_add(&qa_boss_feedback_faults,1,__ATOMIC_RELAXED);bfqa_unlock();return;}
 row.producer_serial=++bfqa_serial;row.thread=bfqa_thread_id();row.kind=0;tag->source=row;tag->valid=1;bfqa_emit(&row);bfqa_unlock();
}
uint32_t qa_boss_feedback_shader_operand(const Cpu*c,uint64_t effect,uint32_t original){
 if(!bfqa_enabled())return catherine_native_boss_feedback_shader_bits(c,effect,original,0);
 bfqa_pending_valid=0;unsigned qualified=0;uint32_t returned=catherine_native_boss_feedback_shader_bits(c,effect,original,&qualified);uint64_t frame=catherine_announcement_frame_clock();
 CatherineBossFeedbackQaSample row={0};unsigned found=0;if(!bfqa_lock())return returned;for(unsigned i=0;i<32;++i)if(bfqa_tags[i].valid&&bfqa_tags[i].source.effect==effect&&bfqa_tags[i].source.frame==frame){row=bfqa_tags[i].source;found=1;break;}bfqa_unlock();if(!found)return returned;
 row.kind=1;row.qualified=qualified;row.original=original;row.returned=returned;row.generation=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE);row.thread=bfqa_thread_id();
 BfScope scope;int scope_valid=bf_scope(row.owner,effect,&scope);if(!scope_valid||scope.world!=row.world||scope.stage!=row.stage||scope.task!=row.task||row.authored!=LD32(effect+0x40)||row.base_pair!=LD64(effect+0x38)||frame!=catherine_announcement_frame_clock())row.validity=0;
 if(scope_valid)row.event_age=LD32(row.owner+0x98);row.fpcr=c->fpcr;row.timing_tick=catherine_timing_tick();
 if(qualified){CatherineBossFeedbackSplit*s=bf_find(row.owner);if(s&&s->valid&&s->effect==effect){row.core_initial=s->initial;row.core_post=s->post_bits;memcpy(&row.elapsed_bits,&s->elapsed,8);row.validity|=2u;}if(row.generation!=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE))row.validity=0;}
 if(!bfqa_lock())return returned;bfqa_emit(&row);bfqa_unlock();bfqa_pending=row;bfqa_pending_valid=1;return returned;
}
void qa_boss_feedback_packet(const Cpu*c,uint64_t effect,uint64_t packet){
 (void)c;if(!bfqa_enabled()||!bfqa_pending_valid)return;bfqa_pending_valid=0;CatherineBossFeedbackQaSample row=bfqa_pending;
 if(row.effect!=effect||row.frame!=catherine_announcement_frame_clock()){__atomic_fetch_add(&qa_boss_feedback_faults,1,__ATOMIC_RELAXED);return;}
 if(row.generation!=__atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE))row.validity=0;
 row.kind=2;memset(row.packet,0,sizeof row.packet);for(unsigned i=0;i<25;++i)row.packet[i]=LD8(packet+i);uint32_t actual;memcpy(&actual,row.packet+8,4);if(actual!=row.returned)row.validity=0;
 if(!bfqa_lock())return;bfqa_emit(&row);bfqa_unlock();
}

/* Kinds 3/4 observe an actual gain operand and evaluated color. No core color
 * admission API exists: qualified remains zero, including changed operands. */
uint32_t qa_boss_color_gain(const Cpu*c,uint64_t owner,uint64_t caller,uint32_t original){
 uint32_t result=catherine_native_boss_block_color_gain(c,owner,caller,original);
 if(!bfqa_enabled())return result;bfqa_color_valid=0;
 if(caller!=0x7000195ea0ULL||original!=0x3dcccccdu)return result;
 CatherineBossFeedbackQaSample row={0};row.frame=catherine_announcement_frame_clock();row.owner=owner;row.world=caller;row.original=original;row.returned=result;row.fpcr=c->fpcr;row.timing_tick=catherine_timing_tick();row.kind=3;row.validity=1;row.thread=bfqa_thread_id();
 if(!bfqa_lock())return result;if(bfqa_serial==UINT64_MAX){__atomic_fetch_add(&qa_boss_feedback_faults,1,__ATOMIC_RELAXED);bfqa_unlock();return result;}
 row.producer_serial=++bfqa_serial;bfqa_emit(&row);bfqa_unlock();bfqa_color=row;bfqa_color_valid=1;return result;
}
void qa_boss_color_sink(const Cpu*c,uint64_t block,uint64_t model,uint64_t args,uint64_t caller,uint32_t dirty){
 (void)c;if(!bfqa_enabled()||!bfqa_color_valid)return;
 if(caller!=0x70001ab298ULL&&caller!=0x70001ab394ULL)return;
 CatherineBossFeedbackQaSample row=bfqa_color;
 if(row.frame!=catherine_announcement_frame_clock()||!block||LD64(block)!=0x7000ac0c40ULL||!model||LD64(model)!=0x70009f5a10ULL||LD64(block+0x20)!=model)return;
 row.kind=4;row.effect=model;row.stage=row.world;row.world=caller;row.base_pair=block;row.validity=1;
 uint32_t post[4];for(unsigned i=0;i<16;++i)row.packet[i]=LD8(args+i);for(unsigned i=0;i<4;++i)post[i]=LD32(model+0x628+4*i);
 row.current=post[0];row.target=post[1];row.gain=post[2];row.authored=post[3];memcpy(row.packet+16,&dirty,4);memcpy(row.packet+20,&row.original,4);memcpy(row.packet+24,&row.returned,4);
 if(row.frame!=catherine_announcement_frame_clock()||LD64(block)!=0x7000ac0c40ULL||LD64(model)!=0x70009f5a10ULL||LD64(block+0x20)!=model)return;
 for(unsigned i=0;i<4;++i)if(LD32(model+0x628+4*i)!=post[i])return;
 if(!bfqa_lock())return;bfqa_emit(&row);bfqa_unlock();
}
#endif
#endif
