"""Run the active host's heap pin and SVC permission paths against real mappings."""
from pathlib import Path
import json,subprocess
r=Path(__file__).resolve().parents[2]
s=(r/'Source/imports/timing-audit/performance-2026-11-16/guest-lookup-cache/host.c').read_text(encoding='utf-8')
helpers=s[s.index('static void *heap, *alias;'):s.index('static struct {uint64_t address,size;uint32_t permission;}')]
blocks=[]
for start,end in [(' if(imm==1) {',' if (imm==8)'),(' if (imm==5) {',' if (imm==6 && c->x[2]>=0x3000100000ull'),(' if(imm==0x13 && c->x[0]==300',' if(imm==6 && c->x[2]>=0x3040000000ull')]:
 a=s.index(start);blocks.append(s[a:s.index(end,a)])
test=r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define CATHERINE_HIGH_REFRESH_BUILD 1
#ifdef _WIN32
#include <windows.h>
#else
#include "guest_host.h"
#include <sys/mman.h>
#include <sys/random.h>
#include <pthread.h>
// The production VM adapter, including its separate mapping lock.
ADAPTER
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <thread>
#include <atomic>
#include <chrono>
#include "catherine_heap_watch.h"
HELPERS
struct TestCpu { uint64_t x[32]{}; };
static uint64_t rt_ticks(){return 0;}
static void svc(TestCpu* c,uint32_t imm) {
BLOCKS
unhandled: c->x[0]=UINT64_MAX;
}
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Heap permission test failed line %d: %s\n",__LINE__,#x);abort();}}while(0)
static TestCpu call(unsigned imm,uint64_t x0,uint64_t x1,uint64_t x2=0,uint64_t x3=0){TestCpu c;c.x[0]=x0;c.x[1]=x1;c.x[2]=x2;c.x[3]=x3;svc(&c,imm);return c;}
int main(){
 heap=VirtualAlloc((void*)CATHERINE_HEAP_WATCH_BASE,CATHERINE_HEAP_WATCH_SIZE,MEM_RESERVE,PAGE_NOACCESS);CHECK(heap);heap_watch_enabled=1;
 const uint64_t base=(uintptr_t)heap,alias_address=0x3000100000ull;
 CHECK(VirtualAlloc((void*)alias_address,2ull<<20,MEM_RESERVE,PAGE_NOACCESS));
 CHECK(call(1,0,2ull<<20).x[0]==0);
 uint64_t epoch;CHECK(catherine_heap_watch_begin(base,8192,&epoch));CHECK(catherine_heap_watch_readable_held(base,8192));
 CHECK(!catherine_heap_watch_readable_held(base-1,1));CHECK(!catherine_heap_watch_readable_held(base,UINT64_MAX));CHECK(!catherine_heap_watch_readable_held(base,0));
 // Mapping/protecting must wait for a previously admitted CPU reader.
 std::atomic<bool> started=false,done=false;
 std::thread protect([&]{started=true;CHECK(call(4,alias_address,base,8192).x[0]==0);done=true;});
 while(!started)std::this_thread::yield();std::this_thread::sleep_for(std::chrono::milliseconds(30));CHECK(!done);CHECK(catherine_heap_watch_readable_held(base,8192));catherine_heap_watch_end();protect.join();
 CHECK(catherine_heap_watch_begin(base,8192,&epoch));const auto before_epoch=epoch;CHECK(!catherine_heap_watch_readable_held(base,8192));CHECK(catherine_heap_watch_readable_held(base+8192,4096));catherine_heap_watch_end();
 memset((void*)alias_address,0x97,8192);
 // Restore waits for pins too; published readable bytes must already be restored.
 CHECK(catherine_heap_watch_begin(base,8192,&epoch));started=false;done=false;
 std::thread restore([&]{started=true;CHECK(call(5,alias_address,base,8192).x[0]==0);done=true;});
 while(!started)std::this_thread::yield();std::this_thread::sleep_for(std::chrono::milliseconds(30));CHECK(!done);CHECK(!catherine_heap_watch_readable_held(base,8192));catherine_heap_watch_end();restore.join();
 CHECK(catherine_heap_watch_begin(base,8192,&epoch));CHECK(epoch==before_epoch&&catherine_heap_watch_readable_held(base,8192));for(unsigned i=0;i<8192;++i)CHECK(((uint8_t*)heap)[i]==0x97);catherine_heap_watch_end();
 // Permission-only failures cannot publish a false readable state or leak locks.
 CHECK(call(4,alias_address,base,8192).x[0]==0);
 CHECK(call(4,alias_address,base,8192).x[0]==0xd401);
 CHECK(catherine_heap_watch_begin(base,8192,&epoch));CHECK(!catherine_heap_watch_readable_held(base,8192));catherine_heap_watch_end();
 CHECK(call(1,0,4ull<<20).x[0]==0);CHECK(catherine_heap_watch_begin(base,8192,&epoch));CHECK(!catherine_heap_watch_readable_held(base,8192));catherine_heap_watch_end();
 CHECK(call(5,alias_address,base,8192).x[0]==0);
 // A blocked isolated page above the current logical end survives later growth.
 CHECK(call(1,0,2ull<<20).x[0]==0);CHECK(call(0x13,300,base+(3ull<<20),4096,1).x[0]==0);
 CHECK(call(4,alias_address,base+(3ull<<20),4096).x[0]==0xd401); // RO source rejected.
 DWORD old;CHECK(VirtualProtect((void*)(base+(3ull<<20)),4096,PAGE_READWRITE,&old));
 CHECK(call(4,alias_address,base+(3ull<<20),4096).x[0]==0);
 CHECK(call(1,0,4ull<<20).x[0]==0);CHECK(catherine_heap_watch_begin(base+(3ull<<20),4096,&epoch));CHECK(!catherine_heap_watch_readable_held(base+(3ull<<20),4096));catherine_heap_watch_end();
 CHECK(call(5,alias_address,base+(3ull<<20),4096).x[0]==0);
 // Shrink discards old exceptions, while overflow-safe intersections stay bounded.
 CHECK(call(4,alias_address,base+(3ull<<20),4096).x[0]==0);CHECK(call(1,0,2ull<<20).x[0]==0);CHECK(call(1,0,4ull<<20).x[0]==0);
 CHECK(catherine_heap_watch_begin(base+(3ull<<20),4096,&epoch));CHECK(catherine_heap_watch_readable_held(base+(3ull<<20),4096));catherine_heap_watch_end();
 heap_watch_permission_begin();heap_watch_permission_set(0,base,0);heap_watch_permission_set(UINT64_MAX-4095,UINT64_MAX,0);heap_watch_permission_end();
 CHECK(catherine_heap_watch_begin(base,4096,&epoch));CHECK(catherine_heap_watch_readable_held(base,4096));catherine_heap_watch_end();
 heap_watch_permission_begin();heap_watch_permission_set(base-4096,8192,0);heap_watch_permission_end();
 CHECK(catherine_heap_watch_begin(base,8192,&epoch));CHECK(!catherine_heap_watch_readable_held(base,1));CHECK(catherine_heap_watch_readable_held(base+4096,4096));catherine_heap_watch_end();
 puts("Heap permission paths: actual SVC1/4/5/13, pin/protect contention, restore ordering, blocked-page growth, shrink, failures and clipped/overflow ranges passed");
}
'''
adapter=(r/'Source/platform/guest_host_linux.inc').read_text(encoding='utf-8')
# Use the real mapping/protection implementation, with write-watch reservation
# startup unreachable in this test's ordinary mmap reservation.
adapter=adapter[adapter.index('// The guest runtime owns'):adapter.index('struct CatherineHostHandle')]
adapter=adapter.replace('start_guest_write_watch(result, size)','0')
test=test.replace('ADAPTER',adapter).replace('HELPERS',helpers).replace('BLOCKS','\n'.join(blocks).replace('unsigned char *memory=VirtualAlloc(', 'unsigned char *memory=(unsigned char*)VirtualAlloc('))
out=r/'Build/heap-permission-check';out.mkdir(exist_ok=True);p=out/'check.cpp';p.write_text(test,encoding='utf-8')
m=json.loads((r/'Source/build-manifest.json').read_text(encoding='utf-8'));u=m['units'][0];includes=[v for v in u['command']if v.startswith('-I')];exe=out/'check.exe'
subprocess.run([m['linker'],'-O2','-std=c++20','-fms-runtime-lib=static','-I'+str(r/'Source/platform'),*includes,str(p),'-o',str(exe)],cwd=r,check=True)
subprocess.run([str(exe)],cwd=r,check=True,timeout=30)
