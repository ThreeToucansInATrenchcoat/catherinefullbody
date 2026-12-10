#include "native_shake_admission.h"
static float clock_dt;static uint64_t frame_clock;
#include "cpu.h"
#include "simd.h"
#include <cstring>
#include <cstdio>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <set>
alignas(16) static unsigned char camera[0x700],app[128],stack_[0x4000],basis[0x80],sdk[0x200],globals[0x1000];
static unsigned legacy,high,tick,rng_calls;static float native_dt;static float elapsed;static std::vector<unsigned char> image;
#include "native_shake_constants.h"
struct Span{uint64_t base;size_t size;};static std::vector<Span> spans;
static std::set<std::pair<uint64_t,size_t>> constant_reads;
struct ReadReport{~ReadReport(){for(auto r:constant_reads)printf("READ %llx %zu\n",(unsigned long long)r.first,r.second);}};static ReadReport read_report;
static void* memory(uint64_t p,size_t n,bool write=false){
 if(p==0x70031cc1e8ull&&n<=4)return &clock_dt;
 if(p==0x7000d06360ull&&n<=4)return &legacy;
 for(auto s:spans)if(p>=s.base&&p-s.base<=s.size&&n<=s.size-(p-s.base))return(void*)(uintptr_t)p;
 if(p>=0x7000cc9000ull&&p-0x7000cc9000ull+n<=sizeof globals)return globals+p-0x7000cc9000ull;
 if(!write)for(auto &s:shake_constants)if(p>=s.address&&p-s.address<=s.size&&n<=s.size-(p-s.address)){constant_reads.insert({p,n});return(void*)(s.bytes+p-s.address);}
 if(p>=0x7000000000ull&&p-0x7000000000ull+n<=image.size()){if(write)throw std::runtime_error("write to numeric image constants");constant_reads.insert({p,n});return image.data()+p-0x7000000000ull;}
 fprintf(stderr,"unqualified %llx/%zu\n",(unsigned long long)p,n);throw std::runtime_error("bounded memory");
}
template<class T>static T read_(uint64_t p){T v;memcpy(&v,memory(p,sizeof v),sizeof v);return v;}
template<class T>static void write_(uint64_t p,T v){memcpy(memory(p,sizeof v,true),&v,sizeof v);}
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
#define LD8(p) read_<uint8_t>(p)
#define LD16(p) read_<uint16_t>(p)
#define LD32(p) read_<uint32_t>(p)
#define LD64(p) read_<uint64_t>(p)
#define LD128(p) read_<u128>(p)
#define ST8(p,v) write_<uint8_t>(p,(uint8_t)(v))
#define ST16(p,v) write_<uint16_t>(p,(uint16_t)(v))
#define ST32(p,v) write_<uint32_t>(p,(uint32_t)(v))
#define ST64(p,v) write_<uint64_t>(p,(uint64_t)(v))
#define ST128(p,v) write_<u128>(p,(u128)(v))
static uint32_t bits(float x){uint32_t b;memcpy(&b,&x,4);return b;}
static float val(uint32_t b){float x;memcpy(&x,&b,4);return x;}
int catherine_high_refresh_active(){return high;}
unsigned catherine_timing_tick(){return tick;}
void rt_udf(Cpu*,uint64_t){throw std::runtime_error("udf");}
void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void catherine_qa_native_camera(Cpu*){}
void f_70005c8290(Cpu*){throw std::runtime_error("nonfinite sqrt fallback");}
void f_700007e6d0(Cpu*){throw std::runtime_error("unexpected child service");}
void f_70002f38a0(Cpu*c){++rng_calls;c->x[0]=(rng_calls*1234567u)&0xffffffu;}
void f_70002e8ad0(Cpu*);
void f_700008ace0(Cpu*);
void f_70002e8b30(Cpu*);
void f_700008b1b0(Cpu*);
void f_700007fb60(Cpu*);
void f_70002d6370(Cpu*);
void f_70002f3a50(Cpu*);
void f_700007fb80(Cpu*);
void f_700007ff50(Cpu*);
static std::vector<uint64_t> trace;
#undef FN_ENTER
#define FN_ENTER(a) trace.push_back(a)





















extern "C" void actual_timing_publish(uint32_t);
extern "C" unsigned actual_timing_tick(void);
extern "C" uint64_t actual_frame_clock(void);
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}
static int native_setting=1;
int catherine_native_camera_active(void){return native_setting&&high;}
uint64_t catherine_announcement_frame_clock(void){return frame_clock;}


void f_700007efe0(Cpu*){trace.push_back(0x700007efe0ull);}
void f_700007f770(Cpu*){trace.push_back(0x700007f770ull);}
void f_700009ce90(Cpu*){trace.push_back(0x700009ce90ull);}
void f_700007f640(Cpu*){trace.push_back(0x700007f640ull);}
void f_700008ac70(Cpu*){trace.push_back(0x700008ac70ull);}
void f_700007d840(Cpu*){trace.push_back(0x700007d840ull);}
























