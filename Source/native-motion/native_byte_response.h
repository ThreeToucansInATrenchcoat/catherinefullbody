#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

// Native state for a byte-valued authored property. Keep fractional response
// in the producer; quantize the output, and retain its authored 30 Hz rounding
// at original boundaries. No previous rendered values are sampled or blended.
typedef struct {double value[3],phase;uint32_t published;unsigned valid;} CatherineNativeByteResponse;
static uint32_t catherine_native_byte_response(CatherineNativeByteResponse* s,
 uint32_t source,const float target[3],float gain,float dt){
 if(!isfinite(gain)||gain<=0||gain>=1||!isfinite(dt)||dt<0||dt>.1f)return source;
 for(unsigned i=0;i<3;++i)if(!isfinite(target[i])||target[i]<0||target[i]>1)return source;
 source&=0xffffff;
 if(!s->valid||source!=s->published){
  for(unsigned i=0;i<3;++i)s->value[i]=double((source>>(i*8))&255)/255.;
  s->phase=0;s->valid=1;s->published=source;
 }
 double remaining=double(dt)*30.;
 while(remaining>1e-9){
  double step=fmin(remaining,1.-s->phase),weight=-expm1(log1p(-(double)gain)*step);
  for(unsigned i=0;i<3;++i)s->value[i]+=(target[i]-s->value[i])*weight;
  s->phase+=step;remaining-=step;
  if(s->phase>=1.-1e-7){
   for(unsigned i=0;i<3;++i)s->value[i]=floor(fmin(255.,fmax(0.,s->value[i]*255.))+1e-5)/255.;
   s->phase=0;
  }
 }
 uint32_t result=0;for(unsigned i=0;i<3;++i)result|=(uint32_t)floor(fmin(255.,fmax(0.,s->value[i]*255.))+1e-5)<<(i*8);
 s->published=result;return result;
}
