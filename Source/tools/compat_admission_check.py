"""Check the compiled SSE palette admission against an independent bit oracle."""
from pathlib import Path
import json,subprocess
r=Path(__file__).resolve().parents[2];out=r/'Build/compat-performance';m=json.loads((r/'Source/build-manifest.json').read_text())
out.mkdir(parents=True,exist_ok=True)
t=(r/'Source/native-renderer/native_skin_integration.inc').read_text();start=t.index('#ifndef CATHERINE_COMPAT_CPU',t.index('// Cached sources already'));end=t.index('enum NativePhase',start)
source=r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <immintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
FUNCTION
#define CHECK(x) do{if(!(x))std::abort();}while(0)
int main(){
 auto* p=static_cast<uint8_t*>(VirtualAlloc(nullptr,8192,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));CHECK(p);DWORD old;CHECK(VirtualProtect(p+4096,4096,PAGE_NOACCESS,&old));
 uint32_t seed=0x815af134;uint64_t cases=0;const auto saved=_mm_getcsr();
 for(unsigned count=0;count<=63;++count)for(unsigned trial=0;trial<4096;++trial){
  const unsigned offset=trial%16;auto* bytes=p+4096-count*64-offset;bool expected=true;
  for(unsigned matrix=0;matrix<count;++matrix)for(unsigned lane=0;lane<16;++lane){
   seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;uint32_t value=seed;
   if(trial&1)value&=0x4e7fffff;
   std::memcpy(bytes+matrix*64+lane*4,&value,4);
   if(lane<12&&(value&0x7fffffff)>0x4e800000)expected=false;
  }
  _mm_setcsr(0x1f80|(trial&63)|((trial%4)<<13)|((trial&1)?0x8040:0));const auto csr=_mm_getcsr();
  CHECK(native_palette_valid(bytes,count)==expected);CHECK(_mm_getcsr()==csr);++cases;
 }
 _mm_setcsr(saved);CHECK(VirtualFree(p,0,MEM_RELEASE));std::printf("PASS %llu SSE palette admissions: arbitrary float payloads, ignored row, bounds, alignment and MXCSR\n",(unsigned long long)cases);
}
'''.replace('FUNCTION',t[start:end])
p=out/'admission.cpp';p.write_text(source);exe=out/'admission.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-DCATHERINE_COMPAT_CPU=1','-fms-runtime-lib=static',str(p),'-o',str(exe)],cwd=r,check=True)
subprocess.run([str(exe)],cwd=r,check=True,timeout=30)
