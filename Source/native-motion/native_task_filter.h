#pragma once
#include "native_undo_filter.h"
/* Derived coordinates only. One C definition in fade producer unit5, extern
   consumer unit7; no logical guest state or saved render poses. */
typedef struct {
 uint64_t serial,world,stage,task,effect,counter,base_pair;
 uint32_t age,authored_bits,stage_id,note_epoch,cache_epoch;
 float progress;
 unsigned valid,progress_valid;
} CatherineTaskFilterDerived;
#ifdef __cplusplus
extern "C" {
#endif
extern CatherineTaskFilterDerived catherine_native_task_filter_state;
#ifdef __cplusplus
}
#endif
static void catherine_native_task_filter_reset(void){
 CatherineTaskFilterDerived*s=&catherine_native_task_filter_state;
 ++s->serial;s->valid=0;s->progress_valid=0;
}
static void catherine_native_task_filter_note(uint64_t effect,uint32_t age,
 uint32_t authored_bits,uint64_t caller,unsigned ordinary_duration){
 CatherineTaskFilterDerived*s=&catherine_native_task_filter_state;
 if(!ordinary_duration||caller!=0x70002219c4ull||(uint32_t)(age-1u)>=19u){s->valid=0;s->progress_valid=0;return;}
 const uint64_t th=LD64(0x7000ccb640ull),task=th?LD64(th):0;
 const uint64_t wh=LD64(0x7000cca5d8ull),world=wh?LD64(wh):0;
 if(!world||LD64(world)!=LD64(0x7000ccb650ull)+0x10ull){s->valid=0;s->progress_valid=0;return;}
 const uint64_t stage=LD64(world+0x668),counter=LD64(0x7000cc9900ull);
 if(!task||LD64(task)!=LD64(0x7000ccb638ull)+0x10ull||LD32(task+8)!=10||
 !stage||LD64(stage)!=LD64(0x7000ccb650ull)+0x10ull||
 (uint32_t)(LD32(stage+0x18)-1u)>=10u||LD8(stage+0x28)!=0||LD32(stage+0x494)!=0||
 !counter||LD32(counter)!=age||LD64(effect)!=0x70009f5b38ull||
 LD64(0x70009f5b88ull)!=0x700008c0a0ull){s->valid=0;s->progress_valid=0;return;}
 const uint32_t id=LD32(stage+0x18),epoch=(uint32_t)(catherine_announcement_frame_clock()>>32);
 const uint64_t base=LD64(effect+0x38);
 if(!s->valid||s->world!=world||s->stage!=stage||s->task!=task||s->effect!=effect||
 s->counter!=counter||s->base_pair!=base||s->age!=age||s->authored_bits!=authored_bits||
 s->stage_id!=id||epoch<s->note_epoch)s->progress_valid=0;
 s->world=world;s->stage=stage;s->task=task;s->effect=effect;s->counter=counter;s->base_pair=base;
 s->age=age;s->authored_bits=authored_bits;s->stage_id=id;s->note_epoch=epoch;s->valid=1;
}
/* kind0: existing pipeline without a valid Undo note; kind1: cached valid
   Undo-note context (not proof native applied); kind2: qualified fade coordinate.
   Kind describes qualification even at p0, never inferred from output change. */
static uint32_t catherine_native_task_filter_shader_bits(const Cpu*c,uint64_t effect,
 uint32_t original_bits,unsigned*kind){
#pragma clang fp contract(off)
 const uint32_t fallback=catherine_native_undo_filter_shader_bits(c,effect,original_bits);
 if(kind)*kind=(catherine_native_undo_filter_state.note_valid&&
  catherine_native_undo_filter_state.effect==effect)?1u:0u;
 CatherineTaskFilterDerived*s=&catherine_native_task_filter_state;
 if(!s->valid||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||
 (LD8(0x7000d06360ull)&1u)||(c->fpcr&((uint64_t)3<<22)))return fallback;
 const uint64_t th=LD64(0x7000ccb640ull),task=th?LD64(th):0;
 const uint64_t wh=LD64(0x7000cca5d8ull),world=wh?LD64(wh):0;
 if(!world||LD64(world)!=LD64(0x7000ccb650ull)+0x10ull){s->valid=0;s->progress_valid=0;return fallback;}
 const uint64_t stage=LD64(world+0x668),counter=LD64(0x7000cc9900ull);
 if(task!=s->task||world!=s->world||stage!=s->stage||counter!=s->counter||
 !task||!stage||!counter||LD64(task)!=LD64(0x7000ccb638ull)+0x10ull||LD32(task+8)!=10||
 LD64(stage)!=LD64(0x7000ccb650ull)+0x10ull||LD32(stage+0x18)!=s->stage_id||
 (uint32_t)(s->stage_id-1u)>=10u||LD8(stage+0x28)!=0||LD32(stage+0x494)!=0||
 LD32(counter)!=s->age||(uint32_t)(s->age-1u)>=19u){s->valid=0;s->progress_valid=0;return fallback;}
 if(effect!=s->effect||LD64(effect)!=0x70009f5b38ull||LD64(0x70009f5b88ull)!=0x700008c0a0ull||
 !LD8(effect+0x28)||LD64(effect+0x38)!=s->base_pair||original_bits!=s->authored_bits||
 LD32(effect+0x40)!=s->authored_bits)return fallback;
 const uint64_t frame=catherine_announcement_frame_clock();const uint32_t epoch=(uint32_t)(frame>>32);
 if(epoch<s->note_epoch){s->valid=0;s->progress_valid=0;return fallback;}
 const float dt=catherine_undo_filter_float((uint32_t)frame);
 float p=catherine_timing_progress();if(!isfinite(p)||p<0||p>1)return fallback;
 const unsigned same=s->progress_valid&&epoch>=s->cache_epoch;
 /* This producer uses the authored global clock, not selected gameplay dt.
    A missing current-epoch note freezes the current parameter coordinate. */
 const unsigned frozen=!isfinite(dt)||dt<=0||dt>.1f||epoch!=s->note_epoch;
 if(frozen)p=same?s->progress:0;else if(same&&p<s->progress)p=s->progress;
 s->progress=p;s->cache_epoch=epoch;s->progress_valid=1;if(kind)*kind=2;
 if(p==0)return original_bits;
 float a=(float)s->age+p;if(a>20.f)a=20.f;
 return catherine_undo_filter_bits(a/30.f);
}
