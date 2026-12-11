#pragma once
#include <math.h>
#include <string.h>
/* Babel clear's authored parameter/RNG updates remain in f1f0410. Only its
   existing 16x4 presentation buffer receives current-curve native samples. */
extern int catherine_native_presentation_enabled(void);
extern uint64_t catherine_announcement_frame_clock(void);
typedef struct {uint32_t base[3],frame;float fraction;unsigned valid;} CatherineBabelClearSlot;
typedef struct {uint64_t widget,root,resource,b0,b1,stage,task;uint32_t floor,frame;unsigned valid,armed;CatherineBabelClearSlot slots[64];} CatherineBabelClearState;
static CatherineBabelClearState catherine_babel_clear;
__attribute__((used)) volatile uint64_t catherine_babel_clear_ornament_widget=0,catherine_babel_clear_ornament_writes=0;
static uint32_t catherine_babel_clear_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static float catherine_babel_clear_float(uint32_t b){float f;memcpy(&f,&b,4);return f;}
static void catherine_native_babel_clear_fresh(uint64_t w){memset(&catherine_babel_clear,0,sizeof catherine_babel_clear);catherine_babel_clear.widget=w;catherine_babel_clear.armed=1;catherine_babel_clear_ornament_widget=0;}
static uint32_t catherine_native_babel_clear_curve(const Cpu*c,uint64_t w,uint64_t o,uint32_t original){
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u)||w<0xa0)return original;
 if(o<w+0x88||(o-(w+0x88))%0x70||(o-(w+0x88))/0x70>=64)return original;
 const uint64_t r=w-0xa0;
 if(LD64(r)!=0x7000ad9260ull||!(LD8(r+0x100)&4u))return original;
 const uint64_t resource=LD64(r+0x3b38),b0=LD64(w+0x70),b1=LD64(w+0x78);
 if(!resource||!b0||!b1||b0==b1||LD32(w+0x80)!=16||LD32(w+0x84)!=4)return original;
 const uint64_t wh=LD64(0x7000cca5d8ull),manager=wh?LD64(wh):0;
 if(!manager||LD64(manager)!=LD64(0x7000ccb650ull)+16)return original;
 const uint64_t stage=LD64(manager+0x668),th=LD64(0x7000ccb640ull),task=th?LD64(th):0;
 if(!stage||!task||LD64(stage)!=LD64(0x7000ccb650ull)+16||LD64(task)!=LD64(0x7000ccb638ull)+16||LD32(stage+0x18)!=301)return original;
 const uint32_t floor=LD32(stage+0x1c);if(floor<1||floor>4)return original;
 const uint64_t ah=LD64(0x7000cc9f98ull),app=ah?LD64(ah):0;if(!app)return original;
 const float step=catherine_babel_clear_float(LD32(app+0x64));
 const uint32_t base[3]={LD32(o+0x44),LD32(o+0x48),LD32(o+0x4c)};
 const float age=catherine_babel_clear_float(base[0]),start=catherine_babel_clear_float(base[1]),duration=catherine_babel_clear_float(base[2]);
 if(!isfinite(step)||step<=0||!isfinite(age)||age<0||!isfinite(start)||start<0||!isfinite(duration)||duration<=start)return original;
 const uint64_t clock=catherine_announcement_frame_clock();const uint32_t frame=(uint32_t)(clock>>32);const float dt=catherine_babel_clear_float((uint32_t)clock),published=catherine_timing_progress();
 if(!frame||!isfinite(dt)||dt<0||dt>.1f||!isfinite(published)||published<0||published>1)return original;
 CatherineBabelClearState*s=&catherine_babel_clear;
 if(!s->valid||s->widget!=w||s->root!=r||s->resource!=resource||s->b0!=b0||s->b1!=b1||s->stage!=stage||s->task!=task||s->floor!=floor){memset(s,0,sizeof*s);s->widget=w;s->root=r;s->resource=resource;s->b0=b0;s->b1=b1;s->stage=stage;s->task=task;s->floor=floor;s->frame=frame;s->valid=1;s->armed=1;}
 if(frame!=s->frame){if(frame-s->frame!=1u){for(unsigned j=0;j<64;++j)s->slots[j].valid=0;s->armed=1;}s->frame=frame;}
 if(s->armed){if(!catherine_timing_tick())return original;s->armed=0;}
 CatherineBabelClearSlot*q=&s->slots[(o-(w+0x88))/0x70];const int changed=!q->valid||memcmp(q->base,base,sizeof base);float fraction=published;
 if(!changed&&(frame==q->frame||!catherine_timing_tick())&&fraction<q->fraction)fraction=q->fraction;
 if(dt==0)fraction=changed?0:q->fraction;
 memcpy(q->base,base,sizeof base);q->frame=frame;q->fraction=fraction;q->valid=1;catherine_babel_clear_ornament_widget=w;
 if(fraction==0)return original;
 float time=age+step*fraction;if(!isfinite(time))return original;if(time>duration)time=duration;
 Cpu p=*c;__attribute__((aligned(16))) unsigned char stack[128];p.sp=(uint64_t)(uintptr_t)(stack+sizeof stack);
 p.v[0]=catherine_babel_clear_bits(time);p.v[1]=base[1];p.v[2]=base[2];fp_op_s(&p,FOP_SUB,3,2,1);p.v[2]=LD32(0x700071a7d8ull);p.v[4]=LD32(0x7000719ba8ull);fp_op_s(&p,FOP_MUL,2,3,2);fp_op_s(&p,FOP_MUL,3,3,4);fp_op_s(&p,FOP_ADD,2,1,2);fp_op_s(&p,FOP_ADD,8,1,3);const uint32_t end=(uint32_t)p.v[8];p.x[0]=1;f_70001f17d0(&p);const uint32_t first=(uint32_t)p.v[0];p.v[0]=catherine_babel_clear_bits(time);p.v[1]=end;p.v[2]=base[2];p.x[0]=1;f_70001f17d0(&p);p.v[9]=first;fp_op_s(&p,FOP_SUB,0,9,0);return(uint32_t)p.v[0];
}
static uint32_t catherine_babel_clear_byte(const Cpu*c,uint32_t value,unsigned channel){
 Cpu p=*c;p.v[0]=value;p.v[8]=0x40800000u;p.v[9]=0x3e800000u;p.v[10]=LD32(0x700071a190ull);p.v[11]=0x40400000u;
 if(channel==0){fp_op_s(&p,FOP_MUL,1,0,8);fp_op_s(&p,FOP_MUL,0,1,9);fp_op_s(&p,FOP_MUL,0,0,10);}
 else if(channel==1){fp_op_s(&p,FOP_MUL,1,0,11);fp_op_s(&p,FOP_MUL,0,1,9);fp_op_s(&p,FOP_MUL,1,0,10);p.v[0]=p.v[1];}
 else if(channel==2){fp_op_s(&p,FOP_ADD,0,0,0);fp_op_s(&p,FOP_MUL,0,0,9);fp_op_s(&p,FOP_MUL,1,0,10);p.v[0]=p.v[1];}
 else{fp_op_s(&p,FOP_MUL,0,0,9);fp_op_s(&p,FOP_MUL,1,0,10);p.v[0]=p.v[1];}
 return(uint32_t)toint_s(&p,((float*)&p.v[0])[0],3,0,32,0)&255u;
}
static void catherine_native_babel_clear_buffer(const Cpu*c,uint64_t w,uint64_t o,unsigned group,unsigned channel){
 static const uint64_t callers[4]={0x7000216074ull,0x70002160a0ull,0x70002160ccull,0x70002160f4ull};
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u)||group>=16||channel>=4||c->x[30]!=callers[channel]||o!=w+0x88+group*0x1c0+channel*0x70)return;
 const uint32_t logical=LD32(o+0x38),native=catherine_native_babel_clear_curve(c,w,o,logical);if(native==logical)return;
 const uint64_t b0=LD64(w+0x70);const unsigned index=group+16*channel;if(LD8(b0+index)!=catherine_babel_clear_byte(c,logical,channel))return;
 Cpu p=*c;p.x[0]=w+0x70;p.x[1]=group;p.x[2]=channel;p.x[3]=catherine_babel_clear_byte(c,native,channel);f_70001ef0e0(&p);++catherine_babel_clear_ornament_writes;
}
