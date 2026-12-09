#pragma once
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
typedef struct {uint32_t logical,age,start,duration,step,progress,time;uint64_t clock,serial;} CatherineQaObservedOperand;
typedef struct {
 uint64_t sequence,frame,generation,world,stage,task,h,p,w,resource,resource2,b0,b1;
 uint32_t version,bytes,fpcr,role,night,floor,index,secondary,flags,completion;
 uint64_t primitive,vertices[4],corners[4];
 uint32_t logical_bytes[4],source_alpha[4],native_alpha[4],native_bytes[4],factor,source_words[4];
 uint32_t geometry_index;
 CatherineQaObservedOperand operand[4];
} CatherineQaCompletedRecord;
#if defined(__cplusplus)
static_assert(sizeof(CatherineQaCompletedRecord)==496,"QA wire size");
#else
_Static_assert(sizeof(CatherineQaCompletedRecord)==496,"QA wire size");
#endif
#ifndef CATHERINE_QA_OBSERVER_ENABLED
static unsigned catherine_qa_completed_enabled(void){static int cached=-1;if(cached<0){const char*s=getenv("CATHERINE_QA_ORNAMENT_COMPLETED");cached=s&&s[0]=='1'&&!s[1];}return(unsigned)cached;}
#define CATHERINE_QA_OBSERVER_ENABLED() catherine_qa_completed_enabled()
#endif
#ifdef __cplusplus
extern "C" {
#endif
__attribute__((used)) volatile uint64_t catherine_qa_completed_epoch,catherine_qa_completed_count;
__attribute__((used)) CatherineQaCompletedRecord catherine_qa_completed_records[4096];
#ifdef __cplusplus
}
#endif
static void catherine_qa_completed_emit(CatherineQaCompletedRecord*row){
 if(!CATHERINE_QA_OBSERVER_ENABLED())return;
 #ifdef CATHERINE_QA_OBSERVER_TEST_ROW
 CATHERINE_QA_OBSERVER_TEST_ROW(row);
#endif
 __atomic_fetch_add(&catherine_qa_completed_epoch,1,__ATOMIC_ACQ_REL);
 const uint64_t sequence=__atomic_load_n(&catherine_qa_completed_count,__ATOMIC_RELAXED)+1;row->sequence=sequence;row->version=1;row->bytes=sizeof(*row);row->completion=1;
 catherine_qa_completed_records[(sequence-1)&4095]=*row;__atomic_store_n(&catherine_qa_completed_count,sequence,__ATOMIC_RELAXED);
 __atomic_fetch_add(&catherine_qa_completed_epoch,1,__ATOMIC_RELEASE);
}
