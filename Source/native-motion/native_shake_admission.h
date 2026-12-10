#pragma once
#include "native_shake_flow.h"
#include "qa_native_shake_done.h"
typedef struct {
 uint64_t owner,sdk,generation;
 uint32_t event[5],epoch,authored[2];
 unsigned valid,have_authored;
 NativeShakeFlow motion;
} NativeShakeOwner;
static NativeShakeOwner native_shake_owners[32];
static uint64_t native_shake_generation=1,native_shake_claimed_thread=0,native_shake_next_thread=1;
static unsigned native_shake_exhausted;
#ifdef __cplusplus
static thread_local uint64_t native_shake_local_thread;
#else
static _Thread_local uint64_t native_shake_local_thread;
#endif
/* Only the first actual native boss-camera producer may access the host table.
   Other threads use the unchanged Source route and atomically retire history. */
static uint64_t native_shake_thread_token(void){
 if(native_shake_local_thread)return native_shake_local_thread;
 uint64_t next=__atomic_load_n(&native_shake_next_thread,__ATOMIC_ACQUIRE);
 for(;;){if(next==UINT64_MAX){__atomic_store_n(&native_shake_exhausted,1,__ATOMIC_RELEASE);return 0;}if(__atomic_compare_exchange_n(&native_shake_next_thread,&next,next+1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){native_shake_local_thread=next;return next;}}
}
static void native_shake_invalidate(void){
 uint64_t generation=__atomic_load_n(&native_shake_generation,__ATOMIC_ACQUIRE);
 for(;;){if(generation==UINT64_MAX){__atomic_store_n(&native_shake_exhausted,1,__ATOMIC_RELEASE);return;}if(__atomic_compare_exchange_n(&native_shake_generation,&generation,generation+1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return;}
}
static int native_shake_thread_admit(void){
 if(__atomic_load_n(&native_shake_exhausted,__ATOMIC_ACQUIRE))return 0;
 uint64_t token=native_shake_thread_token();if(!token)return 0;
 uint64_t expected=0;__atomic_compare_exchange_n(&native_shake_claimed_thread,&expected,token,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
 if(__atomic_load_n(&native_shake_claimed_thread,__ATOMIC_ACQUIRE)!=token){native_shake_invalidate();return 0;}
 static uint64_t seen;
 uint64_t generation=__atomic_load_n(&native_shake_generation,__ATOMIC_ACQUIRE);
 if(generation!=seen){memset(native_shake_owners,0,sizeof native_shake_owners);seen=generation;}
 return 1;
}
static void native_shake_forget(uint64_t owner){
 uint64_t claimed=__atomic_load_n(&native_shake_claimed_thread,__ATOMIC_ACQUIRE);
 if(!claimed)return;
 if(claimed!=native_shake_thread_token()){native_shake_invalidate();return;}
 for(unsigned i=0;i<32;++i)if(native_shake_owners[i].valid&&native_shake_owners[i].owner==owner)memset(&native_shake_owners[i],0,sizeof native_shake_owners[i]);
}
static void native_shake_lifetime_forget(uint64_t owner){native_shake_invalidate();native_shake_forget(owner);}
static NativeShakeOwner* native_shake_begin(uint64_t owner,uint64_t sdk,const uint32_t event[5],uint64_t clock,uint32_t delta_bits,unsigned admitted){
 float dt;memcpy(&dt,&delta_bits,4);uint32_t epoch=(uint32_t)(clock>>32);
 if(!admitted||!owner||!sdk||!epoch||(uint32_t)clock!=delta_bits||!isfinite(dt)||dt<0.f||dt>.1f){native_shake_forget(owner);return 0;}
 if(!native_shake_thread_admit())return 0;
 NativeShakeOwner*q=0,*empty=0;
 for(unsigned i=0;i<32;++i){NativeShakeOwner*p=&native_shake_owners[i];if(p->valid&&p->owner==owner){q=p;break;}if(!p->valid&&!empty)empty=p;}
 if(q){
  uint32_t gap=epoch-q->epoch;
  if(q->sdk!=sdk||memcmp(q->event,event,sizeof q->event)||!(gap==1u||(q->epoch==0xffffffffu&&epoch==1u))){native_shake_forget(owner);return 0;}
 }else{
  if(!empty)return 0;q=empty;memset(q,0,sizeof*q);q->owner=owner;q->sdk=sdk;q->generation=__atomic_load_n(&native_shake_generation,__ATOMIC_ACQUIRE);memcpy(q->event,event,sizeof q->event);q->valid=1;
 }
 q->epoch=epoch;return q;
}
static int native_shake_publish_impl(NativeShakeOwner*q,const uint32_t before[2],const uint32_t after[2],uint32_t delta_bits,unsigned produced,float out[2]){
 if(!q||!native_shake_thread_admit()||!q->valid||q->generation!=__atomic_load_n(&native_shake_generation,__ATOMIC_ACQUIRE))return 0;
 if(q->have_authored&&memcmp(q->authored,before,sizeof q->authored)){native_shake_forget(q->owner);return 0;}
 float b[2],a[2],dt;memcpy(b,before,8);memcpy(a,after,8);memcpy(&dt,&delta_bits,4);
 NativeShakeFlow saved=q->motion;
 if(!native_shake_flow(&q->motion,b,a,dt,produced,out)){q->motion=saved;native_shake_forget(q->owner);return 0;}
 if(q->generation!=__atomic_load_n(&native_shake_generation,__ATOMIC_ACQUIRE)){native_shake_forget(q->owner);return 0;}
 memcpy(q->authored,after,8);q->have_authored=1;return 1;
}
static int native_shake_publish(NativeShakeOwner*q,const uint32_t before[2],const uint32_t after[2],uint32_t delta_bits,unsigned produced,float out[2]){
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
 unsigned saved=__builtin_ia32_stmxcsr();
 int accepted=native_shake_publish_impl(q,before,after,delta_bits,produced,out);
 __builtin_ia32_ldmxcsr(saved);
 return accepted;
#else
 return native_shake_publish_impl(q,before,after,delta_bits,produced,out);
#endif
}
