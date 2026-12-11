"""Compare real byte kernels with the original and inaccessible tail pages."""
from pathlib import Path
import json,subprocess,os
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'Build/native-motion/native-bytes-unroll-test';OUT.mkdir(parents=True,exist_ok=True)
p='Source/native-renderer/cpu_kernels.cpp';s=(ROOT/p).read_text();old=subprocess.check_output(['git','show','HEAD:'+p],cwd=ROOT,text=True)
def function(text,name):
 a=text.index('extern "C" bool NAME(bytes)');b=text.index('extern "C" bool NAME(shapes)',a);return text[a:b].replace('NAME(bytes)',name)
prefix=r'''
#define NOMINMAX
#include <windows.h>
#include <immintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include <cstdlib>
static void hit(unsigned){}
#define CHECK(x)do{if(!(x)){printf("FAIL %d\n",__LINE__);abort();}}while(0)
'''
main=r'''
int main(){
 auto allocate=[](){auto*p=(uint8_t*)VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);CHECK(p);DWORD old;CHECK(VirtualProtect(p+4096,4096,PAGE_NOACCESS,&old));return p;};
 auto*pa=allocate();auto*pb=allocate();unsigned checks=0;
 for(unsigned n=0;n<=512;++n)for(unsigned shift=0;shift<32;++shift){
  auto*a=pa+4096-n;auto*b=pb+4096-n-shift;memset(a,0x71,n);memset(b,0x71,n);
  CHECK(original_bytes(a,b,n)&&candidate_bytes(a,b,n)&&candidate_bytes(b,a,n));++checks;
  if(n<=128){for(unsigned k=0;k<n;++k){b[k]^=0x80;CHECK(!original_bytes(a,b,n)&&!candidate_bytes(a,b,n)&&!candidate_bytes(b,a,n));b[k]^=0x80;++checks;}}
  else for(unsigned k:{0u,n/2,n-1}){b[k]^=0x80;CHECK(!original_bytes(a,b,n)&&!candidate_bytes(a,b,n)&&!candidate_bytes(b,a,n));b[k]^=0x80;++checks;}
 }
 VirtualFree(pa,0,MEM_RELEASE);VirtualFree(pb,0,MEM_RELEASE);
 std::vector<uint8_t>a(32832),b(32832);for(unsigned k=0;k<a.size();++k)a[k]=b[k]=uint8_t(k*97+31);
 for(unsigned n=0;n<8193;++n){unsigned shift=n%64;const auto*x=a.data()+shift,*y=b.data()+shift;CHECK(candidate_bytes(x,y,n)==(memcmp(x,y,n)==0));++checks;if(n){b[shift+n/2]^=1;CHECK(candidate_bytes(x,y,n)==(memcmp(x,y,n)==0));b[shift+n/2]^=1;++checks;}}
 printf("PASS %u exact byte comparisons, variant%d; every short mismatch, misalignment, zero length, vector boundaries, tails and protected pages\n",checks,CPU_VARIANT);
}
'''
(OUT/'check.cpp').write_text(prefix+function(old,'original_bytes')+function(s,'candidate_bytes')+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
for variant in (0,1):
 subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS','-march=x86-64-v2','-DCPU_VARIANT='+str(variant),'-mavx2'if variant else'-mavx',str(OUT/'check.cpp'),'-o',str(OUT/'check.exe')],check=True)
 for unroll in ('0','1'):
  subprocess.run([str(OUT/'check.exe')],check=True,env=dict(os.environ,CATHERINE_NATIVE_BYTES_UNROLL=unroll))
