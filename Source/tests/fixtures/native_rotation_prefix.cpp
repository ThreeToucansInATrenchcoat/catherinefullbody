#include "cpu.h"
#include "simd.h"
#include "app_elapsed.h"
#include <vector>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <cstdint>
#include <cstdio>
#include <set>
static const unsigned char *main_image,*sdk_image;static size_t main_size,sdk_size;
static unsigned high,tick,legacy;static float dt;
alignas(16)static unsigned char app[128],job[0x200],target[0x40],desired[0x40],parent[0x1000],identity[0x40],stack_[0x4000];
static uint64_t vector_type=0x1234,identity_address;static unsigned char fast_coefficients[8];
static uint64_t calls,dispatches;
struct Span{uint64_t base;size_t size;};
static std::vector<Span> spans;
static std::set<std::pair<uint64_t,size_t>> constant_reads;
#ifdef ROTATION_SPARSE
#include "native_rotation_constants.h"
#endif
static void* memory(uint64_t p,size_t n,bool write=false){
 if(p==0x7000cc9650ull&&n<=8)return &vector_type;
 if(p==0x7000cc9668ull&&n<=8)return &identity_address;
 if(p>=0x7000d05b10ull&&p-0x7000d05b10ull+n<=8)return fast_coefficients+p-0x7000d05b10ull;
 if(p==0x7000d06360ull&&n<=4)return &legacy;
 if(p==0x70031cc1e8ull&&n<=4)return &dt;
 for(auto s:spans)if(p>=s.base&&p-s.base<=s.size&&n<=s.size-(p-s.base))return(void*)(uintptr_t)p;
#ifdef ROTATION_SPARSE
 if(!write)for(auto &s:rotation_constants)if(p>=s.address&&p-s.address<=s.size&&n<=s.size-(p-s.address)){constant_reads.insert({p,n});return(void*)(s.bytes+p-s.address);}
#endif
 if(!write&&p>=0x7000000000ull&&p-0x7000000000ull<=main_size&&n<=main_size-(p-0x7000000000ull)){constant_reads.insert({p,n});return(void*)(main_image+p-0x7000000000ull);}
 if(!write&&p>=0x7005000000ull&&p-0x7005000000ull<=sdk_size&&n<=sdk_size-(p-0x7005000000ull)){constant_reads.insert({p,n});return(void*)(sdk_image+p-0x7005000000ull);}
 fprintf(stderr,"unqualified %s %llx/%zu\n",write?"write":"read",(unsigned long long)p,n);
 throw std::runtime_error("bounded guest memory");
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
int catherine_high_refresh_active(void){return high;}
unsigned catherine_timing_tick(void){return tick;}
void f_700009c1a0(Cpu*c){++calls;c->x[0]=(uintptr_t)app;}
void f_700024f8a0(Cpu*){++calls;}
void rt_udf(Cpu*,uint64_t){throw std::runtime_error("unvisited UDF");}
struct Row{double wall;float age,delay,quat[4];uint32_t finished,pad;};
static std::vector<Row> rows;
static std::vector<unsigned char> last_snapshot;
#ifdef _WIN32
#define EXPORT extern "C" __declspec(dllexport)
#else
#define EXPORT extern "C" __attribute__((visibility("default")))
#endif
