"""Execute original/new geometry residency with live-byte and lifetime checks."""
from pathlib import Path
import json,subprocess,os
r=Path(__file__).resolve().parents[2];e=r/'Build/experiments/native-night-20261127'
old=(e/'watched-geometry-before-exact.inc').read_text();new=(r/'Source/imports/graphics/src/nvn/watched-geometry-arena.inc').read_text()
create='''bool create(){if(attempted)return shadow!=nullptr;attempted=true;buffer=next_buffer++;mapped=static_cast<uint8_t*>(std::malloc(kArenaSize));shadow=static_cast<uint8_t*>(std::malloc(kArenaSize));return mapped&&shadow;}'''
parts=[]
for name,source,mode in [('reference',old,0),('candidate',new,1),('oracle',new,2)]:
 source=source.replace('#include "watched-geometry-allocation.inc"',create)
 source=source.replace('return value?unsigned(std::atoi(value)):0u;',f'return {mode}u;')
 parts.append('namespace '+name+' {\n'+source+'\n}')
test=r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <unordered_map>
#include <vector>
#include <immintrin.h>
#include "catherine_heap_watch.h"
using VkBuffer=uint64_t;using VkDeviceMemory=uint64_t;
constexpr uint64_t VK_NULL_HANDLE=0;
struct Upload {uint64_t buffer=0,offset=0;uint8_t* ptr=nullptr;};
namespace nx::vk {}
namespace plat {uint64_t monotonic_ns(){return 1;}}
static void log(const char*,...){}
[[noreturn]]static void fatal(const char* s){fprintf(stderr,"%s\n",s);abort();}
static uint64_t next_buffer=1,allocation_epoch=1,completed=0;
static bool pin_allowed=true,fail_query=false,source_readable=true;
static uint8_t* source_heap;
static constexpr uint64_t zone=1ull<<20,committed_bytes=4ull<<20;
static std::array<uint64_t,3> query_counts{};
#ifndef _WIN32
static std::array<bool,1024> dirty{};
#endif
bool async_gpu(){return true;}bool pipelined(){return false;}
uint64_t gpu_serial(){return completed;}uint64_t frame_completed(){return completed;}
extern "C" int catherine_heap_watch_active(){return 1;}
extern "C" int catherine_heap_watch_begin(uint64_t address,uint64_t bytes,uint64_t* epoch){
 if(!pin_allowed||address<CATHERINE_HEAP_WATCH_BASE||address-CATHERINE_HEAP_WATCH_BASE>committed_bytes||bytes>committed_bytes-(address-CATHERINE_HEAP_WATCH_BASE))return 0;*epoch=allocation_epoch;return 1;}
extern "C" void catherine_heap_watch_end(){}
extern "C" int catherine_heap_watch_readable_held(uint64_t,uint64_t){return source_readable;}
#ifdef _WIN32
static UINT test_watch(DWORD flags,void* address,SIZE_T bytes,void** pages,ULONG_PTR* count,DWORD* granularity){
 const unsigned group=unsigned((uintptr_t(address)-CATHERINE_HEAP_WATCH_BASE)/zone);if(group<3)++query_counts[group];
 const UINT result=GetWriteWatch(flags,address,bytes,pages,count,granularity);return fail_query?1:result;}
#define GetWriteWatch test_watch
#else
extern "C" int catherine_heap_watch_query(uint64_t address,uint64_t bytes,void** pages,size_t* count){
 const unsigned group=unsigned((address-CATHERINE_HEAP_WATCH_BASE)/zone);if(group<3)++query_counts[group];size_t n=0;
 for(uint64_t at=address;at<address+bytes;at+=4096){const auto index=(at-CATHERINE_HEAP_WATCH_BASE)/4096;if(dirty[index]){if(n>=*count)return 0;pages[n++]=(void*)at;dirty[index]=false;}}
 *count=n;return !fail_query;}
#endif
static void write_byte(uint64_t offset,uint8_t value){for(unsigned group=0;group<3;++group){auto* p=source_heap+zone*group+offset;*static_cast<volatile uint8_t*>(p)=value;
#ifndef _WIN32
 dirty[(zone*group+offset)/4096]=true;
#endif
}}
PARTS
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Geometry compare failed line %d frame %u key %u: %s\n",__LINE__,frame_number,key_number,#x);abort();}}while(0)
static unsigned frame_number,key_number;
static uint64_t rng=0x134dc85e911103c7ull;
static uint32_t next(){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return uint32_t(rng);}
template<class Arena>std::vector<uint8_t> materialize(Arena& arena,unsigned group,uint64_t offset,uint64_t size,uint64_t padded,uint64_t generation,bool index){
 const auto* p=source_heap+group*zone+offset;auto upload=arena.lookup({p,size,padded},generation,index);std::vector<uint8_t> out(padded),expected(padded);std::memcpy(expected.data(),p,size);
 if(upload.buffer){CHECK(upload.ptr);std::memcpy(out.data(),upload.ptr,padded);}else std::memcpy(out.data(),p,size);
 CHECK(out==expected);return out;}
