#pragma once
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "native_skin_reference.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// The renderer owns serialization, the Vulkan dispatch macro and Pipeline.
// Probe buffers/commands are separate from game submissions and are compared
// before any tested game dispatch is recorded. No healthy run writes a file.
namespace skin_health {
inline std::filesystem::path cache_path() {
#ifdef _WIN32
    wchar_t path[32768];auto n=GetEnvironmentVariableW(L"RECOMPLAUNCHER_DATA",path,32768);
    if(n&&n<32768)return std::filesystem::path(path)/L"catherine-skinning.cache";
    n=GetModuleFileNameW(nullptr,path,32768);
    if(n&&n<32768)return std::filesystem::path(path).parent_path()/L"catherine-skinning.cache";
#else
    if(const char* data=std::getenv("RECOMPLAUNCHER_DATA"))return std::filesystem::path(data)/"catherine-skinning.cache";
    char path[4096];auto n=readlink("/proc/self/exe",path,sizeof(path)-1);
    if(n>0){path[n]=0;return std::filesystem::path(path).parent_path()/"catherine-skinning.cache";}
#endif
    return {};
}
inline bool read_failure(const std::filesystem::path& path,const std::string& key,std::string& reason) {
    std::ifstream file(path);std::string saved;
    return bool(std::getline(file,saved)&&saved==key&&std::getline(file,reason)&&!reason.empty()&&reason.size()<2048);
}
inline bool write_failure(const std::filesystem::path& path,const std::string& key,const std::string& reason) {
    if(path.empty())return false;
    auto temp=path;temp+=".tmp";
    {std::ofstream file(temp,std::ios::trunc);if(!file)return false;file<<key<<'\n'<<reason<<'\n';file.close();if(!file)return false;}
#ifdef _WIN32
    return MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
    std::error_code error;std::filesystem::rename(temp,path,error);return !error;
#endif
}
inline std::string identity(VkPhysicalDevice physical,const char* build) {
    VkPhysicalDeviceIDProperties id{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES};
    VkPhysicalDeviceProperties2 props{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};props.pNext=&id;
    EXP_VK(vkGetPhysicalDeviceProperties2)(physical,&props);
    uint64_t hash=14695981039346656037ull;
    auto append=[&](const void* bytes,size_t size){auto* p=static_cast<const uint8_t*>(bytes);for(size_t i=0;i<size;++i)hash=(hash^p[i])*1099511628211ull;};
    append(id.deviceUUID,sizeof id.deviceUUID);append(id.driverUUID,sizeof id.driverUUID);
    append(&props.properties.vendorID,4);append(&props.properties.deviceID,4);append(&props.properties.driverVersion,4);
    append(props.properties.pipelineCacheUUID,sizeof props.properties.pipelineCacheUUID);
    append(native_skin_regular,sizeof native_skin_regular);append(native_skin_tangent,sizeof native_skin_tangent);
    append(native_skin_seeded_regular,sizeof native_skin_seeded_regular);append(native_skin_seeded_tangent,sizeof native_skin_seeded_tangent);
    append(build,std::strlen(build));char text[64];std::snprintf(text,sizeof text,"skin-health-v1-%016llx",(unsigned long long)hash);return text;
}
struct Monitor {
    experimental_skin::Pipeline pipeline;
    std::atomic<bool> failed{false};
    bool initialized=false,ready=false;
    VkDevice device{};VkPhysicalDevice physical{};VkQueue queue{};uint32_t family=0;
    std::filesystem::path path;std::string key,reason;
    void (*report)(const char*,bool)=nullptr;
    uint64_t startup_checks=0,live_checks=0;
    unsigned live_remaining[4]{2,2,2,2};
    bool fail(const std::string& message,bool unusable=false,bool remember=true) {
        if(!failed.exchange(true)) {
            reason=message;
            bool saved=!remember||write_failure(path,key,message);
            auto text=message+(saved?"":"; could not save the GPU/driver failure cache");
            if(report)report(text.c_str(),unusable);
        }
        return false;
    }
    bool vk_ok(VkResult result,const char* operation) {
        if(result==VK_SUCCESS)return true;
        char text[256];std::snprintf(text,sizeof text,"%s failed (VkResult %d)",operation,int(result));
        return fail(text,result==VK_ERROR_DEVICE_LOST||result==VK_TIMEOUT);
    }
    bool probe(const uint32_t* source,const uint32_t* palette,const uint32_t* prior,uint32_t count,
               uint32_t matrices,bool tangent,bool seeded,const char* label) {
        if(failed.load())return false;
        const size_t source_bytes=size_t(count)*(tangent?80:64),palette_bytes=size_t(matrices)*64;
        const size_t output_bytes=size_t(count)*(tangent?48:32),preserved_bytes=size_t(count)*(tangent?8:4);
        auto align=[](size_t n){return (n+255)&~size_t(255);};
        const size_t palette_at=align(source_bytes),output_at=align(palette_at+palette_bytes);
        const size_t preserved_at=align(output_at+output_bytes+256),bytes=align(preserved_at+preserved_bytes);
        VkBuffer buffer{};VkDeviceMemory memory{};void* mapped=nullptr;VkCommandPool pool{};VkFence fence{};
        // Never release resources while a failed fence may still be in flight.
        // The renderer report terminates on device loss/timeout, after caching it.
        auto cleanup=[&]{
            if(fence)EXP_VK(vkDestroyFence)(device,fence,nullptr);
            if(pool)EXP_VK(vkDestroyCommandPool)(device,pool,nullptr);
            if(mapped)EXP_VK(vkUnmapMemory)(device,memory);
            if(buffer)EXP_VK(vkDestroyBuffer)(device,buffer,nullptr);
            if(memory)EXP_VK(vkFreeMemory)(device,memory,nullptr);
        };
        auto checked=[&](VkResult r,const char* op){if(vk_ok(r,op))return true;cleanup();return false;};
        VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=bytes;
        bi.usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
        if(!checked(EXP_VK(vkCreateBuffer)(device,&bi,nullptr,&buffer),"skinning test buffer"))return false;
        VkMemoryRequirements requirements{};EXP_VK(vkGetBufferMemoryRequirements)(device,buffer,&requirements);
        VkPhysicalDeviceMemoryProperties types{};EXP_VK(vkGetPhysicalDeviceMemoryProperties)(physical,&types);
        uint32_t type=0;
        for(;type<types.memoryTypeCount;++type)if((requirements.memoryTypeBits&(1u<<type))&&
            (types.memoryTypes[type].propertyFlags&VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT))break;
        if(type==types.memoryTypeCount){cleanup();return fail("skinning test has no host-visible buffer memory");}
        const bool coherent=(types.memoryTypes[type].propertyFlags&VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)!=0;
        VkMemoryAllocateFlagsInfo flags{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};flags.flags=VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.pNext=&flags;ai.allocationSize=requirements.size;ai.memoryTypeIndex=type;
        if(!checked(EXP_VK(vkAllocateMemory)(device,&ai,nullptr,&memory),"skinning test memory"))return false;
        if(!checked(EXP_VK(vkBindBufferMemory)(device,buffer,memory,0),"skinning test bind memory"))return false;
        if(!checked(EXP_VK(vkMapMemory)(device,memory,0,VK_WHOLE_SIZE,0,&mapped),"skinning test map memory"))return false;
        auto* data=static_cast<uint8_t*>(mapped);std::memcpy(data,source,source_bytes);std::memcpy(data+palette_at,palette,palette_bytes);
        auto* output=reinterpret_cast<uint32_t*>(data+output_at);auto* preserved=reinterpret_cast<uint32_t*>(data+preserved_at);
        std::memcpy(output,prior,output_bytes);std::memset(data+output_at+output_bytes,0xa5,256);
        for(uint32_t i=0;i<count;++i){preserved[uint64_t(i)*(tangent?2:1)]=prior[uint64_t(i)*(tangent?12:8)+7];if(tangent)preserved[uint64_t(i)*2+1]=prior[uint64_t(i)*12+11];}
        std::vector<uint32_t> expected(output,output+(output_bytes+256)/4);
        skin_reference::run(source,palette,expected.data(),count,tangent);
        VkMappedMemoryRange range{VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE};range.memory=memory;range.size=VK_WHOLE_SIZE;
        if(!coherent&&!checked(EXP_VK(vkFlushMappedMemoryRanges)(device,1,&range),"skinning test flush memory"))return false;
        VkBufferDeviceAddressInfo address_info{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};address_info.buffer=buffer;
        auto address=EXP_VK(vkGetBufferDeviceAddress)(device,&address_info);
        if(!address){cleanup();return fail("skinning test buffer device address is zero");}
        VkCommandPoolCreateInfo pi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};pi.queueFamilyIndex=family;
        if(!checked(EXP_VK(vkCreateCommandPool)(device,&pi,nullptr,&pool),"skinning test command pool"))return false;
        VkCommandBufferAllocateInfo ci{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};ci.commandPool=pool;ci.level=VK_COMMAND_BUFFER_LEVEL_PRIMARY;ci.commandBufferCount=1;VkCommandBuffer cb{};
        if(!checked(EXP_VK(vkAllocateCommandBuffers)(device,&ci,&cb),"skinning test command buffer"))return false;
        VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        if(!checked(EXP_VK(vkCreateFence)(device,&fi,nullptr,&fence),"skinning test fence"))return false;
        VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};begin.flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        if(!checked(EXP_VK(vkBeginCommandBuffer)(cb,&begin),"skinning test begin"))return false;
        pipeline.record(cb,{address,address+palette_at,address+output_at,seeded?0:address+preserved_at,count,matrices},tangent,true,seeded);
        VkMemoryBarrier barrier{VK_STRUCTURE_TYPE_MEMORY_BARRIER};barrier.srcAccessMask=VK_ACCESS_SHADER_WRITE_BIT;barrier.dstAccessMask=VK_ACCESS_HOST_READ_BIT;
        EXP_VK(vkCmdPipelineBarrier)(cb,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,VK_PIPELINE_STAGE_HOST_BIT,0,1,&barrier,0,nullptr,0,nullptr);
        if(!checked(EXP_VK(vkEndCommandBuffer)(cb),"skinning test end"))return false;
        VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};submit.commandBufferCount=1;submit.pCommandBuffers=&cb;
        if(!checked(EXP_VK(vkQueueSubmit)(queue,1,&submit,fence),"skinning test submit"))return false;
        // A timed-out submission must not be destroyed or reused in this process.
        VkResult waited=EXP_VK(vkWaitForFences)(device,1,&fence,VK_TRUE,2000000000ull);
        if(waited!=VK_SUCCESS){vk_ok(waited,"skinning test wait");return false;}
        if(!coherent&&!checked(EXP_VK(vkInvalidateMappedMemoryRanges)(device,1,&range),"skinning test invalidate memory"))return false;
        const char* inject=std::getenv("CATHERINE_TEST_SKIN_FAILURE");
        if(inject&&((!std::strcmp(inject,"startup")&&!std::strcmp(label,"startup"))||(!std::strcmp(inject,"live")&&std::strcmp(label,"startup"))))output[0]^=1;
        for(size_t i=0;i<expected.size();++i)if(output[i]!=expected[i]) {
            char text[384];std::snprintf(text,sizeof text,"%s skinning test mismatch: %s%s, vertex %llu word %llu, CPU %08x GPU %08x",label,seeded?"seeded ":"",tangent?"tangent":"regular",(unsigned long long)(i/(tangent?12:8)),(unsigned long long)(i%(tangent?12:8)),expected[i],output[i]);
            cleanup();return fail(text);
        }
        cleanup();return true;
    }
    void initialize(VkPhysicalDevice p,VkDevice d,VkQueue q,uint32_t f,bool int64,bool bda,const char* build,void (*logger)(const char*,bool)) {
        if(initialized)return;
        initialized=true;physical=p;device=d;queue=q;family=f;report=logger;path=cache_path();key=identity(p,build);
        std::string previous;
        if(read_failure(path,key,previous)){fail("previous GPU/driver test failed: "+previous,false,false);return;}
        if(!int64||!bda){fail(!int64?"required shaderInt64 feature unavailable":"required buffer device addressing unavailable");return;}
        if(!experimental_skin::supported(p)){fail("required FP32 signed-zero/NaN preservation or nearest-even rounding unavailable");return;}
        if(!pipeline.create(d)) {vk_ok(pipeline.last_result,"skinning pipeline creation");return;}
        // Exercise all four production kernels, a partial workgroup, multi-bone
        // FMA arithmetic, signed zero, subnormals, payload preservation and tails.
        for(bool tangent:{false,true})for(bool seeded:{false,true})for(unsigned edge=0;edge<3;++edge) {
            constexpr uint32_t count=65,matrices=7;const unsigned in=tangent?20:16,out=tangent?12:8,at=tangent?12:8;
            std::vector<uint32_t> source(count*in),palette(matrices*16),prior(count*out);
            uint32_t rng=0x6a7e2026u;
            auto random=[&]{rng=rng*1664525u+1013904223u;return rng;};
            auto number=[&]{return skin_reference::bits(float(int(random()%2001)-1000)/37.f);};
            constexpr uint32_t edges[]={0,0x80000000,1,0x80000001,0x00800000,0x80800000,0x01000000,0x3f000000,0xbf000000,0x3f800000};
            for(auto& v:palette)v=number();for(auto& v:prior)v=random();
            for(uint32_t i=0;i<count;++i){auto* v=source.data()+i*in;for(unsigned k=0;k<at+4;++k)v[k]=edge==1?edges[(i+k)%10]:number();v[3]=0x3f800000u;for(unsigned k=0;k<4;++k)v[at+4+k]=random()%matrices;
                if(edge==2&&i%3==0){unsigned k=tangent?8:0;v[k]=v[k+1]=v[k+2]=0xffc00000u;}}
            if(edge==1)for(size_t k=0;k<palette.size();++k)palette[k]=edges[(k+3)%10];
            if(!probe(source.data(),palette.data(),prior.data(),count,matrices,tangent,seeded,"startup"))return;
            ++startup_checks;
        }
        ready=true;
    }
    bool check_live(const uint8_t* source,const uint8_t* palette,const uint8_t* prior,uint32_t count,uint32_t matrices,bool tangent,bool seeded) {
        if(!ready||failed.load())return false;
        auto& remaining=live_remaining[(tangent?1:0)+(seeded?2:0)];if(!remaining)return true;
        if(!probe(reinterpret_cast<const uint32_t*>(source),reinterpret_cast<const uint32_t*>(palette),reinterpret_cast<const uint32_t*>(prior),count,matrices,tangent,seeded,"initial character"))return false;
        --remaining;++live_checks;return true;
    }
};
inline Monitor state;
}
