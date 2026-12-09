#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
extern uint64_t catherine_announcement_frame_clock(void);
#ifdef __cplusplus
}
#endif
/* Native evolution of the actual source neutral map p*(p/denominator*gain).
   The negative-input fold is the source neutral branch's discrete sign event.
   No prior rendered pose, output cache, snap threshold or artificial zero. */
static uint32_t catherine_native_camera_neutral_flow(Cpu *c,uint32_t previous,uint32_t candidate,
        uint32_t denominator_bits,uint32_t gain_bits,uint32_t delta_bits) {
 float p,d,g,dt;memcpy(&p,&previous,4);memcpy(&d,&denominator_bits,4);
 memcpy(&g,&gain_bits,4);memcpy(&dt,&delta_bits,4);
 if((c->fpcr&((3ull<<22)|(1ull<<24)|(1ull<<25)))||!isfinite(p)||
       !isfinite(d)||!(d>0.f)||!isfinite(g)||!(g>0.f&&g<1.f)||
       !isfinite(dt)||dt<0.f||dt>.1f)
  return catherine_native_camera_response(previous,candidate,gain_bits,delta_bits);
 if(dt==0.f)return previous;
 if(dt==1.f/30.f)return candidate;
 if(p==0.f)return candidate;
 const double k=(double)g/(double)d,scaled=k*fabs((double)p);
 if(!(scaled>0.&&scaled<1.))
  return catherine_native_camera_response(previous,candidate,gain_bits,delta_bits);
 /* Consume the actual finite negative Source fold as a discrete event. */
 if(p<0.f && dt<1.f/30.f)return candidate;
 const double exponent=exp2((double)dt*30.);
 const double result=exp(log(scaled)*exponent)/k;
 float value=(float)result;
 /* The finite Source first fold is the upper bound after a negative event. */
 if(p<0.f){float fold;memcpy(&fold,&candidate,4);if(value>fold)value=fold;}
 if(!isfinite(value))return catherine_native_camera_response(previous,candidate,gain_bits,delta_bits);
 memcpy(&candidate,&value,4);return candidate;
}

/* Native producer event clocks, never rendered poses or scalar output history.
   Reserve the remainder of the first Source interval after a negative fold. */
typedef struct {uint64_t owner,model,generation;uint32_t phase,mode,flags,epoch;double reserve;unsigned axis,valid,interrupted;} CatherineCameraNeutralEvent;
static CatherineCameraNeutralEvent catherine_camera_neutral_events[32];
static void catherine_camera_neutral_forget(uint64_t owner,unsigned axis){
 for(unsigned i=0;i<32;++i)if(catherine_camera_neutral_events[i].valid&&catherine_camera_neutral_events[i].owner==owner&&catherine_camera_neutral_events[i].axis==axis)catherine_camera_neutral_events[i].valid=0;
}
static uint32_t catherine_native_camera_neutral(Cpu*c,uint64_t owner,unsigned axis,uint32_t previous,uint32_t candidate,uint32_t denominator_bits,uint32_t gain_bits,uint32_t delta_bits){
 float p,d,g,dt;memcpy(&p,&previous,4);memcpy(&d,&denominator_bits,4);memcpy(&g,&gain_bits,4);memcpy(&dt,&delta_bits,4);
 const double scaled=(double)g/(double)d*fabs((double)p);
 if(axis>1||(c->fpcr&((3ull<<22)|(1ull<<24)|(1ull<<25)))||!isfinite(p)||!isfinite(d)||!(d>0.f)||!isfinite(g)||!(g>0.f&&g<1.f)||!isfinite(dt)||dt<0.f||dt>.1f||!(scaled<1.)){
  catherine_camera_neutral_forget(owner,axis);return catherine_native_camera_response(previous,candidate,gain_bits,delta_bits);
 }
 if(dt==1.f/30.f){catherine_camera_neutral_forget(owner,axis);return candidate;}
 const uint64_t frame=catherine_announcement_frame_clock(),generation=catherine_boss_camera_generation();const uint32_t epoch=(uint32_t)(frame>>32);
 if(!epoch||!generation||(uint32_t)frame!=delta_bits){catherine_camera_neutral_forget(owner,axis);return catherine_native_camera_response(previous,candidate,gain_bits,delta_bits);}
 const uint64_t model=LD64(owner+0x20);const uint32_t phase=LD32(owner+0x19c),mode=LD32(owner+0x1a4),flags=LD32(owner+0x10)&0x30u;
 CatherineCameraNeutralEvent*q=0,*available=0;
 for(unsigned i=0;i<32;++i){CatherineCameraNeutralEvent*x=&catherine_camera_neutral_events[i];if(!x->valid||x->generation!=generation){if(!available)available=x;continue;}if(x->owner==owner&&x->axis==axis){q=x;break;}}
 if(q&&(q->model!=model||q->phase!=phase||q->mode!=mode||q->flags!=flags||(int32_t)(epoch-q->epoch)<0)){q->valid=0;available=q;q=0;}
 if(!q){if(!available)return catherine_native_camera_response(previous,candidate,gain_bits,delta_bits);q=available;memset(q,0,sizeof*q);q->owner=owner;q->axis=axis;q->generation=generation;q->model=model;q->phase=phase;q->mode=mode;q->flags=flags;q->valid=1;}
 else if(epoch==q->epoch)return previous; /* Once per current producer frame. */
 else if(epoch-q->epoch!=1u && !(q->epoch==0xffffffffu&&epoch==1u))q->interrupted=1;
 q->epoch=epoch;
 if(dt==0.f)return previous;
 /* Missing producer frames invalidate the old event reserve, never catch up. */
 if(q->interrupted){q->reserve=0.;q->interrupted=0;}
 if(p<0.f){q->reserve=fmax(0.,(double)(1.f/30.f)-(double)dt);return catherine_native_camera_neutral_flow(c,previous,candidate,denominator_bits,gain_bits,delta_bits);}
 double step=dt;if(q->reserve>0.){double consumed=fmin(step,q->reserve);q->reserve-=consumed;step-=consumed;}
 if(step==0.)return previous;
 float partial=(float)step;uint32_t partial_bits;memcpy(&partial_bits,&partial,4);
 return catherine_native_camera_neutral_flow(c,previous,candidate,denominator_bits,gain_bits,partial_bits);
}