int main(){
#ifdef _WIN32
 source_heap=static_cast<uint8_t*>(VirtualAlloc((void*)CATHERINE_HEAP_WATCH_BASE,CATHERINE_HEAP_WATCH_SIZE,MEM_RESERVE|MEM_WRITE_WATCH,PAGE_NOACCESS));CHECK(source_heap);
 CHECK(VirtualAlloc(source_heap,committed_bytes,MEM_COMMIT,PAGE_READWRITE)==source_heap);
#else
 source_heap=static_cast<uint8_t*>(mmap((void*)CATHERINE_HEAP_WATCH_BASE,CATHERINE_HEAP_WATCH_SIZE,PROT_NONE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0));CHECK(source_heap!=MAP_FAILED);CHECK(mprotect(source_heap,committed_bytes,PROT_READ|PROT_WRITE)==0);dirty.fill(true);
#endif
 for(uint64_t at=0;at<zone;++at){const uint8_t value=uint8_t(at*13+(at>>9));for(unsigned group=0;group<3;++group)source_heap[group*zone+at]=value;}
 reference::GeometryArena original;candidate::GeometryArena fast;oracle::GeometryArena checked;unsigned calls=0;
 for(frame_number=1;frame_number<=220;++frame_number){
  pin_allowed=frame_number%17!=0;fail_query=frame_number%29==0;
  if(frame_number%37==0)++allocation_epoch;
  if(frame_number%11==0)for(unsigned k=0;k<7;++k)write_byte(next()%100000,uint8_t(next()));
  if(frame_number%13==0){const uint64_t at=next()%100000;write_byte(at,source_heap[at]);}
  if(frame_number%7==0){const uint64_t at=(next()%24)*4096;original.invalidate(source_heap+at,4096);fast.invalidate(source_heap+zone+at,4096);checked.invalidate(source_heap+zone*2+at,4096);}
  if(frame_number==101){original.drain_serial=fast.drain_serial=checked.drain_serial=9;completed=8;}
  if(frame_number==102)completed=9;
  if(frame_number==217)original.disabled=fast.disabled=checked.disabled=true;
  for(unsigned pass=0;pass<2;++pass)for(key_number=0;key_number<16;++key_number){
   const uint64_t offset=uint64_t(key_number%8)*4096,size=key_number<8?32768:65536,padded=size+(key_number%3==0?4096:0);
   const auto a=materialize(original,0,offset,size,padded,frame_number,key_number&1);
   const auto b=materialize(fast,1,offset,size,padded,frame_number,key_number&1);
   const auto c=materialize(checked,2,offset,size,padded,frame_number,key_number&1);
   CHECK(a==b&&a==c);++calls;
  }
 }
 CHECK(fast.stats.exact_hits>100&&checked.stats.exact_verified>100);CHECK(query_counts[0]>query_counts[1]&&query_counts[0]>query_counts[2]);
 CHECK(checked.stats.exact_gpu_proofs>0&&checked.stats.exact_gpu_proofs<checked.stats.exact_verified);
 // Prove a known stale slot cannot survive a clean query after a byte mismatch.
 // Reset dirty state externally to model missing/consumed OS notifications.
 pin_allowed=true;fail_query=false;
 candidate::GeometryArena missing;oracle::GeometryArena missing_checked;
 for(unsigned frame=1;frame<=4;++frame){materialize(missing,1,0,32768,36864,frame,false);materialize(missing_checked,2,0,32768,36864,frame,false);}
 write_byte(13,uint8_t(source_heap[13]^0x59));
 for(unsigned group=1;group<=2;++group){
#ifdef _WIN32
  CHECK(ResetWriteWatch(source_heap+zone*group,32768)==0);
#else
  for(unsigned page=0;page<8;++page)dirty[group*zone/4096+page]=false;
#endif
 }
 materialize(missing,1,0,32768,36864,5,false);materialize(missing_checked,2,0,32768,36864,5,false);
 CHECK(missing.stats.invalidated==1&&missing_checked.stats.invalidated==1);
 for(unsigned frame=6;frame<=9;++frame){materialize(missing,1,0,32768,36864,frame,false);materialize(missing_checked,2,0,32768,36864,frame,false);}
 CHECK(missing_checked.stats.exact_gpu_proofs==2);
 // A clean resident upload remains usable without reading protected CPU pages.
 source_readable=false;
 for(unsigned group=1;group<=2;++group){
#ifdef _WIN32
  DWORD previous;CHECK(VirtualProtect(source_heap+zone*group,32768,PAGE_NOACCESS,&previous));
#else
  CHECK(mprotect(source_heap+zone*group,32768,PROT_NONE)==0);
#endif
 }
 auto protected_fast=missing.lookup({source_heap+zone,32768,36864},10,false);
 auto protected_checked=missing_checked.lookup({source_heap+zone*2,32768,36864},10,false);
 CHECK(protected_fast.buffer&&protected_checked.buffer);
 CHECK(std::memcmp(protected_fast.ptr,protected_checked.ptr,36864)==0);
 CHECK(missing.stats.exact_unreadable==1&&missing_checked.stats.exact_unreadable==1);
 printf("Geometry residency: %u complete byte/padding comparisons across original/fast/oracle, hits %llu/%llu; queries %llu -> %llu/%llu; writes, overlapping pages, same-byte writes, allocation epochs, query failure, software invalidation, pin denial and retired arena reuse passed\n",calls,(unsigned long long)fast.stats.exact_hits,(unsigned long long)checked.stats.exact_verified,(unsigned long long)query_counts[0],(unsigned long long)query_counts[1],(unsigned long long)query_counts[2]);
}
'''.replace('PARTS','\n'.join(parts))
out=r/'Build/geometry-compare-check';out.mkdir(exist_ok=True);p=out/'check.cpp';p.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text());unit=next(u for u in m['units']if u['id']==256);includes=[v for v in unit['command']if v.startswith('-I')];exe=out/'check.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-DNOMINMAX',*includes,str(p),'-o',str(exe)],cwd=r,check=True)
subprocess.run([str(exe)],cwd=r,check=True,timeout=90,env={**os.environ,'NX_WATCHED_GEOMETRY_VERIFY':'1'})
