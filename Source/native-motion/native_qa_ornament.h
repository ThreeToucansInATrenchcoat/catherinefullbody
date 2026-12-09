#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void catherine_native_qa_construct(uint64_t);
void catherine_native_qa_rebind(uint64_t);
unsigned catherine_native_qa_begin(const Cpu*,uint64_t,unsigned);
void catherine_native_qa_end(unsigned);
void catherine_native_qa_tail(unsigned);
unsigned catherine_native_qa_take_tail(void);
void catherine_native_qa_actual_note(const Cpu*,uint64_t,uint64_t);
void catherine_native_qa_geometry(const Cpu*,unsigned);
void catherine_native_qa_corner(unsigned,uint64_t,uint32_t);
void catherine_native_qa_quad(const Cpu*);
void catherine_native_qa_colors(const Cpu*,uint64_t,uint64_t);
#ifdef __cplusplus
}
#endif
#ifdef CATHERINE_NATIVE_QA_IMPLEMENTATION

/* Build-only controlled draft. Implementation requires Cpu, LD macros and actual f1f17d0. */
#include "qa_completed.h"
#include <math.h>
#include <string.h>
typedef struct {uint64_t world,stage,task,h,p,w,resource,resource2,b0,b1;uint32_t night,floor,index,secondary,flags,role;} CatherineQaIdentity;
typedef struct {uint32_t base[3],frame;uint64_t serial;float fraction;unsigned valid,noted;} CatherineQaParameter;
typedef struct {CatherineQaIdentity identity;unsigned valid;CatherineQaParameter slots[64];} CatherineQaRole;
typedef struct {uint64_t frontend,generation;CatherineQaRole roles[28];} CatherineQaState;
static CatherineQaState catherine_qa_parameters;
static float catherine_qa_float(uint32_t x){float f;memcpy(&f,&x,4);return f;}
static uint32_t catherine_qa_bits(float f){uint32_t x;memcpy(&x,&f,4);return x;}
void catherine_native_qa_construct(uint64_t frontend){uint64_t generation=catherine_qa_parameters.generation+1;memset(&catherine_qa_parameters,0,sizeof catherine_qa_parameters);catherine_qa_parameters.frontend=frontend;catherine_qa_parameters.generation=generation?generation:1;}
void catherine_native_qa_rebind(uint64_t w){for(unsigned i=0;i<28;++i)if(catherine_qa_parameters.roles[i].valid&&catherine_qa_parameters.roles[i].identity.w==w)memset(&catherine_qa_parameters.roles[i],0,sizeof(CatherineQaRole));}
static int catherine_native_qa_admit(const Cpu*c,uint64_t w,unsigned map,CatherineQaIdentity*out){
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)||(c->fpcr&0xc00000u))return 0;
 CatherineQaIdentity a;memset(&a,0,sizeof a);
 uint64_t x=LD64(0x7000cca5d8ull);a.world=x?LD64(x):0;
 if(!a.world||LD64(a.world)!=LD64(0x7000ccb650ull)+16)return 0;
 a.stage=LD64(a.world+0x668);
 if(!a.stage||LD64(a.stage)!=LD64(0x7000ccb650ull)+16)return 0;
 x=LD64(0x7000ccb640ull);a.task=x?LD64(x):0;
 if(!a.task||LD64(a.task)!=LD64(0x7000ccb638ull)+16)return 0;
 x=LD64(0x7000ccb628ull);if(!x||LD16(x)||LD8(a.stage+0x28))return 0;
 a.night=LD32(a.stage+0x18);a.floor=LD32(a.stage+0x1c);
 static const unsigned char floors[11]={0,1,3,3,2,3,4,5,2,6,4};
 if(a.night<1||a.night>10||a.floor<1||a.floor>floors[a.night])return 0;
 a.h=LD64(a.stage+0x178);
 if(!a.h||LD64(a.h)!=LD64(0x7000cc9fe8ull)+16)return 0;
 if(LD64(a.h+0x150)!=0x70000ddee0ull||LD64(a.h+0x160)!=0x70000deb70ull)return 0;
 a.p=LD64(a.h+0x10);if(!a.p||a.p>UINT64_MAX-0x2906d0ull||catherine_qa_parameters.frontend!=a.p+0x28||!catherine_qa_parameters.generation)return 0;
 const uint64_t q=a.p+0x30a90ull,first=a.p+0x138ull,mapw=q+0x1a6438ull;
 uint64_t descriptor;
 a.w=w;
 if(map){if(w!=q)return 0;a.role=27;descriptor=q+0x120;a.resource=LD64(q+0x100);a.resource2=LD64(q+0x110);a.secondary=0xffffffffu;}
 else{
  if(w==mapw)a.role=26;
  else{if(w<first||(w-first)%0x1d60ull||(w-first)/0x1d60ull>=26)return 0;a.role=(uint32_t)((w-first)/0x1d60ull);}
  if(w+0x1d60ull>a.p+0x2906d0ull)return 0;
  const uint64_t vt=LD64(0x7000cca5e0ull)+16;
  if(LD64(w)!=vt)return 0;
  if(LD64(vt+0x40)!=0x70000f1680ull)return 0;
  a.resource=LD64(w+0x10);a.index=LD32(w+8);a.secondary=LD32(w+0xc);a.flags=LD32(w+0x98);
  if(!(a.flags&0x200u)||a.index==0xffffu)return 0;
  descriptor=w+0x130;
 }
 if(!a.resource&&!a.resource2)return 0;
 a.b0=LD64(descriptor);a.b1=LD64(descriptor+8);
 if(!a.b0||!a.b1||a.b0==a.b1||LD32(descriptor+16)!=16||LD32(descriptor+20)!=4)return 0;
 *out=a;return 1;
}
static int catherine_native_qa_role(const CatherineQaIdentity*a,CatherineQaRole**out){
 if(a->role>=28)return 0;CatherineQaRole*r=&catherine_qa_parameters.roles[a->role];
 if(!r->valid||memcmp(&r->identity,a,sizeof*a)){memset(r,0,sizeof*r);r->identity=*a;r->valid=1;}
 *out=r;return 1;
}
static int catherine_native_qa_object(const CatherineQaIdentity*a,uint64_t o,unsigned*index){
 uint64_t first=a->w+(a->role==27?0x138:0x148);
 if(o<first||(o-first)%0x70ull||(o-first)/0x70ull>=64)return 0;
 *index=(unsigned)((o-first)/0x70ull);return 1;
}
/* Called ONLY after an actual unchanged f0410 logical execution, not early held return.
   Caller is saved entry LR; original generic call/outer qa_art_tick/pause gates stay unchanged. */
