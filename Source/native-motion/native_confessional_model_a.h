#pragma once
#include "cpu.h"
#include <stdint.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
void cf_native_scope(const Cpu*,uint64_t,uint64_t);
void cf_native_retire(uint64_t);
void cf_native_producer(uint64_t,uint64_t);
void cf_native_phase(unsigned,unsigned,uint32_t,uint32_t);
void cf_native_color(unsigned,unsigned,uint32_t);
void cf_native_draw(uint64_t,uint64_t);
void cf_native_palette(uint64_t,uint32_t);
void cf_native_quad(uint64_t,uint64_t);
void cf_native_created(const Cpu*,uint64_t,uint64_t);
void cf_native_end(void);
#ifdef CF_MODEL_IMPLEMENTATION
#include "simd.h"
#include <immintrin.h>
extern uint64_t catherine_announcement_frame_clock(void);
extern int catherine_high_refresh_active(void);
extern int catherine_native_presentation_enabled(void);
extern void f_70005c8010(Cpu*);
/* Controlled prototype: exact current small-C/P/H role only. No optional-mode
   expansion or root-manager probing. Parameter phase/rate, never rendered data. */
typedef struct{double phase;uint32_t rate,post,color,have,armed;uint64_t serial;}CfModelSlot;
static struct{uint64_t c,p,h,r[2],frame,generation,quad,palette;uint32_t valid,producer,owner_phase,bank,index,color,palette_valid;CfModelSlot slots[128];}cf_model;
static float cf_model_float(uint32_t b){float f;memcpy(&f,&b,4);return f;}
static uint32_t cf_model_bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static void cf_model_disarm(void){for(unsigned i=0;i<128;++i){cf_model.slots[i].armed=0;cf_model.slots[i].have=0;}}
static int cf_model_live(uint64_t p,uint64_t c){
 if(!c||!p||p!=c+0x300)return 0;
 if(LD64(c)!=LD64(0x7000cca310ull)+16)return 0;
 if(LD64(p)!=LD64(0x7000cca308ull)+16)return 0;
 const uint64_t h=LD64(0x7000cca408ull),b=h?LD64(h):0;
 return b&&c==b+0x30&&LD64(c+0x878)==p&&(LD32(p+8)==15||LD32(p+8)==17);
}
static int cf_model_backend(void){return LD64(0x7000cc8098ull)==0x70054f6928ull&&LD64(0x7005c389b0ull)==0x70054f74e0ull&&LD64(0x7005c389b8ull)==0x70054f8de8ull&&LD64(0x7005c389c0ull)==0x70054f7e08ull&&LD32(0x7000719b24ull)==0x40c90fdbu&&LD32(0x700071aa0cull)==0x42b40000u&&LD32(0x700071a190ull)==0x437f0000u;}
static int cf_model_current(void){return cf_model_live(cf_model.p,cf_model.c)&&LD64(cf_model.h+8)==cf_model.r[0]&&LD64(cf_model.h+16)==cf_model.r[1];}
void cf_native_retire(uint64_t p){if(cf_model.p==p){uint64_t g=cf_model.generation+1;memset(&cf_model,0,sizeof cf_model);cf_model.generation=g?g:1;}}
void cf_native_scope(const Cpu*c,uint64_t p,uint64_t owner){
 cf_model.valid=0;cf_model.producer=0;cf_model.palette_valid=0;cf_model.quad=0;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||c->fpcr){cf_model_disarm();return;}
 if(!cf_model_live(p,owner)){cf_model_disarm();return;}
 const uint64_t h=p+0x38,r0=LD64(h+8),r1=LD64(h+16),clock=catherine_announcement_frame_clock();
 if(!r0||!r1){cf_model_disarm();return;}
 if(cf_model.p!=p||cf_model.c!=owner||cf_model.r[0]!=r0||cf_model.r[1]!=r1){uint64_t g=cf_model.generation+1;memset(&cf_model,0,sizeof cf_model);cf_model.generation=g?g:1;}
 cf_model.c=owner;cf_model.p=p;cf_model.h=h;cf_model.r[0]=r0;cf_model.r[1]=r1;
 const uint32_t phase=LD32(p+8);if(cf_model.owner_phase==17&&phase==15)cf_model_disarm();cf_model.owner_phase=phase;
 const uint64_t holder=LD64(0x7000cc9f98ull),app=holder?LD64(holder):0;
 const uint64_t app_vt=LD64(0x7000cc9f80ull);if(!app||!app_vt||LD64(app)!=app_vt+0x10){cf_model_disarm();return;}
 if(!app||(LD8(0x7000d06360ull)&1u)||(app&&(LD8(app+0x11)&4u))||!(clock>>32)||(uint32_t)clock>0x3dcccccdu||!cf_model_backend()){cf_model.frame=clock;cf_model_disarm();return;}
 if(cf_model.frame!=clock){
  if(!cf_model.frame||(clock>>32)!=(cf_model.frame>>32)+1)cf_model_disarm();
  else if((uint32_t)clock&&phase==17){
   const unsigned host=_mm_getcsr();_mm_setcsr(0x1f80u);
   const double step=(double)cf_model_float((uint32_t)clock)*30.;
   for(unsigned i=0;i<128;++i)if(cf_model.slots[i].armed){CfModelSlot*s=&cf_model.slots[i];s->phase+=(double)cf_model_float(s->rate)*step;/* strict > preserves Source exact2pi */if(s->phase>6.283185482025146484375)s->phase-=6.283185482025146484375;}
   _mm_setcsr(host);
  }
  cf_model.frame=clock;
 }
 cf_model.valid=1;
}
void cf_native_producer(uint64_t h,uint64_t caller){if(!cf_model.valid)return;if(h!=cf_model.h||caller!=0x70000cc5b8ull||cf_model.frame!=catherine_announcement_frame_clock()){cf_model.valid=0;cf_model.producer=0;cf_model_disarm();return;}cf_model.producer=1;}
void cf_native_phase(unsigned bank,unsigned index,uint32_t rate,uint32_t post){
 if(!cf_model.valid||!cf_model.producer||bank>1||index>=64)return;
 CfModelSlot*s=&cf_model.slots[bank*64+index];
 const uint32_t rates[10]={0x3d4ccccdu,0x3d75c290u,0x3d8f5c29u,0x3da3d70au,0x3db851ecu,0x3dcccccdu,0x3de147aeu,0x3df5c290u,0x3e051eb8u,0x3e0f5c29u};unsigned legal=0;for(unsigned j=0;j<10;++j)legal|=rate==rates[j];
 if(!legal||post>0x40c90fdbu){s->have=0;s->armed=0;return;}
 s->rate=rate;s->post=post;s->have=1;++s->serial;
}
void cf_native_color(unsigned bank,unsigned index,uint32_t color){if(cf_model.valid&&cf_model.producer&&bank<2&&index<64){CfModelSlot*s=&cf_model.slots[bank*64+index];if(s->have==1&&color>>8==0xffffffu){s->color=color;s->have=3;}}}
void cf_native_draw(uint64_t palette,uint64_t resource){
 if(!cf_model.valid||!cf_model.producer)return;cf_model.palette_valid=0;cf_model.quad=0;
 for(unsigned b=0;b<2;++b)if(palette==cf_model.h+(b?0x324:0x11c)&&resource==cf_model.r[b]&&resource){cf_model.bank=b;cf_model.palette=palette;return;}
 cf_model.valid=0;
}
void cf_native_palette(uint64_t address,uint32_t color){
 if(!cf_model.valid)return;cf_model.palette_valid=0;const uint64_t off=address-cf_model.palette;if(address<cf_model.palette||off>=256||(off&3))return;
 const unsigned i=(unsigned)(off/4);const CfModelSlot*s=&cf_model.slots[cf_model.bank*64+i];if(s->have!=3||s->color!=color)return;cf_model.index=i;cf_model.color=color;cf_model.palette_valid=1;
}
void cf_native_quad(uint64_t caller,uint64_t quad){if(!cf_model.valid||!cf_model.palette_valid)return;if(caller!=0x70000d14a4ull||!quad){cf_model.palette_valid=0;return;}cf_model.quad=quad;}
void cf_native_created(const Cpu*source,uint64_t quad,uint64_t caller){
 /* Integer context match precedes CSR/FP/private-CPU work and guest reads. */
 if(!cf_model.valid||cf_model.owner_phase!=17||!cf_model.palette_valid||!quad||quad!=cf_model.quad||caller!=0x70000d14a4ull)return;
 cf_model.palette_valid=0;
 if(source->fpcr||LD32(cf_model.p+8)!=17||cf_model.frame!=catherine_announcement_frame_clock()||!cf_model_current()||!cf_model_backend()||LD32(quad+0x10)!=4)return;
 CfModelSlot*s=&cf_model.slots[cf_model.bank*64+cf_model.index];
 if(s->have!=3||LD32(cf_model.h+(cf_model.bank?0x224:0x1c)+4*cf_model.index)!=s->post||LD32(cf_model.palette+4*cf_model.index)!=cf_model.color)return;
 uint64_t vertex[4],link=LD64(quad+8);
 for(unsigned k=0;k<4;++k){if(!link)return;vertex[k]=LD64(link+0x18);if(!vertex[k])return;for(unsigned j=0;j<k;++j)if(vertex[k]==vertex[j])return;link=LD64(link+0x30);}if(link)return;
 const unsigned host=_mm_getcsr();
 Cpu c=*source;rt_fpcr_sync(&c);c.v[0]=cf_model_bits(fromint_s(&c,cf_model.color&255u,32,1,0));c.v[1]=0x437f0000u;fp_op_s(&c,FOP_DIV,0,0,1);uint32_t expected=(uint32_t)c.v[0];
 for(unsigned k=0;k<4;++k)if(LD32(vertex[k]+0x34)!=expected){_mm_setcsr(host);return;}
 if(!s->armed){s->phase=(double)cf_model_float(s->post);s->armed=1;_mm_setcsr(host);return;}
 /* Only the source parameter phase is stored. Every draw reevaluates guest sine. */
 _Alignas(16) unsigned char scratch[128];c.sp=(uintptr_t)(scratch+sizeof scratch);c.v[0]=cf_model_bits((float)s->phase);f_70005c8010(&c);
 c.v[12]=0x42b40000u;fp_op_s(&c,FOP_MUL,0,0,12);uint32_t sb=(uint32_t)c.v[0];float sf;memcpy(&sf,&sb,4);uint32_t color=((uint32_t)toint_s(&c,sf,3,0,32,0)+0xa5u)|0xffffff00u;
 c.v[0]=cf_model_bits(fromint_s(&c,color&255u,32,1,0));c.v[1]=0x437f0000u;fp_op_s(&c,FOP_DIV,0,0,1);const uint32_t alpha=(uint32_t)c.v[0];
 _mm_setcsr(host);for(unsigned k=0;k<4;++k)ST32(vertex[k]+0x34,alpha);
}
void cf_native_end(void){cf_model.valid=0;cf_model.producer=0;cf_model.palette_valid=0;cf_model.quad=0;}
#endif
#ifdef __cplusplus
}
#endif
