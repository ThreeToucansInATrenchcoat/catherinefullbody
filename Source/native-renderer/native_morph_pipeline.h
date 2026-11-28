#pragma once
#include <cstdint>
#include "native_morph_spirv.h"

#ifndef EXP_VK
#define EXP_VK(name) name
#endif
namespace experimental_morph {
struct Parameters {
    uint64_t source,base,destination;
    uint32_t count,destination_words,base_words,weight_bits;
};
static_assert(sizeof(Parameters)==40);
struct Pipeline {
    VkPipelineLayout layout=VK_NULL_HANDLE;
    VkPipeline kernel=VK_NULL_HANDLE;
    bool create(VkDevice device,VkPipelineCache cache=VK_NULL_HANDLE) {
        VkPushConstantRange push{VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(Parameters)};
        VkPipelineLayoutCreateInfo li{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        li.pushConstantRangeCount=1;li.pPushConstantRanges=&push;
        if(EXP_VK(vkCreatePipelineLayout)(device,&li,nullptr,&layout)!=VK_SUCCESS)return false;
        VkShaderModuleCreateInfo mi{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        mi.pCode=native_morph_kernel;mi.codeSize=sizeof(native_morph_kernel);
        VkShaderModule module=VK_NULL_HANDLE;
        if(EXP_VK(vkCreateShaderModule)(device,&mi,nullptr,&module)!=VK_SUCCESS){destroy(device);return false;}
        VkComputePipelineCreateInfo ci{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        ci.layout=layout;ci.stage.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        ci.stage.stage=VK_SHADER_STAGE_COMPUTE_BIT;ci.stage.module=module;ci.stage.pName="main";
        const auto result=EXP_VK(vkCreateComputePipelines)(device,cache,1,&ci,nullptr,&kernel);
        EXP_VK(vkDestroyShaderModule)(device,module,nullptr);
        if(result!=VK_SUCCESS){destroy(device);return false;}return true;
    }
    void record(VkCommandBuffer cb,const Parameters& args,bool bind=true) const {
        if(bind)EXP_VK(vkCmdBindPipeline)(cb,VK_PIPELINE_BIND_POINT_COMPUTE,kernel);
        EXP_VK(vkCmdPushConstants)(cb,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(args),&args);
        EXP_VK(vkCmdDispatch)(cb,(args.count+63)/64,1,1);
    }
    void destroy(VkDevice device) {
        if(kernel)EXP_VK(vkDestroyPipeline)(device,kernel,nullptr);
        if(layout)EXP_VK(vkDestroyPipelineLayout)(device,layout,nullptr);
        *this={};
    }
};
}
