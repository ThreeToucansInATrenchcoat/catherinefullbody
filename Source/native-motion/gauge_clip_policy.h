#include "gauge_activeclip_math.h"
void catherine_native_gauge_clip(const Cpu*c){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread()||!ng.active||ng.blocked)return;
 uint64_t caller=c->x[30];if(caller!=0x700008882cull&&caller!=0x7000087c20ull)return;
 unsigned index=caller==0x7000087c20ull;
 uint64_t model=c->x[19];GaugeSink*t=0;
 for(unsigned r=0;r<2;r++)if(ng.sinks[r].valid&&ng.sinks[r].model==model){t=&ng.sinks[r];break;}
 if(!t)return;t->clip_valid[index]=0;
 if(!(c->x[0]&1)||c->fpcr||c->x[29]!=c->sp+(index?0xc0:0x70))return;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u))return;
 if(ng.begin.frame!=catherine_announcement_frame_clock()||ng.begin.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE))return;
 uint64_t job,models[2],nodes[2];if(!ng_scope(ng.begin.owner,&job,models,nodes)||job!=ng.begin.job)return;
 unsigned bound=0;for(unsigned r=0;r<2;r++)bound|=models[r]==model&&nodes[r]==t->sdk;if(!bound)return;
 _Alignas(16)unsigned char frame[128],quaternion[16],source[16],native[16];
 memcpy(frame,(const void*)(uintptr_t)c->sp,sizeof frame);
 for(unsigned k=0;k<4;k++){uint32_t q=LD32(model+0x5f0+4*k),b=LD32(model+0x5d0+4*k);memcpy(quaternion+4*k,&q,4);memcpy(source+4*k,&b,4);}
 if(memcmp(source,t->original,12))return;
 memcpy(native,source,16);memcpy(native,t->native,12);
 activeclip_evaluate(c,frame,quaternion,source,(unsigned char*)t->clip_original[index]);
 activeclip_evaluate(c,frame,quaternion,native,(unsigned char*)t->clip_native[index]);
 t->clip_valid[index]=1;
}
