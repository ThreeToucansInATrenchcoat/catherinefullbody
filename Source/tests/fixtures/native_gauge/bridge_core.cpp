#include "native_gauge_curve.h"
#include <thread>
static bool candidate_enabled=false,pure_presentation=true,wanted_valid;static unsigned late_edit;static bool wrong_backend;static uint64_t unsupported_backend=0x70054f6929ull;static bool late_done;static float fraction;static unsigned bridge_hits,core_reads,csr_checks;
static uint64_t primary_thread,last_epoch,frame_owner,fixture_thread=1;static bool interval_armed;
extern "C" void*gauge_memory(uint64_t p,size_t n,unsigned write){++core_reads;if(wrong_backend&&!write&&p==0x7000cc8098ull&&n==8)return &unsupported_backend;return memory(p,n,write!=0);}
extern "C" void gauge_private_begin(uint64_t p,size_t n){spans.push_back({p,n});}
extern "C" void gauge_private_end(){spans.pop_back();}
extern "C" void gauge_test_applied(){++bridge_hits;}
extern "C" int catherine_native_presentation_enabled(){return candidate_enabled&&pure_presentation;}
static void gauge_begin(Cpu*c,uint64_t o){wanted_valid=false;catherine_native_gauge_begin(c,o);}
static void gauge_prepare(Cpu*c,uint64_t o,unsigned r){Cpu before=*c;unsigned host=_mm_getcsr();for(unsigned status:{0u,1u,4u,8u,16u,32u,63u,0x8040u,0x2000u,0x4000u,0x6000u,0xe040u}){unsigned set=(host&~0xe07fu)|status;_mm_setcsr(set);catherine_native_gauge_prepare(c,o,r);assert(!memcmp(&before,c,sizeof before)&&set==_mm_getcsr());++csr_checks;}_mm_setcsr(host);catherine_native_gauge_prepare(c,o,r);assert(!memcmp(&before,c,sizeof before)&&host==_mm_getcsr());}
static u128 gauge_sink(Cpu*c,uint64_t sdk,u128 original){return catherine_native_gauge_bits(c,sdk,original);}

static bool override_clock;static uint64_t bad_clock;
extern "C" uint64_t catherine_announcement_frame_clock();
extern "C" uint64_t core_clock(){return override_clock?bad_clock:catherine_announcement_frame_clock();}
