#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

extern int catherine_native_presentation_enabled(void);
extern uint64_t catherine_announcement_frame_clock(void);

static int catherine_native_save_frozen(void){
 const uint64_t holder=LD64(0x7000cc9f98ull),app=holder?LD64(holder):0;
 if(app&&(LD8(app+0x11ull)&4u))return 1;
 const uint32_t bits=LD32(0x70031cc1e8ull);float dt;memcpy(&dt,&bits,4);
 return !isfinite(dt)||dt<=0||dt>.1f;
}

static int catherine_native_save_clock(uint64_t owner){
 const uint64_t vt=LD64(owner);
 if(vt!=0x7000ae4e30ull&&vt!=0x7000ae4940ull)return 0;
 const unsigned phase=LD8(owner+0x10);
 if(!((vt==0x7000ae4e30ull&&phase==4u)||
      (vt==0x7000ae4940ull&&(phase==1u||phase==4u||phase==5u))))return 0;
 return catherine_high_refresh_active()&&!(LD8(0x7000d06360ull)&1u)&&catherine_native_presentation_enabled();
}

// Include this header in main0 only. Main16 calls the external tick wrapper,
// so phase commits, helper evaluations and age-5 gates share these records.
typedef struct {
 uint64_t owner, vtable;
 double elapsed;
 uint32_t epoch;
 uint8_t phase, active, tick;
} CatherineNativeSaveOwnerClock;
static CatherineNativeSaveOwnerClock catherine_save_owner_clocks[32];
static unsigned catherine_save_owner_clock_next;

static CatherineNativeSaveOwnerClock* catherine_native_save_owner_find(uint64_t owner){
 for(unsigned i=0;i<32;++i)if(catherine_save_owner_clocks[i].owner==owner)return &catherine_save_owner_clocks[i];
 return 0;
}

// Called only after a PHASE commit, including same-phase ABA re-entry. A
// subphase commit must retain the owner clock, notably entrance subphase 1.
static void catherine_native_save_enter(uint64_t owner){
 CatherineNativeSaveOwnerClock* s=catherine_native_save_owner_find(owner);
 const int active=catherine_native_save_clock(owner);
 if(!s){if(!active)return;s=&catherine_save_owner_clocks[catherine_save_owner_clock_next++%32];}
 memset(s,0,sizeof(*s));s->owner=owner;s->vtable=LD64(owner);s->phase=LD8(owner+0x10);
 s->active=(uint8_t)active;s->epoch=(uint32_t)(catherine_announcement_frame_clock()>>32);
 // The current epoch's delta ended before this phase commit: never consume it.
}

static CatherineNativeSaveOwnerClock* catherine_native_save_owner_update(uint64_t owner){
 CatherineNativeSaveOwnerClock* s=catherine_native_save_owner_find(owner);
 if(!s||!s->active)return 0;
 if(!catherine_native_save_clock(owner)||LD64(owner)!=s->vtable||LD8(owner+0x10)!=s->phase){s->active=0;return 0;}
 const uint32_t epoch=(uint32_t)(catherine_announcement_frame_clock()>>32);
 if(catherine_native_save_frozen()){s->epoch=epoch;s->tick=0;return s;}
 if(epoch==s->epoch)return s;
 s->epoch=epoch;s->tick=0;
 // After missing epochs, consume only the CURRENT interval, never the gap.
 // Invalid or paused intervals are stamped but contribute no elapsed time.
 uint32_t bits=LD32(0x70031cc1e8ull);float dt;memcpy(&dt,&bits,4);
 // Frame-counted callers can consume at most one authored age per render.
 // A stall must not finish this visual clock before age-gated side effects run.
 const double prior=s->elapsed;s->elapsed+=fmin((double)dt*30.,1.);
 s->tick=(uint8_t)(floor(s->elapsed)>floor(prior));return s;
}

unsigned catherine_native_save_tick(uint64_t owner){
 CatherineNativeSaveOwnerClock* s=catherine_native_save_owner_update(owner);
 return s?s->tick:(int)catherine_timing_tick();
}

static float catherine_native_save_fraction(uint64_t owner){
 CatherineNativeSaveOwnerClock* s=catherine_native_save_owner_update(owner);
 if(!s)return 0.f;
 const double remainder=s->elapsed-floor(s->elapsed);float value=(float)remainder;
 // Preserve the API's [0,1) range if conversion rounds a true remainder to 1.
 return value<1.f?value:nextafterf(1.f,0.f);
}

// Evaluate the authored scalar/vector curve using its own elapsed clock.
// This retains the game's start/target values, rather than rendered history.
typedef struct {
 uint64_t address;
 uint32_t endpoints[4], owner_age;
 uint16_t duration, expected_age, expected_delay;
 uint8_t mode, phase, subphase, started;
 double age, delay, initial_age, initial_delay, elapsed, previous_step;
} CatherineNativeSaveTween;

static CatherineNativeSaveTween catherine_save_tweens[32];
static unsigned catherine_save_tween_next;
static void catherine_native_save_tween_reset(uint64_t p){
 for(unsigned i=0;i<32;++i)if(catherine_save_tweens[i].address==p)catherine_save_tweens[i].address=0;
}

