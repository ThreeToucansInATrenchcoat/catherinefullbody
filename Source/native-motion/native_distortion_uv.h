#pragma once
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern float catherine_timing_progress(void);
extern uint64_t catherine_announcement_frame_clock(void);
extern int catherine_native_presentation_enabled(void);

static uint32_t catherine_distortion_bits(float value) {
    uint32_t bits; memcpy(&bits,&value,4); return bits;
}
static float catherine_distortion_float(uint32_t bits) {
    float value; memcpy(&value,&bits,4); return value;
}

/* Current producer parameters only; no rendered matrices or sampled poses. */
typedef struct {
    uint64_t owner, texture;
    uint32_t epoch, base[3], increment[3];
    float progress[3], value[3];
    int valid;
} CatherineDistortionState;

static int catherine_native_distortion_values(Cpu *c, uint64_t owner,
        uint32_t app_step_bits, int reset, float values[3]) {
#pragma clang fp contract(off)
    static int mode=-1;
    static CatherineDistortionState state;
    if(mode<0) { const char *e=getenv("CATHERINE_NATIVE_DISTORTION"); mode=!(e&&e[0]=='0'); }
    if(!mode||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||
       (LD8(0x7000d06360ull)&1u)||(c->fpcr&((uint64_t)3<<22)))return 0;
    if(LD64(owner)!=0x70009f5b38ull||LD64(0x70009f5b88ull)!=0x700008c0a0ull)return 0;
    const uint64_t frame=catherine_announcement_frame_clock();
    const uint32_t epoch=(uint32_t)(frame>>32);
    const uint64_t holder=LD64(0x7000cc9f10ull),texture=holder?LD64(holder):0;
    const uint32_t base[3]={LD32(0x7000d022e0ull),LD32(0x7000d022e4ull),LD32(0x70009f5c38ull)};
    /* Current producer increments. The callback re-evaluates phase after its
       original authored global update; all original stores and RNG remain. */
    const uint32_t increment[3]={LD32(owner+0x74),LD32(owner+0x7c),LD32(owner+0x7c)};
    float progress=catherine_timing_progress();
    const float step=catherine_distortion_float(app_step_bits);
    const float dt=catherine_distortion_float((uint32_t)frame);
    if(!isfinite(progress)||progress<0||progress>1)return 0;
    for(unsigned i=0;i<3;++i)
        if(!isfinite(catherine_distortion_float(base[i]))||
           !isfinite(catherine_distortion_float(increment[i])))return 0;
    const int fresh=reset||!state.valid||state.owner!=owner||state.texture!=texture||
        epoch<state.epoch||epoch-state.epoch>1;
    const int frozen=!isfinite(step)||step<=0||!isfinite(dt)||dt<=0||dt>.1f;
    const int authored=catherine_timing_tick()&&step!=0&&epoch!=state.epoch;
    for(unsigned i=0;i<3;++i) {
        const float b=catherine_distortion_float(base[i]),inc=catherine_distortion_float(increment[i]);
        const int unchanged=!fresh&&!(i&&authored)&&state.base[i]==base[i]&&state.increment[i]==increment[i];
        float p=frozen?0:progress;
        if(unchanged) {
            if(frozen) { values[i]=state.value[i]; continue; }
            /* Resume within the same authored interval without moving backwards. */
            if(p<state.progress[i])p=state.progress[i];
        }
        float value=b;
        if(p>0&&inc!=0) { const float delta=inc*p; value=b+delta; }
        /* RNG/reset decisions stay in the original callback. */
        if(i&&inc>=0&&b<=1&&value>1)value=1;
        if(!isfinite(value))return 0;
        values[i]=value; state.progress[i]=p;
    }
    state.owner=owner;state.texture=texture;state.epoch=epoch;state.valid=1;
    for(unsigned i=0;i<3;++i) {
        state.base[i]=base[i];state.increment[i]=increment[i];state.value[i]=values[i];
    }
    return 1;
}

typedef struct {
    uint64_t sequence, frame, owner;
    uint32_t logical[3], app_step_bits;
    float progress;
    uint32_t native_applied, authored_tick, reserved;
    uint8_t payload[48];
} CatherineDistortionSample;
__attribute__((used)) volatile uint64_t qa_native_distortion_sequence=0,qa_native_distortion_epoch=0;
typedef char CatherineDistortionSampleSize[(sizeof(CatherineDistortionSample)==104)?1:-1];
__attribute__((used)) CatherineDistortionSample qa_native_distortion_samples[4096]={0};

static void catherine_native_distortion_observe(uint64_t owner,uint32_t app_step_bits,
        int native_applied,uint64_t payload) {
    static int enabled=-1;
    if(enabled<0) { const char *e=getenv("CATHERINE_QA_NATIVE_DISTORTION"); enabled=e&&strcmp(e,"0"); }
    if(!enabled)return;
    const uint64_t next=__atomic_load_n(&qa_native_distortion_sequence,__ATOMIC_RELAXED)+1;
    CatherineDistortionSample row={0};
    row.sequence=next;row.frame=catherine_announcement_frame_clock();row.owner=owner;
    row.logical[0]=LD32(0x7000d022e0ull);row.logical[1]=LD32(0x7000d022e4ull);
    row.logical[2]=LD32(0x70009f5c38ull);row.app_step_bits=app_step_bits;
    row.progress=catherine_timing_progress();row.native_applied=native_applied;
    row.authored_tick=catherine_timing_tick();
    memcpy(row.payload,(const void*)(uintptr_t)payload,sizeof row.payload);
    __atomic_fetch_add(&qa_native_distortion_epoch,1,__ATOMIC_RELEASE);
    qa_native_distortion_samples[next%4096]=row;
    __atomic_store_n(&qa_native_distortion_sequence,next,__ATOMIC_RELEASE);
    __atomic_fetch_add(&qa_native_distortion_epoch,1,__ATOMIC_RELEASE);
}
