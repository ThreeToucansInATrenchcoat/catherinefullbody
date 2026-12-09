#pragma once
#include "native_task_filter.h"
#include <stdlib.h>
typedef struct {
 uint64_t sequence,frame,effect,world,stage,task,counter,serial;
 uint32_t original_bits,returned_bits,age,authored_bits,stage_id,note_epoch,cache_epoch,state_flags,kind,flags,app_step_bits,fpcr;
 float progress;
 uint32_t observed_field_bits,override,version;
} CatherineTaskFilterSample;
typedef char CatherineTaskFilterSample128[(sizeof(CatherineTaskFilterSample)==128)?1:-1];
#ifdef __cplusplus
extern "C" {
#endif
unsigned catherine_timing_tick(void);
extern volatile uint64_t qa_native_task_filter_sequence,qa_native_task_filter_epoch;
extern CatherineTaskFilterSample qa_native_task_filter_samples[4096];
#ifdef CATHERINE_TASK_FILTER_QA_IMPLEMENTATION
__attribute__((used)) volatile uint64_t qa_native_task_filter_sequence=0,qa_native_task_filter_epoch=0;
__attribute__((used)) CatherineTaskFilterSample qa_native_task_filter_samples[4096]={0};
#endif
#ifdef __cplusplus
}
#endif
/* Selected final operand, not a queued packet or GPU observation. kind1 means
   cached Undo-note context, which may fall back. kind2 means qualified phase10
   fade even at p0; it is never derived from returned_bits != original_bits. */
static uint32_t catherine_native_task_filter_shader_bits_qa(const Cpu*c,uint64_t effect,uint32_t original_bits){
 unsigned kind;const uint32_t returned=catherine_native_task_filter_shader_bits(c,effect,original_bits,&kind);
 static int enabled=-1;if(enabled<0){const char*e=getenv("CATHERINE_QA_NATIVE_TASK_FILTER");enabled=e&&e[0]&&!(e[0]=='0'&&!e[1]);}
 if(!enabled)return returned;
 CatherineTaskFilterSample row={0};const uint64_t next=__atomic_load_n(&qa_native_task_filter_sequence,__ATOMIC_RELAXED)+1;
 row.sequence=next;row.frame=catherine_announcement_frame_clock();row.effect=effect;row.original_bits=original_bits;row.returned_bits=returned;row.kind=kind;row.version=2;
 if(kind==1){const CatherineUndoFilterDerived d=catherine_native_undo_filter_state;row.world=d.world_owner;row.stage=d.current_stage;row.age=d.age;row.authored_bits=d.authored_bits;row.stage_id=d.stage_id;row.note_epoch=d.note_epoch;row.cache_epoch=d.cache_epoch;row.state_flags=(d.note_valid?1u:0u)|(d.progress_valid?2u:0u);row.progress=d.progress;}
 else{const CatherineTaskFilterDerived d=catherine_native_task_filter_state;row.world=d.world;row.stage=d.stage;row.task=d.task;row.counter=d.counter;row.serial=d.serial;row.age=d.age;row.authored_bits=d.authored_bits;row.stage_id=d.stage_id;row.note_epoch=d.note_epoch;row.cache_epoch=d.cache_epoch;row.state_flags=(d.valid?1u:0u)|(d.progress_valid?2u:0u);row.progress=d.progress;}
 const uint64_t ah=LD64(0x7000cc9f98ull),app=ah?LD64(ah):0;
 row.app_step_bits=app?LD32(app+((LD8(app+0x10)&1u)?0x70:0x68)):0;
 row.flags=(returned!=original_bits?1u:0u)|(catherine_timing_tick()?2u:0u)|(catherine_high_refresh_active()?4u:0u)|(catherine_native_presentation_enabled()?8u:0u)|((LD8(0x7000d06360ull)&1u)?16u:0u);
 row.fpcr=(uint32_t)c->fpcr;row.observed_field_bits=LD32(effect+0x40);row.override=LD8(effect+0x28);
 __atomic_fetch_add(&qa_native_task_filter_epoch,1,__ATOMIC_ACQ_REL);qa_native_task_filter_samples[next%4096]=row;__atomic_store_n(&qa_native_task_filter_sequence,next,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_native_task_filter_epoch,1,__ATOMIC_RELEASE);
 return returned;
}
