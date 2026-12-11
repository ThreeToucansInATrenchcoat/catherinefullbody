"""Compare actual memo callbacks with colliding keys, changed data and ring epochs."""
from pathlib import Path
import json,subprocess,os
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/model-memo-test';OUT.mkdir(parents=True,exist_ok=True)
s=(ROOT/'Source/imports/timing-audit/campaign-c02-translation-candidate-2026-11-19/native_material_core.inc').read_text()
callbacks=s[s.index('Range uniform_range('):s.index('bool memo_viewport_match(')]
methods=s[s.index('bool memo_lookup('):s.index('bool storage_source(')]
reference=methods.replace('    if(r.model_transform)return false;\n','').replace('    if(r.model_transform)return;\n','')
h=(ROOT/'Source/imports/timing-audit/performance-2026-11-16/sets87/binding_memo87.h').read_text()
on=h[h.index('inline bool on()'):h.index('struct Entry {')]
entries=h[h.index('struct Entry {'):h.index('// The guest bytes')]
prefix=r'''
#include <array>
#include <vector>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <cstdio>
struct Range{uint64_t address=0,size=0;};
struct DescriptorBinding{unsigned id=0;};struct ShaderInfo{};
struct VkDescriptorBufferInfo{uint64_t buffer=0,offset=0,range=0;bool operator==(const VkDescriptorBufferInfo&)const=default;};
static bool gpu_owned=false;static unsigned frame=0;
[[noreturn]]static void fatal(const char*s){std::puts(s);std::abort();}
static const uint8_t*guest_bytes(uint64_t p){return (const uint8_t*)p;}
static bool written_overlaps(const uint8_t*,uint64_t size){return size&&gpu_owned;}
'''
parts=[]
for name,body in [('reference',reference),('candidate',methods)]:
 part='namespace '+name+'{\nnamespace memo87{\nstd::atomic<uint64_t>g_epoch{1};uint64_t g_hits=0,g_misses=0;\n'+on+entries
 part+='bool lookup(const ShaderInfo*,const DescriptorBinding&,int,float,float,VkDescriptorBufferInfo&){return false;}\n}\n'
 part+=r'''
struct Recipe;
using Match=bool(*)(const Recipe&,const memo87::Entry&,float,float);
using Capture=bool(*)(const Recipe&,memo87::Entry&,float,float);
struct Recipe{const DescriptorBinding*legacy=nullptr;const ShaderInfo*shader=nullptr;int stage=0,slot=0;bool model_transform=false;Match memo_match=nullptr;Capture memo_capture=nullptr;};
struct{Range uniforms[6][18];}g_state;
struct{uint64_t memo_compared=0,memo_hits=0;}census;
constexpr int mode(){return 0;}
'''
 part+=callbacks+body
 part+=r'''
std::vector<std::array<unsigned,2>> observations;unsigned ordinary_resolves=0;
VkDescriptorBufferInfo execute(const DescriptorBinding*b,unsigned index){
 Recipe r;r.legacy=b;r.slot=index;r.model_transform=index%2;r.memo_match=memo_uniform_match;r.memo_capture=memo_uniform_capture;
 VkDescriptorBufferInfo result;
 if(memo_lookup(r,1280,720,result))return result;
 const auto range=uniform_range(r);uint64_t hash=0;
 for(unsigned n=0;n<range.size;++n)hash=hash*131+guest_bytes(range.address)[n];
 if(r.model_transform){observations.push_back({index,frame});hash^=uint64_t(frame)<<32;}
 else{++ordinary_resolves;if(gpu_owned&&range.size)hash^=uint64_t(frame)<<32;}
 result={hash,index,range.size};memo_store(r,1280,720,result);return result;
}
}
'''
 parts.append(part)
main=r'''
#define CHECK(x)do{if(!(x)){printf("FAIL %d\n",__LINE__);return 1;}}while(0)
int main(){
 std::vector<DescriptorBinding> pool(1<<18);std::array<std::vector<const DescriptorBinding*>,4096>buckets;
 std::vector<const DescriptorBinding*>keys;
 for(auto&b:pool){const auto slot=((uintptr_t(&b)*0x9e3779b97f4a7c15ull)>>40)&4095;auto&v=buckets[slot];v.push_back(&b);if(v.size()==6){keys=v;break;}}
 CHECK(keys.size()==6);
 std::array<std::array<uint8_t,64>,6>data{};constexpr unsigned order[]={0,1,0,2,3,2,4,5,4};
 for(frame=0;frame<30000;++frame){
  if(frame%79==0){++reference::memo87::g_epoch;++candidate::memo87::g_epoch;}
  gpu_owned=frame%149<7;const unsigned i=order[frame%9];data[i][frame%64]^=uint8_t(frame%11==0);
  for(unsigned n=0;n<6;++n){Range r{uint64_t(data[n].data()),frame%131<3?0u:64u};reference::g_state.uniforms[0][n]=candidate::g_state.uniforms[0][n]=r;}
  CHECK(reference::execute(keys[i],i)==candidate::execute(keys[i],i));
 }
 CHECK(reference::observations==candidate::observations&&candidate::observations.size()>9000);
 CHECK(candidate::ordinary_resolves<=reference::ordinary_resolves);
 if(reference::memo87::on())CHECK(candidate::ordinary_resolves<reference::ordinary_resolves);
 printf("PASS 30000 ordered descriptors, %zu model observations, changed bytes/ownership/epochs; ordinary resolvers %u -> %u\n",candidate::observations.size(),reference::ordinary_resolves,candidate::ordinary_resolves);
}
'''
(OUT/'check.cpp').write_text(prefix+'\n'.join(parts)+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS',str(OUT/'check.cpp'),'-o',str(OUT/'check.exe')],check=True)
for enabled in ['0','1']:
 subprocess.run([str(OUT/'check.exe')],check=True,env=dict(os.environ,CATHERINE_PARALLEL87=enabled))
