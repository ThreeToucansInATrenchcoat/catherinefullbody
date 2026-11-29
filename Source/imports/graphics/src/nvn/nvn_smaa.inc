// SMAA 1x, applied to the finished game image before the host UI is composed.
// Reference shaders and lookup tables: shaders/smaa/upstream.json and LICENSE.txt.
// This spatial pass can complement MSAA without temporal history or motion ghosts.
namespace morphological_aa {
#include "nvn_smaa_shaders.inc"
#include "shaders/smaa/AreaTex.h"
#include "shaders/smaa/SearchTex.h"

struct Resources {
    VkSampler sampler = VK_NULL_HANDLE;
    VkDescriptorSetLayout descriptors = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkShaderModule vertex = VK_NULL_HANDLE, fragments[3]{};
    std::map<std::pair<unsigned, VkFormat>, VkPipeline> pipelines;
    std::shared_ptr<GpuImage> area, search, edges, weights, output;
    VkQueryPool timing = VK_NULL_HANDLE;
    bool failed = false;
};
Resources& resources() { static Resources value; return value; }

std::shared_ptr<GpuImage> image(uint32_t width, uint32_t height, VkFormat format) {
    auto result = std::make_shared<GpuImage>();
    result->width = width; result->height = height; result->format = format;
    result->aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ci.imageType = VK_IMAGE_TYPE_2D; ci.format = format;
    ci.extent = {width, height, 1}; ci.mipLevels = ci.arrayLayers = 1;
    ci.samples = VK_SAMPLE_COUNT_1_BIT; ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
               VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    if (p_vkCreateImage(vk_device(), &ci, nullptr, &result->image) != VK_SUCCESS) return {};
    VkMemoryRequirements requirements{};
    p_vkGetImageMemoryRequirements(vk_device(), result->image, &requirements);
    VkMemoryAllocateInfo allocation{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    allocation.allocationSize = requirements.size;
    allocation.memoryTypeIndex = memory_type(requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VkImageViewCreateInfo view{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    view.image = result->image; view.viewType = VK_IMAGE_VIEW_TYPE_2D; view.format = format;
    view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    if (p_vkAllocateMemory(vk_device(), &allocation, nullptr, &result->memory) != VK_SUCCESS ||
        p_vkBindImageMemory(vk_device(), result->image, result->memory, 0) != VK_SUCCESS ||
        p_vkCreateImageView(vk_device(), &view, nullptr, &result->view) != VK_SUCCESS) {
        retire_gpu_image(std::move(result));
        return {};
    }
    return result;
}

bool initialise() {
    auto& r = resources();
    if (r.layout) return true;
    if (r.failed || !p_vkCmdBeginRendering || render_pass_objects()) return false;
    VkSamplerCreateInfo sampler{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    sampler.minFilter = sampler.magFilter = VK_FILTER_LINEAR;
    sampler.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    sampler.addressModeU = sampler.addressModeV = sampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (p_vkCreateSampler(vk_device(), &sampler, nullptr, &r.sampler) != VK_SUCCESS) return false;
    VkDescriptorSetLayoutBinding bindings[4]{};
    for (uint32_t i = 0; i < 4; ++i)
        bindings[i] = {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, &r.sampler};
    VkDescriptorSetLayoutCreateInfo descriptors{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    descriptors.bindingCount = 4; descriptors.pBindings = bindings;
    if (p_vkCreateDescriptorSetLayout(vk_device(), &descriptors, nullptr, &r.descriptors) != VK_SUCCESS) return false;
    VkPushConstantRange push{VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(float) * 4};
    VkPipelineLayoutCreateInfo layout{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    layout.setLayoutCount = 1; layout.pSetLayouts = &r.descriptors;
    layout.pushConstantRangeCount = 1; layout.pPushConstantRanges = &push;
    if (p_vkCreatePipelineLayout(vk_device(), &layout, nullptr, &r.layout) != VK_SUCCESS) return false;
    r.vertex = module(kVertex, sizeof kVertex);
    r.fragments[0] = module(kSmaaEdges, sizeof kSmaaEdges);
    r.fragments[1] = module(kSmaaWeights, sizeof kSmaaWeights);
    r.fragments[2] = module(kSmaaBlend, sizeof kSmaaBlend);
    return r.vertex && r.fragments[0] && r.fragments[1] && r.fragments[2];
}

VkPipeline pipeline(unsigned stage, VkFormat format) {
    auto& r = resources();
    auto [it, fresh] = r.pipelines.try_emplace({stage, format}, VK_NULL_HANDLE);
    if (!fresh) return it->second;
    VkPipelineShaderStageCreateInfo shaders[2] = {{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO},
                                                {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO}};
    shaders[0].stage = VK_SHADER_STAGE_VERTEX_BIT; shaders[0].module = r.vertex; shaders[0].pName = "main";
    shaders[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT; shaders[1].module = r.fragments[stage]; shaders[1].pName = "main";
    VkPipelineVertexInputStateCreateInfo vertices{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo assembly{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPipelineViewportStateCreateInfo viewport{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    viewport.viewportCount = viewport.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo raster{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    raster.lineWidth = 1;
    VkPipelineMultisampleStateCreateInfo multisample{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineColorBlendAttachmentState color{}; color.colorWriteMask = 15;
    VkPipelineColorBlendStateCreateInfo blend{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    blend.attachmentCount = 1; blend.pAttachments = &color;
    VkDynamicState states[]{VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dynamic{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    dynamic.dynamicStateCount = 2; dynamic.pDynamicStates = states;
    VkPipelineRenderingCreateInfo rendering{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rendering.colorAttachmentCount = 1; rendering.pColorAttachmentFormats = &format;
    VkGraphicsPipelineCreateInfo create{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, &rendering};
    create.stageCount = 2; create.pStages = shaders;
    create.pVertexInputState = &vertices; create.pInputAssemblyState = &assembly;
    create.pViewportState = &viewport; create.pRasterizationState = &raster;
    create.pMultisampleState = &multisample; create.pColorBlendState = &blend;
    create.pDynamicState = &dynamic; create.layout = r.layout;
    p_vkCreateGraphicsPipelines(vk_device(), VK_NULL_HANDLE, 1, &create, nullptr, &it->second);
    return it->second;
}

bool lookup(VkCommandBuffer cb, std::shared_ptr<GpuImage>& target, uint32_t width, uint32_t height,
            VkFormat format, const unsigned char* bytes, size_t count) {
    if (target) return true;
    auto candidate = image(width, height, format);
    if (!candidate) return false;
    Upload upload = upload_alloc(count, 16);
    if (!upload.ptr) { retire_gpu_image(std::move(candidate)); return false; }
    std::memcpy(upload.ptr, bytes, count);
    transition(cb, *candidate, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkBufferImageCopy copy{}; copy.bufferOffset = upload.offset;
    copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}; copy.imageExtent = {width, height, 1};
    p_vkCmdCopyBufferToImage(cb, upload.buffer, candidate->image, candidate->layout, 1, &copy);
    transition(cb, *candidate, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    target = std::move(candidate);
    return true;
}

bool draw(VkCommandBuffer cb, unsigned stage, GpuImage& source, GpuImage& auxiliary, GpuImage& target) {
    auto& r = resources();
    VkPipeline selected = pipeline(stage, target.format);
    VkDescriptorSet set = selected ? descriptor_set(r.descriptors) : VK_NULL_HANDLE;
    if (!set) return false;
    GpuImage* inputs[]{&source, &auxiliary, r.area.get(), r.search.get()};
    VkDescriptorImageInfo images[4]{};
    VkWriteDescriptorSet writes[4]{};
    for (uint32_t i = 0; i < 4; ++i) {
        transition(cb, *inputs[i], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        images[i] = {r.sampler, inputs[i]->view, inputs[i]->layout};
        writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET; writes[i].dstSet = set;
        writes[i].dstBinding = i; writes[i].descriptorCount = 1;
        writes[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; writes[i].pImageInfo = &images[i];
    }
    p_vkUpdateDescriptorSets(vk_device(), 4, writes, 0, nullptr);
    transition(cb, target, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRenderingAttachmentInfo attachment{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    attachment.imageView = target.view; attachment.imageLayout = target.layout;
    // Edge detection discards pixels without edges. Clear them on every frame.
    attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo rendering{VK_STRUCTURE_TYPE_RENDERING_INFO};
    rendering.renderArea.extent = {target.width, target.height}; rendering.layerCount = 1;
    rendering.colorAttachmentCount = 1; rendering.pColorAttachments = &attachment;
    p_vkCmdBeginRendering(cb, &rendering);
    const VkViewport viewport{0, 0, float(target.width), float(target.height), 0, 1};
    const VkRect2D scissor{{0, 0}, {target.width, target.height}};
    const float metrics[]{1.f / target.width, 1.f / target.height, float(target.width), float(target.height)};
    p_vkCmdSetViewport(cb, 0, 1, &viewport); p_vkCmdSetScissor(cb, 0, 1, &scissor);
    p_vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, selected);
    descriptor_bytes_legacy_bind(cb);
    p_vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, r.layout, 0, 1, &set, 0, nullptr);
    p_vkCmdPushConstants(cb, r.layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof metrics, metrics);
    p_vkCmdDraw(cb, 3, 1, 0, 0);
    p_vkCmdEndRendering(cb);
    transition(cb, target, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    return true;
}

GpuImage* apply(VkCommandBuffer cb, GpuImage& source) {
    auto& r = resources();
    if (r.failed || source.levels != 1 || source.layers != 1 || !source.width || !source.height ||
        source.view_type != VK_IMAGE_VIEW_TYPE_2D || source.aspect != VK_IMAGE_ASPECT_COLOR_BIT) return nullptr;
    auto fail = [&]() -> GpuImage* {
        r.failed = true;
        log("nvn/vk: SMAA unavailable; preserving the unfiltered game image");
        return nullptr;
    };
    if (!initialise() || !lookup(cb, r.area, AREATEX_WIDTH, AREATEX_HEIGHT, VK_FORMAT_R8G8_UNORM, areaTexBytes, sizeof areaTexBytes) ||
        !lookup(cb, r.search, SEARCHTEX_WIDTH, SEARCHTEX_HEIGHT, VK_FORMAT_R8_UNORM, searchTexBytes, sizeof searchTexBytes)) return fail();
    if (!r.output || r.output->width != source.width || r.output->height != source.height || r.output->format != source.format) {
        auto edges = image(source.width, source.height, VK_FORMAT_R8G8_UNORM);
        auto weights = image(source.width, source.height, VK_FORMAT_R8G8B8A8_UNORM);
        auto output = image(source.width, source.height, source.format);
        if (!edges || !weights || !output) {
            if (edges) retire_gpu_image(std::move(edges));
            if (weights) retire_gpu_image(std::move(weights));
            if (output) retire_gpu_image(std::move(output));
            return fail();
        }
        for (auto* old : {&r.edges, &r.weights, &r.output}) if (*old) retire_gpu_image(std::move(*old));
        r.edges = std::move(edges); r.weights = std::move(weights); r.output = std::move(output);
        log("nvn/vk: SMAA Ultra: %ux%u final image, before host controls", source.width, source.height);
    }
    static const bool timed=std::getenv("CATHERINE_SMAA_TIMING") && std::getenv("NX_HEADLESS");
    if(timed && !r.timing) {
        VkQueryPoolCreateInfo queries{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        queries.queryType=VK_QUERY_TYPE_TIMESTAMP;queries.queryCount=2;
        p_vkCreateQueryPool(vk_device(),&queries,nullptr,&r.timing);
    }
    if(r.timing) {p_vkCmdResetQueryPool(cb,r.timing,0,2);p_vkCmdWriteTimestamp(cb,VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,r.timing,0);}
    if (!draw(cb, 0, source, source, *r.edges) || !draw(cb, 1, source, *r.edges, *r.weights) ||
        !draw(cb, 2, source, *r.weights, *r.output)) return fail();
    if(r.timing)p_vkCmdWriteTimestamp(cb,VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,r.timing,1);
    // Optional same-frame diagnostic: compare MSAA's finished image with SMAA's
    // output, without camera/animation differences between separate captures.
    static const bool compare = std::getenv("CATHERINE_SMAA_COMPARE") != nullptr;
    if (compare && std::getenv("NX_HEADLESS")) {
        const uint64_t id = 0xa0000000ull + nx::g_frame.load(std::memory_order_relaxed) * 4;
        debug_snapshot(cb, source, id); debug_snapshot(cb, *r.output, id + 1);
    }
    return r.output.get();
}
void log_timing() {
    auto& r=resources();if(!r.timing)return;
    uint64_t samples[2]{};
    if(p_vkGetQueryPoolResults(vk_device(),r.timing,0,2,sizeof samples,samples,8,VK_QUERY_RESULT_64_BIT)!=VK_SUCCESS)return;
    VkPhysicalDeviceProperties properties{};p_vkGetPhysicalDeviceProperties(vk_physical(),&properties);
    log("nvn/vk: SMAA GPU total %.4f ms",double(samples[1]-samples[0])*properties.limits.timestampPeriod/1e6);
}
} // namespace morphological_aa
