"""Run the real direct-warp guard/order with a typed Rapunzel scene fixture."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2]
I=R/'Source/imports/base/dev-start/generated/include'
O=R/'Build/native-motion/rapunzel-warp-lifecycle-test';O.mkdir(parents=True,exist_ok=True)
def function(path,name):
 text=path.read_text();start=text.index(name);start=text.rfind('static ',0,start);a=text.index('{',start);depth=1;b=a+1
 while depth:
  depth+=(text[b]=='{')-(text[b]=='}');b+=1
 return text[start:b]
helper=function(I/'supplemental_dev_levels.h','catherine_dev_optional_retire_rapunzel_effects(')
tick=function(I/'dev_direct_guest.h','catherine_dev_direct_tick(')
cpu_declaration=(R/'Source/imports/base/dev-start/runtime-nofn/cpu.h').read_text().split('typedef void (*GuestFn)')[0]
source=cpu_declaration+r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <unordered_map>
static std::unordered_map<uint64_t,uint64_t> m;
static uint64_t forbidden;
static uint64_t LD64(uint64_t a){assert(a!=forbidden);return m[a];}
static uint32_t LD32(uint64_t a){assert(a!=forbidden);return uint32_t(m[a]);}
static uint8_t LD8(uint64_t a){return uint8_t(m[a]);}
static void ST32(uint64_t a,uint32_t v){m[a]=v;}
static int drained,enqueued;static bool expect_drain=true;
void f_70001554d0(Cpu*c){assert(!enqueued);assert(c->x[0]==0x6000);assert(m[0x6018]);++drained;m[0x6018]=0;c->x[0]=0xdead;c->sp=0xbad;}
static int catherine_dev_direct_staged,catherine_dev_direct_waiting,catherine_dev_direct_field_return;
static uint32_t catherine_optional_target,catherine_dev_direct_target=22002;
static int catherine_dev_loader_adopt_next(){return 0;}
static int dev_standalone_tick(Cpu*,uint64_t){return 0;}
static void catherine_dev_optional_tick(Cpu*,uint64_t){}
static void catherine_dev_direct_ready(uint64_t){}
static int catherine_dev_loader_is_bootstrapped(){return 1;}
static int catherine_dev_loader_pending(){return 1;}
static int catherine_dev_movie_active(){return 0;}
static int catherine_dev_sleep_active(){return 0;}
static int catherine_dev_title_owned(){return 0;}
static int catherine_dev_direct_prepare(Cpu*){catherine_dev_direct_staged=1;return 1;}
static void f_70000a50c0(Cpu*){}
enum{CATHERINE_DEV_WAIT_SAFE};
static void catherine_dev_loader_progress(int,const char*){}
static void catherine_dev_direct_enqueue(Cpu*,uint32_t){assert((drained!=0)==expect_drain);++enqueued;}
'''+helper+'\n'+tick+r'''
static Cpu cpu;
static void reset(){
 m.clear();forbidden=0;drained=enqueued=0;catherine_dev_direct_staged=0;catherine_dev_direct_field_return=0;
 m[0x1004]=3;m[0x7000cca5d8]=0x2000;m[0x2000]=0x3000;m[0x3668]=0x4000;m[0x4018]=701;
 m[0x7000ccb650]=0x9000;m[0x3000]=m[0x4000]=0x9010;
 m[0x7000ccadf0]=0x5000;m[0x5000]=0x5100;m[0x5100]=0x7000abff90;m[0x5120]=0x5200;m[0x53b0]=0x6000;
 m[0x7000ccae20]=0x7000;m[0x6000]=0x7010;m[0x6018]=0x8000;expect_drain=true;
 memset(&cpu,0x5a,sizeof cpu);for(unsigned i=0;i<32;++i)cpu.x[i]=i+123;cpu.sp=0x123456;cpu.pc=0x789;cpu.nzcv=17;
}
int main(){
 for(int root:{3,5})for(int stage:{701,702}){reset();m[0x1004]=root;m[0x4018]=stage;Cpu before=cpu;assert(catherine_dev_direct_tick(&cpu,0x1000)==1);assert(drained==1&&enqueued==1);assert(!memcmp(&cpu,&before,sizeof cpu));catherine_dev_optional_retire_rapunzel_effects(&cpu,root);assert(drained==1);}
 for(int scene:{0,2,16,18,19,22,23}){reset();catherine_dev_optional_retire_rapunzel_effects(&cpu,scene);assert(!drained);}
 for(int stage:{0,101,501,801}){reset();m[0x4018]=stage;expect_drain=false;assert(catherine_dev_direct_tick(&cpu,0x1000)==1);assert(!drained&&enqueued==1);}
 for(uint64_t a:{0x7000cca5d8ull,0x2000ull,0x7000ccb650ull,0x3668ull,0x7000ccadf0ull,0x5000ull,0x5120ull,0x53b0ull,0x7000ccae20ull,0x6018ull}){reset();m[a]=0;catherine_dev_optional_retire_rapunzel_effects(&cpu,3);assert(!drained);}
 reset();m[0x3000]=0x9020;forbidden=0x3668;catherine_dev_optional_retire_rapunzel_effects(&cpu,3);assert(!drained);
 reset();m[0x4000]=0x9020;forbidden=0x4018;catherine_dev_optional_retire_rapunzel_effects(&cpu,3);assert(!drained);
 reset();m[0x5100]=0x7000abff80;catherine_dev_optional_retire_rapunzel_effects(&cpu,3);assert(!drained);
 reset();m[0x6000]=0x7011;catherine_dev_optional_retire_rapunzel_effects(&cpu,3);assert(!drained);
 reset();m[0x1000]=1;assert(!catherine_dev_direct_tick(&cpu,0x1000));assert(!drained&&!enqueued);
 puts("PASS: native Rapunzel effect drain precedes direct warp, preserves Cpu, skips empty/mismatched/non-Rapunzel owners.");
}
'''
(O/'fixture.cpp').write_text(source)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2',str(O/'fixture.cpp'),'-o',str(O/'fixture.exe')],check=True)
subprocess.run([str(O/'fixture.exe')],check=True)
