"""Exercise the real SPSC recorder's publish, wrap, full-ring and drain paths."""
from pathlib import Path
import json,subprocess,os
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/vulkan-record-ring-test';OUT.mkdir(parents=True,exist_ok=True)
s=(ROOT/'Source/imports/timing-audit/performance-2026-11-16/cmd174/cmdthread86.cpp').read_text()
body=s[s.index('constexpr size_t kRing'):s.index('PFN_vkCmdBeginConditionalRendering2EXT')]
body=body.replace('constexpr size_t kRing = size_t(32) << 20;', 'constexpr size_t kRing = 32768;')
prefix=r'''
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>
#include <immintrin.h>
#include <atomic>
#include <mutex>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <thread>
#include <array>
#define CHECK(x)do{if(!(x)){printf("FAIL %d\n",__LINE__);abort();}}while(0)
'''
main=r'''
alignas(64)uint8_t storage[kRing];std::atomic<unsigned>executed{0};
struct Payload{unsigned index;std::array<uint32_t,79>words;};
struct Execute{void operator()(const Payload&p)const{
 CHECK(executed.load(std::memory_order_relaxed)==p.index);
 for(unsigned n=0;n<p.words.size();++n)CHECK(p.words[n]==(p.index*73129u+n*9173u));
 if(p.index%71==0)for(unsigned n=0;n<64;++n)_mm_pause();
 executed.fetch_add(1,std::memory_order_relaxed);
}};
int main(){g_ring=storage;std::thread(worker).detach();Sleep(10);constexpr unsigned count=60000;
 for(unsigned n=0;n<count;++n){Payload p;p.index=n;for(unsigned k=0;k<p.words.size();++k)p.words[k]=n*73129u+k*9173u;push(p,Execute{});memset(&p,0xa5,sizeof p);
  if(n%137==0){drain();CHECK(executed.load()==n+1);}
 }
 drain();CHECK(executed.load()==count&&g_read.load()==g_local_write&&g_deferred.load()==count);
 printf("PASS %u ordered owned records, publish%u, forced drains, full32KB ring and wraps; inline help %llu\n",count,32u,(unsigned long long)g_helped164);
}
'''
(OUT/'check.cpp').write_text(prefix+body+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
sync=sorted(Path('C:/Program Files (x86)/Windows Kits/10/Lib').glob('*/um/x64/synchronization.lib'))[-1]
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS',str(OUT/'check.cpp'),str(sync),'-o',str(OUT/'check.exe')],check=True)
for help in ('0','1'):
 subprocess.run([str(OUT/'check.exe')],check=True,env=dict(os.environ,CATHERINE_PARALLEL164=help))
