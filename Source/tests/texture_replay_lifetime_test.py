"""Exercise the renderer's replay and handle caches without a Vulkan device."""
import json
import os
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = json.loads((root / 'Source/build-manifest.json').read_text())

def local(path):
    return root / path.split('C:/catherine/recomp/')[1]

def compiled_source(unit_id, expected):
    unit = next(u for u in manifest['units'] if u['id'] == unit_id)
    source = unit['source']
    assert source in unit['command']
    # Clang searches the last overlay first. Check the selected source against
    # the tracked dependencies so a redirected translation unit fails this test.
    for index in reversed(range(len(unit['command']))):
        if unit['command'][index] != '-ivfsoverlay':
            continue
        overlay = json.loads(local(unit['command'][index+1]).read_text())
        match = next((r for r in overlay['roots'] if r['name'].lower() == source.lower()), None)
        if match:
            source = match['external-contents']
            break
    assert source in unit['dependencies'] and source.endswith('/' + expected), source
    return local(source).read_text()

def dependency(unit_id, filename):
    unit = next(u for u in manifest['units'] if u['id'] == unit_id)
    path, = [d for d in unit['dependencies'] if d.endswith('/' + filename)]
    return local(path).read_text()

header = dependency(188, 'nvn.h')
images = compiled_source(182, 'nvn_image_shadow_quality.cpp')
versions = compiled_source(183, 'nvn_incarnation_native_resources.cpp')
life = compiled_source(188, 'nvn_objects_compound_views.cpp')
samplers = compiled_source(196, 'nvn_sampler_objects_native_builders.cpp')
sets = compiled_source(198, 'nvn_sets_c02_uniform.cpp')
objects = compiled_source(206, 'nvn_trace_publisher.cpp')
pools = dependency(188, 'native_pool_publisher.h')
for unit_id in (196, 198, 206):
    assert pools == dependency(unit_id, 'native_pool_publisher.h')
# Run the competing replacement immediately before acquisition of the write lock.
header = header.replace('void lock() { m.lock()', 'void lock() { if (before_lock) before_lock(); m.lock()')

def section(source, start, end):
    begin = source.index(start)
    return source[begin:source.index(end, begin)]

