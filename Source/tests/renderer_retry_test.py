"""Inject recoverable Vulkan failures into the compiled renderer source paths."""
from pathlib import Path
import os
import subprocess as sp
import tempfile
from renderer_sources import unit, part

p=unit(190);r=unit(194);images=unit(182);clears=unit(167)
code=r"""
#include <vulkan/vulkan_core.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <array>
#include <set>
#include <map>
#include <tuple>
#include <memory>
#include <cassert>
#define CATHERINE_ERROR(...) ((void)0)
void log(const char*,...){}
VkDevice vk_device(){return nullptr;}
struct GpuImage{
 VkDeviceMemory memory=(VkDeviceMemory)7;VkImage image=(VkImage)1; VkImageView view=(VkImageView)2;
 VkFormat format=VK_FORMAT_R8_UNORM;
 VkImageViewType view_type=VK_IMAGE_VIEW_TYPE_2D;
 VkComponentMapping swizzle{};
 uint32_t levels=4,layers=1,depth=1,usage=0;
 VkImageAspectFlags aspect=VK_IMAGE_ASPECT_COLOR_BIT;
 bool alpha_from_r=false;
};
struct ViewInfo{uint32_t swizzle=0,base_level=1,levels=1,min_layer=0,layers=1,format=0;};
VkFormat view_format(GpuImage& img,uint32_t){return img.format;}
int calls=0,passes=0,frames=0,fail=0;
VkResult p_vkCreateImageView(VkDevice,const VkImageViewCreateInfo* ci,void*,VkImageView* v){
 ++calls;if(calls==1){*v=nullptr;return VK_ERROR_OUT_OF_DEVICE_MEMORY;}
 *v=(VkImageView)3;return VK_SUCCESS;
}
VkResult p_vkCreateRenderPass(VkDevice,const VkRenderPassCreateInfo*,void*,VkRenderPass* v){
 ++passes;if((fail==1&&passes==1)||(fail==3&&passes==2))return VK_ERROR_OUT_OF_DEVICE_MEMORY;
 *v=(VkRenderPass)4;return VK_SUCCESS;
}
VkResult p_vkCreateFramebuffer(VkDevice,const VkFramebufferCreateInfo*,void*,VkFramebuffer* v){
 ++frames;if(fail==2&&frames==1)return VK_ERROR_OUT_OF_DEVICE_MEMORY;
 *v=(VkFramebuffer)5;return VK_SUCCESS;
}
struct Targets {};
bool pending_slots(const Targets&,int* slots) {
    std::fill_n(slots,9,-1);
    slots[0]=0;
    return true;
}
""" +part(clears,'struct Pending {','// begin_rendering')+part(clears,'uint32_t clears_apply(', '// A pending clear')+r"""
void p_vkDestroyImageView(VkDevice,VkImageView,void*){}
void p_vkDestroyFramebuffer(VkDevice,VkFramebuffer,void*){}
""" +part(r,'using PassKey','}  // namespace')+part(r,'bool prepare_render_pass(', 'void render_pass_log(')+part(p,'using SampledKey','// R11G11B10F (0x3f) has no alpha')+part(p,'VkImageView attachment_view(','GpuImage* ensure_contents(')+part(p,'void forget_image_views(', '}  // namespace nx::nvn')+r"""
int destroyed=0,freed=0;
void p_vkDestroyImage(VkDevice,VkImage,void*){++destroyed;}
void p_vkFreeMemory(VkDevice,VkDeviceMemory,void*){++freed;}
void gpu_hung(const char*){abort();}
""" +part(images,'bool check(VkResult','\n}\n')+r"""
}
struct Texture {std::shared_ptr<GpuImage> image;int memory=1;};
std::map<int,std::weak_ptr<GpuImage>> g_live_images;
void sweep_live_images(int){}
namespace native_resources {void invalidate(int){}}
GpuImage* publish(Texture* t){
 int key=1,guest=1;
 auto img=std::make_shared<GpuImage>();
 VkImageViewCreateInfo vi{};
""" +part(images,'    VkImageView view = VK_NULL_HANDLE;','    static uint64_t created')+part(images,'    native_resources::invalidate(guest);\n    t->image = img;', 'bool image_fast_eligible')+r"""
int main() {
    Texture t;
    assert(!publish(&t));
    assert(!t.image && g_live_images.empty() && destroyed==1 && freed==1);
    assert(publish(&t) && t.image->view && g_live_images.size()==1);
    GpuImage img;
    ViewInfo view;
    for (bool attachment : {false,true}) {
        auto get = [&](){return attachment ? attachment_view(img,1,0,img.format) : view_of(img,img.view_type,view);};
        calls=0;
        assert(!get() && g_attachment_views.empty() && g_sampled_views.empty());
        assert(get()==(VkImageView)3 && get()==(VkImageView)3 && calls==2);
        forget_image_views(img);
        assert(get()==(VkImageView)3 && calls==3);
        forget_image_views(img);
    }
    // Fail the main pass, framebuffer, then compatible pass, once apiece.
    for (fail=1;fail<=3;fail++) {
        g_passes.clear();
        g_framebuffers.clear();
        frames=passes=0;
        VkRenderingAttachmentInfo color{};
        color.imageView=img.view;
        VkRenderPassBeginInfo begin{};
        VkClearValue clears[9]{};
        g_pending.on=true;
        g_pending.color[0].color.float32[0]=0.75f;
        auto prepare=[&](){
            VkRenderingAttachmentInfo depth{},stencil{};
            auto bits=clears_apply({},&color,depth,stencil);
            assert(bits==1 && color.loadOp==VK_ATTACHMENT_LOAD_OP_CLEAR);
            return prepare_render_pass(begin,clears,1,&img.format,&color,VK_FORMAT_UNDEFINED,{}, {},{32,32});
        };
        assert(!prepare() && g_framebuffers.empty() && g_pending.on);
        for (auto& entry:g_passes) assert(entry.second);
        assert(prepare() && begin.framebuffer && begin.renderPass);
        assert(prepare() && frames==(fail==2?2:1) && passes==(fail==2?2:3));
        assert(begin.pClearValues[0].color.float32[0]==0.75f);
        clears_commit();
        assert(!g_pending.on);
        forget_framebuffers(img.view);
        assert(g_framebuffers.empty());
    }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'view_retry.cpp'
    src.write_text(code)
    exe=src.with_suffix('.exe' if os.name=='nt' else '.bin')
    compiler=os.environ.get('CXX','clang++' if os.name=='nt' else 'g++')
    includes=['-I'+str(Path(os.environ['VULKAN_SDK'])/'Include')] if os.name=='nt' else []
    sp.run([compiler,*includes,'-std=c++20',str(src),'-o',str(exe)],check=True,cwd=tmp)
    sp.run([str(exe)],check=True,timeout=15)
    print('PASS primary, sampled and attachment views, render passes and framebuffers')
