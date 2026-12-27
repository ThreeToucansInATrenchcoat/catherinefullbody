"""Exercise the renderer's replay and handle caches without a Vulkan device."""
import os
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
audit = root / 'Source/imports/timing-audit'
header = (root / 'Source/imports/graphics/src/nvn/nvn.h').read_text()
versions = (audit / 'vulkan-native-submit-resources-2026-11-18/nvn_incarnation_native_resources.cpp').read_text()
objects = (audit / 'vulkan-native-pool-publisher-2026-11-18/nvn_trace_publisher.cpp').read_text()
sets = (root / 'Source/native-renderer/nvn_sets_c02_uniform.cpp').read_text()

pools = (audit / 'vulkan-native-pool-publisher-2026-11-18/native_pool_publisher.h').read_text()
life = next(audit.glob('vulkan-native-compound-views-*/nvn_objects_compound_views.cpp')).read_text()
samplers = next(audit.glob('vulkan-native-window-builders-*/nvn_sampler_objects_native_builders.cpp')).read_text()

def section(source, start, end):
    begin = source.index(start)
    return source[begin:source.index(end, begin)]

# Stub GPU types and sampler compilation. Exercise both production pool lookup paths.
code = """
#define _CRT_SECURE_NO_WARNINGS
#include <atomic>
#include <map>
#include <algorithm>
#include <cstdint>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <type_traits>
#include <unordered_map>
#include <vector>
#include <cassert>
#include <cstring>
namespace nx::nvn {
void fatal(const char*) { abort(); }
void log(const char*, ...) {}
namespace native_pools { void drained(uint64_t); }
""" + section(header, 'struct Object {', 'void drain_objects();') + """
struct Texture : Object { int memory=0,width=0,height=0,depth=0,levels=0,target=0,format=0; };
struct SamplerInfo { int index=0; };
""" + section(header,'struct ViewInfo {','ViewInfo read_view') + section(header,'struct DescriptorPool : Object','// NVNformat ->') + """
""" + section(objects, 'ObjectsLock& objects_lock()', '}  // namespace nvn') + """
}
""" + versions.replace('#include "nvn.h"', '') + """
""" + section(pools, 'namespace nx::nvn::native_pools {', 'inline VkSamplerAddressMode') + """
struct SamplerPlan { SamplerInfo source; };
auto compile_sampler(SamplerInfo info) { return std::make_shared<SamplerPlan>(SamplerPlan{info}); }
""" + section(pools, 'inline bool same_entry', '// namespace nx::nvn::native_pools') + """
namespace nx::nvn {
struct CPU { uint64_t x[4]; };
using VkSampler = void*;
struct { uint64_t texture_pool=1, sampler_pool=2; } g_state;
void verify_published_sampler(auto&,bool) {}
bool draw_slow(int) { return false; }
constexpr int kSlowHandles=1;
""" + section(life,'void DescriptorPoolInitialize(', '// nvnTexturePoolRegisterTexture') + section(
    samplers,'void register_info(', 'void RegisterSampler(') + section(
    sets,'uint32_t handle_texture', 'namespace {') + section(
    sets,'void lookup_handle(', '}  // namespace') + section(sets, 'struct HandleSlot {', '// Host data every draw') + """
}
using namespace nx::nvn;

void publish(uint64_t key, bool create=true) {
    std::lock_guard lock(objects_lock());
    note_replaced(key);
    auto& p=objects()[key];
    if (p) defer_object(std::move(p));
    if (create) p=std::make_unique<Texture>();
    else objects().erase(key);
}

void pool(uint64_t key) {
    CPU c{{key,0,0,128}};
    DescriptorPoolInitialize(c);
}
void bind(uint32_t id,uint64_t key,uint32_t mip=0,uint64_t snapshot=0) {
    auto* d=get<DescriptorPool>(1);
    std::lock_guard lock(objects_lock());
    PoolEntry before{};
    if(d->textures.count(id)){
        before.has=true; before.texture=d->textures[id]; before.snapshot=d->snapshots[id];
        before.has_view=true; before.view=d->views[id];
    }
    note_pool_change(1,id,before);
    d->textures[id]=key; d->snapshots[id]=snapshot; d->views[id].base_level=mip;
    PoolEntry after{true,true,key,snapshot,d->views[id]};
    native_pools::texture(1,d,id,current_epoch(),before,after);
}
void test_slots() {
    pool(1); pool(2);
    publish(100); publish(200); publish(300);
    bind(4,100,1); register_info(2,1,{25});
    ReplayScope replay(0);
    auto* empty=handle_slot(1);
    assert(!empty->object && !empty->has_sampler);
    empty->vk_sampler[0]=empty->vk_sampler[1]=empty;
    bind(1,100,3); register_info(2,0,{8});
    auto* first=handle_slot(1);
    assert(first->texture==100 && first->view.base_level==3 && first->sampler.index==8);
    assert(!first->vk_sampler[0] && !first->vk_sampler[1]);
    first->vk_sampler[0]=first->vk_sampler[1]=first;
    bind(1,200,5); register_info(2,0,{9});
    auto* next=handle_slot(1);
    assert(next->texture==200 && next->view.base_level==5 && next->sampler.index==9);
    assert(!next->vk_sampler[0] && !next->vk_sampler[1]);
    // Absent at the mark, first observed after registration, with a stable sampler.
    constexpr auto live=(1u<<20)|7;
    bind(7,100,1);
    assert(handle_slot(live)->texture==100);
    bind(7,200,4);
    assert(handle_slot(live)->texture==200 && handle_slot(live)->view.base_level==4);
    // A sampler can change independently of the texture.
    assert(handle_slot(4)->sampler.index==9);
    register_info(2,0,{10});
    assert(handle_slot(4)->sampler.index==10);
    constexpr auto fixed=(1u<<20)|4;
    auto* marked=handle_slot(fixed);
    marked->vk_sampler[1]=marked;
    bind(4,200,2); register_info(2,1,{26});
    auto* same=handle_slot(fixed);
    assert(same->texture==100 && same->view.base_level==1 && same->sampler.index==25);
    assert(same->vk_sampler[1]==marked);
    publish(400); bind(3,400,0,300);
    assert(handle_slot(3)->texture==400);
    publish(400); get<Texture>(400)->memory=99;
    assert(handle_slot(3)->texture==300);
    publish(400);
    assert(handle_slot(3)->texture==400);
    // Repeated writes to a single late sampler must not consume more hash slots.
    const auto used=g_handle_used;
    for (int i=0; i<1500; ++i) {
        register_info(2,0,{100+i});
        auto* updated=handle_slot(4);
        assert(updated->sampler.index==100+i && updated->texture==100);
        assert(g_handle_used==used && handle_slot(fixed)->vk_sampler[1]==marked);
    }
    auto* old=get<DescriptorPool>(1);
    pool(1);
    assert(get<DescriptorPool>(1)!=old && !handle_slot(fixed)->object);
    bind(4,300,6);
    assert(handle_slot(fixed)->texture==300);
    bind(4,200,7);
    assert(handle_slot(fixed)->view.base_level==7);
    CPU c{{2}}; DescriptorPoolFinalize(c);
    assert(!handle_slot(fixed)->has_sampler);
    pool(2); register_info(2,1,{45});
    assert(handle_slot(fixed)->sampler.index==45 && g_handle_used==used);
}
int main() {
    test_slots();
    pool(1); pool(2);
    constexpr uint64_t early=0x1000, late=0x2000;
    publish(early); bind(early,early); bind(late,late); register_info(2,0,{1});
    {
        ReplayScope replay(0);
        auto first=handle_slot(early)->object;
        assert(first);
        publish(early);
        assert(get<Texture>(early)==first && handle_slot(early)->object==first);
        assert(!handle_slot(late)->object);
        for (int i=0; i<1000; ++i) {
            publish(late);
            auto current=objects()[late].get();
            assert(get<Texture>(late)==current && handle_slot(late)->object==current);
            publish(late);
            auto next=objects()[late].get();
            assert(next!=current && get<Texture>(late)==next && handle_slot(late)->object==next);
            publish(late,false);
            assert(!get<Texture>(late) && !handle_slot(late)->object);
        }
        assert(deferred_objects().size()==2001);
    }
    {
        ReplayScope replay(0);
        assert(deferred_objects().empty());
        assert(handle_slot(early)->object==objects()[early].get());
    }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / 'probe.cpp'
    path.write_text(code)
    exe = path.with_suffix('.exe')
    subprocess.run([os.environ.get('CXX', 'clang++' if os.name == 'nt' else 'c++'), '-std=c++20', str(path), '-o', str(exe)], check=True, cwd=tmp)
    for mode in ('1', '0'):
        for publisher in ('0', '1', '2'):
            env = {k:v for k,v in os.environ.items() if not k.startswith('NX_')}
            env.update(NX_RESOLVE_CACHE=mode, CATHERINE_VULKAN_POOL_PUBLISHER=publisher)
            subprocess.run([str(exe)], env=env, check=True, timeout=15)
            print(f'PASS resolve_cache={mode} publisher={publisher}')
