#include "cpu.h"
#include <stddef.h>
extern void*harness_bf_memory(uint64_t,size_t);
#undef LD8
#undef LD32
#undef LD64
#define LD8(p) (*(uint8_t*)harness_bf_memory(p,1))
#define LD32(p) (*(uint32_t*)harness_bf_memory(p,4))
#define LD64(p) (*(uint64_t*)harness_bf_memory(p,8))
#define CATHERINE_BOSS_FEEDBACK_IMPLEMENTATION
#include "native_boss_feedback_split.candidate.h"
CatherineBossFeedbackSplit fixture_context(unsigned i){return catherine_boss_feedback[i];}
void fixture_set_context(unsigned i,const CatherineBossFeedbackSplit*s){catherine_boss_feedback[i]=*s;}
void fixture_clear_all(void){memset(catherine_boss_feedback,0,sizeof catherine_boss_feedback);}
/* REAL existing overlay state and optional observer, not API stubs. */
#include "native_task_filter.h"
CatherineUndoFilterDerived catherine_native_undo_filter_state;
CatherineTaskFilterDerived catherine_native_task_filter_state;
#define CATHERINE_TASK_FILTER_QA_IMPLEMENTATION
#include "native_task_filter_qa.h"

uint64_t fixture_generation(void){return __atomic_load_n(&bf_lifetime_generation,__ATOMIC_ACQUIRE);}
uint64_t fixture_thread_count(void){return __atomic_load_n(&bf_next_thread,__ATOMIC_ACQUIRE);}
uint64_t fixture_owner_thread(void){return __atomic_load_n(&bf_owner_thread,__ATOMIC_ACQUIRE);}
void fixture_reset_admission(void){__atomic_store_n(&bf_owner_thread,0,__ATOMIC_RELEASE);__atomic_store_n(&bf_fatal,0,__ATOMIC_RELEASE);__atomic_store_n(&bf_lifetime_generation,0,__ATOMIC_RELEASE);bf_seen_generation=0;memset(catherine_boss_feedback,0,sizeof catherine_boss_feedback);}

uint64_t fixture_fatal(void){return __atomic_load_n(&bf_fatal,__ATOMIC_ACQUIRE);}
void fixture_set_atomic(unsigned which,uint64_t value){if(which==0)__atomic_store_n(&bf_next_thread,value,__ATOMIC_RELEASE);else __atomic_store_n(&bf_lifetime_generation,value,__ATOMIC_RELEASE);}

#include "native_boss_block_color.candidate.h"
#define CATHERINE_BOSS_FEEDBACK_QA_IMPLEMENTATION
#include "native_boss_feedback_qa.candidate.h"
