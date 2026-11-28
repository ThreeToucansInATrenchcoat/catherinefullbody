#include <vulkan/vulkan.h>
#include "native_skin_pipeline.h"
#include "native_morph_pipeline.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>
#include <immintrin.h>

void check(VkResult result,const char* operation) {
    if(result!=VK_SUCCESS){std::fprintf(stderr,"%s failed: %d\n",operation,int(result));std::exit(2);}
}
float f(uint32_t word){return std::bit_cast<float>(word);}
uint32_t bits(float value){return std::bit_cast<uint32_t>(value);}
int main(){
    _mm_setcsr((_mm_getcsr()&~_MM_ROUND_MASK)|_MM_ROUND_NEAREST|_MM_MASK_MASK|_MM_FLUSH_ZERO_ON|_MM_DENORMALS_ZERO_ON);
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};app.pApplicationName="Native morph kernel validation";app.apiVersion=VK_API_VERSION_1_2;
    VkInstanceCreateInfo ii{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};ii.pApplicationInfo=&app;VkInstance instance{};check(vkCreateInstance(&ii,nullptr,&instance),"create instance");
    uint32_t count=0;check(vkEnumeratePhysicalDevices(instance,&count,nullptr),"enumerate GPUs");std::vector<VkPhysicalDevice> devices(count);check(vkEnumeratePhysicalDevices(instance,&count,devices.data()),"enumerate GPUs");
    VkPhysicalDevice physical=VK_NULL_HANDLE;VkPhysicalDeviceProperties props{};
    for(auto d:devices){VkPhysicalDeviceProperties p{};vkGetPhysicalDeviceProperties(d,&p);if(p.deviceType==VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU){physical=d;props=p;break;}}
    if(!physical)return 3;if(!experimental_skin::supported(physical)){std::fprintf(stderr,"Required FP32 float controls unavailable\n");return 3;}std::printf("Validating on %s\n",props.deviceName);
    uint32_t families=0;vkGetPhysicalDeviceQueueFamilyProperties(physical,&families,nullptr);std::vector<VkQueueFamilyProperties> queues(families);vkGetPhysicalDeviceQueueFamilyProperties(physical,&families,queues.data());
    uint32_t family=0;while(family<families&&!(queues[family].queueFlags&VK_QUEUE_COMPUTE_BIT))++family;if(family==families)return 3;
    float priority=1;VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};qi.queueFamilyIndex=family;qi.queueCount=1;qi.pQueuePriorities=&priority;
    VkPhysicalDeviceBufferDeviceAddressFeatures bda{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES};bda.bufferDeviceAddress=VK_TRUE;
    VkPhysicalDeviceFeatures features{};features.shaderInt64=VK_TRUE;
    VkDeviceCreateInfo di{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};di.pNext=&bda;di.queueCreateInfoCount=1;di.pQueueCreateInfos=&qi;di.pEnabledFeatures=&features;
    VkDevice device{};check(vkCreateDevice(physical,&di,nullptr,&device),"create device");VkQueue queue{};vkGetDeviceQueue(device,family,0,&queue);
    constexpr size_t bytes=4u<<20;VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=bytes;bi.usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;VkBuffer buffer{};check(vkCreateBuffer(device,&bi,nullptr,&buffer),"create buffer");
    VkMemoryRequirements req{};vkGetBufferMemoryRequirements(device,buffer,&req);VkPhysicalDeviceMemoryProperties memory{};vkGetPhysicalDeviceMemoryProperties(physical,&memory);
    uint32_t type=0;while(type<memory.memoryTypeCount&&(!(req.memoryTypeBits&(1u<<type))||(memory.memoryTypes[type].propertyFlags&(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))!=(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)))++type;if(type==memory.memoryTypeCount)return 3;
    VkMemoryAllocateFlagsInfo flags{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};flags.flags=VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.pNext=&flags;ai.allocationSize=req.size;ai.memoryTypeIndex=type;VkDeviceMemory allocation{};check(vkAllocateMemory(device,&ai,nullptr,&allocation),"allocate memory");check(vkBindBufferMemory(device,buffer,allocation,0),"bind memory");void* mapped{};check(vkMapMemory(device,allocation,0,bytes,0,&mapped),"map memory");
    VkBufferDeviceAddressInfo address_info{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};address_info.buffer=buffer;VkDeviceAddress address=vkGetBufferDeviceAddress(device,&address_info);if(!address)return 3;
    auto* source=static_cast<uint32_t*>(mapped);auto* palette=source+(1u<<18);auto* destination=source+(1u<<19);auto* preserved=source+(3u<<18);
    experimental_morph::Pipeline pipeline;if(!pipeline.create(device))return 4;
    VkCommandPoolCreateInfo pi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};pi.queueFamilyIndex=family;pi.flags=VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;VkCommandPool pool{};check(vkCreateCommandPool(device,&pi,nullptr,&pool),"create pool");
    VkCommandBufferAllocateInfo ci{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};ci.commandPool=pool;ci.level=VK_COMMAND_BUFFER_LEVEL_PRIMARY;ci.commandBufferCount=1;VkCommandBuffer cb{};check(vkAllocateCommandBuffers(device,&ci,&cb),"allocate CB");
    VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};VkFence fence{};check(vkCreateFence(device,&fi,nullptr,&fence),"create fence");

    std::mt19937 rng(0x4D4F5250);
    auto random_float=[&](float scale){return bits((float(int(rng()%20001)-10000)/10000.f)*scale);};
    constexpr uint32_t edge[]={0u,0x80000000u,1u,0x80000001u,0x007fffffu,0x807fffffu,
        0x00800000u,0x80800000u,0x01000000u,0x3f000000u,0xbf000000u,0x3f800000u,0x4e800000u,0xce800000u};
    constexpr uint32_t weights[]={0u,0x80000000u,0x3f800000u,0xbf800000u,0x3e800000u,1u,0x00800000u,0x47000000u};
    unsigned cases=0;uint64_t vertices=0,words=0;
    for(unsigned iteration=0;iteration<16;++iteration)for(bool separate:{false,true})
    for(unsigned output_words:{8u,16u})for(unsigned n:{0u,1u,2u,63u,64u,65u,513u,4096u}) {
        const unsigned offset=iteration%4,total_words=n*output_words+128;
        for(unsigned k=0;k<n*4+4;++k){source[k]=random_float(10000.f);palette[k]=random_float(10000.f);}
        for(unsigned k=0;k<total_words;++k)destination[k]=rng();
        for(unsigned i=0;i<n;++i)for(unsigned lane=0;lane<3;++lane)
            destination[offset+i*output_words+lane]=random_float(10000.f);
        if(iteration>=8)for(unsigned i=0;i<n;++i)for(unsigned lane=0;lane<3;++lane) {
            source[offset+i*4+lane]=edge[(i+lane*5+iteration)%std::size(edge)];
            palette[offset+i*4+lane]=edge[(i*3+lane+iteration)%std::size(edge)];
            destination[offset+i*output_words+lane]=edge[(i*7+lane+iteration)%std::size(edge)];
        }
        // Ignored source/base W contains arbitrary payloads, including NaNs.
        for(unsigned i=0;i<n;++i){source[offset+i*4+3]=rng();palette[offset+i*4+3]=rng();}
        const uint32_t weight=weights[iteration%std::size(weights)];
        std::vector<uint32_t> expected(destination,destination+total_words);
        for(unsigned i=0;i<n;++i)for(unsigned lane=0;lane<3;++lane) {
            const auto initial=separate?palette[offset+i*4+lane]:expected[offset+i*output_words+lane];
            expected[offset+i*output_words+lane]=bits(std::fma(f(source[offset+i*4+lane]),f(weight),f(initial)));
        }
        check(vkResetCommandBuffer(cb,0),"reset CB");
        VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        begin.flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;check(vkBeginCommandBuffer(cb,&begin),"begin CB");
        const VkDeviceAddress adjust=uint64_t(offset)*4;
        experimental_morph::Parameters parameters{address+adjust,
            address+(separate?(1u<<20):(2u<<20))+adjust,address+(2u<<20)+adjust,
            n,output_words,separate?4u:output_words,weight};
        pipeline.record(cb,parameters);
        VkMemoryBarrier barrier{VK_STRUCTURE_TYPE_MEMORY_BARRIER};
        barrier.srcAccessMask=VK_ACCESS_SHADER_WRITE_BIT;barrier.dstAccessMask=VK_ACCESS_HOST_READ_BIT;
        vkCmdPipelineBarrier(cb,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,VK_PIPELINE_STAGE_HOST_BIT,0,1,&barrier,0,nullptr,0,nullptr);
        check(vkEndCommandBuffer(cb),"end CB");check(vkResetFences(device,1,&fence),"reset fence");
        VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};submit.commandBufferCount=1;submit.pCommandBuffers=&cb;
        check(vkQueueSubmit(queue,1,&submit,fence),"submit");
        check(vkWaitForFences(device,1,&fence,VK_TRUE,5000000000ull),"wait fence");
        for(unsigned k=0;k<total_words;++k)if(destination[k]!=expected[k]) {
            std::fprintf(stderr,"Morph mismatch case %u separate %d stride %u count %u word %u expected %08x actual %08x weight %08x\n",
                cases,separate,output_words*4,n,k,expected[k],destination[k],weight);return 5;
        }
        ++cases;vertices+=n;words+=total_words;
    }
    std::printf("PASS %u native GPU morph cases, %llu vertices, %llu exact output/padding words\n",
        cases,(unsigned long long)vertices,(unsigned long long)words);
    check(vkDeviceWaitIdle(device),"idle");vkDestroyFence(device,fence,nullptr);vkDestroyCommandPool(device,pool,nullptr);pipeline.destroy(device);vkUnmapMemory(device,allocation);vkDestroyBuffer(device,buffer,nullptr);vkFreeMemory(device,allocation,nullptr);vkDestroyDevice(device,nullptr);vkDestroyInstance(instance,nullptr);
}
