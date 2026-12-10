#include <initializer_list>

#include "native_shake_admission.h"
#include <cassert>
#include <cstdio>
static uint32_t bits(float x){uint32_t b;memcpy(&b,&x,4);return b;}
static uint64_t frame(unsigned n,float dt){return(uint64_t)n<<32|bits(dt);}
int main(){unsigned cases=0;uint32_t event[5]={1,2,3,4,5},before[2]={0,0},after[2]={0,0};float out[2]={};
 auto clear=[](){memset(native_shake_owners,0,sizeof native_shake_owners);};
 auto get=[&](unsigned n,float dt=1.f/60){return native_shake_begin(1,2,event,frame(n,dt),bits(dt),1);};
 clear();auto*q=get(1);assert(q&&native_shake_publish(q,before,after,bits(1.f/60),0,out));++cases;
 q=get(2);after[0]=bits(1);assert(q&&native_shake_publish(q,before,after,bits(1.f/60),1,out));assert(out[0]==0);++cases;
 NativeShakeFlow saved=q->motion;
 for(unsigned n=3;n<103;++n){q=get(n,0);assert(q&&native_shake_publish(q,after,after,bits(0),0,out));assert(!memcmp(&saved,&q->motion,sizeof saved));}++cases;
 q=get(103);assert(q&&native_shake_publish(q,after,after,bits(1.f/60),0,out));assert(fabs(out[0]-.5f)<1e-6);++cases;
 assert(!get(103));assert(!native_shake_owners[0].valid);++cases;
 clear();assert(get(1));assert(!get(3));++cases;
 clear();assert(get(3));assert(!get(2));++cases;
 clear();assert(get(0xffffffff));assert(get(1));++cases;
 clear();assert(get(1));assert(!native_shake_begin(1,3,event,frame(2,1.f/60),bits(1.f/60),1));++cases;
 clear();assert(get(1));++event[0];assert(!get(2));--event[0];++cases;
 clear();assert(get(1));assert(!native_shake_begin(1,2,event,frame(2,1.f/60),bits(1.f/120),1));++cases;
 clear();assert(get(1));assert(!native_shake_begin(1,2,event,frame(2,1.f/60),bits(1.f/60),0));++cases;
 for(float dt:{-1.f,.101f,INFINITY,NAN}){clear();assert(!get(1,dt));++cases;}
 clear();assert(!get(0));++cases;
 clear();for(unsigned n=1;n<=32;++n)assert(native_shake_begin(n,n+100,event,frame(1,1.f/60),bits(1.f/60),1));assert(!native_shake_begin(99,199,event,frame(1,1.f/60),bits(1.f/60),1));native_shake_forget(16);assert(native_shake_begin(99,199,event,frame(1,1.f/60),bits(1.f/60),1));++cases;
 clear();q=get(1);before[0]=after[0]=0;assert(native_shake_publish(q,before,after,bits(1.f/60),0,out));q=get(2);before[0]=bits(2);assert(!native_shake_publish(q,before,after,bits(1.f/60),1,out));++cases;
 clear();q=get(1);before[0]=bits(NAN);assert(!native_shake_publish(q,before,after,bits(1.f/60),1,out));++cases;
 clear();assert(get(1));native_shake_forget(1);assert(get(1));++cases;
 clear();before[0]=before[1]=after[0]=after[1]=0;
 for(unsigned n=1;n<=5;++n){q=get(n,.001f);after[0]=bits((float)n);int accepted=native_shake_publish(q,before,after,bits(.001f),1,out);if(n<5)assert(accepted);else assert(!accepted&&!native_shake_owners[0].valid);memcpy(before,after,8);}++cases;
 clear();q=get(1,.001f);before[0]=before[1]=after[1]=0;after[0]=bits(.3f);unsigned saved_mxcsr=__builtin_ia32_stmxcsr();unsigned mxcsr=saved_mxcsr&~0x3fu;__builtin_ia32_ldmxcsr(mxcsr);assert(native_shake_publish(q,before,after,bits(.001f),1,out));assert(__builtin_ia32_stmxcsr()==mxcsr);__builtin_ia32_ldmxcsr(saved_mxcsr);++cases;
 printf("PASS %u admission/lifecycle controls\n",cases);
}
