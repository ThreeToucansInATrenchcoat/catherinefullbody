#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>
/* Native stochastic-drive integration. Identity/lifetime admission is supplied
   by native_shake_admission.h. No rendered-frame samples are retained. */
typedef struct {
 double velocity[2],remaining;
} NativeShakeImpulse;
typedef struct {
 double current[2];
 NativeShakeImpulse queue[4];
 unsigned valid,count;
} NativeShakeFlow;
static void native_shake_integrate(NativeShakeFlow*s,double amount){
 while(s->count&&amount>0.){
  NativeShakeImpulse*q=&s->queue[0];double step=fmin(amount,q->remaining);
  for(unsigned a=0;a<2;++a)s->current[a]+=q->velocity[a]*step;
  amount-=step;
  if(step==q->remaining){--s->count;memmove(s->queue,s->queue+1,s->count*sizeof s->queue[0]);memset(&s->queue[s->count],0,sizeof s->queue[0]);}
  else q->remaining-=step;
 }
}
static int native_shake_flow(NativeShakeFlow*s,const float before[2],const float after[2],float dt,unsigned produced,float out[2]){
 const double period=(double)(1.f/30.f);
 if(!isfinite(dt)||dt<0.f||dt>.1f||!isfinite(before[0])||!isfinite(before[1])||!isfinite(after[0])||!isfinite(after[1])){memset(s,0,sizeof*s);return 0;}
 if(!s->valid){s->current[0]=before[0];s->current[1]=before[1];s->valid=1;}
 /* Causal producer time: integrate previously emitted drives up to this call.
    A newly observed Source impulse starts now, never earlier in this call. */
 native_shake_integrate(s,dt);
 if(produced&&dt>0.f){
  /* A new Source impulse is a drive parameter. No rendered target is stored. */
  if(s->count==4)return 0;
  NativeShakeImpulse*q=&s->queue[s->count++];
  for(unsigned a=0;a<2;++a)q->velocity[a]=((double)after[a]-(double)before[a])/period;
  q->remaining=period;
 }
 for(unsigned a=0;a<2;++a){out[a]=(float)s->current[a];if(!isfinite(out[a]))return 0;}
 return 1;
}
