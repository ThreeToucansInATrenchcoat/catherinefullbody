namespace {
experimental_morph::Pipeline g_native_morph_pipeline;
bool g_native_morph_failed=false;
uint64_t g_native_morph_calls=0,g_native_morph_vertices=0,g_native_morph_zero=0;
uint64_t g_native_morph_expected=0,g_native_morph_seed_zero=0,g_native_morph_nonzero=0;
uint64_t g_native_morph_compact=0,g_native_morph_device=0,g_native_morph_seed_bytes=0;
int native_morph_buffers() {
    static const int mode=[] {const auto* e=std::getenv("CATHERINE_NATIVE_MORPH_BUFFERS");return e?std::atoi(e):0;}();return mode;
}
bool native_morph_identity_base(const uint8_t* base,uint32_t count,uint32_t stride) {
    for(uint32_t i=0;i<count;++i)for(unsigned lane=0;lane<3;++lane) {
        uint32_t bits;std::memcpy(&bits,base+uint64_t(i)*stride+lane*4,4);
        const auto exponent=bits&0x7f800000u;
        if(exponent==0x7f800000u||(!exponent&&bits!=0))return false;
    }
    return true;
}
void native_morph_log() {
    if(!native_morph_mode())return;
    log("Native GPU morph: dispatches %llu vertices %llu identity-followers %llu zero-seeds %llu nonzero %llu reference-captures %llu",
        (unsigned long long)g_native_morph_calls,(unsigned long long)g_native_morph_vertices,
        (unsigned long long)g_native_morph_zero,(unsigned long long)g_native_morph_seed_zero,
        (unsigned long long)g_native_morph_nonzero,(unsigned long long)g_native_morph_expected);
    log("Native CPU morph: zero-seeds %llu verified %llu retained-identities %llu",
        (unsigned long long)g_native_cpu_morph_seeds,(unsigned long long)g_native_cpu_morph_verified,
        (unsigned long long)g_native_cpu_morph_identities);
    log("Native morph buffers: compact %llu device-local %llu seed-bytes %llu",
        (unsigned long long)g_native_morph_compact,(unsigned long long)g_native_morph_device,
        (unsigned long long)g_native_morph_seed_bytes);
}
}

