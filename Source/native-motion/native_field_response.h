#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

// Advance the live authored yaw, including its authored minimum angular step. This is a
// current-state response to the current target, with no rendered-pose history.
static uint32_t catherine_native_field_yaw(uint32_t previous_bits,uint32_t target_bits,
    uint32_t candidate_bits,uint32_t divisor_bits,uint32_t limit_bits,uint32_t delta_bits){
 float previous,target,candidate,divisor,limit,dt;
 memcpy(&previous,&previous_bits,4);memcpy(&target,&target_bits,4);memcpy(&candidate,&candidate_bits,4);
 memcpy(&divisor,&divisor_bits,4);memcpy(&limit,&limit_bits,4);memcpy(&dt,&delta_bits,4);
 if(!isfinite(previous)||!isfinite(target)||!isfinite(candidate)||!isfinite(divisor)||divisor<=0.f||
    !isfinite(limit)||limit<0.f||!isfinite(dt)||dt<0.f||dt>.1f)return candidate_bits;
 if(dt==0.f)return previous_bits;
 if(dt==1.f/30.f)return candidate_bits;
 double difference=remainder((double)target-previous,360.);
 const double distance=fabs(difference);double remaining=distance,ticks=dt*30.;
 if(divisor<=1.f)remaining=0;
 else {
  // The guest uses max(abs(error/divisor), minimum), then clamps at the
  // target. Advance its proportional response and its constant-speed tail.
  const double threshold=(double)limit*divisor;
  if(remaining>threshold){
   const double rate=-log1p(-1./divisor);
   const double until_tail=threshold>0?log(remaining/threshold)/rate:INFINITY;
   const double time=fmin(ticks,until_tail);
   remaining*=exp(-rate*time);ticks-=time;
  }
  if(ticks>0)remaining=fmax(0.,remaining-(double)limit*ticks);
 }
 const double step=copysign(distance-remaining,difference);
 double angle=fmod((double)previous+step,360.);if(angle<0)angle+=360.;
 float value=(float)angle;if(!isfinite(value))return candidate_bits;
 memcpy(&candidate_bits,&value,4);return candidate_bits;
}
