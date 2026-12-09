#include "cpu.h"
#include "simd.h"
extern unsigned char* harness_memory(uint64_t);
extern int harness_high(void);
extern float harness_progress(void);
extern uint64_t harness_frame(void);
#undef LD8
#undef LD32
#undef LD64
#define LD8(p) (*(uint8_t*)harness_memory(p))
#define LD32(p) (*(uint32_t*)harness_memory(p))
#define LD64(p) (*(uint64_t*)harness_memory(p))
#define catherine_high_refresh_active harness_high
#define catherine_timing_progress harness_progress
#define catherine_announcement_frame_clock harness_frame
#define CATHERINE_TASK_FILTER_QA_IMPLEMENTATION 1
#include "native_task_filter_qa.h"
#include <stdio.h>
#include <assert.h>
extern unsigned harness_access_count(void);
static uint64_t seen;static unsigned offchecks;static FILE*trace;
uint32_t harness_shader_bits(const Cpu*c,uint64_t effect,uint32_t bits){
 const char*env=getenv("CATHERINE_QA_NATIVE_TASK_FILTER");int qa=env&&env[0]&&!(env[0]=='0'&&!env[1]);uint32_t result;
 if(!qa){CatherineUndoFilterDerived u=catherine_native_undo_filter_state;CatherineTaskFilterDerived t=catherine_native_task_filter_state;unsigned kind;
 unsigned a=harness_access_count();uint32_t want=catherine_native_task_filter_shader_bits(c,effect,bits,&kind);unsigned b=harness_access_count();CatherineUndoFilterDerived u2=catherine_native_undo_filter_state;CatherineTaskFilterDerived t2=catherine_native_task_filter_state;catherine_native_undo_filter_state=u;catherine_native_task_filter_state=t;
 unsigned d=harness_access_count();result=catherine_native_task_filter_shader_bits_qa(c,effect,bits);unsigned e=harness_access_count();assert(result==want&&b-a==e-d&&!memcmp(&u2,&catherine_native_undo_filter_state,sizeof u2)&&!memcmp(&t2,&catherine_native_task_filter_state,sizeof t2));assert(!qa_native_task_filter_sequence&&!qa_native_task_filter_epoch);++offchecks;
 }else{result=catherine_native_task_filter_shader_bits_qa(c,effect,bits);uint64_t n=qa_native_task_filter_sequence;assert(n==++seen&&qa_native_task_filter_epoch==2*n);const CatherineTaskFilterSample*r=&qa_native_task_filter_samples[n%4096];assert(r->sequence==n&&r->version==2&&r->effect==effect&&r->original_bits==bits&&r->returned_bits==result&&r->observed_field_bits==LD32(effect+0x40));if(!trace){trace=fopen(getenv("TASK_FILTER_TRACE"),"wb");assert(trace);}assert(fwrite(r,sizeof *r,1,trace)==1);}
 return result;
}
void harness_qa_finish(void){if(trace)fclose(trace);fprintf(stderr,"QA128 records%llu off-extra-read-checks%u\n",(unsigned long long)seen,offchecks);}
