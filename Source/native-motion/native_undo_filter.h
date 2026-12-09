#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>
extern int catherine_high_refresh_active(void);
extern float catherine_timing_progress(void);
extern uint64_t catherine_announcement_frame_clock(void);
extern int catherine_native_presentation_enabled(void);
/* One C definition in the Undo producer unit; the consumer unit includes this
   header with extern state only. Coordinates, never rendered outputs. */
typedef struct {
    uint64_t world_owner,current_stage,effect,base_pair;
    uint32_t stage_id,age,authored_bits,note_epoch,cache_epoch;
    float progress;
    unsigned note_valid,progress_valid;
} CatherineUndoFilterDerived;
#ifdef __cplusplus
extern "C" {
#endif
extern CatherineUndoFilterDerived catherine_native_undo_filter_state;
#ifdef __cplusplus
}
#endif
static float catherine_undo_filter_float(uint32_t bits){float f;memcpy(&f,&bits,4);return f;}
static uint32_t catherine_undo_filter_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static void catherine_native_undo_filter_note(uint64_t stage,uint64_t effect,
        uint32_t age,uint32_t authored_bits,unsigned fresh_event) {
    CatherineUndoFilterDerived *s=&catherine_native_undo_filter_state;
    if(LD64(stage)!=LD64(0x7000ccb650ull)+0x10ull||
       LD64(effect)!=0x70009f5b38ull||LD64(0x70009f5b88ull)!=0x700008c0a0ull) {s->note_valid=0;s->progress_valid=0;return;}
    const uint64_t holder=LD64(0x7000cca5d8ull),world_owner=holder?LD64(holder):0;
    if(!world_owner||LD64(world_owner+0x668)!=stage) {s->note_valid=0;s->progress_valid=0;return;}
    const uint32_t id=LD32(stage+0x18);
    if((uint32_t)(id-1u)>=10u||LD8(stage+0x28)!=0||LD32(stage+0x494)!=2||
       (uint32_t)(age-1u)>=19u||LD32(stage+0x498)!=age) {s->note_valid=0;s->progress_valid=0;return;}
    const uint32_t epoch=(uint32_t)(catherine_announcement_frame_clock()>>32);
    const uint64_t base_pair=LD64(effect+0x38);
    if(fresh_event||!s->note_valid||s->world_owner!=world_owner||s->current_stage!=stage||s->effect!=effect||
       s->stage_id!=id||s->age!=age||s->base_pair!=base_pair||s->authored_bits!=authored_bits||
       epoch<s->note_epoch)s->progress_valid=0;
    s->world_owner=world_owner;s->current_stage=stage;s->effect=effect;s->base_pair=base_pair;s->stage_id=id;s->age=age;
    s->authored_bits=authored_bits;s->note_epoch=epoch;s->note_valid=1;
}
static uint32_t catherine_native_undo_filter_shader_bits(const Cpu *c,
        uint64_t effect,uint32_t original_bits) {
#pragma clang fp contract(off)
    CatherineUndoFilterDerived *s=&catherine_native_undo_filter_state;
    if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||
       (LD8(0x7000d06360ull)&1u)||(c->fpcr&((uint64_t)3<<22)))return original_bits;
    if(!s->note_valid||s->effect!=effect)return original_bits;
    const uint64_t holder=LD64(0x7000cca5d8ull),world_owner=holder?LD64(holder):0;
    const uint64_t current_stage=world_owner?LD64(world_owner+0x668):0;
    if(world_owner!=s->world_owner||current_stage!=s->current_stage||!current_stage) {s->note_valid=0;s->progress_valid=0;return original_bits;}
    const uint32_t age=LD32(current_stage+0x498),id=LD32(current_stage+0x18);
    if(LD64(current_stage)!=LD64(0x7000ccb650ull)+0x10ull||id!=s->stage_id||
       (uint32_t)(id-1u)>=10u||LD8(current_stage+0x28)!=0||LD32(current_stage+0x494)!=2||
       age!=s->age||(uint32_t)(age-1u)>=19u) {s->note_valid=0;s->progress_valid=0;return original_bits;}
    /* A different last writer retains complete ownership of its actual field. */
    if(LD64(effect)!=0x70009f5b38ull||LD64(0x70009f5b88ull)!=0x700008c0a0ull||
       !LD8(effect+0x28)||LD64(effect+0x38)!=s->base_pair||
       original_bits!=s->authored_bits||LD32(effect+0x40)!=s->authored_bits)return original_bits;
    const uint64_t ah=LD64(0x7000cc9f98ull),app=ah?LD64(ah):0;
    if(!app)return original_bits;
    const uint64_t frame=catherine_announcement_frame_clock();
    const uint32_t epoch=(uint32_t)(frame>>32);
    if(epoch<s->note_epoch) {s->note_valid=0;s->progress_valid=0;return original_bits;}
    const float dt=catherine_undo_filter_float((uint32_t)frame);
    const float step=catherine_undo_filter_float(LD32(app+((LD8(app+0x10)&1u)?0x70:0x68)));
    float p=catherine_timing_progress();
    if(!isfinite(p)||p<0||p>1)return original_bits;
    const unsigned same=s->progress_valid&&epoch>=s->cache_epoch;
    const unsigned frozen=!isfinite(dt)||dt<=0||dt>.1f||!isfinite(step)||step<=0||
        (LD8(app+0x11)&4u);
    if(frozen)p=same?s->progress:0;else if(same&&p<s->progress)p=s->progress;
    s->progress=p;s->cache_epoch=epoch;s->progress_valid=1;
    if(p==0)return original_bits;
    float a=(float)age+p;if(a>20.f)a=20.f;
    float value;if(a<5.f){value=a/5.f;value=value*3.f;}
    else{value=a-5.f;value=value/-15.f;value=1.f+value;value=value*3.f;}
    return catherine_undo_filter_bits(value);
}
