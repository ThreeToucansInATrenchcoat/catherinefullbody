"""Fault and throughput checks for the actual native-motion reader under release LTO."""
from pathlib import Path
import json, subprocess

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/guarded-read-test'
OUT.mkdir(parents=True,exist_ok=True)
source=(ROOT/'Source/native-motion/direct_speed.cpp').read_text()
begin=source.index('// Same guarantee as catherine_host_read')
end=source.index('int guarded_host_read',begin)
code='#include <windows.h>\n#include <cstring>\n#include <cstdint>\n#include <cstdio>\n'+source[begin:end]
code+=r'''
#define CHECK(x) do { if(!(x)){printf("FAIL line %d\n",__LINE__);++failures;} } while(0)
int main(){
 int failures=0;
 char*reserved=(char*)VirtualAlloc(nullptr,65536,MEM_RESERVE,PAGE_READWRITE);
 char*inaccessible=(char*)VirtualAlloc(nullptr,65536,MEM_RESERVE|MEM_COMMIT,PAGE_NOACCESS);
 char*data=(char*)VirtualAlloc(nullptr,65536,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
 CHECK(reserved&&inaccessible&&data);if(failures)return failures;
 DWORD old;CHECK(VirtualProtect(data+4096,4096,PAGE_NOACCESS,&old));
 data[100]=42;uint64_t value=0;
 CHECK(!native_guarded_read(nullptr,&value,8));
 CHECK(!native_guarded_read(reserved,&value,8));
 CHECK(!native_guarded_read(inaccessible,&value,8));
 CHECK(!native_guarded_read((void*)0x7ffffffff000ull,&value,8));
 CHECK(!native_guarded_read(data+4094,&value,8));
 CHECK(native_guarded_read(data+96,&value,8)&&((unsigned char*)&value)[4]==42);
 for(int i=0;i<100000;++i)if(native_guarded_read(inaccessible+(i&4095),&value,8)){++failures;break;}
 LARGE_INTEGER hz,a,b;QueryPerformanceFrequency(&hz);QueryPerformanceCounter(&a);
 volatile uint64_t sum=0;
 for(int i=0;i<1000000;++i){native_guarded_read(data+((i&255)*8),&value,8);sum=sum+value;}
 QueryPerformanceCounter(&b);double fast=1000.*(b.QuadPart-a.QuadPart)/hz.QuadPart;
 QueryPerformanceCounter(&a);
 for(int i=0;i<1000000;++i){SIZE_T got;ReadProcessMemory(GetCurrentProcess(),data+((i&255)*8),&value,8,&got);sum=sum+value;}
 QueryPerformanceCounter(&b);double slow=1000.*(b.QuadPart-a.QuadPart)/hz.QuadPart;
 VirtualFree(reserved,0,MEM_RELEASE);VirtualFree(inaccessible,0,MEM_RELEASE);VirtualFree(data,0,MEM_RELEASE);
 printf("failures=%d; 1M reads guarded=%.2fms system=%.2fms\n",failures,fast,slow);
 return failures;
}
'''
(OUT/'reader.cpp').write_text(code)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O3','-flto=thin','-fuse-ld=lld',str(OUT/'reader.cpp'),'-o',str(OUT/'reader.exe')],check=True)
subprocess.run([str(OUT/'reader.exe')],check=True)
