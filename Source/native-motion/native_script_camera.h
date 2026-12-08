#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>

// Evaluate authored camera keys at elapsed script time. This state contains
// only the script clock and its identity, never previously rendered poses.
typedef struct {
 uint64_t owner,table;uint32_t mode,count,frame,epoch;double phase;unsigned valid;
} CatherineNativeScriptCamera;
// Explicit sequence construction/reset owns lifetime. Missing render epochs can
// simply be a paused script and must retain its fractional elapsed phase.
static void catherine_native_script_reset(CatherineNativeScriptCamera* s,uint64_t owner){
 if(s->owner==owner)memset(s,0,sizeof *s);
}
static int catherine_native_script_phase(CatherineNativeScriptCamera* s,
 uint64_t owner,uint64_t table,uint32_t mode,uint32_t count,uint32_t frame,
 uint32_t epoch,float dt,double* phase){
 if(!owner||!table||!count||count>1048576||frame>=count||!isfinite(dt)||dt<0||dt>.1f){
  memset(s,0,sizeof *s);return 0;
 }
 if(!s->valid||s->owner!=owner||s->table!=table||s->mode!=mode||s->count!=count||
    frame<s->frame||frame-s->frame>1u){
  *s=(CatherineNativeScriptCamera){owner,table,mode,count,frame,epoch,(double)frame,1};
 }else if(epoch!=s->epoch){
  s->phase+=dt*30.;s->frame=frame;s->epoch=epoch;
  // A script jump, external reset or a stalled authored owner wins over time.
  if(s->phase-frame>1.001||frame-s->phase>1.001)s->phase=frame;
 }
 *phase=fmin((double)count-1.,fmax(0.,s->phase));return 1;
}
static int catherine_native_script_keys(const uint32_t a[11],const uint32_t b[11],
 double phase,uint32_t row[11]){
 if(!isfinite(phase)||phase<0||phase>1)return 0;
 memcpy(row,a,11*4);
 static const unsigned continuous[8]={0,1,2,3,4,5,9,10};
 for(unsigned i=0;i<8;++i){
  unsigned field=continuous[i];float av,bv;memcpy(&av,a+field,4);memcpy(&bv,b+field,4);
  if(!isfinite(av)||!isfinite(bv))return 0;
  float value=(float)((double)av+((double)bv-av)*phase);memcpy(row+field,&value,4);
 }
 return 1;
}
