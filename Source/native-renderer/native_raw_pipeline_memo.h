#pragma once
// Included after the original compatibility-key constructor. Cache only
// pipelines created by that constructor/backend, and only within one submit.
namespace raw_pipeline_memo {
struct Entry {
    uint64_t epoch=0;
    PipelineKey key{};
    VkPipelineLayout layout=VK_NULL_HANDLE;
    VkPipeline pipeline=VK_NULL_HANDLE;
    bool bytes=false;
};
// A raw-cache hit may still need to recapture a block instancing template.
// That consumer needs the full retained key even when ordinary key construction
// was skipped on this draw.
inline const PipelineKey* capture_key(const PipelineKey* supplied,const Entry* raw) {
    return supplied?supplied:raw?&raw->key:nullptr;
}
inline Entry entries[256][4];
inline uint8_t next_way[256]{};
inline uint64_t epoch=1,requests=0,hits=0,verified=0;
inline int mode() {
    static const int value=[] {const auto* e=std::getenv("CATHERINE_NATIVE_RAW_PIPELINE");return e?std::atoi(e):0;}();return value;
}
inline void begin_submit() {
    if(++epoch==0){for(auto& bucket:entries)for(auto& e:bucket)e.epoch=0;epoch=1;}
}
inline unsigned bucket(const ShaderInfo* vs,const ShaderInfo* fs,const ProgramLayout& layout,uint32_t topology) {
    uint64_t hash=(uint64_t(vs)>>4)^((uint64_t(fs)>>4)*0x9e3779b97f4a7c15ull)^(uint64_t(layout.layout)>>4);
    hash^=uint64_t(topology)<<9;hash^=uint64_t(g_state.attribs.size())<<17;
    if(!g_state.streams.empty())hash^=uint64_t(g_state.streams[0].stride)<<25;
    hash^=uint64_t(g_state.depth.depth_func)<<33;
    hash^=hash>>32;hash^=hash>>16;hash^=hash>>8;return unsigned(hash)&255;
}
inline bool same(const Entry& e,const ShaderInfo* vs,const ShaderInfo* fs,const ProgramLayout& layout,
                 uint32_t topology,const Targets& t,const PipelineAttachmentKey& attachments) {
    const auto& k=e.key;const auto& g=g_state;
    const uint32_t ac=uint32_t(std::min<size_t>(g.attribs.size(),16)),sc=uint32_t(std::min<size_t>(g.streams.size(),16));
    return e.epoch==epoch&&e.layout==layout.layout&&e.bytes==(layout.bytes[0]!=nullptr)&&
        k.vs==vs&&k.fs==fs&&k.topology==topology&&k.attrib_count==ac&&k.stream_count==sc&&
        k.color_count==t.color_count&&k.samples==g_pass_samples&&
        k.depth_format==attachments.depth&&k.ufloat_colors==attachments.ufloat&&
        k.depth_clamp==g.depth_clamp&&k.alpha_to_coverage==g.alpha_to_coverage&&
        !std::memcmp(k.color_formats,attachments.colors.data(),sizeof k.color_formats)&&
        (!ac||!std::memcmp(k.attribs,g.attribs.data(),ac*sizeof(VertexAttrib)))&&
        (!sc||!std::memcmp(k.streams,g.streams.data(),sc*sizeof(VertexStream)))&&
        !std::memcmp(k.blend,g.blend,sizeof k.blend)&&
        !std::memcmp(&k.color,&g.color,sizeof k.color)&&!std::memcmp(&k.mask,&g.mask,sizeof k.mask)&&
        !std::memcmp(&k.depth,&g.depth,sizeof k.depth)&&!std::memcmp(&k.polygon,&g.polygon,sizeof k.polygon);
}
inline Entry* find(const ShaderInfo* vs,const ShaderInfo* fs,const ProgramLayout& layout,uint32_t topology,
                   const Targets& t,const PipelineAttachmentKey& attachments) {
    if(!mode())return nullptr;++requests;
    for(auto& e:entries[bucket(vs,fs,layout,topology)])if(same(e,vs,fs,layout,topology,t,attachments)) {
        ++hits;return &e;
    }
    return nullptr;
}
inline void store(const PipelineKey& key,const ProgramLayout& layout,VkPipeline pipeline) {
    if(!mode()||!pipeline)return;
    const auto slot=bucket(key.vs,key.fs,layout,key.topology);
    auto& e=entries[slot][next_way[slot]++&3];
    e.key=key;e.layout=layout.layout;e.pipeline=pipeline;e.bytes=layout.bytes[0]!=nullptr;e.epoch=epoch;
}
inline void compare(VkPipeline selected,VkPipeline original) {
    if(selected!=original)fatal("Native raw pipeline memo differs from compatibility pipeline");
    ++verified;
}
inline void report() {
    if(mode()&&requests&&(requests==1||requests%100000==0))
        log("Native raw pipeline memo: requests %llu hits %llu verified %llu",
            (unsigned long long)requests,(unsigned long long)hits,(unsigned long long)verified);
}
}