bool try_native_morph(VkCommandBuffer cb,const ShaderInfo& cs,uint32_t x,uint32_t y,uint32_t z) {
    if(cpu_character_fallback_selected()||!native_morph_mode()||!async_gpu()||pipelined()||written_separate()||!descriptor_ring_address()||
       !vk_features().shaderInt64||g_graphics_storage_seen||y!=1||z!=1||x>UINT32_MAX/64)return false;
    const auto* kernel=morph_kernel(cs);if(!kernel)return false;
    const bool separate=kernel->separate_base;
    const unsigned source_slot=separate?1:0,base_slot=separate?0:1,dest_slot=separate?2:1;
    if(!cpu_kernel_bindings(cs,source_slot,base_slot,dest_slot,dest_slot))return false;
    const auto& args=g_state.uniforms[5][0];const auto& src=g_state.storage[5][source_slot];
    const auto& dst=g_state.storage[5][dest_slot];
    const auto* arg=args.size>=8?guest_bytes(args.address):nullptr;
    const auto* source=guest_bytes(src.address);const auto* destination=guest_bytes(dst.address);
    if(!arg||!source||!destination)return false;
    arg=cpu_view(arg,8);if(!arg)return false;
    uint32_t count,weight_bits;std::memcpy(&count,arg,4);std::memcpy(&weight_bits,arg+4,4);
    count=std::min(count,x*64);
    constexpr uint64_t cap=16ull<<20;
    const uint32_t stride=kernel->dest_stride;
    const uint64_t source_size=uint64_t(count)*16,used=uint64_t(count)*stride,size=std::min(dst.size,cap);
    if(!count||source_size>std::min(src.size,cap)||used>size||size%4||
       (weight_bits&0x7fffffffu)>0x4e800000u||!aligned_disjoint(source,source_size,destination,size))return false;
    const auto* source_view=cpu_view(source,source_size);if(!source_view)return false;
    const bool zero=(weight_bits&0x7fffffffu)==0;
    auto owner=containing(destination,size,size,1,overlapping(destination,size));
    if(!separate&&zero&&owner!=g_regions.end()&&owner->second.gpu_written&&
       owner->second.morph_identity_stride==stride&&owner->second.morph_identity_count>=count&&
       finite_zero_morph_source(source_view,count)) {
        ++g_native_morph_zero;return true;
    }
    // Preserve the cheap CPU identity chain. Only real work, or its separate
    // seed, is submitted to this kernel.
    if(!separate&&zero)return false;
    It existing;if(!find_cpu_destination(destination,size,existing))return false;
    if(existing!=g_regions.end()&&existing->second.up.buffer!=descriptor_ring_buffer())return false;
    const uint8_t* base=existing==g_regions.end()?destination:existing->second.up.ptr;
    uint32_t base_stride=stride;
    if(separate) {
        const auto& range=g_state.storage[5][base_slot];const auto* key=guest_bytes(range.address);
        if(!key||source_size>std::min(range.size,cap)||!aligned_disjoint(key,source_size,destination,size))return false;
        base=cpu_view(key,source_size);if(!base)return false;base_stride=16;
    }
    const int buffers=native_morph_buffers();
    const uint64_t capacity=existing==g_regions.end()?cpu_destination_capacity(size):existing->second.cap;
    const uint64_t need=source_size+(separate?source_size:0)+(buffers?capacity:size+kTail)+1024;
    if(need>frame_ring_size()/2||frame_upload_used()>frame_ring_size()/2-need)return false;
    static const bool supported=experimental_skin::supported(vk_physical());
    if(!supported||g_native_morph_failed)return false;
    if(!g_native_morph_pipeline.layout&&!g_native_morph_pipeline.create(vk_device())) {g_native_morph_failed=true;return false;}
    Upload device_output{};VkDeviceAddress device_address=0;
    if(buffers>=2) {
        device_output=frame_skin_vertex_alloc(capacity);if(!device_output.buffer)return false;
        static std::unordered_map<VkBuffer,VkDeviceAddress> addresses;
        auto [entry,inserted]=addresses.try_emplace(device_output.buffer,0);
        if(inserted) {
            VkBufferDeviceAddressInfo info{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};info.buffer=device_output.buffer;
            entry->second=p_vkGetBufferDeviceAddress(vk_device(),&info);
        }
        device_address=entry->second;if(!device_address)return false;
    }
    Upload source_upload=upload_alloc(source_size,16);std::memcpy(source_upload.ptr,source_view,source_size);
    Upload base_upload{};
    if(separate){base_upload=upload_alloc(source_size,16);std::memcpy(base_upload.ptr,base,source_size);base=base_upload.ptr;}
    // These bounds exclude exceptional/overflowing arithmetic. W is deliberately
    // ignored; its payload is preserved byte for byte in the seeded destination.
    for(uint32_t i=0;i<count;++i)
        if(!bounded_skin_floats(source_upload.ptr+uint64_t(i)*16,7)||!bounded_skin_floats(base+uint64_t(i)*base_stride,7))return false;
    const bool identity=zero&&native_morph_identity_base(base,count,base_stride);
    std::shared_ptr<std::vector<uint8_t>> expected;
#ifndef CATHERINE_COMPAT_CPU
    if(native_morph_verify()) {
        const uint64_t bytes=existing==g_regions.end()?size:existing->second.size;
        const auto* initial=existing==g_regions.end()?destination:existing->second.up.ptr;
        expected=std::make_shared<std::vector<uint8_t>>(initial,initial+bytes);
        float weight;std::memcpy(&weight,&weight_bits,4);
        run_cpu_morph(reinterpret_cast<const float*>(source_upload.ptr),
                      separate?reinterpret_cast<const float*>(base):reinterpret_cast<const float*>(expected->data()),
                      reinterpret_cast<float*>(expected->data()),count,weight,stride/4,base_stride/4);
    }
#endif
    // No fallible preparation follows this point. This retains the exact before
    // snapshot and all partial-write/fence semantics of the original shader path.
    Upload output{};Region* region=nullptr;
    if(!buffers) {
        output=written_bind(cb,destination,size,size);
        region=&g_regions.find(destination)->second;
    } else {
        // The authored kernel has bounded BDA accesses. It does not need the
        // generic translated descriptor's 64 KiB padding. Later broad readers
        // still compose/pad through written_read exactly as for CPU morphs.
        auto it=existing;
        if(it==g_regions.end()) {
            Region fresh=make_region(destination,size,capacity,0);
            fresh.gpu_accessed=fresh.gpu_written=false;
            it=g_regions.emplace(destination,std::move(fresh)).first;
            mark_written_region(destination,size);dedup_invalidate(destination,size);
        }
        write_after_read(cb);invalidate_skin_mirror(it->second);
        if(it->second.native_expected){it->second.native_expected.reset();++g_native_verify_skipped;}
        it->second.native_flushed=false;it->second.gpu_accessed=it->second.gpu_written=true;
        ++g_binds;region=&it->second;output=region->up;++g_native_morph_compact;
    }
    const auto ring=descriptor_ring_address();
    VkDeviceAddress output_address=ring+output.offset;
    if(buffers>=2) {
        // Keep the frozen host snapshot for selective write-back, but let the
        // kernel and subsequent GPU consumers use the device-local version.
        VkBufferCopy seed{output.offset,device_output.offset,region->cap};
        p_vkCmdCopyBuffer(cb,output.buffer,device_output.buffer,1,&seed);
        region->native_readback=output;
        region->up={device_output.buffer,device_output.offset,output.ptr};
        output=region->up;output_address=device_address+device_output.offset;
        ++g_native_morph_device;g_native_morph_seed_bytes+=region->cap;
    }
    const VkDeviceAddress base_address=separate?ring+base_upload.offset:output_address;
    VkMemoryBarrier before{VK_STRUCTURE_TYPE_MEMORY_BARRIER};
    before.srcAccessMask=VK_ACCESS_TRANSFER_WRITE_BIT|VK_ACCESS_HOST_WRITE_BIT;
    before.dstAccessMask=VK_ACCESS_SHADER_READ_BIT|VK_ACCESS_SHADER_WRITE_BIT;
    p_vkCmdPipelineBarrier(cb,VK_PIPELINE_STAGE_TRANSFER_BIT|VK_PIPELINE_STAGE_HOST_BIT,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,0,1,&before,0,nullptr,0,nullptr);
    g_native_morph_pipeline.record(cb,{ring+source_upload.offset,base_address,output_address,count,stride/4,base_stride/4,weight_bits},native_compute_bind_needed(cb,g_native_morph_pipeline.kernel));
    native_compute_publish(cb);
    auto& result=*region;
    result.native_expected=std::move(expected);
    if(result.native_expected)++g_native_morph_expected;
    result.morph_identity_count=identity?count:0;result.morph_identity_stride=identity?stride:0;
    ++g_native_morph_calls;g_native_morph_vertices+=count;
    if(separate&&zero)++g_native_morph_seed_zero;else if(!zero)++g_native_morph_nonzero;
    return true;
}
