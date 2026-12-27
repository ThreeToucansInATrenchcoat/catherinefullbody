"""Exercise the selected Vulkan renderer functions with one-shot allocation failures."""
import os
from pathlib import Path
import subprocess as sp
import tempfile
from renderer_sources import unit, units, local, part

# The batch helper is included by the selected draw translation unit.
draw = next(u for u in units if u["id"] == 175)
[batch] = [local(p) for p in draw["dependencies"] if p.endswith("/batch91.inc")]
assert '#include "batch91.inc"' in unit(175)

sets, pipeline, seed, dummy = map(unit, (198, 190, 186, 176))
code = r"""
#define _CRT_SECURE_NO_WARNINGS
#include <vulkan/vulkan_core.h>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <utility>
VkDevice vk_device(){return nullptr;}
int fail, calls, destroyed, freed, updates, binds, allocs;
bool failing(){return ++calls == fail;}
template<class T> VkResult make(T* p){
    if(failing()){ *p=(T)99; return VK_ERROR_OUT_OF_DEVICE_MEMORY; }
    *p=(T)(uintptr_t)calls;
    return VK_SUCCESS;
}
#define CREATE(name) VkResult p_vkCreate##name(VkDevice,const Vk##name##CreateInfo*,void*,Vk##name* p){return make(p);}
CREATE(Image)
CREATE(ImageView)
CREATE(Sampler)
CREATE(DescriptorSetLayout)
CREATE(PipelineLayout)
CREATE(ShaderModule)
VkResult p_vkCreateGraphicsPipelines(VkDevice,VkPipelineCache,int,const VkGraphicsPipelineCreateInfo*,void*,VkPipeline* p){return make(p);}
void p_vkGetImageMemoryRequirements(VkDevice,VkImage i,VkMemoryRequirements*){assert(i);}
unsigned memory_type(unsigned,unsigned){return 0;}
VkResult p_vkAllocateMemory(VkDevice,VkMemoryAllocateInfo*,void*,VkDeviceMemory* p){return make(p);}
VkResult p_vkBindImageMemory(VkDevice,VkImage,VkDeviceMemory,int){return failing()?VK_ERROR_OUT_OF_DEVICE_MEMORY:VK_SUCCESS;}
void p_vkDestroyImage(VkDevice,VkImage,void*){++destroyed;}
void p_vkFreeMemory(VkDevice,VkDeviceMemory,void*){++freed;}
struct GpuImage{ VkImage image{}; VkImageView view{}; VkDeviceMemory memory{}; };
struct ProgramLayout{VkDescriptorSetLayout sets[4]{}; VkPipelineLayout layout{}; bool bytes[4]{}; uint64_t dynamic{};};
const uint32_t kSeedVertex[]={0}, kSeedFragment[]={0};
struct DescriptorValue{};
constexpr int kSlowEmptySets=0;
bool draw_slow(int){return false;}
VkDescriptorSet descriptor_set(VkDescriptorSetLayout){return ++allocs==2?nullptr:(VkDescriptorSet)(uintptr_t)allocs;}
void bind_descriptor_values(const auto&...){assert(false);}
void bind_descriptor_bytes(const auto&...){assert(false);}
void descriptor_bytes_legacy_bind(VkCommandBuffer){}
unsigned g_sets_skipped;
void p_vkUpdateDescriptorSets(VkDevice,unsigned n,VkWriteDescriptorSet* w,int,const VkCopyDescriptorSet*){
    while(n--){assert(w[n].dstSet);++updates;}
}
void p_vkCmdBindDescriptorSets(VkCommandBuffer,VkPipelineBindPoint,VkPipelineLayout,unsigned,unsigned n,VkDescriptorSet* s,unsigned,uint32_t*){
    while(n--){assert(s[n]);++binds;}
}
""" + part(dummy,'bool create_dummy_image(', 'bool dummy_ready(') + part(
    pipeline,'VkDescriptorSetLayout set_layout(', 'const DescriptorByteLayout* byte_layout('
) + part(pipeline,'static bool create_program_layout(', 'const ProgramLayout& program_layout(') + part(
    seed,'struct SeedResources', '}  // namespace'
) + part(sets,'struct SetWrite {','#include "nvn_uniform_extents.inc"') + part(
    sets,'bool bind_sets(', '// Texture bindings of a program'
) + r"""
struct DescriptorBinding{unsigned set,binding,count;};
struct ShaderInfo{struct {std::vector<DescriptorBinding> bindings;} refl;};
namespace fast89 {
struct Template{
    ProgramLayout* layout;
    VkDescriptorSet sets[4]{};
    struct {DescriptorBinding destination;} matrix_recipe{};
    std::vector<const ShaderInfo*> shaders;
};
}
namespace replay::materials {
bool mode(){return false;}
struct Plan {std::vector<DescriptorBinding> set0_copies;};
Plan plan(const auto&,const auto&){return {};}
}
VkDescriptorSet frame_descriptor_set(VkDescriptorSetLayout l){return descriptor_set(l);}
""" + part(batch.read_text(),'bool bind_legacy(', 'void flush(') + r"""
int main(int argc,char** argv){
    fail=std::atoi(argv[1]);
    const auto& first=resources();
    if(fail<=5) assert(!first.vertex || !first.fragment);
    const auto& ready=resources();
    assert(ready.vertex && ready.fragment && ready.sampler && ready.descriptors && ready.layout);
    auto get=[](){return seed_pipeline(VK_FORMAT_R8_UNORM,VK_SAMPLE_COUNT_4_BIT,resources());};
    if(fail==6) assert(!get());
    auto result=get();
    assert(result && get()==result && calls==7);

    for(int i=1;i<=4;++i){
        calls=freed=destroyed=0;fail=i;
        GpuImage target;
        assert(!create_dummy_image(target,{},{}));
        assert(!target.image && !target.memory && !target.view);
        assert(destroyed==(i>=2) && freed==(i>=3));
        assert(create_dummy_image(target,{},{}) && target.image && target.memory && target.view);
    }
    ProgramLayout pl;
    fail=1;calls=0;
    std::vector<VkDescriptorSetLayoutBinding> bindings(1);
    assert(!set_layout(bindings,false));
    assert(!create_program_layout(pl) && calls==1);
    for(auto& s:pl.sets)s=set_layout(bindings,false);
    assert(calls==2);
    fail=3;
    assert(!create_program_layout(pl) && !pl.layout);
    assert(create_program_layout(pl) && calls==4);

    if (!set_cache_on()) {
        auto& d=g_sets;
        const auto& layout=pl;
        const bool every_set=false;
""" + part(sets, '    const bool cached = layout.bytes[0] || set_cache_on();', '    auto& writes = d.writes;') + r"""
        assert(set_of(0) && !set_of(2) && d.failed);
        assert(!bind_sets(nullptr,VK_PIPELINE_BIND_POINT_GRAPHICS,pl) && !updates && !binds);
        return 0;
    }
    auto bind=[&](){
        g_sets=Descriptors{};
        g_sets.writes.resize(2);
        g_sets.set_index={0,2};
        g_sets.writes[1].dstBinding=1;
        return bind_sets(nullptr,VK_PIPELINE_BIND_POINT_GRAPHICS,pl);
    };
    assert(!bind() && updates==1 && binds==0);
    assert(bind() && updates==2 && binds==2 && allocs==3);
    assert(bind() && updates==2 && binds==4 && allocs==3);
    g_sets.failed=true;
    assert(!bind_sets(nullptr,VK_PIPELINE_BIND_POINT_COMPUTE,pl) && binds==4);
    fast89::Template t{&pl};
    t.sets[0]=(VkDescriptorSet)1;
    allocs=1;
    assert(!bind_legacy(nullptr,t,{}) && binds==4 && updates==2);
    assert(bind_legacy(nullptr,t,{}) && binds==5 && updates==3);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'allocation_retry.cpp'
    src.write_text(code)
    exe=src.with_suffix('.exe' if os.name=='nt' else '.bin')
    compiler=os.environ.get('CXX','clang++' if os.name=='nt' else 'g++')
    includes=['-I'+str(Path(os.environ['VULKAN_SDK'])/'Include')] if os.name=='nt' else []
    sp.run([compiler,*includes,'-std=c++20',str(src),'-o',str(exe)],check=True,cwd=tmp)
    for fail in range(1,7):
        sp.run([str(exe),str(fail)],check=True,timeout=15,env={**os.environ,'NX_SET_CACHE':'1'})
    sp.run([str(exe),'1'],check=True,timeout=15,env={**os.environ,'NX_SET_CACHE':'0'})
    print('PASS descriptor reuse, layout retries, dummy cleanup and MSAA retries')
