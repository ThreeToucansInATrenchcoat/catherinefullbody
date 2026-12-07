
#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>
// Advance the game's existing current-state camera response by actual elapsed
// time. No stored rendered poses, prior-frame samples or presentation history.
static uint32_t catherine_native_camera_response(uint32_t previous,uint32_t candidate,uint32_t gain_bits,uint32_t delta_bits){
 float p,n,g,dt;memcpy(&p,&previous,4);memcpy(&n,&candidate,4);memcpy(&g,&gain_bits,4);memcpy(&dt,&delta_bits,4);
 if(!isfinite(p)||!isfinite(n)||!isfinite(g)||!(g>0.f&&g<1.f)||!isfinite(dt)||dt<0.f||dt>.1f)return candidate;
 if(dt==0.f)return previous;
 if(dt==1.f/30.f)return candidate;
 const double weight=-expm1(log1p(-(double)g)*((double)dt*30.));
 const double result=(double)p+((double)n-p)*(weight/g);
 float value=(float)result;if(!isfinite(value))return candidate;
 memcpy(&candidate,&value,4);return candidate;
}
