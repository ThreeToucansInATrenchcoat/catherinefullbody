#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <immintrin.h>
using VkCommandBuffer=uint64_t;
using PFN_vkCmdSetStencilReference=void(*)(VkCommandBuffer,uint32_t,uint32_t);
constexpr uint32_t VK_STENCIL_FACE_FRONT_BIT=1,VK_STENCIL_FACE_BACK_BIT=2,VK_STENCIL_FACE_FRONT_AND_BACK=3;
struct Features {bool depthBiasClamp=false;}features;
const Features&vk_features(){return features;}float equal_slack_units(){return 4.f;}
struct Driver {uint32_t stencil[6]{};float bias[3]{};uint64_t stencil_calls=0,depth_calls=0;}*driver;
static void set(unsigned kind,uint32_t faces,uint32_t value){for(unsigned f=0;f<2;++f)if(faces&(1u<<f))driver->stencil[kind*2+f]=value;++driver->stencil_calls;}
void reference_set(VkCommandBuffer,uint32_t f,uint32_t v){set(0,f,v);}void compare_set(VkCommandBuffer,uint32_t f,uint32_t v){set(1,f,v);}void write_set(VkCommandBuffer,uint32_t f,uint32_t v){set(2,f,v);}
void depth_set(VkCommandBuffer,float units,float clamp,float factor){driver->bias[0]=units;driver->bias[1]=clamp;driver->bias[2]=factor;++driver->depth_calls;}
auto p_vkCmdSetStencilReference=reference_set;auto p_vkCmdSetStencilCompareMask=compare_set;auto p_vkCmdSetStencilWriteMask=write_set;auto p_vkCmdSetDepthBias=depth_set;
#include "stencil_dynamic_reference.inc"
#include "stencil_dynamic_candidate.inc"
#include "stencil_dynamic_mask.inc"
static uint64_t seed=129333;uint32_t random32(){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return uint32_t(seed);}
int main(){
 Driver expected[3]{},actual[3]{};uint32_t previous[3][10]{};bool valid[3]{};unsigned calls=0;
 for(unsigned n=0;n<100000;++n){unsigned cb=n%17?0:random32()%3;uint32_t state[10];memcpy(state,previous[cb],sizeof state);
  if(n%7==0)for(unsigned k=0;k<10;++k)state[k]=random32();else state[random32()%10]=random32();
  if(n%13==0){valid[cb]=false;features.depthBiasClamp=(n/13)&1;}
  // An external rendering helper sets all states and invalidates the draw cache.
  if(n%43==0){uint32_t outside[10];for(auto&v:outside)v=random32();unsigned csr=0x1f80;_mm_setcsr(csr);driver=&expected[cb];reference::raster_dynamic_values(cb,outside);_mm_setcsr(csr);driver=&actual[cb];candidate::raster_dynamic_values_masked(cb,outside,7);valid[cb]=false;}
  const bool all=!valid[cb];valid[cb]=true;const bool changed=all||memcmp(previous[cb],state,sizeof state);
  if(changed){const uint32_t mask=caller_mask(all,previous[cb],state);
   const unsigned csr=0x1f80|((n%4)<<13)|(n%2?0x8040:0);_mm_setcsr(csr);driver=&expected[cb];reference::raster_dynamic_values(cb,state);const auto status=_mm_getcsr();_mm_setcsr(csr);driver=&actual[cb];candidate::raster_dynamic_values_masked(cb,state,mask);
   if(memcmp(expected[cb].stencil,actual[cb].stencil,sizeof actual[cb].stencil)||memcmp(expected[cb].bias,actual[cb].bias,sizeof actual[cb].bias)||expected[cb].depth_calls!=actual[cb].depth_calls||_mm_getcsr()!=status){printf("FAIL %u cb%u mask%u csr%x/%x\n",n,cb,mask,status,_mm_getcsr());abort();}memcpy(previous[cb],state,sizeof state);++calls;
  }
 }
 uint64_t old_calls=0,new_calls=0;for(unsigned cb=0;cb<3;++cb){old_calls+=expected[cb].stencil_calls;new_calls+=actual[cb].stencil_calls;}
 printf("PASS %u raster transitions, command buffers, resets, external setters, face masks, arbitrary float payloads and FP states; stencil calls %llu -> %llu\n",calls,(unsigned long long)old_calls,(unsigned long long)new_calls);
}