static void catherine_native_qa_note(const Cpu*c,const CatherineQaIdentity*a,uint64_t o,uint64_t caller){
 unsigned k;if(!catherine_native_qa_object(a,o,&k))return;
 int call=0;if(a->role==27)call=caller==0x70000ed2b4ull||caller==0x70000ed2ecull||caller==0x70000ed324ull||caller==0x70000ed35cull;
 else call=caller==0x70000f1d94ull||caller==0x70000f1dd8ull||caller==0x70000f1e18ull||caller==0x70000f1e58ull;
 if(!call)return;CatherineQaIdentity check;if(!catherine_native_qa_admit(c,a->w,a->role==27,&check)||memcmp(a,&check,sizeof check))return;
 CatherineQaRole*r;if(!catherine_native_qa_role(a,&r))return;
 CatherineQaParameter*s=&r->slots[k];uint64_t serial=s->serial+1;memset(s,0,sizeof*s);s->serial=serial?serial:1;s->noted=1;
 s->base[0]=LD32(o+0x44);s->base[1]=LD32(o+0x48);s->base[2]=LD32(o+0x4c);s->frame=(uint32_t)(catherine_announcement_frame_clock()>>32);
}
static int catherine_native_qa_fraction_ex(const Cpu*c,const CatherineQaIdentity*a,uint64_t o,float*out,CatherineQaObservedOperand*observed){
 unsigned k;if(!catherine_native_qa_object(a,o,&k))return 0;
 CatherineQaIdentity check;if(!catherine_native_qa_admit(c,a->w,a->role==27,&check)||memcmp(a,&check,sizeof check))return 0;
 CatherineQaRole*r;if(!catherine_native_qa_role(a,&r))return 0;CatherineQaParameter*s=&r->slots[k];
 const uint64_t clock=catherine_announcement_frame_clock();const uint32_t frame=(uint32_t)(clock>>32);const float dt=catherine_qa_float((uint32_t)clock),f=catherine_timing_progress();
 if(!frame||!isfinite(dt)||dt<0.f||dt>.1f||!isfinite(f)||f<0.f||f>1.f){memset(s,0,sizeof*s);return 0;}
 if(observed){observed->clock=clock;observed->serial=s->serial;}
 const uint32_t base[3]={LD32(o+0x44),LD32(o+0x48),LD32(o+0x4c)};
 const float age=catherine_qa_float(base[0]),start=catherine_qa_float(base[1]),duration=catherine_qa_float(base[2]);
 if(!isfinite(age)||age<0.f||!isfinite(start)||start<0.f||!isfinite(duration)||duration<=start){memset(s,0,sizeof*s);return 0;}
 const uint64_t apph=LD64(0x7000cc9f98ull),app=apph?LD64(apph):0;if(!app)return 0;
 const float step=catherine_qa_float(LD32(app+0x64));if(!isfinite(step)||step<0.f||step>.1f){memset(s,0,sizeof*s);return 0;}
 const int frozen=(LD8(app+0x11)&4u)||dt==0.f;
 if(s->noted&&s->frame!=frame){memset(s,0,sizeof*s);return 0;}
 if(s->valid&&frame!=s->frame&&frame-s->frame!=1u){memset(s,0,sizeof*s);return 0;}
 if(memcmp(s->base,base,sizeof base)){memset(s,0,sizeof*s);return 0;}
 if(frozen){if(!s->valid)return 0;s->frame=frame;*out=s->fraction;return 1;}
 if(!s->valid&&!s->noted)return 0;
 float progress=f;if(s->valid&&!s->noted&&progress<s->fraction)progress=s->fraction;
 s->valid=1;s->noted=0;s->frame=frame;s->fraction=progress;*out=progress;return 1;
}

