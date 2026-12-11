"""Check actual image thunks and ring payload copies, ownership, order and fallbacks."""
from pathlib import Path
import json,subprocess,os
ROOT=Path(__file__).resolve().parents[2]
s=(ROOT/'Source/imports/timing-audit/performance-2026-11-16/cmd174/cmdthread86.cpp').read_text()
helper=s[s.index('bool copied_image_commands()'):s.index('void VKAPI_CALL thunk_vkCmdBlitImage(')]
def thunk(name):
 a=s.index('void VKAPI_CALL thunk_'+name+'(');b=s.index('\n}\n',a)+3;return s[a:b]
push=s[s.index('template <class A, class F>\nvoid push('):s.index('\nvoid worker()')]
header=s[s.index('using Exec ='):s.index('\nuint64_t owner_thread_id()')]
prefix=r'''
#include <vulkan/vulkan.h>
#include <atomic>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cstdio>
#include <cassert>
#include <immintrin.h>
static constexpr size_t kRing=32768;
alignas(64) static uint8_t ring_storage[kRing];static uint8_t*g_ring=ring_storage;
static std::atomic<uint64_t>g_read{0},g_write{0},g_deferred{0},g_fallbacks{0};
static uint64_t g_local_write=0,g_cached_read=0,g_full_ticks=0,g_fn_drains[1024]{};
static uint32_t g_unpublished=0;static bool t_replay=true;
'''
mock=r'''
static void publish(bool=false){g_write.store(g_local_write);g_unpublished=0;}
static void drain(){uint64_t r=g_read.load();while(r!=g_local_write){Header h;memcpy(&h,g_ring+r%kRing,sizeof h);if(h.exec)h.exec(g_ring+r%kRing+sizeof h);r+=h.size;}g_read.store(r);publish();}
using Trace=std::vector<std::vector<uint8_t>>;static Trace expected,actual;static Trace*trace=&actual;
static void append(std::vector<uint8_t>&v,const void*p,size_t size){auto*b=(const uint8_t*)p;v.insert(v.end(),b,b+size);}
template<class T>void field(std::vector<uint8_t>&v,T value){append(v,&value,sizeof value);}
static void payload(std::vector<uint8_t>&v,const void*p,size_t size){field(v,bool(p));if(p&&size)append(v,p,size);}
static void VKAPI_CALL real_vkCmdBlitImage(VkCommandBuffer cb,VkImage src,VkImageLayout sl,VkImage dst,VkImageLayout dl,uint32_t n,const VkImageBlit*r,VkFilter filter){
 std::vector<uint8_t>v;field(v,1);field(v,cb);field(v,src);field(v,sl);field(v,dst);field(v,dl);field(v,n);field(v,filter);payload(v,r,size_t(n)*sizeof(*r));trace->push_back(std::move(v));}
static void VKAPI_CALL real_vkCmdClearColorImage(VkCommandBuffer cb,VkImage im,VkImageLayout layout,const VkClearColorValue*c,uint32_t n,const VkImageSubresourceRange*r){
 std::vector<uint8_t>v;field(v,2);field(v,cb);field(v,im);field(v,layout);field(v,n);payload(v,c,sizeof(*c));payload(v,r,size_t(n)*sizeof(*r));trace->push_back(std::move(v));}
static void VKAPI_CALL real_vkCmdClearDepthStencilImage(VkCommandBuffer cb,VkImage im,VkImageLayout layout,const VkClearDepthStencilValue*d,uint32_t n,const VkImageSubresourceRange*r){
 std::vector<uint8_t>v;field(v,3);field(v,cb);field(v,im);field(v,layout);field(v,n);payload(v,d,sizeof(*d));payload(v,r,size_t(n)*sizeof(*r));trace->push_back(std::move(v));}
'''
main=r'''
static uint32_t seed=71937;static uint32_t rng(){seed^=seed<<13;seed^=seed>>17;return seed^=seed<<5;}
int main(){
 const auto cb=reinterpret_cast<VkCommandBuffer>(0x100);const auto src=reinterpret_cast<VkImage>(0x200),dst=reinterpret_cast<VkImage>(0x300);
 unsigned expected_deferred=0;
 for(unsigned i=0;i<10000;++i){
  if(i%13==0){drain();t_replay=false;}else t_replay=true;
  const unsigned n=i%10;VkImageBlit blits[9]{};VkImageSubresourceRange ranges[9]{};VkClearColorValue color{};VkClearDepthStencilValue depth{};
  for(auto&x:color.uint32)x=rng();uint32_t bits=rng();memcpy(&depth.depth,&bits,4);depth.stencil=rng();
  for(unsigned k=0;k<9;++k){ranges[k]={VK_IMAGE_ASPECT_COLOR_BIT,rng(),rng(),rng(),rng()};blits[k].srcSubresource={VK_IMAGE_ASPECT_COLOR_BIT,rng(),rng(),rng()};blits[k].dstSubresource=blits[k].srcSubresource;for(auto&o:blits[k].srcOffsets)o={int(rng()),int(rng()),int(rng())};for(auto&o:blits[k].dstOffsets)o={int(rng()),int(rng()),int(rng())};}
  const auto*bp=i%101==0?nullptr:blits;const auto*rp=i%103==0?nullptr:ranges;const auto*cp=i%107==0?nullptr:&color;const auto*dp=i%109==0?nullptr:&depth;
  const bool eligible=t_replay&&copied_image_commands()&&n>0&&n<=8;expected_deferred+=eligible*(unsigned(bool(bp))+unsigned(bool(cp)&&bool(rp))+unsigned(bool(dp)&&bool(rp)));
  trace=&expected;real_vkCmdBlitImage(cb,src,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,dst,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,n,bp,VK_FILTER_LINEAR);trace=&actual;thunk_vkCmdBlitImage(cb,src,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,dst,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,n,bp,VK_FILTER_LINEAR);
  trace=&expected;real_vkCmdClearColorImage(cb,dst,VK_IMAGE_LAYOUT_GENERAL,cp,n,rp);trace=&actual;thunk_vkCmdClearColorImage(cb,dst,VK_IMAGE_LAYOUT_GENERAL,cp,n,rp);
  trace=&expected;real_vkCmdClearDepthStencilImage(cb,dst,VK_IMAGE_LAYOUT_GENERAL,dp,n,rp);trace=&actual;thunk_vkCmdClearDepthStencilImage(cb,dst,VK_IMAGE_LAYOUT_GENERAL,dp,n,rp);
  memset(blits,0xa5,sizeof blits);memset(ranges,0x5a,sizeof ranges);memset(&color,0x31,sizeof color);memset(&depth,0x62,sizeof depth);
  if(i%4==0)drain();
 }
 drain();assert(actual==expected&&actual.size()==30000);assert(g_deferred==expected_deferred);assert(copied_image_commands()?g_deferred>10000:g_deferred==0);
 printf("PASS %zu ordered commands; deferred=%llu, bitwise payloads, overwritten caller memory, ring wraps, direct and bounded fallbacks\n",actual.size(),(unsigned long long)g_deferred.load());
}
'''
OUT=ROOT/'Build/native-motion/image-record-test';OUT.mkdir(parents=True,exist_ok=True)
f=OUT/'check.cpp';f.write_text(prefix+header+mock+push+helper+'\n'.join(thunk(n)for n in ('vkCmdBlitImage','vkCmdClearColorImage','vkCmdClearDepthStencilImage'))+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS','-IC:/recomp/wetrix_dc/VulkanSDK/Include',str(f),'-o',str(OUT/'check.exe')],check=True)
for mode in ['0','1']:subprocess.run([str(OUT/'check.exe')],check=True,env=dict(os.environ,CATHERINE_PARALLEL86_IMAGE_COMMANDS=mode))
