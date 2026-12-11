#include "cpu.h"
#include "simd.h"
#include <array>
#include <vector>
#include <cstring>
#include <cassert>
#include <cstdio>
#include <cstdlib>
alignas(16) static unsigned char stage[0x800],world[0x700],task[64],actors[2][0x9000],stack[0x800],bitsvt[64],mapmanager[0x80000],mapbytes[128];
static uint64_t worldptr=(uintptr_t)world,worldholder=(uintptr_t)&worldptr,taskptr=(uintptr_t)task,taskholder=(uintptr_t)&taskptr,sentinel=0x12345678;
static uint64_t queueptr=(uintptr_t)bitsvt,mapptr=(uintptr_t)mapmanager,mapholder=(uintptr_t)&mapptr;
static bool high=false,tick=true,legacy=false,death=true;
static unsigned services=0,rounds=0,calls=0;
static unsigned char* mem(uint64_t p){
 if(p==0x7000cca5d8ull)return(unsigned char*)&worldholder;
 if(p==0x7000ccb640ull)return(unsigned char*)&taskholder;
 if(p==0x7000ccad20ull)return(unsigned char*)&sentinel;
 if(p==0x7000cc9058ull)return(unsigned char*)&queueptr;
 if(p==0x7000ccac90ull)return(unsigned char*)&mapholder;
 if(p==0x7000d06360ull)return(unsigned char*)&legacy;
 if(p<65536||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}
 return(unsigned char*)(uintptr_t)p;
}
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#undef ST128
#define LD8(p) (*(uint8_t*)mem(p))
#define LD16(p) (*(uint16_t*)mem(p))
#define LD32(p) (*(uint32_t*)mem(p))
#define LD64(p) (*(uint64_t*)mem(p))
#define LD128(p) (*(u128*)mem(p))
#define ST8(p,v) (*(uint8_t*)mem(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)mem(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)mem(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)mem(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)mem(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
static int catherine_high_refresh_active(){return high;}
static unsigned catherine_timing_tick(){return tick;}
#include "native_colosseum_terminal.h"
void rt_udf(Cpu*,uint64_t){abort();}
void rt_dispatch(Cpu*c){++calls;assert(c->pc==0x1111||c->pc==0x2222);c->x[0]=c->pc==0x2222?sentinel:0;}
/* STUBS */
/* ORIGINAL */
/* CANDIDATE */
static void reset(){memset(stage,0,sizeof stage);memset(world,0,sizeof world);memset(task,0,sizeof task);memset(actors,0,sizeof actors);memset(stack,0,sizeof stack);memset(bitsvt,0,sizeof bitsvt);high=false;tick=true;legacy=false;death=true;services=rounds=calls=0;
 ST64((uintptr_t)stage,0x7000ad96e0ull);ST32((uintptr_t)stage+0x18,501);ST32((uintptr_t)stage+0x1c,1);ST64((uintptr_t)stage+0x60,(uintptr_t)bitsvt);ST64((uintptr_t)bitsvt+0x30,0x1111);
 ST64((uintptr_t)world,0x7000ad96e0ull);ST64((uintptr_t)world+0x668,(uintptr_t)stage);ST64((uintptr_t)task,0x7000ad96b8ull);ST32((uintptr_t)task+8,32);
 ST64((uintptr_t)mapmanager+0x78260,(uintptr_t)mapbytes);
 for(auto&a:actors){ST64((uintptr_t)a,(uintptr_t)bitsvt);ST64((uintptr_t)bitsvt,0x2222);}
}
static Cpu run(bool original){Cpu c={};c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=(uintptr_t)stage;rt_fpcr_sync(&c);(original?original_2309a0:candidate_2309a0)(&c);assert(c.sp==(uintptr_t)(stack+sizeof stack));return c;}
int main(){
 unsigned tests=0;
 /* The real callback must match the frozen original in both30/default fallback. */
 for(bool h:{false,true})for(bool l:{false,true})for(unsigned n=0;n<7;++n){reset();high=h;legacy=l;tick=true;ST32((uintptr_t)stage+0x48c,n);auto oldstage=std::array<unsigned char,sizeof stage>{};auto oldactors=std::array<unsigned char,sizeof actors>{};
  Cpu a=run(true);memcpy(oldstage.data(),stage,sizeof stage);memcpy(oldactors.data(),actors,sizeof actors);auto os=services,orr=rounds;reset();high=h;legacy=l;tick=true;ST32((uintptr_t)stage+0x48c,n);Cpu b=run(false);assert(!memcmp(&a,&b,sizeof a));assert(!memcmp(oldstage.data(),stage,sizeof stage));assert(!memcmp(oldactors.data(),actors,sizeof actors));assert(os==services&&orr==rounds);++tests;
 }
 /* Six original visits at30Hz, even when services visit at60/120/240Hz. */
 for(unsigned ratio:{1u,2u,4u,8u})for(unsigned floor=1;floor<=11;++floor){reset();high=ratio>1;ST32((uintptr_t)stage+0x1c,floor);unsigned done=0;
  for(unsigned frame=1;frame<=6*ratio;++frame){tick=frame%ratio==0;auto before=LD32((uintptr_t)stage+0x48c);Cpu c=run(false);assert(LD32((uintptr_t)stage+0x48c)==before+tick);assert(services==frame);if(c.x[0]){done=frame;break;}}
  assert(done==6*ratio);++tests;
 }
 /* Expiry, increment and services are independent: age5 on a held frame waits. */
 reset();high=true;tick=false;ST32((uintptr_t)stage+0x48c,5);assert(run(false).x[0]==0);assert(LD32((uintptr_t)stage+0x48c)==5&&services==1&&rounds==0);++tests;
 reset();high=true;tick=false;ST32((uintptr_t)stage+0x48c,6);assert(run(false).x[0]==0);assert(LD32((uintptr_t)stage+0x48c)==6&&services==1&&rounds==0);++tests;
 /* Typed/lifecycle failures conservatively retain the original callback. */
 for(unsigned kind=0;kind<8;++kind){reset();high=true;tick=false;switch(kind){case 0:break;case 1:ST64((uintptr_t)world,0);break;case 2:ST64((uintptr_t)stage,0);break;case 3:ST64((uintptr_t)task,0);break;case 4:ST32((uintptr_t)task+8,33);break;case 5:ST32((uintptr_t)stage+0x18,301);break;case 6:ST32((uintptr_t)stage+0x1c,0);break;case 7:ST32((uintptr_t)stage+0x1c,12);break;}
  assert(catherine_hold_colosseum_death_counter((uintptr_t)stage)==(kind==0));++tests;
 }
 puts("{\"passed\":true,\"actual_callback_cases\":82,\"services_remain_per_render\":true}");
}
