#pragma once
#include "native_stage_alpha.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Host arguments/result of the exact84650 store helper. No guest observations. */
typedef struct {
 uint64_t sequence,frame,after_frame,batch,quad,source_vertex,caller,decision_frame,decision_serial,provenance_serial;
 uint32_t ordinal,original_word,returned_word,source_alpha_bits,opacity_bits,age,progress_bits,native_argument,qualified,applied,reason,fpcr,version,status;
} CatherineNativeStageAlphaSample;
typedef char CatherineNativeStageAlpha136[(sizeof(CatherineNativeStageAlphaSample)==136)?1:-1];
extern volatile uint64_t qa_native_stage_alpha_sequence,qa_native_stage_alpha_epoch,qa_native_stage_alpha_faults;
extern CatherineNativeStageAlphaSample qa_native_stage_alpha_samples[4096];
/* Optional QA304 host-only source-created primitive provenance. Never core state. */
uint64_t catherine_qa_stage_alpha_provenance(uint64_t,uint64_t,uint64_t,uint32_t,uint64_t);
uint32_t catherine_native_stage_alpha_bits_qa(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t,CatherineNativeAlphaDecision*);
#ifdef CATHERINE_NATIVE_STAGE_ALPHA_QA_IMPLEMENTATION
__attribute__((used)) volatile uint64_t qa_native_stage_alpha_sequence,qa_native_stage_alpha_epoch,qa_native_stage_alpha_faults;
__attribute__((used)) CatherineNativeStageAlphaSample qa_native_stage_alpha_samples[4096];
static int catherine_native_alpha_qa_enabled(void){
 static int enabled=-1;if(enabled<0){const char*e=getenv("CATHERINE_QA_NATIVE_STAGE_ALPHA");enabled=e&&e[0]=='1'&&!e[1];}return enabled;
}
uint32_t catherine_native_stage_alpha_bits_qa(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t original,uint32_t alpha,uint32_t opacity,CatherineNativeAlphaDecision*requested){
 if(!catherine_native_alpha_qa_enabled())return catherine_native_stage_alpha_bits(c,batch,quad,ordinal,vertex,original,alpha,opacity,requested); /* QA_OFF_NO_METADATA */
 const uint64_t frame=catherine_announcement_frame_clock();
 const uint64_t provenance=catherine_qa_stage_alpha_provenance(frame,batch,quad,ordinal,vertex);
 if(!provenance)return catherine_native_stage_alpha_bits(c,batch,quad,ordinal,vertex,original,alpha,opacity,requested); /* FILTER_SOURCE_PRIMITIVE */
 CatherineNativeAlphaDecision decision={0};
 const uint32_t result=catherine_native_stage_alpha_bits(c,batch,quad,ordinal,vertex,original,alpha,opacity,&decision);
 if(requested)*requested=decision;
 CatherineNativeStageAlphaSample row={0};row.frame=frame;row.after_frame=catherine_announcement_frame_clock();
 row.batch=batch;row.quad=quad;row.source_vertex=vertex;row.caller=c->x[30];row.ordinal=ordinal;row.provenance_serial=provenance;
 row.original_word=original;row.returned_word=result;row.source_alpha_bits=alpha;row.opacity_bits=opacity;
 row.decision_frame=decision.frame;row.decision_serial=decision.serial;row.age=decision.age;row.progress_bits=decision.progress_bits;
 row.native_argument=decision.native_argument;row.qualified=decision.qualified;row.applied=decision.applied;row.reason=decision.reason;row.fpcr=c->fpcr;row.version=1;
 row.status=frame!=row.after_frame;
 const uint64_t previous=__atomic_load_n(&qa_native_stage_alpha_sequence,__ATOMIC_RELAXED);
 if(previous==UINT64_MAX){__atomic_fetch_or(&qa_native_stage_alpha_faults,2,__ATOMIC_RELEASE);return result;}
 row.sequence=previous+1;
 __atomic_add_fetch(&qa_native_stage_alpha_epoch,1,__ATOMIC_ACQ_REL);
 if(row.status)__atomic_fetch_or(&qa_native_stage_alpha_faults,1,__ATOMIC_RELAXED);
 qa_native_stage_alpha_samples[row.sequence%4096u]=row;
 __atomic_store_n(&qa_native_stage_alpha_sequence,row.sequence,__ATOMIC_RELEASE);
 __atomic_add_fetch(&qa_native_stage_alpha_epoch,1,__ATOMIC_RELEASE);
 return result;
}
#endif
#ifdef __cplusplus
}
#endif
