#pragma once
#include <math.h>
#include <string.h>
extern int catherine_native_presentation_enabled(void);
extern uint64_t catherine_announcement_frame_clock(void);

/* Only the source-owned Colosseum start/results byte sinks are sampled here.
   The actual f0410 ages, random resets and original byte writes run unchanged. */
typedef struct { uint32_t base[3],frame;float fraction;unsigned valid; } CatherineColosseumParameter;
typedef struct {
 uint64_t frontend,root,widget,resource,b0,b1,stage,task;
 uint32_t floor,frame;unsigned valid,armed;
 CatherineColosseumParameter parameters[64];
} CatherineColosseumOrnament;
static CatherineColosseumOrnament catherine_colosseum_ornaments[10];
__attribute__((used)) volatile uint64_t catherine_colosseum_ornament_writes[10];
static uint32_t catherine_colosseum_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static float catherine_colosseum_float(uint32_t b){float f;memcpy(&f,&b,4);return f;}
static void catherine_native_colosseum_fresh(uint64_t widget){
 for(unsigned i=0;i<10;++i)if(catherine_colosseum_ornaments[i].widget==widget){memset(&catherine_colosseum_ornaments[i],0,sizeof(CatherineColosseumOrnament));catherine_colosseum_ornaments[i].widget=widget;catherine_colosseum_ornaments[i].armed=1;}
}
static uint32_t catherine_native_colosseum_curve(const Cpu*c,unsigned role,uint64_t descriptor,uint64_t o,unsigned row,unsigned channel,uint32_t original){
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u)||role>=10||channel>=4)return original;
 static const uint32_t offsets[10]={0xa0,0xa0,0x2b58,0x3a18,0xa8,0x1e70,0x3af8,0x58b8,0x7548,0x9458};
 const unsigned width=(role==0||role==2||role==3)?8:16;
 if(row>=width)return original;
 const uint64_t fh=LD64(0x7000ccb3b0ull),frontend=fh?LD64(fh):0;
 if(!frontend)return original;
 const uint64_t root=LD64(frontend+(role<4?0x6a20:0x6a28));
 if(!root||LD64(root)!=(role<4?0x7000ad4c08ull:0x7000ad4cb0ull))return original;
 const uint64_t widget=root+offsets[role];
 const unsigned desc_offset=role==1?0xa0:role<4?0x88:0x70;
 const unsigned param_offset=role<2?0xb8:role<4?0xa0:0x88;
 if(descriptor!=widget+desc_offset||o!=widget+param_offset+row*0x1c0+channel*0x70||!(LD8(widget+(role<4?0x78:0x60))&4u))return original;
 if(LD32(descriptor+0x10)!=width||LD32(descriptor+0x14)!=4)return original;
 const uint64_t b0=LD64(descriptor),b1=LD64(descriptor+8),resource=LD64(root+(role<4?0x4a10:0xb8e8));
 if(!b0||!b1||b0==b1||!resource)return original;
 const uint64_t wh=LD64(0x7000cca5d8ull),manager=wh?LD64(wh):0;
 if(!manager||LD64(manager)!=LD64(0x7000ccb650ull)+16)return original;
 const uint64_t stage=LD64(manager+0x668),th=LD64(0x7000ccb640ull),task=th?LD64(th):0;
 if(!stage||!task||LD64(stage)!=LD64(0x7000ccb650ull)+16||LD64(task)!=LD64(0x7000ccb638ull)+16||LD32(stage+0x18)!=501)return original;
 const uint32_t floor=LD32(stage+0x1c);if(floor<1||floor>11)return original;
 const uint64_t ah=LD64(0x7000cc9f98ull),app=ah?LD64(ah):0;if(!app)return original;
 const float step=catherine_colosseum_float(LD32(app+0x64));
 const uint32_t base[3]={LD32(o+0x44),LD32(o+0x48),LD32(o+0x4c)};
 const float age=catherine_colosseum_float(base[0]),start=catherine_colosseum_float(base[1]),duration=catherine_colosseum_float(base[2]);
 if(!isfinite(step)||step<=0||!isfinite(age)||age<0||!isfinite(start)||start<0||!isfinite(duration)||duration<=start)return original;
 const uint64_t clock=catherine_announcement_frame_clock();const uint32_t frame=(uint32_t)(clock>>32);
 const float dt=catherine_colosseum_float((uint32_t)clock),published=catherine_timing_progress();
 if(!frame||!isfinite(dt)||dt<0||dt>.1f||!isfinite(published)||published<0||published>1)return original;
 CatherineColosseumOrnament*s=&catherine_colosseum_ornaments[role];
 if(!s->valid||s->frontend!=frontend||s->root!=root||s->widget!=widget||s->resource!=resource||s->b0!=b0||s->b1!=b1||s->stage!=stage||s->task!=task||s->floor!=floor){memset(s,0,sizeof*s);s->frontend=frontend;s->root=root;s->widget=widget;s->resource=resource;s->b0=b0;s->b1=b1;s->stage=stage;s->task=task;s->floor=floor;s->frame=frame;s->valid=1;s->armed=1;}
 if(frame!=s->frame){if(frame-s->frame!=1u){for(unsigned i=0;i<64;++i)s->parameters[i].valid=0;s->armed=1;}s->frame=frame;}
 if(s->armed){if(!catherine_timing_tick())return original;s->armed=0;}
 CatherineColosseumParameter*q=&s->parameters[row*4+channel];
 const int changed=!q->valid||memcmp(q->base,base,sizeof base);float fraction=published;
 if(!changed&&(frame==q->frame||!catherine_timing_tick())&&fraction<q->fraction)fraction=q->fraction;
 if(dt==0)fraction=changed?0:q->fraction;
 memcpy(q->base,base,sizeof base);q->frame=frame;q->fraction=fraction;q->valid=1;
 if(fraction==0)return original;
 float time=age+step*fraction;if(!isfinite(time))return original;if(time>duration)time=duration;
 Cpu p=*c;__attribute__((aligned(16))) unsigned char stack[128];p.sp=(uint64_t)(uintptr_t)(stack+sizeof stack);
 p.v[0]=catherine_colosseum_bits(time);p.v[1]=base[1];p.v[2]=base[2];
 fp_op_s(&p,FOP_SUB,3,2,1);p.v[2]=LD32(0x700071a7d8ull);p.v[4]=LD32(0x7000719ba8ull);
 fp_op_s(&p,FOP_MUL,2,3,2);fp_op_s(&p,FOP_MUL,3,3,4);fp_op_s(&p,FOP_ADD,2,1,2);fp_op_s(&p,FOP_ADD,8,1,3);
 const uint32_t end=(uint32_t)p.v[8];p.x[0]=1;f_70001f17d0(&p);const uint32_t first=(uint32_t)p.v[0];
 p.v[0]=catherine_colosseum_bits(time);p.v[1]=end;p.v[2]=base[2];p.x[0]=1;f_70001f17d0(&p);p.v[9]=first;fp_op_s(&p,FOP_SUB,0,9,0);
 return(uint32_t)p.v[0];
}
static unsigned catherine_colosseum_byte(const Cpu*c,uint32_t value){Cpu p=*c;p.v[0]=value;p.v[1]=LD32(0x700071a190ull);fp_op_s(&p,FOP_MUL,0,0,1);return(unsigned)toint_s(&p,((float*)&p.v[0])[0],3,0,32,0)&255u;}
static void catherine_native_colosseum_buffer(const Cpu*c,unsigned role,uint64_t descriptor,uint64_t o,unsigned row,unsigned channel){
 static const uint64_t callers[9][4]={
  {0x7000203e58,0x7000203e7c,0x7000203ea0,0x7000203ec4},
  {0x7000203f08,0x7000203f30,0x7000203f58,0x7000203f80},
  {0x7000204058,0x700020407c,0x70002040a0,0x70002040c4},
  {0x7000204198,0x70002041bc,0x70002041e0,0x7000204204},
  {0x700020a19c,0x700020a1c0,0x700020a1e4,0x700020a208},
  {0x700020a27c,0x700020a2a0,0x700020a2c4,0x700020a2e8},
  {0x700020a35c,0x700020a380,0x700020a3a4,0x700020a3c8},
  {0x700020a43c,0x700020a460,0x700020a484,0x700020a4a8},
  {0x700020a51c,0x700020a540,0x700020a564,0x700020a588}};
 if(role>=9||channel>=4||c->x[30]!=callers[role][channel])return;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u))return;
 /* The final results widget is instantiated once for each player. */
 if(role==8){const uint64_t fh=LD64(0x7000ccb3b0ull),f=fh?LD64(fh):0,r=f?LD64(f+0x6a28):0;if(r&&descriptor==r+0x9458+0x70)role=9;}
 const uint32_t logical=LD32(o+0x38),value=catherine_native_colosseum_curve(c,role,descriptor,o,row,channel,logical);
 if(value==logical)return;
 const uint64_t buffer=LD64(descriptor);const unsigned width=LD32(descriptor+0x10),index=row+width*channel;
 if(LD8(buffer+index)!=catherine_colosseum_byte(c,logical))return;
 Cpu p=*c;p.x[0]=descriptor;p.x[1]=row;p.x[2]=channel;p.x[3]=catherine_colosseum_byte(c,value);f_70001ef0e0(&p);
 ++catherine_colosseum_ornament_writes[role];
}
