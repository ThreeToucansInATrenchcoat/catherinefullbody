#include <vulkan/vulkan.h>
#include <cstdint>
#include <cstdlib>
namespace nx::nvn {
struct Texture {
    unsigned target=1,depth=1,levels=1,samples=1,stride=0,format=0,width=640,height=360;
};
struct GpuImage {unsigned width=0,height=0,effect_base_width=0,effect_base_height=0;};
inline uint32_t format_aspect(uint32_t format) {return format;}
}
#include "screen_effect_quality.h"
#include <cassert>
#include <cstring>
extern "C" unsigned catherine_resolution_applied_width() {return 3840;}
extern "C" unsigned catherine_resolution_applied_height() {return 2160;}
static unsigned dof_scale=100;
extern "C" unsigned catherine_depth_of_field_scale() {return dof_scale;}

int main() {
    using namespace nx::nvn;
    namespace q=screen_effect_quality;
    q::begin_submit();
    Texture target;
    assert(q::candidate(target));
    assert(q::extent(target).width==1920 && q::extent(target).height==1080);
    assert(q::extent(target,true).width==3840 && q::extent(target,true).height==2160);
    dof_scale=50;q::begin_submit();assert(q::extent(target,true).width==1920 && q::extent(target,true).height==1080);
    dof_scale=25;q::begin_submit();assert(q::extent(target,true).width==960 && q::extent(target,true).height==540);
    // Auto follows the applied internal height, including live resizes.
    dof_scale=0;q::begin_submit();
    for(const auto height:{720u,1080u,1440u,2160u,4320u}) {
        q::render_height=height;q::render_width=height*16/9;
        const auto expected=height>=1440 ? height : height/2;
        assert(q::extent(target,true).height==expected);
        assert(q::extent(target,true).width==(height>=1440 ? q::render_width : q::render_width/2));
    }
    q::render_width=3840;q::render_height=2160;
    dof_scale=50;q::begin_submit();assert(q::extent(target,true).height==1080);
    dof_scale=100;q::begin_submit();assert(q::extent(target,true).height==2160);
    dof_scale=100;
    target.width=320;target.height=180;
    assert(q::extent(target).width==960 && q::extent(target).height==540);
    target.width=512;target.height=512;assert(!q::candidate(target));
    target.width=640;target.height=360;target.stride=2560;assert(!q::candidate(target));
    target.stride=0;target.format=1;assert(!q::candidate(target));
    target.format=0;target.levels=2;assert(!q::candidate(target));
    target.levels=1;
    q::render_width=1920;q::render_height=1080;
    assert(q::extent(target).width==960 && q::extent(target).height==540);
    GpuImage image{960,540,640,360};
    VkViewport viewport{0,360,640,-360,0,1};
    VkRect2D scissor{{1,1},{3,3}};
    q::raster(image,viewport,scissor,true,true);
    assert(viewport.y==540 && viewport.width==960 && viewport.height==-540);
    assert(scissor.offset.x==2 && scissor.offset.y==2 && scissor.extent.width==4 && scissor.extent.height==4);
    int32_t region[]{1,1,0,3,3,1};q::rectangle(image,region);
    assert(region[0]==2 && region[1]==2 && region[3]==4 && region[4]==4);
    GpuImage destination{960,540,640,360};
    VkImageCopy copy{};copy.extent={640,360,1};
    VkImageBlit blit{};blit.srcOffsets[1]=blit.dstOffsets[1]={640,360,1};
    bool direct=true;q::transfer(image,destination,copy,blit,direct);
    assert(direct && copy.extent.width==960 && copy.extent.height==540);
    assert(blit.srcOffsets[1].x==960 && blit.dstOffsets[1].y==540);
    q::render_width=5040;q::render_height=2160;
    assert(q::extent(target).width==2520 && q::extent(target).height==1080);
    q::render_width=1280;q::render_height=720;
    assert(q::extent(target).width==640 && q::extent(target).height==360);
    GpuImage native{640,360,640,360};assert(!q::scaled(native));
    VkViewport original{0,360,640,-360,0,1};viewport=original;
    q::raster(native,viewport,scissor,true,false);assert(!std::memcmp(&original,&viewport,sizeof original));
}
