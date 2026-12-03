"""Exercise actual fallback policies with simulated adapter/format failures and bounded texture rows."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'Build/render-fallback-test';out.mkdir(exist_ok=True)
m=json.loads((ROOT/'Source/build-manifest.json').read_text())
recipe=next(u['command']for u in m['units']if u['id']==182)
includes=[a for a in recipe if a.startswith('-I')]
source=(ROOT/'Source/native-renderer/nvn_image_shadow_quality.cpp').read_text()
image_policy=source[source.index('bool image_supported('):source.index('\n}  // namespace')]
frames=(ROOT/'Source/native-renderer/nvn_frames_async_skin.cpp').read_text()
modes=frames[frames.index('bool pipelined()'):frames.index('\nbool frame_timeline_requested()')]
fixture=r'''
#include <cassert>
#include <array>
#include <vector>
#include <map>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <limits>
#include "image_format_fallback.h"
#include "cpu_fallback_modes.h"
#include "nvn_gpu_pick.h"
using namespace nx::nvn;
static int driver_mode=0,error_reports=0;
#define CATHERINE_ERROR(...) (++error_reports)
static void log(const char*,...){}
static VkPhysicalDevice vk_physical(){return VK_NULL_HANDLE;}
static VkResult p_vkGetPhysicalDeviceImageFormatProperties(VkPhysicalDevice,VkFormat format,VkImageType,VkImageTiling,VkImageUsageFlags usage,VkImageCreateFlags,VkImageFormatProperties* p){
 p->maxMipLevels=16;p->maxArrayLayers=2048;p->maxExtent={16384,16384,2048};
 if(driver_mode==2)return VK_ERROR_FORMAT_NOT_SUPPORTED;
 if(driver_mode==0&&format!=VK_FORMAT_R8G8B8A8_UNORM)return VK_ERROR_FORMAT_NOT_SUPPORTED;
 if(driver_mode==1&&(usage&VK_IMAGE_USAGE_STORAGE_BIT))return VK_ERROR_FORMAT_NOT_SUPPORTED;
 return VK_SUCCESS;
}
static int env_int(const char* name){const auto* e=std::getenv(name);return e?atoi(e):0;}
static uint64_t g_chunk_draws=0;
'''
main=r'''
int main(int argc,char** argv){
 assert(argc==2);int mode=atoi(argv[1]);
 _putenv_s("NX_ASYNC_GPU",mode==1?"0":"2");_putenv_s("NX_PIPELINED","3");_putenv_s("NX_CPU_ASYNC","0");
 assert(desktop_cpu_fallback_required());assert(!pipelined());assert(async_gpu()==(mode!=1));assert(async_cpu_compute()==(mode!=1));
 std::vector<int> devices={1,2,3},attempts;
 assert(try_gpu_candidates(devices,2,[&](int d){attempts.push_back(d);return d==1;}));assert((attempts==std::vector<int>{2,1}));
 attempts.clear();assert(try_gpu_candidates(devices,2,[&](int d){attempts.push_back(d);return true;}));assert((attempts==std::vector<int>{2}));
 attempts.clear();assert(!try_gpu_candidates(devices,2,[&](int d){attempts.push_back(d);return false;}));assert((attempts==std::vector<int>{2,1,3}));
 assert(!try_gpu_candidates(std::vector<int>{},0,[](int){assert(false);return true;}));
 for(VkFormat format:{VK_FORMAT_R8G8B8_UNORM,VK_FORMAT_R8G8B8_SNORM,VK_FORMAT_R8G8B8_UINT,VK_FORMAT_R8G8B8_SINT,
     VK_FORMAT_R16G16B16_SFLOAT,VK_FORMAT_R16G16B16_UNORM,VK_FORMAT_R16G16B16_SNORM,VK_FORMAT_R16G16B16_UINT,VK_FORMAT_R16G16B16_SINT,
     VK_FORMAT_R32G32B32_SFLOAT,VK_FORMAT_R32G32B32_UINT,VK_FORMAT_R32G32B32_SINT}){
  auto e=rgb_expansion(format);assert(e.format!=VK_FORMAT_UNDEFINED&&e.channel_bytes);
  unsigned c=e.channel_bytes;std::vector<uint8_t> src(65*c*3),dest(65*c*4+16,0xa5);
  for(unsigned i=0;i<src.size();++i)src[i]=uint8_t(i*17+1);
  expand_rgb_texels(src.data(),dest.data(),65,e);
  for(unsigned i=0;i<65;++i){assert(!memcmp(src.data()+i*c*3,dest.data()+i*c*4,c*3));assert(!memcmp(dest.data()+i*c*4+c*3,&e.alpha,c));}
  for(unsigned i=65*c*4;i<dest.size();++i)assert(dest[i]==0xa5);
 }
 assert(!rgb_expansion(VK_FORMAT_R8_UNORM).channel_bytes);
 std::array<uint8_t,48> pitched;for(unsigned i=0;i<pitched.size();++i)pitched[i]=uint8_t(i);
 std::array<uint8_t,36> packed;packed.fill(0xa5);
 assert(pack_texture_rows(pitched.data(),44,16,12,3,packed.data()));
 for(unsigned row=0;row<3;++row)assert(!memcmp(pitched.data()+row*16,packed.data()+row*12,12));
 packed.fill(0xa5);
 for(auto v:std::vector<std::array<uint64_t,4>>{{43,16,12,3},{48,8,12,3},{48,16,12,0},{48,0,12,3},{48,16,0,3},{48,UINT64_MAX,12,2}})
  assert(!pack_texture_rows(pitched.data(),v[0],v[1],v[2],v[3],packed.data()));
 for(auto b:packed)assert(b==0xa5);
 VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};ci.format=VK_FORMAT_R8G8B8_UNORM;ci.extent={64,64,1};ci.mipLevels=1;ci.arrayLayers=1;
 ci.usage=VK_IMAGE_USAGE_SAMPLED_BIT|VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
 assert(image_supported(ci,0x19));assert(ci.format==VK_FORMAT_R8G8B8A8_UNORM&&(ci.usage&VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT));assert(!error_reports);
 driver_mode=1;ci.usage|=VK_IMAGE_USAGE_STORAGE_BIT;assert(image_supported(ci,0x25));assert(!(ci.usage&VK_IMAGE_USAGE_STORAGE_BIT));assert(ci.usage&VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
 driver_mode=2;assert(!image_supported(ci,0xffff));assert(error_reports==1);assert(!image_supported(ci,0xffff));assert(error_reports==1);
 puts("Adapter retry, renderer modes, RGB payloads, pitched-row bounds and image capability fallbacks passed");
}
'''
fixture_path=out/'fallback.cpp';fixture_path.write_text(fixture+image_policy+'\n'+modes+main)
exe=out/'fallback.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-D_CRT_SECURE_NO_WARNINGS','-I'+str(ROOT/'Source/native-renderer'),*includes,str(fixture_path),'-o',str(exe)],check=True)
for mode in [0,1]:subprocess.run([str(exe),str(mode)],check=True)
