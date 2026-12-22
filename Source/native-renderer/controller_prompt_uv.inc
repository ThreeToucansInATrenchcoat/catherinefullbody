// Full-resolution prompt cells apply to native UI and model sprite layouts.
// Rewrite replay copies only; preserve guest memory, geometry and bindings.
struct PromptUvAttribute {unsigned stream=0,offset=0,bytes=0;bool half=false;};
bool prompt_uv_attribute(const ShaderInfo& shader,PromptUvAttribute& result) {
    unsigned candidates=0;PromptUvAttribute first{};
    for(const auto& input:shader.refl.inputs) {
        if(!input.location||input.location>=g_state.attribs.size())continue;
        const auto& a=g_state.attribs[input.location];
        if(a.stream>=15||a.stream>=g_state.streams.size()||g_state.streams[a.stream].divisor)continue;
        const auto format=vk_vertex_format(a.format);
        if(format!=VK_FORMAT_R32G32_SFLOAT&&format!=VK_FORMAT_R16G16_SFLOAT)continue;
        PromptUvAttribute found{a.stream,a.offset,format==VK_FORMAT_R16G16_SFLOAT?4u:8u,format==VK_FORMAT_R16G16_SFLOAT};
        if(a.offset+found.bytes>g_state.streams[a.stream].stride)continue;
        if(input.location==2){result=found;return true;}
        first=found;++candidates;
    }
    if(candidates!=1)return false;result=first;return true;
}
float prompt_half_float(uint16_t h) {
    const unsigned sign=unsigned(h&0x8000)<<16,exponent=(h>>10)&31,mantissa=h&1023;
    if(!exponent)return std::ldexp(float(mantissa),-24)*(sign?-1.f:1.f);
    uint32_t bits=sign|((exponent==31?255:exponent+112)<<23)|(mantissa<<13);
    float f;std::memcpy(&f,&bits,4);return f;
}
uint16_t prompt_float_half(float f) {
    uint32_t b;std::memcpy(&b,&f,4);const unsigned sign=(b>>16)&0x8000;
    const int exponent=int((b>>23)&255)-127+15;unsigned mantissa=b&0x7fffff;
    if(exponent>=31)return uint16_t(sign|0x7c00);
    if(exponent<=0) {
        if(exponent<-10)return uint16_t(sign);
        mantissa|=0x800000;const unsigned shift=unsigned(14-exponent);
        return uint16_t(sign|((mantissa+((1u<<(shift-1))-1)+((mantissa>>shift)&1))>>shift));
    }
    const unsigned rounded=mantissa+0xfff+((mantissa>>13)&1);
    return uint16_t(sign|((unsigned(exponent)<<10)+(rounded>>13)));
}
void controller_prompt_uv(DrawInputs& in,const Cmd& cmd,uint32_t mode,bool indexed,const ShaderInfo& shader,unsigned expanded_quads=0) {
    PromptUvAttribute a;if(!prompt_uv_attribute(shader,a)||!(in.used&(1u<<a.stream))||(mode!=4&&mode!=5&&mode!=7))return;
    const GpuImage* image=nullptr;
    for(const auto& binding:g_textures.resolved) {
        const auto* object=binding.texture?get<Texture>(binding.texture):nullptr;
        if(object&&object->image&&controller_art_has_regions(*object->image)){image=object->image.get();break;}
    }
    if(!image)return;
    const auto& range=g_state.vertex_buffers[a.stream];const unsigned stride=g_state.streams[a.stream].stride;
    const auto* vertices=in.vertex[a.stream].ptr?in.vertex[a.stream].ptr:guest_bytes(range.address);
    const bool use_indices=indexed||mode==7;
    const auto* indices=in.index.ptr?in.index.ptr:use_indices?guest_bytes(cmd.a[0]):nullptr;
    const unsigned count=mode==7?expanded_quads:unsigned(std::max(0,cmd.i[indexed?0:1]));
    if(!vertices||count<3||count>16384||(use_indices&&!indices))return;
    const unsigned index_bytes=use_indices?(in.index_type==VK_INDEX_TYPE_UINT32?4:in.index_type==VK_INDEX_TYPE_UINT16?2:1):0;
    const int base=mode==7&&!indexed?cmd.i[0]:cmd.i[indexed?1:0];
    struct Point {uint32_t index;float u,v;};std::vector<Point> points;points.reserve(count);
    for(unsigned i=0;i<count;++i) {
        uint32_t index=i;if(use_indices){index=0;std::memcpy(&index,indices+size_t(i)*index_bytes,index_bytes);}
        const int64_t vertex=int64_t(index)+base;
        if(vertex<0||uint64_t(vertex)*stride+a.offset+a.bytes>range.size)return;
        Point point{uint32_t(vertex),0,0};const auto* source=vertices+uint64_t(vertex)*stride+a.offset;
        if(a.half){uint16_t h[2];std::memcpy(h,source,4);point.u=prompt_half_float(h[0]);point.v=prompt_half_float(h[1]);}
        else {float uv[2];std::memcpy(uv,source,8);point.u=uv[0];point.v=uv[1];}
        if(!std::isfinite(point.u)||!std::isfinite(point.v))return;
        points.push_back(point);
    }
    std::map<uint32_t,int> regions;bool conflict=false;
    const unsigned step=mode==5?1:3;
    for(unsigned i=0;i+2<count;i+=step) {
        float u0=INFINITY,v0=INFINITY,u1=-INFINITY,v1=-INFINITY;
        for(unsigned k=0;k<3;++k){const auto& p=points[i+k];u0=std::min(u0,p.u);u1=std::max(u1,p.u);v0=std::min(v0,p.v);v1=std::max(v1,p.v);}
        const int region=controller_art_hd_region(*image,u0,v0,u1,v1,g_pass_extent.height);
        for(unsigned k=0;k<3;++k){auto [it,added]=regions.emplace(points[i+k].index,region);if(!added&&it->second!=region)conflict=true;}
    }
    if(regions.empty())return;
    const uint64_t bytes=(uint64_t(regions.rbegin()->first)+1)*stride;if(bytes>4*1024*1024)return;
    auto patched=upload(vertices,bytes,16);if(!patched.ptr)return;
    for(const auto& [index,region]:regions) {
        const uint64_t at=uint64_t(index)*stride+a.offset;float uv[2];
        if(a.half){uint16_t h[2];std::memcpy(h,vertices+at,4);uv[0]=prompt_half_float(h[0]);uv[1]=prompt_half_float(h[1]);}
        else std::memcpy(uv,vertices+at,8);
        controller_art_hd_uv(*image,uv[0],uv[1],conflict?-1:region);
        if(a.half){uint16_t h[2]={prompt_float_half(uv[0]),prompt_float_half(uv[1])};std::memcpy(patched.ptr+at,h,4);}
        else std::memcpy(patched.ptr+at,uv,8);
    }
    in.vertex[a.stream]=patched;
}