static int catherine_native_save_tween(uint64_t p,uint64_t caller,uint64_t* result){
 uint64_t owner,vt;
 switch(caller){
 case 0x700026d158ull:owner=p-0xb44ull;vt=0x7000ae4e30ull;break;
 case 0x7000267f68ull:
 case 0x7000268020ull:case 0x70002680c0ull:
 case 0x7000268100ull:case 0x70002681a0ull:
  owner=p-0x50ull;vt=0x7000ae4940ull;break;
 default:return 0;
 }
 if(LD64(owner)!=vt)return 0;
 CatherineNativeSaveTween* states=catherine_save_tweens;
 CatherineNativeSaveTween* s=0;
 for(unsigned i=0;i<32;++i)if(states[i].address==p){s=&states[i];break;}
 if(!catherine_high_refresh_active()||(LD8(0x7000d06360ull)&1u)||!catherine_native_presentation_enabled()){
  if(s)s->address=0;return 0;
 }
 const unsigned mode=LD8(p),duration=LD16(p+2),age=LD16(p+4),delay=LD16(p+6);
 if(mode<1||mode>3||!duration||age>duration)return 0;
 uint32_t endpoints[4];float values[4],dt,angle;
 for(unsigned i=0;i<4;++i){endpoints[i]=LD32(p+8+4*i);memcpy(values+i,endpoints+i,4);if(!isfinite(values[i]))return 0;}
 uint32_t bits=LD32(0x70031cc1e8ull);memcpy(&dt,&bits,4);
 bits=LD32(0x7000719f70ull);memcpy(&angle,&bits,4);if(!isfinite(angle))return 0;
 if(!s){s=&states[catherine_save_tween_next++%32];memset(s,0,sizeof(*s));}
 const uint32_t owner_age=LD32(owner+8);const unsigned phase=LD8(owner+0x10),subphase=LD8(owner+0x11);
 const int reset=s->address!=p||s->duration!=duration||s->mode!=mode||s->expected_age!=age||s->expected_delay!=delay||
    s->phase!=phase||s->subphase!=subphase||owner_age<s->owner_age||memcmp(s->endpoints,endpoints,sizeof endpoints);
 if(reset){
  memset(s,0,sizeof(*s));s->address=p;s->duration=(uint16_t)duration;s->mode=(uint8_t)mode;
  memcpy(s->endpoints,endpoints,sizeof endpoints);s->age=s->initial_age=age;s->delay=s->initial_delay=delay;
 }
 s->owner_age=owner_age;s->phase=(uint8_t)phase;s->subphase=(uint8_t)subphase;
 s->expected_age=(uint16_t)age;s->expected_delay=(uint16_t)delay;
 // No catch-up after pauses or anomalous long frames.
 *result=1;if(catherine_native_save_frozen())return 1;
 const double advance=fmin((double)dt*30.,1.);
 if(s->started){
  // The guest delta describes the interval ending at this callback. Replace
  // the preceding interval's provisional advance before evaluating the curve.
  // With varying frame lengths, eval-then-advance otherwise uses the wrong dt.
  s->elapsed+=advance-s->previous_step;
 }else if(catherine_native_save_tick(owner)){
  // A render may land just after an authored boundary. Start from that
  // boundary's real remainder, so it cannot add an entire logical tick.
  const float fraction=catherine_native_save_fraction(owner);
  if(isfinite(fraction)&&fraction>=0&&fraction<1){
   s->elapsed=fraction;
  }
  s->started=1;
 }
 s->age=fmin((double)duration,s->initial_age+fmax(0.,s->elapsed-s->initial_delay));
 s->delay=fmax(0.,s->initial_delay-s->elapsed);
 const float ratio=(float)(s->age/duration);
 const float gain=mode==2?ratio:sinf(ratio*angle);
 for(unsigned i=0;i<(mode==3?1u:2u);++i){
  const unsigned target=mode==3?1u:i+2u;
  const float difference=values[target]-values[i];const float product=gain*difference;
  const float value=values[i]+product;memcpy(&bits,&value,4);ST32(p+0x18+4*i,bits);
 }
 // Publish the start value during the initialization hold: callers copy the
 // output every render, even before the first authored curve evaluation.
 if(!s->started)return 1;
 if(s->delay<=0&&s->age>=duration){
  *result=catherine_native_save_tick(owner)?0:1;s->elapsed+=advance;s->previous_step=advance;
  s->expected_age=(uint16_t)duration;s->expected_delay=0;ST16(p+4,duration);ST16(p+6,0);return 1;
 }
 s->elapsed+=advance;s->previous_step=advance;
 s->age=fmin((double)duration,s->initial_age+fmax(0.,s->elapsed-s->initial_delay));
 s->delay=fmax(0.,s->initial_delay-s->elapsed);
 if(fabs(s->age-round(s->age))<1e-5)s->age=round(s->age);
 if(s->delay<1e-5)s->delay=0;
 s->expected_age=(uint16_t)floor(s->age+1e-7);s->expected_delay=(uint16_t)ceil(s->delay-1e-7);
 ST16(p+4,s->expected_age);ST16(p+6,s->expected_delay);return 1;
}
