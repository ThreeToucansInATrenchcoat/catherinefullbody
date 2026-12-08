#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

// Native continuation of the game's recursive fade C += (target-C)*gain.
// Advance the live property through its authored gain schedule. No saved
// rendered colours, pose pairs, prediction or delayed presentation are used.
static uint32_t catherine_native_feedback_gain_power(uint32_t before_bits,uint32_t after_bits,
    uint32_t duration_bits,uint32_t delta_bits,uint32_t authored_gain_bits,unsigned power){
 float before,after,duration,dt;
 memcpy(&before,&before_bits,4);memcpy(&after,&after_bits,4);
 memcpy(&duration,&duration_bits,4);memcpy(&dt,&delta_bits,4);
 if(!isfinite(before)||!isfinite(after)||!isfinite(duration)||!isfinite(dt)||
    before<0||after<before||duration<=0||dt<0||dt>.1f)return authored_gain_bits;
 if(dt==0.f||after==before)return 0;
 if(dt==1.f/30.f)return authored_gain_bits;
 double start=before,end=after,retention=1.;
 const double period=(double)(1.f/30.f);
 for(unsigned piece=0;start<end&&piece<8;++piece){
  if(start>=duration){retention=0;break;}
  const double tick=floor(start/period+1e-6);
  const double boundary=(tick+1.)*period;
  const double stop=fmin(end,fmin(boundary,(double)duration));
  if(stop<=start)return authored_gain_bits;
  double gain=fmin(1.,boundary/duration);
  if(power==2)gain*=gain;
  if(gain>=1.){
   // The last authored update reaches the target exactly. The live response
   // spends the remaining time in this interval reaching that same endpoint.
   const double remaining=fmin(boundary,(double)duration)-start;
   retention*=fmax(0.,1.-(stop-start)/remaining);
  }else retention*=exp(log1p(-gain)*((stop-start)/period));
  start=stop;
 }
 if(start<end&&retention>0)return authored_gain_bits;
 float gain=(float)(1.-retention);if(!isfinite(gain))return authored_gain_bits;
 gain=fminf(1.f,fmaxf(0.f,gain));memcpy(&authored_gain_bits,&gain,4);return authored_gain_bits;
}

static uint32_t catherine_native_feedback_gain(uint32_t before,uint32_t after,uint32_t duration,uint32_t dt,uint32_t authored){
 return catherine_native_feedback_gain_power(before,after,duration,dt,authored,1);
}
// The colour job applies its gain twice: once to its desired colour and once
// in the channel-mask helper. Preserve that squared authored response.
static uint32_t catherine_native_feedback_double_gain(uint32_t before,uint32_t after,uint32_t duration,uint32_t dt,uint32_t authored){
 float g;memcpy(&g,&authored,4);if(!isfinite(g)||g<0||g>1)return authored;
 float squared=g*g;uint32_t b;memcpy(&b,&squared,4);
 b=catherine_native_feedback_gain_power(before,after,duration,dt,b,2);
 memcpy(&g,&b,4);g=sqrtf(g);memcpy(&b,&g,4);return b;
}
