#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef struct {uint64_t sequence,frame,serial,generation,c,p,h,resource,palette,quad,vertex[4];uint32_t kind,scope_flags,bank,index,rng,pre,delta,post,sine,color,fpcr,tick,progress,guest_dt,owner_phase,owner_age,alpha[4];} CatherineConfessionalRecord;
#if defined(__cplusplus)
static_assert(sizeof(CatherineConfessionalRecord)==192,"confessional wire192");
extern "C" {
#else
_Static_assert(sizeof(CatherineConfessionalRecord)==192,"confessional wire192");
#endif
extern volatile uint64_t qa_confessional_epoch,qa_confessional_sequence;
extern volatile uint32_t qa_confessional_faults;
extern CatherineConfessionalRecord qa_confessional_records[4096];
void qa_cf_scope(uint64_t p,uint64_t c);
void qa_cf_retire(uint64_t p);
void qa_cf_producer(uint64_t h,uint64_t caller);
void qa_cf_phase(unsigned bank,unsigned index,uint32_t rng,uint32_t pre,uint32_t delta,uint32_t post);
void qa_cf_color(unsigned bank,unsigned index,uint32_t sine,uint32_t color);
void qa_cf_flush(const Cpu*c);
void qa_cf_draw(uint64_t palette,uint64_t resource);
void qa_cf_palette(uint64_t address,uint32_t color);
void qa_cf_quad(uint64_t caller,uint64_t quad);
void qa_cf_created(const Cpu*c,uint64_t batch,uint64_t quad,uint64_t caller);
void qa_cf_end(void);
#if defined(__cplusplus)
}
#endif
#ifdef CATHERINE_CONFESSIONAL_QA_IMPLEMENTATION
extern uint64_t catherine_announcement_frame_clock(void);
extern unsigned catherine_timing_tick(void);
extern float catherine_timing_progress(void);
__attribute__((used)) volatile uint64_t qa_confessional_epoch,qa_confessional_sequence;
__attribute__((used)) volatile uint32_t qa_confessional_faults;
__attribute__((used)) CatherineConfessionalRecord qa_confessional_records[4096];
typedef struct{uint32_t rng,pre,delta,post,sine,color,have;uint64_t serial;} QaCfSlot;
static struct{uint64_t c,p,h,resources[2],generation,serial,frame,quad,palette,resource;unsigned valid,producer,bank,index,palette_valid;uint32_t color;QaCfSlot slots[128];} qa_cf;
static unsigned qa_cf_enabled(void){static int cached=-1;if(cached<0){const char*s=getenv("CATHERINE_QA_CONFESSIONAL");cached=s&&s[0]=='1'&&!s[1];}return(unsigned)cached;}
static int qa_cf_live(uint64_t p,uint64_t c){
 if(!p||!c||p!=c+0x300)return 0;
 if(LD64(c)!=LD64(0x7000cca310ull)+16)return 0;
 if(LD64(p)!=LD64(0x7000cca308ull)+16)return 0;
 const uint64_t holder=LD64(0x7000cca408ull),b=holder?LD64(holder):0;
 if(!b||c!=b+0x30)return 0;
 return LD64(c+0x878)==p;
}
static int qa_cf_current(void){return qa_cf_live(qa_cf.p,qa_cf.c)&&LD64(qa_cf.h+8)==qa_cf.resources[0]&&LD64(qa_cf.h+16)==qa_cf.resources[1];}
static void qa_cf_emit(CatherineConfessionalRecord*r){uint64_t n=__atomic_load_n(&qa_confessional_sequence,__ATOMIC_RELAXED);if(n==UINT64_MAX){__atomic_fetch_or(&qa_confessional_faults,1u,__ATOMIC_RELAXED);return;}__atomic_fetch_add(&qa_confessional_epoch,1,__ATOMIC_ACQ_REL);r->sequence=++n;qa_confessional_records[n&4095]=*r;__atomic_store_n(&qa_confessional_sequence,n,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_confessional_epoch,1,__ATOMIC_RELEASE);}
void qa_cf_scope(uint64_t p,uint64_t c){if(!qa_cf_enabled())return;qa_cf.valid=0;if(!qa_cf_live(p,c))return;uint64_t h=p+0x38,r0=LD64(h+8),r1=LD64(h+16);if(qa_cf.p!=p||qa_cf.c!=c||qa_cf.resources[0]!=r0||qa_cf.resources[1]!=r1){uint64_t gen=qa_cf.generation+1;memset(&qa_cf,0,sizeof qa_cf);qa_cf.generation=gen?gen:1;}qa_cf.p=p;qa_cf.c=c;qa_cf.h=h;qa_cf.resources[0]=r0;qa_cf.resources[1]=r1;qa_cf.valid=1;qa_cf.producer=0;qa_cf.palette_valid=0;qa_cf.quad=0;}
void qa_cf_retire(uint64_t p){if(!qa_cf_enabled())return;if(qa_cf.p==p){uint64_t gen=qa_cf.generation+1;memset(&qa_cf,0,sizeof qa_cf);qa_cf.generation=gen?gen:1;}}
void qa_cf_producer(uint64_t h,uint64_t caller){if(!qa_cf_enabled()||!qa_cf.valid)return;qa_cf.producer=h==qa_cf.h&&caller==0x70000cc5b8ull;qa_cf.frame=catherine_announcement_frame_clock()>>32;for(unsigned i=0;i<128;++i)qa_cf.slots[i].have&=4u;}
void qa_cf_phase(unsigned bank,unsigned index,uint32_t rng,uint32_t pre,uint32_t delta,uint32_t post){if(!qa_cf_enabled()||!qa_cf.valid||!qa_cf.producer||bank>1||index>=64)return;QaCfSlot*s=&qa_cf.slots[bank*64+index];s->rng=rng;s->pre=pre;s->delta=delta;s->post=post;s->have=1;}
void qa_cf_color(unsigned bank,unsigned index,uint32_t sine,uint32_t color){if(!qa_cf_enabled()||!qa_cf.valid||!qa_cf.producer||bank>1||index>=64)return;QaCfSlot*s=&qa_cf.slots[bank*64+index];if(!(s->have&1))return;s->sine=sine;s->color=color;s->have|=2;}
static void qa_cf_base(CatherineConfessionalRecord*r,const Cpu*c,unsigned bank,unsigned index,const QaCfSlot*s){memset(r,0,sizeof*r);const uint64_t clock=catherine_announcement_frame_clock();r->frame=clock>>32;r->guest_dt=(uint32_t)clock;r->owner_phase=LD32(qa_cf.p+8);r->owner_age=LD32(qa_cf.p+0xc);r->serial=s->serial;r->generation=qa_cf.generation;r->c=qa_cf.c;r->p=qa_cf.p;r->h=qa_cf.h;r->resource=qa_cf.resources[bank];r->scope_flags=1;/* typed owner ONLY: main/optional classification OPEN */r->bank=bank;r->index=index;r->rng=s->rng;r->pre=s->pre;r->delta=s->delta;r->post=s->post;r->sine=s->sine;r->color=s->color;r->fpcr=c->fpcr;r->tick=catherine_timing_tick();float f=catherine_timing_progress();memcpy(&r->progress,&f,4);}
void qa_cf_flush(const Cpu*c){if(!qa_cf_enabled()||!qa_cf.valid||!qa_cf.producer)return;if(!qa_cf_current()||qa_cf.frame!=(catherine_announcement_frame_clock()>>32)){qa_cf.valid=0;return;}unsigned count=0;for(unsigned i=0;i<128;++i)count+=(qa_cf.slots[i].have&3)==3;if(!count)return;if(count!=128){__atomic_fetch_or(&qa_confessional_faults,2u,__ATOMIC_RELAXED);return;}++qa_cf.serial;for(unsigned i=0;i<128;++i){QaCfSlot*s=&qa_cf.slots[i];s->serial=qa_cf.serial;s->have=4;CatherineConfessionalRecord r;qa_cf_base(&r,c,i/64,i%64,s);r.kind=0;qa_cf_emit(&r);}}
void qa_cf_draw(uint64_t palette,uint64_t resource){if(!qa_cf_enabled()||!qa_cf.valid)return;qa_cf.palette_valid=0;qa_cf.quad=0;for(unsigned b=0;b<2;++b)if(palette==qa_cf.h+(b?0x324:0x11c)&&resource==qa_cf.resources[b]&&resource){qa_cf.bank=b;qa_cf.palette=palette;qa_cf.resource=resource;return;}qa_cf.valid=0;}
void qa_cf_palette(uint64_t address,uint32_t color){if(!qa_cf_enabled()||!qa_cf.valid)return;qa_cf.palette_valid=0;uint64_t offset=address-qa_cf.palette;if(address<qa_cf.palette||offset>=256||(offset&3))return;unsigned index=(unsigned)(offset/4);QaCfSlot*s=&qa_cf.slots[qa_cf.bank*64+index];if(!(s->have&4)||s->color!=color)return;qa_cf.index=index;qa_cf.color=color;qa_cf.palette_valid=1;}
void qa_cf_quad(uint64_t caller,uint64_t quad){if(!qa_cf_enabled()||!qa_cf.valid||!qa_cf.palette_valid)return;if(caller!=0x70000d14a4ull||!quad){qa_cf.palette_valid=0;return;}qa_cf.quad=quad;}
void qa_cf_created(const Cpu*c,uint64_t batch,uint64_t quad,uint64_t caller){(void)batch;if(!qa_cf_enabled()||!qa_cf.valid||!qa_cf.palette_valid)return;if(caller!=0x70000d14a4ull||!quad||quad!=qa_cf.quad||!qa_cf_current()||qa_cf.frame!=(catherine_announcement_frame_clock()>>32)||LD32(quad+0x10)!=4)return;CatherineConfessionalRecord r;QaCfSlot*s=&qa_cf.slots[qa_cf.bank*64+qa_cf.index];if(LD32(qa_cf.h+(qa_cf.bank?0x224:0x1c)+qa_cf.index*4)!=s->post||LD32(qa_cf.palette+qa_cf.index*4)!=qa_cf.color)return;qa_cf_base(&r,c,qa_cf.bank,qa_cf.index,s);r.kind=1;r.palette=qa_cf.palette;r.quad=quad;uint64_t link=LD64(quad+8);for(unsigned i=0;i<4;++i){if(!link)return;r.vertex[i]=LD64(link+0x18);if(!r.vertex[i])return;for(unsigned j=0;j<i;++j)if(r.vertex[i]==r.vertex[j])return;r.alpha[i]=LD32(r.vertex[i]+0x34);link=LD64(link+0x30);}if(link)return;qa_cf_emit(&r);qa_cf.palette_valid=0;qa_cf.quad=0;}
void qa_cf_end(void){if(!qa_cf_enabled())return;qa_cf.valid=0;qa_cf.producer=0;qa_cf.palette_valid=0;qa_cf.quad=0;}
#endif
