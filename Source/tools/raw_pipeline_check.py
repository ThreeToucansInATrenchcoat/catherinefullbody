"""Mutation-test native pipeline admission against the actual compatibility key."""
from pathlib import Path
import json,subprocess
root=Path(__file__).resolve().parents[2]
source=(root/'Source/native-renderer/nvn_draw_native_depth.cpp').read_text(encoding='utf-8')
a=source.index('PipelineKey compatibility_pipeline_key(');b=source.index('\n#include ',a)
original=source[a:b]
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
unit=next(u for u in manifest['units'] if u['id']==175)
test=r'''
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include "nvn_draw_state.h"
using namespace nx;using namespace nx::nvn;using namespace nx::nvn::replay;
namespace nx::nvn::replay { State g_state; }
namespace {
VkSampleCountFlagBits g_pass_samples=VK_SAMPLE_COUNT_1_BIT;
#include "pass-pipeline-attachments.inc"
namespace native_pipeline {inline uint64_t compatibility_key_builds=0;}
ORIGINAL_CONSTRUCTOR
#include "native_raw_pipeline_memo.h"
uint64_t rng=0x872629f95572a1bcull;
uint32_t next(){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return uint32_t(rng);}
template<class T>void mutate(T& value){reinterpret_cast<unsigned char*>(&value)[next()%sizeof(T)]^=uint8_t(1u<<(next()%8));}
}
int main() {
    unsigned accepted=0,rejected=0;
    for(unsigned n=0;n<100000;++n) {
        g_state=State{};g_state.attribs.resize(next()%25);g_state.streams.resize(next()%25);
        for(auto& v:g_state.attribs.mutable_values()){v.format=next();v.offset=next();v.stream=next();}
        for(auto& v:g_state.streams.mutable_values()){v.stride=next();v.divisor=next();}
        for(auto& v:g_state.blend)mutate(v);
        mutate(g_state.color);mutate(g_state.mask);mutate(g_state.depth);mutate(g_state.polygon);
        Targets t{};t.color_count=next()%9;
        PipelineAttachmentKey attachments;for(auto& v:attachments.colors)v=VkFormat(next()%185);
        attachments.depth=VkFormat(next()%185);attachments.ufloat=next();
        ProgramLayout layout;layout.layout=VkPipelineLayout(uintptr_t(16));
        const ShaderInfo* vs=reinterpret_cast<const ShaderInfo*>(uintptr_t(32));
        const ShaderInfo* fs=reinterpret_cast<const ShaderInfo*>(uintptr_t(48));
        uint32_t topology=next()%8;g_pass_samples=VK_SAMPLE_COUNT_1_BIT;
        raw_pipeline_memo::Entry e;e.key=compatibility_pipeline_key(vs,fs,topology,t,attachments);
        e.layout=layout.layout;e.bytes=false;e.epoch=raw_pipeline_memo::epoch;
        if(!raw_pipeline_memo::same(e,vs,fs,layout,topology,t,attachments))abort();
        switch(n%22) {
        case 0:if(!g_state.attribs.empty())mutate(g_state.attribs.mutable_values()[next()%g_state.attribs.size()]);break;
        case 1:if(!g_state.streams.empty())mutate(g_state.streams.mutable_values()[next()%g_state.streams.size()]);break;
        case 2:mutate(g_state.blend[next()%8]);break;
        case 3:mutate(g_state.color);break;case 4:mutate(g_state.mask);break;
        case 5:mutate(g_state.depth);break;case 6:mutate(g_state.polygon);break;
        case 7:g_state.depth_clamp=!g_state.depth_clamp;break;
        case 8:g_state.alpha_to_coverage=!g_state.alpha_to_coverage;break;
        case 9:mutate(attachments.colors[next()%8]);break;
        case 10:mutate(attachments.depth);break;case 11:mutate(attachments.ufloat);break;
        case 12:t.color_count=(t.color_count+1)%9;break;
        case 13:topology=(topology+1)%8;break;
        case 14:vs=reinterpret_cast<const ShaderInfo*>(uintptr_t(64));break;
        case 15:fs=reinterpret_cast<const ShaderInfo*>(uintptr_t(80));break;
        case 16:layout.layout=VkPipelineLayout(uintptr_t(96));break;
        case 17:layout.bytes[0]=reinterpret_cast<const DescriptorByteLayout*>(uintptr_t(112));break;
        case 18:g_pass_samples=VK_SAMPLE_COUNT_2_BIT;break;
        case 19:++raw_pipeline_memo::epoch;break;
        case 20:mutate(g_state.uniforms[next()%6][next()%18]);break;
        case 21:mutate(g_state.textures[next()%6][next()%32]);break;
        }
        const bool hit=raw_pipeline_memo::same(e,vs,fs,layout,topology,t,attachments);
        if(hit) {
            const auto actual=compatibility_pipeline_key(vs,fs,topology,t,attachments);
            if(memcmp(&actual,&e.key,sizeof(actual))||e.layout!=layout.layout||e.bytes!=(layout.bytes[0]!=nullptr)||e.epoch!=raw_pipeline_memo::epoch)abort();
            ++accepted;
        } else ++rejected;
    }
    // Regression: an admitted block template can be recaptured on a raw hit.
    // Ordinary key construction is absent there; preserve the retained key.
    Targets capture_targets{};PipelineAttachmentKey capture_attachments{};
    raw_pipeline_memo::Entry captured;captured.key=compatibility_pipeline_key(nullptr,nullptr,3,capture_targets,capture_attachments);
    PipelineKey supplied=compatibility_pipeline_key(nullptr,nullptr,7,capture_targets,capture_attachments);
    if(raw_pipeline_memo::capture_key(nullptr,&captured)!=&captured.key ||
       raw_pipeline_memo::capture_key(&supplied,&captured)!=&supplied ||
       raw_pipeline_memo::capture_key(&supplied,nullptr)!=&supplied ||
       raw_pipeline_memo::capture_key(nullptr,nullptr)!=nullptr)abort();
    PipelineKey recaptured=*raw_pipeline_memo::capture_key(nullptr,&captured);
    if(memcmp(&recaptured,&captured.key,sizeof recaptured))abort();
    printf("Native raw pipeline memo: 100000 mutation cases, %u exact hits, %u conservative rejections passed\n",accepted,rejected);
}
'''.replace('ORIGINAL_CONSTRUCTOR',original)
out=root/'Build/raw-pipeline-check';out.mkdir(exist_ok=True);p=out/'check.cpp';p.write_text(test,encoding='utf-8')
includes=[a for a in unit['command'] if a.startswith('-I')]
exe=out/'check.exe'
subprocess.run([manifest['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-DNOMINMAX','-D_CRT_SECURE_NO_WARNINGS',
                '-I'+str(root/'Source/native-renderer'),*includes,'-ivfsoverlay',str(root/'Source/native-renderer/selected-vfs.json'),str(p),'-o',str(exe)],cwd=root,check=True)
subprocess.run([str(exe)],cwd=root,check=True,timeout=30)