static int catherine_native_qa_fraction(const Cpu*c,const CatherineQaIdentity*a,uint64_t o,float*out){return catherine_native_qa_fraction_ex(c,a,o,out,0);}
void f_70001f17d0(Cpu*);
typedef struct {CatherineQaIdentity id;uint64_t generation,epoch,corners[4];uint32_t bytes[4],factor,words[4],mask;unsigned admitted,geometry;uint32_t geometry_index;} CatherineQaDraw;
static CatherineQaDraw catherine_qa_draws[4];static unsigned catherine_qa_depth;static unsigned catherine_qa_tail_pending=UINT32_MAX;
/* Token is caller-saved host-only; pop after every original exit, including former tailcall. */
unsigned catherine_native_qa_begin(const Cpu*c,uint64_t producer,unsigned map){unsigned token=catherine_qa_depth;if(catherine_qa_depth>=4){++catherine_qa_depth;return token;}CatherineQaDraw*d=&catherine_qa_draws[catherine_qa_depth++];memset(d,0,sizeof*d);d->admitted=catherine_native_qa_admit(c,producer,map,&d->id);d->generation=catherine_qa_parameters.generation;d->epoch=catherine_announcement_frame_clock()>>32;return token;}
void catherine_native_qa_end(unsigned token){if(catherine_qa_depth==token+1)catherine_qa_depth=token;else catherine_qa_depth=0;}
void catherine_native_qa_tail(unsigned token){if(catherine_qa_depth==token+1)catherine_qa_tail_pending=token;}
unsigned catherine_native_qa_take_tail(void){unsigned token=catherine_qa_tail_pending;catherine_qa_tail_pending=UINT32_MAX;return token;}
static CatherineQaDraw*catherine_native_qa_current(void){return catherine_qa_depth&&catherine_qa_depth<=4?&catherine_qa_draws[catherine_qa_depth-1]:0;}
void catherine_native_qa_actual_note(const Cpu*c,uint64_t o,uint64_t caller){CatherineQaDraw*d=catherine_native_qa_current();if(d&&d->admitted&&d->generation==catherine_qa_parameters.generation)catherine_native_qa_note(c,&d->id,o,caller);}
void catherine_native_qa_geometry(const Cpu*c,unsigned map){CatherineQaDraw*d=catherine_native_qa_current();if(!d)return;d->geometry=0;d->mask=0;if(!d->admitted||map!=(d->id.role==27)||d->generation!=catherine_qa_parameters.generation||d->epoch!=(catherine_announcement_frame_clock()>>32))return;CatherineQaIdentity a;if(!catherine_native_qa_admit(c,d->id.w,map,&a)||memcmp(&a,&d->id,sizeof a))return;
 if(c->x[0]!=a.w+(map?0x120:0x130))return;
 if(map){if(!c->x[1]||(c->x[1]!=a.resource&&c->x[1]!=a.resource2))return;}
 else if(c->x[1]!=a.resource||((uint32_t)c->x[2]!=a.index&&(uint32_t)c->x[2]!=a.secondary))return;
 d->geometry_index=(uint32_t)c->x[2];d->geometry=1;
}
/* Capture EXISTING LD8 register value/address only. */
void catherine_native_qa_corner(unsigned corner,uint64_t address,uint32_t byte){CatherineQaDraw*d=catherine_native_qa_current();if(!d||!d->geometry||corner>=4)return;if(address<d->id.b0||address>=d->id.b0+64||byte>255||(d->mask&(1u<<corner))){d->geometry=0;return;}d->corners[corner]=address;d->bytes[corner]=byte;d->mask|=1u<<corner;}
void catherine_native_qa_quad(const Cpu*c){CatherineQaDraw*d=catherine_native_qa_current();if(!d||!d->geometry)return;d->factor=(uint32_t)c->v[14];for(unsigned i=0;i<4;++i)d->words[i]=(uint32_t)c->x[i];}
static int catherine_native_qa_byte(const Cpu*c,const CatherineQaIdentity*a,unsigned index,unsigned native,uint32_t*out,CatherineQaObservedOperand*observed){if(index>=64)return 0;unsigned group=index%16,channel=index/16;uint64_t o=a->w+(a->role==27?0x138:0x148)+group*0x1c0+channel*0x70;Cpu q=*c;__attribute__((aligned(16))) unsigned char stack[128];q.sp=(uint64_t)(uintptr_t)(stack+128);uint32_t value=LD32(o+0x38);if(observed)observed->logical=value;if(!isfinite(catherine_qa_float(value)))return 0;
 if(native){float fraction;if(!catherine_native_qa_fraction_ex(c,a,o,&fraction,observed))return 0;const uint64_t h=LD64(0x7000cc9f98ull),app=h?LD64(h):0;if(!app)return 0;q.v[0]=LD32(app+0x64);if(observed)observed->step=(uint32_t)q.v[0];q.v[1]=catherine_qa_bits(fraction);fp_op_s(&q,FOP_MUL,0,0,1);q.v[2]=LD32(o+0x44);if(observed){observed->age=(uint32_t)q.v[2];observed->progress=catherine_qa_bits(fraction);}fp_op_s(&q,FOP_ADD,0,0,2);float t=catherine_qa_float((uint32_t)q.v[0]),duration=catherine_qa_float(LD32(o+0x4c));if(!isfinite(t))return 0;if(t>duration)t=duration;uint32_t time=catherine_qa_bits(t);if(observed)observed->time=time;q.v[0]=time;q.v[1]=LD32(o+0x48);q.v[2]=LD32(o+0x4c);if(observed){observed->start=(uint32_t)q.v[1];observed->duration=(uint32_t)q.v[2];}fp_op_s(&q,FOP_SUB,3,2,1);q.v[2]=LD32(0x700071a7d8ull);q.v[4]=LD32(0x7000719ba8ull);fp_op_s(&q,FOP_MUL,2,3,2);fp_op_s(&q,FOP_MUL,3,3,4);fp_op_s(&q,FOP_ADD,2,1,2);fp_op_s(&q,FOP_ADD,8,1,3);uint32_t second=(uint32_t)q.v[8];q.x[0]=1;f_70001f17d0(&q);uint32_t first=(uint32_t)q.v[0];q.v[0]=time;q.v[1]=second;q.v[2]=LD32(o+0x4c);q.x[0]=1;f_70001f17d0(&q);q.v[9]=first;fp_op_s(&q,FOP_SUB,0,9,0);value=(uint32_t)q.v[0];}
 q.v[0]=value;q.v[1]=0x40800000u;q.v[8]=0x40400000u;q.v[12]=0x3e800000u;q.v[13]=LD32(0x700071a190ull);
 if(channel==0){fp_op_s(&q,FOP_MUL,3,0,1);fp_op_s(&q,FOP_MUL,0,3,12);}else if(channel==1){fp_op_s(&q,FOP_MUL,1,0,8);fp_op_s(&q,FOP_MUL,0,1,12);}else if(channel==2){fp_op_s(&q,FOP_ADD,0,0,0);fp_op_s(&q,FOP_MUL,0,0,12);}else fp_op_s(&q,FOP_MUL,0,0,12);
 fp_op_s(&q,FOP_MUL,0,0,13);*out=(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0)&255u;return 1;
}
static uint32_t catherine_native_qa_packed(const Cpu*c,uint32_t byte,uint32_t factor){Cpu q=*c;q.v[0]=catherine_qa_bits(fromint_s(&q,byte,32,1,0));q.v[1]=factor;fp_op_s(&q,FOP_MUL,0,1,0);return(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0)&255u;}
static uint32_t catherine_native_qa_alpha(const Cpu*c,uint32_t packed){Cpu q=*c;q.v[0]=catherine_qa_bits(fromint_s(&q,packed,32,1,0));q.v[1]=LD32(0x700071a190ull);fp_op_s(&q,FOP_DIV,0,0,1);return(uint32_t)q.v[0];}
/* Four actual created vertex alpha fields only; all validation and computation precedes writes. */
static void catherine_native_qa_colors_impl(const Cpu*c,uint64_t primitive,uint64_t caller){CatherineQaDraw*d=catherine_native_qa_current();if(!d||!d->geometry||d->mask!=15u)return;d->mask=0;if(caller!=(d->id.role==27?0x70001f037cull:0x70001f0024ull)||d->epoch!=(catherine_announcement_frame_clock()>>32)||d->generation!=catherine_qa_parameters.generation)return;CatherineQaIdentity a;if(!catherine_native_qa_admit(c,d->id.w,d->id.role==27,&a)||memcmp(&a,&d->id,sizeof a))return;if(!primitive||LD32(primitive+0x10)!=4||!isfinite(catherine_qa_float(d->factor)))return;
 uint64_t vertices[4],link=LD64(primitive+8);uint32_t values[4],source_alpha[4],native_bytes[4];CatherineQaObservedOperand operands[4];memset(operands,0,sizeof operands);const unsigned observing=CATHERINE_QA_OBSERVER_ENABLED();
 for(unsigned k=0;k<4;++k){if(!link)return;vertices[k]=LD64(link+0x18);if(!vertices[k])return;for(unsigned j=0;j<k;++j)if(vertices[k]==vertices[j])return;link=LD64(link+0x30);unsigned index=(unsigned)(d->corners[k]-a.b0);uint32_t logical;if(!catherine_native_qa_byte(c,&a,index,0,&logical,0)||logical!=d->bytes[k]||LD8(d->corners[k])!=d->bytes[k])return;uint32_t packed=catherine_native_qa_packed(c,logical,d->factor);if((d->words[k]&255u)!=packed)return;source_alpha[k]=LD32(vertices[k]+0x34);if(source_alpha[k]!=catherine_native_qa_alpha(c,packed))return;}
 if(link)return;
 /* Only validated exact positive-zero factors; keep native parameter clocks warm. */
 if(a.role==27u&&d->factor==0u&&!observing){for(unsigned k=0;k<4;++k){unsigned index=(unsigned)(d->corners[k]-a.b0);uint64_t o=a.w+0x138+(index%16)*0x1c0+(index/16)*0x70;float ignored;if(!catherine_native_qa_fraction_ex(c,&a,o,&ignored,0))return;}return;}
 for(unsigned k=0;k<4;++k){uint32_t value;if(!catherine_native_qa_byte(c,&a,(unsigned)(d->corners[k]-a.b0),1,&value,observing?&operands[k]:0))return;native_bytes[k]=value;values[k]=catherine_native_qa_alpha(c,catherine_native_qa_packed(c,value,d->factor));}
 for(unsigned k=0;k<4;++k)ST32(vertices[k]+0x34,values[k]);
 if(observing){CatherineQaCompletedRecord row;memset(&row,0,sizeof row);row.frame=d->epoch;row.generation=d->generation;row.fpcr=c->fpcr;row.world=a.world;row.stage=a.stage;row.task=a.task;row.h=a.h;row.p=a.p;row.w=a.w;row.resource=a.resource;row.resource2=a.resource2;row.b0=a.b0;row.b1=a.b1;row.role=a.role;row.night=a.night;row.floor=a.floor;row.index=a.index;row.secondary=a.secondary;row.flags=a.flags;row.primitive=primitive;row.factor=d->factor;row.geometry_index=d->geometry_index;memcpy(row.vertices,vertices,sizeof vertices);memcpy(row.corners,d->corners,sizeof row.corners);memcpy(row.logical_bytes,d->bytes,sizeof row.logical_bytes);memcpy(row.source_words,d->words,sizeof row.source_words);memcpy(row.source_alpha,source_alpha,sizeof source_alpha);memcpy(row.native_alpha,values,sizeof values);memcpy(row.native_bytes,native_bytes,sizeof native_bytes);memcpy(row.operand,operands,sizeof operands);catherine_qa_completed_emit(&row);}

}

void catherine_native_qa_colors(const Cpu*c,uint64_t primitive,uint64_t caller){
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
 CatherineQaDraw*d=catherine_native_qa_current();if(!d||!d->geometry||d->mask!=15u)return;
 const unsigned host_mxcsr=__builtin_ia32_stmxcsr();
 catherine_native_qa_colors_impl(c,primitive,caller);
 __builtin_ia32_ldmxcsr(host_mxcsr);
#else
 /* This private Source-FP implementation is only qualified on current x86 targets. */
 (void)c;(void)primitive;(void)caller;
#endif
}

#endif /* one implementation/storage in actual main14 only */
