"""Compare actual post-resolution upload memo with the original uploader path."""
from pathlib import Path
import json,subprocess,os
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'Build/native-motion/rendered-model-upload-test';OUT.mkdir(parents=True,exist_ok=True)
p='Source/native-renderer/nvn_sets_c02_uniform.cpp';s=(ROOT/p).read_text();old=subprocess.check_output(['git','show','HEAD:'+p],cwd=ROOT,text=True)
helper=s[s.index('namespace rendered_model_memo {'):s.index('VkDescriptorBufferInfo uniform_info(VkCommandBuffer cb,const Recipe& r)')]
def function(text):
 a=text.index('VkDescriptorBufferInfo uniform_info(VkCommandBuffer cb,const Recipe& r)');return text[a:text.index('bool matrix_bytes(',a)]
prefix=r'''
#include <array>
#include <vector>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cstdio>
using VkDevice=uint64_t;using VkBuffer=uint64_t;using VkCommandBuffer=uint64_t;constexpr uint64_t VK_NULL_HANDLE=0;
struct VkDescriptorBufferInfo{uint64_t buffer=0,offset=0,range=0;};
static const unsigned legacy_binding=7;
struct Recipe{unsigned actor=0;bool model_transform=true,uniform_descriptor=true;const void*shader=nullptr;const unsigned*legacy=&legacy_binding;int stage=0;};
struct UniformData{const uint8_t*bytes=nullptr,*native=nullptr;uint64_t size=0,padding=0;bool zero=false;};
static uint64_t epoch=1,t_replay_serial=1,device=1,ring=2;static unsigned step=0,backend_mode=1;static bool gpu=false,ordinary_memo=true;
static int performance_scene=0;static int catherine_beta_performance_scene(){return performance_scene;}
static int mode(){return backend_mode;}static uint64_t vk_device(){return device;}static uint64_t descriptor_ring_buffer(){return ring;}
static bool written_overlaps(const uint8_t*,uint64_t){return gpu;}
static void log(const char*,...){}
namespace memo87{struct Epoch{uint64_t load(std::memory_order)const{return epoch;}}g_epoch;static bool on(){return ordinary_memo;}}
#define CHECK(x)do{if(!(x)){printf("FAIL %d\n",__LINE__);abort();}}while(0)
'''
mock=r'''
alignas(64)std::array<std::array<uint8_t,64>,256>raw{},rendered{};
struct Payload{std::array<uint8_t,64>bytes{};uint64_t padding=0,epoch=0,serial=0,device=0,ring=0;};
std::vector<Payload>uploads(1);std::vector<std::array<unsigned,3>>observations;
UniformData uniform_data(const Recipe&r){
 observations.push_back({step,r.actor,unsigned(r.model_transform)});
 rendered[r.actor]=raw[r.actor];if(r.model_transform)for(unsigned k=0;k<64;++k)rendered[r.actor][k]^=uint8_t(step*19+k);
 const bool native=step%17==0;return {native?raw[r.actor].data():rendered[r.actor].data(),raw[r.actor].data(),step%71==0?32u:64u,64u<<(step%3),false};
}
VkDescriptorBufferInfo buffer_of(VkCommandBuffer,const void*p,uint64_t size,uint64_t padding,bool,bool){
 Payload result;memcpy(result.bytes.data(),p,size);if(gpu)for(auto&b:result.bytes)b^=uint8_t(step+37);
 result.padding=padding;result.epoch=epoch;result.serial=t_replay_serial;result.device=device;result.ring=ring;uploads.push_back(result);return {device,uploads.size()-1,padding};
}
VkDescriptorBufferInfo zero_uniform(uint64_t padding){std::array<uint8_t,64>zero{};return buffer_of(0,zero.data(),0,padding,false,false);}
VkDescriptorBufferInfo uniform_info89(VkCommandBuffer cb,const void*,const unsigned&,int,const void*){Recipe r;auto d=uniform_data(r);return buffer_of(cb,d.bytes,d.size,d.padding,false,false);}
const void*shader_uniform_extents(const void*){return nullptr;}
'''
code=prefix+'namespace reference{'+mock+function(old)+'}\nnamespace candidate{'+mock+helper+function(s)+'}\n'
code+=r'''
int main(){
 for(unsigned n=0;n<60000;++n){
  step=n/8;gpu=n%211<5;backend_mode=n%389<5?0:1;ordinary_memo=n%373>4;
  if(n%64==0){performance_scene=(n/64)%3;candidate::rendered_model_memo::begin_submit();}
  if(n%97==0)++epoch;if(n%149==0)++t_replay_serial;if(n%191==0)++device;if(n%233==0)++ring;
  Recipe r;r.actor=(n/32)%256;r.model_transform=n%157>2;r.uniform_descriptor=n%163>2;
  if(n%101==0){auto&v=reference::raw[r.actor];v[n%64]^=uint8_t(n);candidate::raw[r.actor]=v;}
  const auto a=reference::uniform_info(0,r),b=candidate::uniform_info(0,r);
  const auto&pa=reference::uploads.at(a.offset);const auto&pb=candidate::uploads.at(b.offset);
  CHECK(pa.bytes==pb.bytes&&pa.padding==pb.padding&&a.range==b.range);
  CHECK(pb.epoch==epoch&&pb.serial==t_replay_serial&&pb.device==device&&pb.ring==ring);
 }
 CHECK(reference::observations==candidate::observations&&reference::observations.size()==60000);
 performance_scene=1;candidate::rendered_model_memo::begin_submit();
 if(candidate::rendered_model_memo::enabled())CHECK(candidate::rendered_model_memo::hits>(candidate::rendered_model_memo::setting()==-1?5000:20000));
 else CHECK(candidate::rendered_model_memo::hits==0);
 printf("PASS 60000 exact uniform payloads and original callback observations; changed raw/rendered bytes, GPU ownership, epochs, serials, devices, rings, padding and collisions; uploads %zu -> %zu, hits %llu\n",reference::uploads.size()-1,candidate::uploads.size()-1,(unsigned long long)candidate::rendered_model_memo::hits);
}
'''
(OUT/'check.cpp').write_text(code);compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS',str(OUT/'check.cpp'),'-o',str(OUT/'check.exe')],check=True)
for flags in ({'CATHERINE_RENDERED_MODEL_MEMO':'0'},{'CATHERINE_RENDERED_MODEL_MEMO':'1'},{'CATHERINE_RENDERED_MODEL_MEMO':'auto'},{'CATHERINE_RENDERED_MODEL_MEMO':'1','NX_NO_DEDUP':'1'},{'CATHERINE_RENDERED_MODEL_MEMO':'1','NX_DRAW_SLOW':'1'}):
 env=dict(os.environ);env.pop('NX_NO_DEDUP',None);env.pop('NX_DRAW_SLOW',None);env.update(flags);subprocess.run([str(OUT/'check.exe')],check=True,env=env)
