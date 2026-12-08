#pragma once
#include <math.h>
// The authored 30 -> 10 fall-speed handoff includes one full 30 Hz impulse.
// Retain its remaining time when logic changes speed after a short render.
// This integrates the producer's velocity; it never samples rendered poses.
typedef struct {double remaining;float previous;unsigned valid;} CatherineNativeFallImpulse;
static float catherine_native_fall_impulse(CatherineNativeFallImpulse* s,float source,float dt){
 if(!isfinite(source)||!isfinite(dt)||dt<0||dt>.1f)return source;
 if(source!=30.f&&source!=10.f){s->valid=0;return source*dt*30.f;}
 if(!s->valid){s->remaining=source==30.f?1./30.:0.;s->previous=source;s->valid=1;}
 else if(source==30.f&&s->previous!=30.f)s->remaining=1./30.;
 double distance=source*double(dt)*30.;
 if(source==10.f)distance+=20.*fmin(double(dt),s->remaining)*30.;
 s->remaining=fmax(0.,s->remaining-double(dt));s->previous=source;
 return (float)distance;
}
