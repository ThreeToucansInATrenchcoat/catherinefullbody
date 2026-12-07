#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

// Advance the live authored yaw, including its angular speed limit. This is a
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
 double step;
 if(divisor<=1.f||fabs(difference)>(double)limit*divisor){
  step=copysign(fmin(fabs(difference),(double)limit*dt*30.),difference);
 }else{
  step=difference*(-expm1(log1p(-1./divisor)*((double)dt*30.)));
  step=copysign(fmin(fabs(step),(double)limit*dt*30.),step);
 }
 double angle=fmod((double)previous+step,360.);if(angle<0)angle+=360.;
 float value=(float)angle;if(!isfinite(value))return candidate_bits;
 memcpy(&candidate_bits,&value,4);return candidate_bits;
}
