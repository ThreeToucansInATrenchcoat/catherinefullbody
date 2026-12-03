"""Verify CPU fallback can read GPU-read-only versions and copy on write without changing earlier draw data."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[2];s=(ROOT/'Source/native-renderer/nvn_written_sheep.cpp').read_text()
code=s[s.index('const uint8_t* cpu_view('):s.index('\nint mode107()')]
prefix=r'''
#include <cassert>
#include <array>
#include <map>
#include <vector>
#include <memory>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <cstdio>
struct Upload{int buffer=0;uint64_t offset=0;uint8_t* ptr=nullptr;};
struct Region{uint64_t size=0,cap=0;Upload up,skin_mirror;std::shared_ptr<std::vector<uint8_t>> before;bool gpu_accessed=true,gpu_written=true,pending=false;};
using Regions=std::map<const uint8_t*,Region>;using It=Regions::iterator;Regions g_regions;
struct RegionSpan{It first,last;bool empty()const{return first==last;}bool single()const{return !empty()&&std::next(first)==last;}};
static std::vector<std::unique_ptr<uint8_t[]>> arena;
static unsigned joins=0,invalidations=0,marked=0,dedup=0;
constexpr uint64_t kTail=0x10010;
struct {uint64_t blocked_cpu_reads=0,blocked_cpu_writers=0;}g_skin_mirror_stats;
enum class SkinJoinReason{Read,Write};
RegionSpan overlapping(const uint8_t* p,uint64_t size){auto a=g_regions.end(),b=a;for(auto i=g_regions.begin();i!=g_regions.end();++i)if(i->first<p+size&&i->first+i->second.size>p){if(a==g_regions.end())a=i;b=std::next(i);}return{a,b};}
It containing(const uint8_t*p,uint64_t size,uint64_t,uint64_t,RegionSpan span){if(!span.single())return g_regions.end();auto i=span.first;return p>=i->first&&uint64_t(p-i->first)<=i->second.size&&size<=i->second.size-uint64_t(p-i->first)?i:g_regions.end();}
Upload at(It i,uint64_t offset){auto result=i->second.up;result.ptr+=offset;return result;}
void wait_async_skin_region(Region&r,SkinJoinReason){++joins;if(r.pending){memset(r.up.ptr,0x7a,r.size);r.pending=false;}}
Upload alloc_anchored(uint64_t size,uint64_t){arena.emplace_back(new uint8_t[size]);return {1,0,arena.back().get()};}
Region make_region(const uint8_t*p,uint64_t size,uint64_t cap,uint64_t){Region r;r.size=size;r.cap=cap;r.up=alloc_anchored(cap,0);memcpy(r.up.ptr,p,size);memset(r.up.ptr+size,0,cap-size);r.before=std::make_shared<std::vector<uint8_t>>(p,p+size);return r;}
void mark_written_region(const uint8_t*,uint64_t){++marked;}
void dedup_invalidate(const uint8_t*,uint64_t){++dedup;}
void invalidate_skin_mirror(Region&r){r.skin_mirror={};++invalidations;}
'''
main=r'''
int main(){
 _putenv_s("NX_CPU_LAZY_TAIL","1");
 std::array<uint8_t,128> guest;guest.fill(0x11);
 assert(cpu_view(guest.data(),16)==guest.data());
 Region r=make_region(guest.data(),64,80,0);memset(r.up.ptr,0x33,64);r.gpu_accessed=true;r.gpu_written=false;r.skin_mirror.buffer=1;
 auto old=r.up.ptr;auto before=r.before;g_regions.emplace(guest.data(),r);
 assert(cpu_view(guest.data()+4,16)==old+4);assert(!g_skin_mirror_stats.blocked_cpu_reads);
 It found;assert(find_cpu_destination(guest.data(),32,found));
 auto next=(uint8_t*)ensure_cpu_destination(guest.data(),32,found);assert(next!=old);
 assert(found->second.size==64&&found->second.cap==80&&found->second.before==before);
 assert(!found->second.gpu_written&&!found->second.gpu_accessed&&!found->second.skin_mirror.buffer);
 for(unsigned i=0;i<64;++i){assert(next[i]==0x33);assert(old[i]==0x33);}for(unsigned i=64;i<80;++i)assert(next[i]==0);
 memset(next,0x55,64);for(unsigned i=0;i<64;++i){assert(old[i]==0x33);assert(guest[i]==0x11);}assert(dedup==1);
 assert((uint8_t*)ensure_cpu_destination(guest.data(),32,found)==next);
 assert(!find_cpu_destination(guest.data()+4,16,found));
 auto& active=g_regions.begin()->second;active.gpu_written=true;active.gpu_accessed=true;
 assert(!cpu_view(guest.data(),16));assert(!find_cpu_destination(guest.data(),32,found));
 active.gpu_written=false;active.pending=true;assert(cpu_view(guest.data(),16)==next);assert(!active.pending&&next[0]==0x7a);
 g_regions.clear();assert(find_cpu_destination(guest.data(),32,found));next=(uint8_t*)ensure_cpu_destination(guest.data(),32,found);
 assert(marked==1);assert(next[0]==0x11);assert(!g_regions.begin()->second.gpu_accessed);
 puts("CPU fallback buffer bounds, pending producers, GPU-writer exclusion and immutable earlier draw versions passed");
}
'''
out=ROOT/'Build/cpu-buffer-fallback-test';out.mkdir(exist_ok=True);fixture=out/'fallback.cpp';fixture.write_text(prefix+code+main)
m=json.loads((ROOT/'Source/build-manifest.json').read_text());exe=out/'fallback.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-D_CRT_SECURE_NO_WARNINGS',str(fixture),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
