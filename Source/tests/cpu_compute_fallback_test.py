"""Run actual fallback admission and skin/morph arithmetic on the AVX baseline."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[2]
SOURCE=ROOT/'Source/native-renderer/nvn_written_sheep.cpp'
s=SOURCE.read_text()
admission=''
morph=s[s.index('__attribute__((target("avx,fma"))) void run_cpu_morph'):s.index('\nstruct CpuShaderSignature')]
extra=s[s.index('bool bounded_skin_floats('):s.index('\nusing SkinJoints')]
validator=s[s.index('bool valid_skin_inputs('):s.index('\nstruct SkinMatrix')]
enum=s[s.index('enum class SkinReject {'):s.index('constexpr const char* kSkinRejectNames')]
fused=(ROOT/'Source/imports/timing-audit/pub-native-vertex-range-2026-11-19/nvn_skin_fused.inc').read_text().split('#include "skin_repeat_joints.inc"')[0]
prefix=r'''
#include <windows.h>
#include <immintrin.h>
#include <array>
#include <vector>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cassert>
#include "native_skin_reference.h"
#include <random>
static void log(const char*,...){}
[[noreturn]]static void fatal(const char*s){std::puts(s);std::abort();}
#define catherine_cpu_compute_host_supported actual_host_supported
#include "cpu_compute_policy.h"
#undef catherine_cpu_compute_host_supported
constexpr uint32_t all_features=(1u<<12)|(1u<<26)|(1u<<27)|(1u<<28);
static uint32_t host_features=all_features;static uint64_t host_xcr0=6;
bool catherine_cpu_compute_host_supported(){return catherine_cpu_compute_capable(host_features,host_xcr0);}
static bool async=true,cpu_async=true,separate=false;
bool async_gpu(){return async;}bool async_cpu_compute(){return cpu_async;}bool written_separate(){return separate;}
static unsigned gpu_queries=0;
struct VkPhysicalDeviceProperties{unsigned vendorID,deviceID;};
int vk_physical(){return 0;}
void p_vkGetPhysicalDeviceProperties(int,VkPhysicalDeviceProperties*p){++gpu_queries;p->vendorID=0x10de;p->deviceID=0x1b80;}
using SkinJoints=std::array<uint32_t,4>;
struct SkinMatrix{__m128 columns[4];};
'''
main=r'''
static float f(uint32_t b){float v;memcpy(&v,&b,4);return v;}
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static void arithmetic(){
 if(!actual_host_supported())return;
 const SkinMxcsr rounding;
 std::mt19937 random(0x10805090);auto value=[&]{return float(int(random()%20001)-10000)/128.f;};
 unsigned cases=0;
 for(bool tangent:{false,true})for(unsigned count:{1u,63u,64u,65u,513u})for(unsigned iteration=0;iteration<8;++iteration){
  constexpr unsigned joints=7;unsigned in=tangent?20:16,out=tangent?12:8;
  std::vector<float> palette(joints*16),source(count*in),prior(count*out+16),result,expected;
  for(auto&v:palette)v=value()/64.f;for(auto&v:source)v=value();for(auto&v:prior)v=value();
  for(unsigned i=0;i<count;++i){float*p=source.data()+i*in;unsigned at=tangent?12:8;p[3]=1.f;
   for(unsigned b=0;b<4;++b){unsigned j=random()%joints;memcpy(p+at+4+b,&j,4);}
   if(i%2==0){memcpy(p+at+6,p+at+5,4);memcpy(p+at+7,p+at+5,4);}
   if(iteration>=4){constexpr uint32_t edge[]={0,0x80000000,1,0x80000001,0x00800000,0x80800000,0x3f800000,0xbf000000};for(unsigned lane=0;lane<at+4;++lane)p[lane]=f(edge[(i+lane+iteration)%8]);p[3]=1.f;}
  }
  result=prior;expected=prior;
  for(unsigned i=0;i<count;++i){const float*p=source.data()+i*in;unsigned at=tangent?12:8;
   for(unsigned part=0;part<(tangent?3u:2u);++part)for(unsigned axis=0;axis<3;++axis){
    float accum=0;bool first=true;
    for(unsigned b:{1u,0u,2u,3u}){unsigned j;memcpy(&j,p+at+4+b,4);const float*m=palette.data()+j*16+axis*4;const float*v=p+part*4;
     float n=v[0]*m[0];n=std::fma(v[1],m[1],n);n=std::fma(v[2],m[2],n);if(part==0)n=std::fma(v[3],m[3],n);
     accum=first?n*p[at+b]:std::fma(n,p[at+b],accum);first=false;
    }expected[i*out+part*4+axis]=accum;
   }expected[i*out+3]=1.f;
  }
  std::vector<SkinMatrix> matrices;uint32_t element=0;assert(transpose_skin_palette((const uint8_t*)palette.data(),joints,matrices,element));
  SkinReject reason{};SkinJoints bad{};uint64_t canonical=0;
  bool ok=tangent?run_cpu_skin_fused_original<true>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical):run_cpu_skin_fused_original<false>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical);
  assert(ok&&canonical==0);assert(!memcmp(result.data(),expected.data(),result.size()*4));
  result=prior;canonical=0;
  ok=tangent?run_cpu_skin_fused_repeated<true>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical):run_cpu_skin_fused_repeated<false>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical);
  assert(ok&&canonical==0);assert(!memcmp(result.data(),expected.data(),result.size()*4));
  // The emergency no-FMA kernel must match the existing admitted CPU output,
  // preserve payloads/tails and use the validated joint snapshot.
  std::vector<SkinJoints> snapshot(count);
  for(unsigned i=0;i<count;++i)memcpy(snapshot[i].data(),source.data()+i*in+(tangent?16:12),16);
  auto portable=prior;
  skin_reference::run((const uint32_t*)source.data(),(const uint32_t*)palette.data(),(uint32_t*)portable.data(),count,tangent,snapshot.data());
  assert(!memcmp(portable.data(),expected.data(),portable.size()*4));
  // Invalid indices and unqualified NaNs must remain rejected on unknown GPUs.
  unsigned invalid=joints;memcpy(source.data()+(tangent?16:12),&invalid,4);canonical=0;
  ok=tangent?run_cpu_skin_fused_original<true>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical):run_cpu_skin_fused_original<false>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical);
  assert(!ok&&reason==SkinReject::JointIndex);unsigned valid=0;memcpy(source.data()+(tangent?16:12),&valid,4);source[0]=f(0xffc00000u);
  // The reused-transform path must retain malformed-input rejection too.
  ok=tangent?run_cpu_skin_fused_repeated<true>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical):run_cpu_skin_fused_repeated<false>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical);
  assert(!ok&&reason==SkinReject::VertexValue);
  ok=tangent?run_cpu_skin_fused_original<true>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical):run_cpu_skin_fused_original<false>((const uint8_t*)source.data(),matrices,result.data(),prior.data(),count,false,reason,element,bad,canonical);
  assert(!ok&&reason==SkinReject::VertexValue);
  // Morph writes xyz only; all other lanes and the tail must be preserved.
  for(unsigned stride:{8u,16u}){std::vector<float> src(count*4),base(count*4),dst(count*stride+16),want;for(auto&v:src)v=value();for(auto&v:base)v=value();for(auto&v:dst)v=value();want=dst;float weight=.375f;
   for(unsigned i=0;i<count;++i)for(unsigned lane=0;lane<3;++lane)want[i*stride+lane]=std::fma(src[i*4+lane],weight,base[i*4+lane]);
   run_cpu_morph(src.data(),base.data(),dst.data(),count,weight,stride,4);assert(!memcmp(dst.data(),want.data(),dst.size()*4));
  }++cases;
 }
 printf("%u actual CPU skin/morph arithmetic, invalid-input and preserved-byte cases passed\n",cases);
}

static void canonical_cases(){
 _putenv_s("NX_CPU_SKIN_NAN_TANGENTS","1");_putenv_s("NX_CPU_SKIN_NAN_POSITIONS","1");
 assert(canonical_skin_nan_opt_in("NX_CPU_SKIN_NAN_TANGENTS"));
 assert(canonical_skin_nan_opt_in("NX_CPU_SKIN_NAN_POSITIONS"));assert(gpu_queries==0);
 for(bool tangent:{false,true}) {
  constexpr unsigned count=65;unsigned in=tangent?20:16,out=tangent?12:8,at=tangent?12:8;
  std::vector<uint32_t> source(count*in),palette(16),prior(count*out+16,0x12345678u),result,expected;
  palette[0]=palette[5]=palette[10]=bits(1.f);
  for(unsigned i=0;i<count;++i){auto*p=source.data()+i*in;p[0]=bits(.25f);p[1]=bits(.5f);p[2]=bits(.75f);p[3]=bits(1.f);p[4]=bits(1.f);p[8]=bits(1.f);p[at]=bits(1.f);}
  for(unsigned i:{0u,count-1})for(unsigned k=0;k<3;++k)source[i*in+(tangent?8:0)+k]=0xffc00000u;
  std::vector<SkinJoints> joints(count);SkinReject reason{};uint32_t element=0;uint64_t canonical=0;
  auto validate=[&](bool allow=true){canonical=0;return valid_skin_inputs((const uint8_t*)source.data(),(const uint8_t*)palette.data(),count,1,tangent,joints.data(),reason,element,allow,canonical);};
  assert(validate()&&canonical==2);assert(!validate(false)&&reason==SkinReject::VertexValue);assert(validate());
  expected=prior;skin_reference::run(source.data(),palette.data(),expected.data(),count,tangent,joints.data());
  for(unsigned i:{0u,count-1})for(unsigned k=0;k<3;++k)assert(expected[i*out+(tangent?8:0)+k]==0x7fffffffu);
  for(unsigned i=0;i<count;++i){assert(expected[i*out+7]==prior[i*out+7]);if(tangent)assert(expected[i*out+11]==prior[i*out+11]);}
  if(actual_host_supported()){
   std::vector<SkinMatrix> matrices;assert(transpose_skin_palette((const uint8_t*)palette.data(),1,matrices,element));
   result=prior;SkinJoints bad;canonical=0;
   bool ok=tangent?run_cpu_skin_fused_original<true>((const uint8_t*)source.data(),matrices,(float*)result.data(),(const float*)prior.data(),count,true,reason,element,bad,canonical):run_cpu_skin_fused_original<false>((const uint8_t*)source.data(),matrices,(float*)result.data(),(const float*)prior.data(),count,true,reason,element,bad,canonical);
   assert(ok&&canonical==2&&result==expected);
   result=prior;canonical=0;
   ok=tangent?run_cpu_skin_fused_repeated<true>((const uint8_t*)source.data(),matrices,(float*)result.data(),(const float*)prior.data(),count,true,reason,element,bad,canonical):run_cpu_skin_fused_repeated<false>((const uint8_t*)source.data(),matrices,(float*)result.data(),(const float*)prior.data(),count,true,reason,element,bad,canonical);
   assert(ok&&canonical==2&&result==expected);
  }
  // Known sentinels do not authorize malformed vertices, palettes or indices.
  unsigned sentinel=tangent?8:0;source[sentinel]=0x7fc00000u;assert(!validate()&&reason==SkinReject::VertexValue);source[sentinel]=0xffc00000u;
  source[at]=0x7f800000u;assert(!validate()&&reason==SkinReject::VertexValue);source[at]=bits(1.f);
  source[at+4]=1;assert(!validate()&&reason==SkinReject::JointIndex);source[at+4]=0;
  palette[0]=0x7f800000u;assert(!validate()&&reason==SkinReject::PaletteValue);palette[0]=bits(1.f);
 }
 _putenv_s("NX_CPU_SKIN_NAN_TANGENTS","0");assert(!canonical_skin_nan_opt_in("NX_CPU_SKIN_NAN_TANGENTS"));assert(gpu_queries==0);
 puts("GPU-independent canonical input, scalar/FMA parity, tails and malformed-input checks passed");
}

int main(int argc,char**argv){
 assert(argc==2);unsigned mode=atoi(argv[1]);
 if(mode==1)host_features&=~(1u<<12);if(mode==2)host_features&=~(1u<<27);if(mode==3)host_xcr0=2;
 assert(catherine_cpu_compute_capable(all_features,6));
 for(unsigned bit:{12u,26u,27u,28u})assert(!catherine_cpu_compute_capable(all_features&~(1u<<bit),6));
 for(uint64_t state:{0u,2u,4u})assert(!catherine_cpu_compute_capable(all_features,state));
 // CPU-only arithmetic must work in every simulated CPU/OS feature mode.
 assert(gpu_queries==0);
 arithmetic();canonical_cases();puts("CPU-only arithmetic selection and CPU/OS safety checks passed");
}
'''
out=ROOT/'Build/cpu-compute-fallback-test';out.mkdir(exist_ok=True)
fixture=out/'fallback.cpp';fixture.write_text(prefix+admission+extra+enum+morph+fused+validator+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
for profile,flags in [('automatic',['-DCATHERINE_COMPAT_CPU=1','-DCATHERINE_CPU_DISPATCH=1']),('standard',[])]:
 exe=out/(profile+'.exe')
 subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS','-I'+str(ROOT/'Source/native-renderer'),*flags,str(fixture),'-o',str(exe)],check=True)
 for mode in range(4):subprocess.run([str(exe),str(mode)],check=True)
