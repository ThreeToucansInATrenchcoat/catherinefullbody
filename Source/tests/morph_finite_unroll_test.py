"""Check actual morph admission predicates, ignored W lanes and page-end bounds."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/morph-finite-test';OUT.mkdir(parents=True,exist_ok=True)
s=(ROOT/'Source/native-renderer/nvn_written_sheep.cpp').read_text()
code=s[s.index('bool finite_morph_inputs_original('):s.index('// These kernels accumulate xyz')]
zero=(ROOT/'Source/imports/timing-audit/pub-native-vertex-range-2026-11-19/zero_morph_checks.inc').read_text()
code+=zero[zero.index('bool finite_zero_morph_source_original('):zero.index('#include "morph_finite_avx.inc"')]
code+=(ROOT/'Source/imports/timing-audit/pub-native-vertex-range-2026-11-19/morph_finite_avx.inc').read_text()
prefix='#include <windows.h>\n#include <immintrin.h>\n#include <cstdint>\n#include <cstdlib>\n#include <cstring>\n#include <cstdio>\n#include <vector>\nextern "C" int catherine_beta_performance_scene(){return 1;}\n'
prefix+='#include <atomic>\nstatic void log(const char*,...){}\n'
main=r'''
unsigned state=0xa0193;
unsigned rng(){state^=state<<13;state^=state>>17;return state^=state<<5;}
#define CHECK(x) do{if(!(x)){printf("FAIL line %d\n",__LINE__);return 1;}}while(0)
int main(){
 unsigned cases=0;const bool avx2=IsProcessorFeaturePresent(PF_AVX2_INSTRUCTIONS_AVAILABLE);
 CHECK(finite_morph_inputs(nullptr,nullptr,0,16));
 for(unsigned count:{1u,2u,3u,4u,5u,7u,8u,15u,16u,17u,63u,64u,65u,513u})
 for(unsigned stride:{16u,32u,48u,64u}){
  std::vector<unsigned> source(count*4),base(count*stride/4);
  for(unsigned repeat=0;repeat<256;++repeat){
   for(auto&x:source)x=rng();for(auto&x:base)x=rng();
   CHECK(finite_morph_inputs((uint8_t*)source.data(),(uint8_t*)base.data(),count,stride)==finite_morph_inputs_original((uint8_t*)source.data(),(uint8_t*)base.data(),count,stride));++cases;
   CHECK(morph_finite_scan::unrolled((uint8_t*)source.data(),count)==finite_zero_morph_source_original((uint8_t*)source.data(),count));++cases;
   if(avx2){const unsigned csr=_mm_getcsr();CHECK(morph_finite_scan::avx((uint8_t*)source.data(),count)==finite_zero_morph_source_original((uint8_t*)source.data(),count));CHECK(_mm_getcsr()==csr);++cases;}
  }
  std::fill(source.begin(),source.end(),0);std::fill(base.begin(),base.end(),0);
  for(unsigned i=0;i<count;++i){source[i*4+3]=0x7fc00001;base[i*stride/4+3]=0xff800000;}
  CHECK(finite_morph_inputs((uint8_t*)source.data(),(uint8_t*)base.data(),count,stride));
  CHECK(morph_finite_scan::unrolled((uint8_t*)source.data(),count));
  if(avx2)CHECK(morph_finite_scan::avx((uint8_t*)source.data(),count));
  for(unsigned i=0;i<count;++i)for(unsigned axis=0;axis<3;++axis){
   source[i*4+axis]=0x7f800000;if(avx2)CHECK(!morph_finite_scan::avx((uint8_t*)source.data(),count));CHECK(!finite_morph_inputs((uint8_t*)source.data(),(uint8_t*)base.data(),count,stride));source[i*4+axis]=0;
   base[i*stride/4+axis]=0xffc00001;CHECK(!finite_morph_inputs((uint8_t*)source.data(),(uint8_t*)base.data(),count,stride));base[i*stride/4+axis]=0;++cases;
  }
 }
 // Put the final permitted record directly against an inaccessible page.
 for(unsigned count=1;count<20;++count)for(unsigned stride:{16u,64u}){
  auto*s=(uint8_t*)VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
  auto*b=(uint8_t*)VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
  CHECK(s&&b);DWORD old;CHECK(VirtualProtect(s+4096,4096,PAGE_NOACCESS,&old));CHECK(VirtualProtect(b+4096,4096,PAGE_NOACCESS,&old));
  CHECK(finite_morph_inputs(s+4096-count*16,b+4096-((count-1)*stride+16),count,stride));
  CHECK(morph_finite_scan::unrolled(s+4096-count*16,count));
  if(avx2)CHECK(morph_finite_scan::avx(s+4096-count*16,count));
  VirtualFree(s,0,MEM_RELEASE);VirtualFree(b,0,MEM_RELEASE);++cases;
 }
 printf("PASS %u morph admission cases, xyz/W rules and guarded page-end reads\n",cases);
}
'''
(OUT/'check.cpp').write_text(prefix+code+main)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
subprocess.run([compiler,'-std=c++20','-O3','-flto=thin','-fuse-ld=lld','-D_CRT_SECURE_NO_WARNINGS',str(OUT/'check.cpp'),'-o',str(OUT/'check.exe')],check=True)
subprocess.run([str(OUT/'check.exe')],check=True)
