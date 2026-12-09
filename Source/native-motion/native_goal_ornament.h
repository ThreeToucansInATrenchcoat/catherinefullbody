#pragma once
#include <math.h>
#include <string.h>
extern int catherine_native_presentation_enabled(void);
extern uint64_t catherine_announcement_frame_clock(void);
/* Build-only candidate. Include in actual main14 after Cpu/LD macros/declarations.
   Only returns the local value consumed by goal buffer writes; never stores guest state. */
typedef struct { uint32_t base[3], frame;float progress;unsigned valid; } CatherineGoalSlot;
typedef struct { uint64_t root,a,task,stage,resource,target,b0,b1;uint32_t frame,night,floor;unsigned valid,armed;CatherineGoalSlot slots[8]; } CatherineGoalPresentation;
static CatherineGoalPresentation catherine_goal_presentation;
static void catherine_native_goal_enter(uint64_t a) {
    /* Hook only the actual fresh phase1 branch of f1fd010. No guest reads. */
    memset(&catherine_goal_presentation,0,sizeof catherine_goal_presentation);
    catherine_goal_presentation.a=a;catherine_goal_presentation.armed=1;
}
static uint32_t catherine_goal_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static float catherine_goal_float(uint32_t b){float f;memcpy(&f,&b,4);return f;}
static uint32_t catherine_native_goal_ornament_bits(const Cpu*c,uint64_t a,uint64_t o,uint32_t original) {
    if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||
       (LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u))return original;
    if(o<a+0x98ull||(o-(a+0x98ull))%0x70ull)return original;
    const uint64_t i=(o-(a+0x98ull))/0x70ull;if(i>=8)return original;
    const uint64_t h=LD64(0x7000ccb3b0ull),r=h?LD64(h):0;if(!r||a!=r+0x6a30ull)return original;
    /* Admission retains typed campaign stage/mode gates. Raw mode0 is a conservative additional gate. */
    const uint64_t th=LD64(0x7000ccb640ull),task=th?LD64(th):0;
    const uint64_t sh=LD64(0x7000cca5d8ull),manager=sh?LD64(sh):0;
    if(!manager||LD64(manager)!=LD64(0x7000ccb650ull)+0x10ull)return original;
    const uint64_t stage=LD64(manager+0x668);
    const uint64_t mode=LD64(0x7000ccb628ull);
    if(!task||!stage||!mode||LD64(task)!=LD64(0x7000ccb638ull)+0x10ull||
       LD64(stage)!=LD64(0x7000ccb650ull)+0x10ull||LD8(stage+0x28)!=0u||LD16(mode)!=0u)return original;
    /* Exact main story CALL_PUZZLE tuples; optional kinds use normalized300/500/700/900 IDs. */
    const uint32_t night=LD32(stage+0x18),floor=LD32(stage+0x1c);
    static const unsigned char max_floor[11]={0,1,3,3,2,3,4,5,2,6,4};
    if(night<1||night>10||floor<1||floor>max_floor[night])return original;
    const uint64_t w=r+0x6a00ull;
    if(LD64(w)!=0x7000ac80c0ull||!(LD8(r+0x64)&2u)||!LD8(w+0x18)||LD32(a+0x60)!=1)return original;
    if(LD32(a+0x90)!=8||LD32(a+0x94)!=5)return original;
    const uint64_t b0=LD64(a+0x80),b1=LD64(a+0x88),resource=LD64(r+0x10),target=LD64(a+0x78);
    if(!b0||!b1||b0==b1||!resource)return original;
    const uint64_t ah=LD64(0x7000cc9f98ull),app=ah?LD64(ah):0;if(!app)return original;
    const float step=catherine_goal_float(LD32(app+0x64));
    const uint32_t base[3]={LD32(o+0x44),LD32(o+0x48),LD32(o+0x4c)};
    const float age=catherine_goal_float(base[0]),start=catherine_goal_float(base[1]),duration=catherine_goal_float(base[2]);
    if(!isfinite(step)||step<=0.f||!isfinite(age)||age<0.f||!isfinite(start)||start<0.f||!isfinite(duration)||duration<=start)return original;
    const uint64_t clock=catherine_announcement_frame_clock();const uint32_t frame=(uint32_t)(clock>>32);
    const float dt=catherine_goal_float((uint32_t)clock),published=catherine_timing_progress();
    if(!frame||!isfinite(dt)||dt<0.f||dt>.1f||!isfinite(published)||published<0.f||published>1.f)return original;
    CatherineGoalPresentation*s=&catherine_goal_presentation;
    const int changed=!s->valid||s->root!=r||s->a!=a||s->task!=task||s->stage!=stage||s->night!=night||s->floor!=floor||s->resource!=resource||s->target!=target||s->b0!=b0||s->b1!=b1;
    if(changed){const unsigned armed=1;memset(s,0,sizeof*s);s->root=r;s->a=a;s->task=task;s->stage=stage;s->night=night;s->floor=floor;s->resource=resource;s->target=target;s->b0=b0;s->b1=b1;s->valid=1;s->armed=armed;s->frame=frame;}
    if(frame!=s->frame){const uint32_t gap=frame-s->frame;if(gap!=1u){for(unsigned j=0;j<8;++j)s->slots[j].valid=0;s->armed=1;}s->frame=frame;}
    if(s->armed){if(!catherine_timing_tick())return original;s->armed=0;}
    CatherineGoalSlot*q=&s->slots[i];const int newbase=!q->valid||memcmp(q->base,base,sizeof base);
    float f=published;
    if(!newbase){
        if(frame==q->frame||!catherine_timing_tick()){if(f<q->progress)f=q->progress;}
    }
    if(dt==0.f){if(!newbase)f=q->progress;else f=0.f;}
    memcpy(q->base,base,sizeof base);q->frame=frame;q->progress=f;q->valid=1;
    if(f==0.f)return original;
    float t=age+step*f;if(!isfinite(t))return original;if(t>duration)t=duration;
    /* Actual f1f17d0 on a private CPU and private stack preserves source rounding,
       sine implementation, FPCR, and the caller's entire Cpu state. */
    Cpu temp=*c;__attribute__((aligned(16))) unsigned char stack[128];temp.sp=(uint64_t)(uintptr_t)(stack+sizeof stack);
    temp.v[0]=catherine_goal_bits(t);temp.v[1]=base[1];temp.v[2]=base[2];
    fp_op_s(&temp,FOP_SUB,3,2,1);temp.v[2]=LD32(0x700071a7d8ull);temp.v[4]=LD32(0x7000719ba8ull);
    fp_op_s(&temp,FOP_MUL,2,3,2);fp_op_s(&temp,FOP_MUL,3,3,4);fp_op_s(&temp,FOP_ADD,2,1,2);fp_op_s(&temp,FOP_ADD,8,1,3);
    const uint32_t end2=(uint32_t)temp.v[8];temp.x[0]=1;f_70001f17d0(&temp);const uint32_t first=(uint32_t)temp.v[0];
    temp.v[0]=catherine_goal_bits(t);temp.v[1]=end2;temp.v[2]=base[2];temp.x[0]=1;f_70001f17d0(&temp);temp.v[9]=first;fp_op_s(&temp,FOP_SUB,0,9,0);
    return(uint32_t)temp.v[0];
}