# Stub GPU types and sampler compilation. Exercise both production pool lookup paths.
code = """
#define _CRT_SECURE_NO_WARNINGS
#include <atomic>
#include <map>
#include <deque>
#include <unordered_set>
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
void (*before_lock)() = nullptr;
namespace plat { uint64_t now=1; uint64_t monotonic_ns(){return now;} }
struct GpuImage {};
int retired_count=0;
void retire_gpu_image(std::shared_ptr<GpuImage> image){assert(image);++retired_count;}
void fatal(const char*) { abort(); }
void log(const char*, ...) {}
namespace native_pools { void drained(uint64_t); }
""" + section(header, 'struct Object {', 'void drain_objects();') + """
struct Texture : Object {
    std::shared_ptr<GpuImage> image;
    std::atomic<uint64_t> last_sampled{0};
    int memory=0,width=0,height=0,depth=0,levels=0,target=0,format=0;
    int flags=0,samples=0,depth_stencil_mode=0,stride=0,pool=0,offset=0,storage_size=0,gpu=0,block_height_gobs=0;
    int swizzle[4]{};
    std::atomic<uint32_t> pool_swizzle{0};
};
struct SamplerInfo { int index=0; };
struct Sampler : Object { SamplerInfo info; };
""" + section(images,'struct StorageKey {','GpuImage* image_from_texture_scaled_original') + """
""" + section(images, 'void prune_live_images()', '}  // namespace nx::nvn') + """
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
bool trace_textures(){return false;}
ViewInfo read_view(CPU&,uint64_t level){ViewInfo v{};v.base_level=uint32_t(level);return v;}
auto& pool_textures(){static std::map<uint64_t,std::unordered_set<uint64_t>> values;return values;}
""" + section(life,'// Pool registrations by texture:', '// NVN pools hold') + section(
    life,'constexpr uint64_t kSnapshot =', '// A kept texture no slot') + section(
    life,'void drain_snapshot_images(', '}  // namespace nx::nvn') + section(
    life,'void release_kept(', '// nvnTextureWriteTexels') + section(
    life,'void unregister_slot(', 'void DescriptorPoolGetMemoryPool(') + section(
    samplers,'void register_info(', 'void RegisterSamplerBuilder(') + section(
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
void test_retirement() {
    pool(1);pool(2);
    publish(101);publish(102);
    CPU first{{1,7,101,3}}, second{{2,8,101,0}}, missing{{1,7,999,0}};
    TexturePoolRegister(first);TexturePoolRegister(second);
    auto snapshot=get<DescriptorPool>(1)->snapshots.at(7);
    auto other=get<DescriptorPool>(2)->snapshots.at(8);
    assert(g_registered.at(101).size()==2);
    {
        ReplayScope replay(0);
        TexturePoolRegister(missing);
        assert(!get<DescriptorPool>(1)->snapshots.count(7));
        assert(!objects().count(snapshot) && get<Texture>(snapshot));
        assert(g_registered.at(101).size()==1 && objects().count(other));
        CPU finish{{2}};
        DescriptorPoolFinalize(finish);
        assert(!objects().count(other) && get<Texture>(other));
        assert(!g_registered.count(101) && !g_snapshots_of.count(101));
    }
    {
        ReplayScope replay(0);
        assert(!get<Texture>(snapshot) && !get<Texture>(other));
        assert(!handle_slot(7)->object);
    }
    for(int i=0;i<500;++i){
        first.x[2]=101+i%2;
        TexturePoolRegister(first);
        TexturePoolRegister(first);
        assert(g_registered.size()==1 && g_registered.at(first.x[2]).size()==1);
        assert(g_snapshots_of.size()==1 && g_snapshots_of.at(first.x[2]).size()==1);
        auto key=get<DescriptorPool>(1)->snapshots.at(7);
        pool(1);
        assert(!objects().count(key) && g_registered.empty() && g_snapshots_of.empty());
    }
    ReplayScope drained(0);
    assert(deferred_objects().empty());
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
void test_cache_cleanup() {
    pool(2);
    register_info(2,3,{11});
    auto* old=get<DescriptorPool>(2);
    static uint64_t mark;
    before_lock=[](){
        before_lock=nullptr;
        pool(2);
        register_info(2,3,{22});
        mark=current_epoch();
    };
    register_info(2,3,{33});
    auto* fresh=get<DescriptorPool>(2);
    assert(old!=fresh && old->samplers.at(3).index==11 && fresh->samplers.at(3).index==33);
    SamplerSlot ss;
    assert(sampler_entry_at(2,3,mark,ss) && ss.has && ss.info.index==22);
    auto source=std::make_unique<Sampler>(); source->info.index=44;
    objects()[900]=std::move(source);
    CPU reg{{2,3,900}};
    RegisterSampler(reg);
    assert(fresh->samplers.at(3).index==44);

    std::vector<uint64_t> keys;
    for(int i=0;i<120;++i){
        auto guest=uint64_t(1000+i);
        publish(guest);
        auto* t=get<Texture>(guest);
        t->target=8;t->image=std::make_shared<GpuImage>();
        {
            std::lock_guard guard(objects_lock());
            keys.push_back(make_snapshot(guest));
            hand_image_to_snapshots(guest);
        }
        publish(guest,false);
        assert(!get<Texture>(keys.back())->image);
    }
    {ReplayScope drain(0);}
    assert(g_snapshot_images.size()==120 && g_snapshot_transfers.empty());
    plat::now+=3000000000ull;
    auto* hot=get<Texture>(keys.front());
    hot->last_sampled=plat::now;
    auto* changed=get<Texture>(keys.back());
    changed->image=std::make_shared<GpuImage>();
    for(int i=0;i<16;++i){ReplayScope drain(0);}
    assert(hot->image && changed->image && retired_count==118 && g_snapshot_images.size()==1);
    plat::now+=3000000000ull;
    {ReplayScope drain(0);}
    assert(!hot->image && retired_count==119 && g_snapshot_images.empty());
    auto alive=std::make_shared<GpuImage>();
    g_live_images[StorageKey{1}]=alive;
    for(unsigned i=2;i<5000;++i){
        sweep_live_images(4);
        g_live_images[StorageKey{i}]=std::make_shared<GpuImage>();
    }
    assert(g_live_images.size()<=3);
    {ReplayScope drain(0);}
    assert(g_live_images.size()==1 && g_live_images.begin()->second.lock()==alive);
    alive.reset();
    {ReplayScope drain(0);}
    assert(g_live_images.empty());
}
int main() {
    test_cache_cleanup();
    test_retirement();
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
