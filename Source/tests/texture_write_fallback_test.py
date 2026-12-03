"""Exercise actual queued texture writes after RGB/alpha CPU format conversion."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[2]
s=(ROOT/'Source/imports/timing-audit/vulkan-selective-dynamic-ubo-2026-11-19/nvn_pipeline_selective_dynamic.cpp').read_text();code=s[s.index('void apply_texel_writes('):s.index('\nuint64_t g_submit_serial')]
fixture=r'''
#include <cassert>
#include <vector>
#include <atomic>
#include <mutex>
#include <memory>
#include <algorithm>
#include <cstdio>
#include "image_format_fallback.h"
using namespace nx::nvn;
struct Upload{VkBuffer buffer;uint64_t offset;uint8_t* ptr;};
struct Texture{struct TexelWrite{uint32_t level=0,x=0,y=0,z=0,w=0,h=0,d=0;std::vector<uint8_t> data;};std::atomic<bool>has_writes{false};std::vector<TexelWrite>writes;uint32_t format=0;};
struct GpuImage{VkImage image{};uint32_t width=2,height=1,depth=1,levels=1,layers=1;VkFormat format=VK_FORMAT_R8G8B8A8_UNORM;VkImageAspectFlags aspect=VK_IMAGE_ASPECT_COLOR_BIT;VkImageViewType view_type=VK_IMAGE_VIEW_TYPE_2D;VkImageLayout layout=VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;bool texels=false,alpha_from_r=false;uint32_t controller_art_id=1;};
static std::mutex mutex;std::mutex& objects_lock(){return mutex;}
static std::vector<std::vector<uint8_t>> uploads;
static unsigned copies=0,identified=0;
Upload upload_alloc(uint64_t n,uint64_t){uploads.emplace_back(n);return {reinterpret_cast<VkBuffer>(uploads.size()),0,uploads.back().data()};}
Upload upload(const void*p,uint64_t n,uint64_t){auto u=upload_alloc(n,16);memcpy(u.ptr,p,n);return u;}
void transition(VkCommandBuffer,GpuImage& img,VkImageLayout layout){img.layout=layout;}
void controller_art_identify(GpuImage&,const uint8_t*,uint64_t){++identified;}
void p_vkCmdCopyBufferToImage(VkCommandBuffer,VkBuffer,VkImage,VkImageLayout,uint32_t,const VkBufferImageCopy*){++copies;}
VkFormat vk_format(uint32_t f){return f==0x19?VK_FORMAT_R8G8B8_UNORM:f==0x25?VK_FORMAT_R8G8B8A8_UNORM:VK_FORMAT_R8_UNORM;}
void format_block(uint32_t f,uint32_t&bw,uint32_t&bh,uint32_t&bytes){bw=bh=1;bytes=f==0x19?3:f==0x25?4:1;}
bool astc_decoded(uint32_t){return false;}bool bc_host_decode(uint32_t){return false;}
uint32_t bc_decoded_bytes(uint32_t){assert(false);return 0;}
void astc_decode_image(const uint8_t*,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,bool,uint8_t*){assert(false);}
void bc_decode(uint32_t,const uint8_t*,uint32_t,uint32_t,uint32_t,uint8_t*){assert(false);}
'''
main=r'''
int main(){
 Texture t;GpuImage image;t.format=0x19;
 auto write=[&](std::vector<uint8_t> bytes,uint32_t width=2){Texture::TexelWrite w;w.w=width;w.h=w.d=1;w.data=bytes;t.writes.push_back(w);t.has_writes=true;apply_texel_writes(VK_NULL_HANDLE,t,image);assert(!t.has_writes&&t.writes.empty());};
 write({1,2,3,4,5,6});assert(copies==1&&identified==0&&image.texels);assert((uploads.back()==std::vector<uint8_t>{1,2,3,255,4,5,6,255}));
 write({7,8,9},1);assert(copies==2);assert((uploads.back()==std::vector<uint8_t>{7,8,9,255}));
 write({7,8},1);assert(copies==2); // Incomplete RGB source never becomes a GPU read beyond the upload.
 write({1,2,3,4,5,6,7,8,9},3);assert(copies==2); // Region exceeds image bounds.
 t.format=1;image.alpha_from_r=true;write({10,20});assert(copies==3);assert((uploads.back()==std::vector<uint8_t>{255,255,255,10,255,255,255,20}));
 t.format=0x25;image.alpha_from_r=false;write({1,2,3,4,5,6,7,8});assert(copies==4&&identified==1);assert((uploads.back()==std::vector<uint8_t>{1,2,3,4,5,6,7,8}));
 assert(image.layout==VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
 puts("Queued RGB/alpha conversion, repeated writes, raw uploads and source/region bounds passed");
}
'''
m=json.loads((ROOT/'Source/build-manifest.json').read_text());recipe=next(u['command']for u in m['units']if u['id']==182)
out=ROOT/'Build/texture-write-fallback-test';out.mkdir(exist_ok=True);cpp=out/'fallback.cpp';cpp.write_text(fixture+code+main);exe=out/'fallback.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-I'+str(ROOT/'Source/native-renderer'),*[a for a in recipe if a.startswith('-I')],str(cpp),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