/* Called after the original channel byte write. All original Cpu, source arithmetic,
   source stores, logical outputs, and RNG execute unchanged. Only the same buffer byte
   is overwritten from a private Source-ordered arithmetic/byte-writer invocation. */
static void catherine_native_goal_buffer_write(const Cpu*c,uint64_t a,uint64_t o,unsigned channel) {
    if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||
       (LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u)||channel>=5)return;
    const uint32_t logical=LD32(o+0x38),value=catherine_native_goal_ornament_bits(c,a,o,logical);
    if(value==logical)return;
    Cpu q=*c;q.v[0]=value;q.v[1]=LD32(a+0x38);
    if(channel==0){fp_op_s(&q,FOP_MUL,0,0,1);fp_op_s(&q,FOP_MUL,1,0,8);fp_op_s(&q,FOP_DIV,0,1,8);fp_op_s(&q,FOP_MUL,0,0,10);q.x[3]=(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0);}
    else if(channel==1){fp_op_s(&q,FOP_MUL,3,0,1);fp_op_s(&q,FOP_MUL,0,3,11);fp_op_s(&q,FOP_DIV,0,0,8);fp_op_s(&q,FOP_MUL,1,0,10);q.x[3]=(uint32_t)toint_s(&q,((float*)&q.v[1])[0],3,0,32,0);}
    else if(channel==2){fp_op_s(&q,FOP_MUL,0,0,1);fp_op_s(&q,FOP_MUL,1,0,12);fp_op_s(&q,FOP_DIV,0,1,8);fp_op_s(&q,FOP_MUL,0,0,10);q.x[3]=(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0);}
    else if(channel==3){fp_op_s(&q,FOP_MUL,3,0,1);fp_op_s(&q,FOP_ADD,0,3,3);fp_op_s(&q,FOP_DIV,0,0,8);fp_op_s(&q,FOP_MUL,0,0,10);q.x[3]=(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0);}
    else {fp_op_s(&q,FOP_MUL,3,0,1);fp_op_s(&q,FOP_DIV,0,3,8);fp_op_s(&q,FOP_MUL,0,0,10);q.x[3]=(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0);}
    f_70001ef0e0(&q);
}
