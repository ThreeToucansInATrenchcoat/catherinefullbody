#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
/* Opt-in QA only. A record is published AFTER actual SDK/cache setter and
   Source last-time store. No extra guest reads unless exact opt-in is set. */
typedef struct {
 uint64_t serial,frame,owner,sdk;
 uint32_t input_time,active,authored[2],cache[3],sdk_offset[3];
 double native_current[2];
 uint32_t event[5],queued;
 uint64_t generation;
} QaNativeShakeDone;
#ifdef __cplusplus
static_assert(sizeof(QaNativeShakeDone)==120 && offsetof(QaNativeShakeDone,native_current)==72 && offsetof(QaNativeShakeDone,generation)==112,"Shake QA record ABI");
#else
_Static_assert(sizeof(QaNativeShakeDone)==120 && offsetof(QaNativeShakeDone,native_current)==72 && offsetof(QaNativeShakeDone,generation)==112,"Shake QA record ABI");
#endif
static uint64_t qa_native_shake_done_sequence __attribute__((used));
static uint64_t qa_native_shake_done_count __attribute__((used));
static QaNativeShakeDone qa_native_shake_done_rows[4096] __attribute__((used));
static int qa_native_shake_done_enabled(void){
 const char *v=getenv("CATHERINE_QA_NATIVE_SHAKE_DONE");
 return v&&v[0]=='1'&&v[1]==0;
}
static void qa_native_shake_done_publish(QaNativeShakeDone row){
 uint64_t n=__atomic_load_n(&qa_native_shake_done_count,__ATOMIC_RELAXED);
 if(n>=UINT64_MAX/2)return; /* Never wrap the even publication sequence. */
 __atomic_add_fetch(&qa_native_shake_done_sequence,1,__ATOMIC_ACQ_REL);
 row.serial=n+1;qa_native_shake_done_rows[n%4096]=row;
 __atomic_store_n(&qa_native_shake_done_count,n+1,__ATOMIC_RELEASE);
 __atomic_add_fetch(&qa_native_shake_done_sequence,1,__ATOMIC_RELEASE);
}
