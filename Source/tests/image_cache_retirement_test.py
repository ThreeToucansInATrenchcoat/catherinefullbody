"""Exercise the renderer cache with controlled settings and counted Vulkan calls."""
import os
from pathlib import Path
import subprocess as sp
import tempfile

from renderer_sources import unit, part, units, local

f=unit(179);images=unit(182)
s=r"""
#define _CRT_SECURE_NO_WARNINGS
#include <memory>
#include <vector>
#include <map>
#include <mutex>
#include <algorithm>
#include <tuple>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cassert>
struct GpuImage {int width=32,height=32,shadow_requested=0;int image=1,view=1,memory=1;bool rendered=true,alpha_from_r=false;};
struct Texture {uint64_t memory=42;uint32_t format=1,width=32,height=32,depth=1,levels=1,target=1,samples=1,swizzle[4]={},pool_swizzle=0;bool watched=false;std::shared_ptr<GpuImage> image;~Texture();};
namespace plat {void write_watch_remove(uint64_t){}}
using VkBuffer=int;using VkDeviceMemory=int;
int g_submitted=0,freed=0,forgot=0,mem=0;
int vk_device(){return 0;}
void p_vkDestroyBuffer(int,int,void*){}
void p_vkFreeMemory(int,int,void*){mem++;}
void p_vkDestroyImageView(int,int,void*){}
void p_vkDestroyImage(int,int,void*){freed++;}
void free_msaa_attachment(GpuImage&){}
void forget_image_views(GpuImage&){forgot++;}
void log(const char*,...){}
#define VK_NULL_HANDLE 0
""" +part(f,'std::mutex g_grave_lock;', 'uint64_t g_reuse_clock')+part(f,'uint64_t g_reuse_clock',';')+';\n'+part(f,'void retire_gpu_image(', '// A host-visible buffer of its own')+part(f,'std::shared_ptr<GpuImage> reuse_image(', '}  // namespace nx::nvn')+r"""
namespace native_resources{void invalidate(uint64_t){}}
bool distortion_settings_current(const GpuImage&){return true;}
GpuImage* resolve(Texture* t){
    bool effect_target=false;int shadow=0,guest=99;
    Texture wanted;
""" +part(images,'    const bool widened =','    StorageKey key{')+r"""
"""+part(images,'    if (auto reused = reuse_image(*t))','    auto img = std::make_shared<GpuImage>();')+r"""
    return nullptr;
}
int main(){
 enum Case { Single, Shared, Staggered, Rendered, DelayedFence };
 for (Case mode : {Single, Shared, Staggered, Rendered, DelayedFence}) {
    freed = forgot = mem = 0;
    auto a = std::make_unique<Texture>();
    a->image = std::make_shared<GpuImage>();
    a->image->rendered = mode == Rendered || mode == DelayedFence;
    std::weak_ptr<GpuImage> w = a->image;
    auto b = std::make_unique<Texture>();
    if (mode != Single) b->image = a->image;
    a.reset();
    if (mode == Staggered) {
        free_retired_images(++g_submitted);
        assert(!w.expired() && !freed && !forgot && !mem);
    }
    b.reset();
    if (mode == DelayedFence) {
        // Allow reuse entries to expire while the GPU still owns their images.
        for (int i = 0; i < 10; ++i) free_retired_images(0);
        assert(!w.expired() && !freed && !forgot && !mem);
    }
    for (int i = 0; i < 20; ++i) free_retired_images(++g_submitted);
    assert(w.expired() && freed == 1 && forgot == 1 && mem == 1);
    assert(g_grave.empty() && g_reusable.empty());
 }
 for(bool old_wide : {false,true}){
    Texture next;
    next.pool_swizzle=old_wide?0:0x02010101u;
    { Texture old;old.image=std::make_shared<GpuImage>();old.image->alpha_from_r=old_wide; }
    assert(!resolve(&next));
    next.pool_swizzle=old_wide?0x02010101u:0;
    assert(resolve(&next) && next.image->alpha_from_r==old_wide);
    next.memory = 0; // Retire this match without putting it back in the reuse cache.
 }
}
"""
deps = next(x for x in units if x['id']==197)['dependencies']
q, = [local(x).read_text() for x in deps if x.endswith('/sampler_quality.h')]
header, = [local(x).read_text() for x in deps if x.endswith('/nvn.h')]
sampler = unit(197)
code=r"""
#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <cassert>
#define VK_TRUE 1
#define VK_FALSE 0
#define VK_SAMPLER_MIPMAP_MODE_LINEAR 1
struct VkSamplerCreateInfo {int type=0,addressModeU=0,addressModeV=0,addressModeW=0,compareEnable=0,borderColor=0; int minFilter=0,magFilter=0,mipmapMode=0,compareOp=0,anisotropyEnable=0;float mipLodBias=0,maxAnisotropy=1,maxLod=8,minLod=0;};
struct VkPhysicalDeviceProperties{struct {float maxSamplerAnisotropy=16;}limits;};
int vk_physical(){return 0;}
void p_vkGetPhysicalDeviceProperties(int,VkPhysicalDeviceProperties*){}
struct Features{bool samplerAnisotropy=true;};
Features vk_features(){return {};}
namespace catherine{
// A second read during creation would store a 16x sampler under the 2x key.
int reads=0;
int requested_anisotropic_filtering(){return 2;}
int requested_anisotropic_filtering_level(){return ++reads==2?16:2;}
}
""" +q.replace('#pragma once','')+r"""
namespace nx::nvn{
void log(const char*,...){}
using VkSampler=int;
""" +part(header,'struct SamplerInfo {','\n};')+r"""};
enum {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO, VK_FILTER_LINEAR, VK_FILTER_NEAREST,
      VK_SAMPLER_MIPMAP_MODE_NEAREST, VK_COMPARE_OP_ALWAYS, VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE,
      VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK, VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK};
int vk_wrap(unsigned x){return x;}
int vk_compare(unsigned x){return x;}
template<size_t N>struct ByteKey{char b[N];bool operator<(const ByteKey& x)const{return std::memcmp(b,x.b,N)<0;}};
namespace native_pools{struct SamplerPlan {VkSamplerCreateInfo values[2];std::array<char,sizeof(SamplerInfo)+1> keys[2]{};SamplerInfo source;};struct{int sampler_uses=0;}census;}
void verify_published_sampler(const native_pools::SamplerPlan&,bool){}
int vk_device(){return 0;}
void p_vkCreateSampler(int,VkSamplerCreateInfo* ci,void*,int* v){*v=int(ci->maxAnisotropy);}
""" +sampler[sampler.index('using SamplerCacheKey'):sampler.index('auto& sampler_cache()')]+r"""
auto& sampler_cache(){static std::map<SamplerCacheKey,VkSampler> cache;return cache;}
""" +sampler[sampler.index('void sampler_quality('):sampler.index('namespace {',sampler.index('VkSampler sampler_for('))]+sampler[sampler.index('VkSampler sampler_for_published('):sampler.index('// ---- pitch-linear')]+r"""
}
int main(){using namespace nx::nvn;native_pools::SamplerPlan plan;
plan.source.min_filter=5;
for(bool published : {false,true}){
    sampler_cache().clear();
    catherine::reads=0;
    auto get=[&](){return published?sampler_for_published(plan,false):sampler_for(plan.source,false);};
    assert(get()==2);
    assert(get()==16);
    assert(get()==2);
    assert(catherine::reads==3 && sampler_cache().size()==2);
}
}
"""
with tempfile.TemporaryDirectory() as tmp:
    for name, source in [('retirement', s), ('filtering', code)]:
        src = Path(tmp) / (name + '.cpp')
        src.write_text(source)
        exe = src.with_suffix('.exe' if os.name=='nt' else '.bin')
        sp.run([os.environ.get('CXX','clang++' if os.name=='nt' else 'g++'),
                '-std=c++20',str(src),'-o',str(exe)],check=True,cwd=tmp)
        env = {k:v for k,v in os.environ.items() if not k.startswith('NX_')}
        sp.run([str(exe)],env=env,check=True,timeout=15)
        print('PASS',name)
