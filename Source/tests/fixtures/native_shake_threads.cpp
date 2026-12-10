
#include "native_shake_admission.h"
#include <thread>
#include <atomic>
#include <vector>
#include <cassert>
#include <cstdio>
#include <cstdlib>
static uint32_t bits(float x){uint32_t b;memcpy(&b,&x,4);return b;}
static uint64_t frame(unsigned n){return(uint64_t)n<<32|bits(.001f);}
int main(int argc,char**argv){int mode=argc>1?atoi(argv[1]):0;uint32_t event[5]={1,2,3,4,5},xy[2]={};float out[2]={};
 if(mode==1){native_shake_next_thread=UINT64_MAX;assert(!native_shake_begin(1,2,event,frame(1),bits(.001f),1));assert(native_shake_exhausted&&native_shake_next_thread==UINT64_MAX);puts("PASS thread-token saturation fallback");return 0;}
 auto*q=native_shake_begin(1,2,event,frame(1),bits(.001f),1);assert(q);assert(native_shake_publish(q,xy,xy,bits(.001f),0,out));
 if(mode==2){native_shake_generation=UINT64_MAX;native_shake_lifetime_forget(1);assert(native_shake_exhausted);assert(!native_shake_begin(1,2,event,frame(2),bits(.001f),1));puts("PASS generation saturation fallback");return 0;}
 std::vector<uint64_t>tokens(32);std::vector<std::thread>workers;
 for(unsigned i=0;i<32;++i)workers.emplace_back([&,i](){tokens[i]=native_shake_thread_token();assert(!native_shake_begin(1,2,event,frame(2),bits(.001f),1));native_shake_lifetime_forget(1);});
 for(auto&t:workers)t.join();for(unsigned i=0;i<32;++i){assert(tokens[i]&&tokens[i]!=native_shake_local_thread);for(unsigned j=0;j<i;++j)assert(tokens[i]!=tokens[j]);}
 assert(!native_shake_publish(q,xy,xy,bits(.001f),0,out));assert(!native_shake_owners[0].valid);
 q=native_shake_begin(1,2,event,frame(2),bits(.001f),1);assert(q&&native_shake_publish(q,xy,xy,bits(.001f),0,out));
 std::atomic<bool>go{false};workers.clear();for(unsigned i=0;i<8;++i)workers.emplace_back([&](){while(!go.load(std::memory_order_acquire))std::this_thread::yield();for(unsigned n=0;n<10000;++n)native_shake_lifetime_forget(1);});
 go.store(true,std::memory_order_release);unsigned accepted=0;for(unsigned n=3;n<20003;++n){q=native_shake_begin(1,2,event,frame(n),bits(.001f),1);if(q)accepted+=native_shake_publish(q,xy,xy,bits(.001f),0,out);}
 for(auto&t:workers)t.join();q=native_shake_begin(1,2,event,frame(20003),bits(.001f),1);assert(q&&native_shake_publish(q,xy,xy,bits(.001f),0,out));assert(out[0]==0&&out[1]==0);
 printf("PASS32foreignthreads/unique-tokens +80000atomic-lifetime-invalidations +20000primary-publications accepted=%u (scheduling-dependent)\n",accepted);
}
