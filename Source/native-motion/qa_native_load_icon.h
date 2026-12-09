#pragma once
#include "native_load_icon.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Actual84560 helper arguments/decision/return only. No guest observations. */
typedef struct{
 uint64_t sequence,frame,after_frame,batch,quad,source_vertex,caller,decision_frame,decision_serial,provenance_serial;
 uint32_t ordinal,original_word,returned_word,source_alpha_bits,opacity_bits,source_used_age,source_stored_age,progress_bits,decision_used_age,decision_stored_age,decision_progress_bits,qualified,applied,reason,fpcr,version,status,reserved;
}CatherineNativeLoadIconSample;
typedef char CatherineNativeLoadIcon152[(sizeof(CatherineNativeLoadIconSample)==152)?1:-1];
extern volatile uint64_t qa_native_load_icon_sequence,qa_native_load_icon_epoch,qa_native_load_icon_faults;
extern CatherineNativeLoadIconSample qa_native_load_icon_samples[4096];
uint64_t catherine_qa_load_icon_provenance(uint64_t,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t*,uint32_t*);
uint32_t catherine_native_load_icon_bits_qa(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t,CatherineNativeLoadIconDecision*);
#ifdef CATHERINE_NATIVE_LOAD_ICON_QA_IMPLEMENTATION
__attribute__((used))volatile uint64_t qa_native_load_icon_sequence,qa_native_load_icon_epoch,qa_native_load_icon_faults;
__attribute__((used))CatherineNativeLoadIconSample qa_native_load_icon_samples[4096];
static int catherine_native_load_icon_qa_enabled(void){static int enabled=-1;if(enabled<0){const char*e=getenv("CATHERINE_QA_NATIVE_LOAD_ICON");enabled=e&&e[0]=='1'&&!e[1];}return enabled;}
uint32_t catherine_native_load_icon_bits_qa(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t alpha,uint32_t opacity,uint32_t original,CatherineNativeLoadIconDecision*requested){
 if(!catherine_native_load_icon_qa_enabled())return catherine_native_load_icon_bits(c,batch,quad,ordinal,vertex,alpha,opacity,original,requested); /* QA_OFF_NO_METADATA */
 const uint64_t frame=catherine_announcement_frame_clock();uint32_t used=0,stored=0;
 const uint64_t provenance=catherine_qa_load_icon_provenance(frame,batch,quad,ordinal,vertex,&used,&stored);
 if(!provenance)return catherine_native_load_icon_bits(c,batch,quad,ordinal,vertex,alpha,opacity,original,requested); /* FILTER_SOURCE_CREATED_ICON */
 CatherineNativeLoadIconDecision d={0};const uint32_t result=catherine_native_load_icon_bits(c,batch,quad,ordinal,vertex,alpha,opacity,original,&d);if(requested)*requested=d;
 CatherineNativeLoadIconSample r={0};r.frame=frame;r.after_frame=catherine_announcement_frame_clock();r.batch=batch;r.quad=quad;r.source_vertex=vertex;r.caller=c->x[30];r.decision_frame=d.frame;r.decision_serial=d.serial;r.provenance_serial=provenance;
 r.ordinal=ordinal;r.original_word=original;r.returned_word=result;r.source_alpha_bits=alpha;r.opacity_bits=opacity;r.source_used_age=used;r.source_stored_age=stored;
 const float progress=catherine_timing_progress();memcpy(&r.progress_bits,&progress,4);r.decision_used_age=d.used_age;r.decision_stored_age=d.stored_age;r.decision_progress_bits=d.progress_bits;r.qualified=d.qualified;r.applied=d.applied;r.reason=d.reason;r.fpcr=(uint32_t)c->fpcr;r.version=1;
 r.status=(frame!=r.after_frame)|((c->x[30]!=0x700008488cull)?2u:0u);
 const uint64_t previous=__atomic_load_n(&qa_native_load_icon_sequence,__ATOMIC_RELAXED);if(previous==UINT64_MAX){__atomic_fetch_or(&qa_native_load_icon_faults,2,__ATOMIC_RELEASE);return result;}r.sequence=previous+1;
 __atomic_add_fetch(&qa_native_load_icon_epoch,1,__ATOMIC_ACQ_REL);if(r.status)__atomic_fetch_or(&qa_native_load_icon_faults,1,__ATOMIC_RELAXED);qa_native_load_icon_samples[r.sequence%4096u]=r;__atomic_store_n(&qa_native_load_icon_sequence,r.sequence,__ATOMIC_RELEASE);__atomic_add_fetch(&qa_native_load_icon_epoch,1,__ATOMIC_RELEASE);return result;
}
#endif
#ifdef __cplusplus
}
#endif
