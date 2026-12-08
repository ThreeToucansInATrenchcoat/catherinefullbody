"""Run Class7's actual embedded controller with the observed 0/0 ID fields.

The fixture feeds the controller's virtual flags and records real vector-job
submissions. It checks authored allocation cadence while the job itself remains
native; changing every callback to 30 Hz would fail the surrounding service test.
"""
import argparse
import json
from pathlib import Path
import re
import subprocess

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',type=Path,default=ROOT/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/class9-environment-feedback-1795300671307149800/candidate/main11-boss-camera-presentation.c')
parser.add_argument('--output-dir',type=Path,default=ROOT/'Build/native-motion/class7-controller-callback-test')
a=parser.parse_args();a.output_dir.mkdir(parents=True,exist_ok=True)
text=a.source.read_text();start=text.index('void f_70001877d0(Cpu *c) {');stop=text.index('\nvoid ',start+30);callback=text[start:stop]
calls=sorted(set(re.findall(r'(f_[0-9a-f]+)\(c\)',callback)))
code=r'''
#include "cpu.h"
#include "simd.h"
#include "app_elapsed.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <initializer_list>
static unsigned high,tick,legacy,jobs,services;
static float dt;
static unsigned char app[128],constants[0x2000];
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static unsigned char* memory(uint64_t p){
 if(p==0x7000d06360ull)return (unsigned char*)&legacy;
 if(p==0x70031cc1e8ull)return (unsigned char*)&dt;
 if(p>=0x7000719000ull&&p<0x700071b000ull)return constants+p-0x7000719000ull;
 return (unsigned char*)(uintptr_t)p;
}
#undef LD8
#undef LD32
#define LD8(p) (*(uint8_t*)memory(p))
#define LD32(p) (*(uint32_t*)memory(p))
int catherine_high_refresh_active(void){return high;}
unsigned catherine_timing_tick(void){return tick;}
void rt_dispatch(Cpu*c){++services;c->x[0]=(c->x[1]==1||c->x[1]==0x4000);}
void rt_udf(Cpu*,uint64_t){abort();}
void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void f_7000197280(Cpu*){++jobs;}
'''
for name in calls:
    if name not in ('f_700009c1a0','f_7000197280'):
        code+='void '+name+'(Cpu*){abort();}\n'
code+=callback+r'''
int main(){
 alignas(16) unsigned char parent[0x1000],stack[0x2000];
 uint64_t flags_vt[16]={0};flags_vt[0x30/8]=0x1234;
 for(unsigned rate:{30u,60u,120u,240u})for(unsigned ids:{0u,1u,2u,3u,4u,5u}){
  memset(parent,0,sizeof parent);high=rate>30;dt=1.f/rate;jobs=services=0;
  const uint64_t owner=(uintptr_t)parent,controller=owner+(ids==5?0x608:0x508);
  ST64(owner,ids==3?0x7000abff90ull:0x7000ac2c48ull);ST64(controller,ids==4?0x7000ac0000ull:0x7000ac2df8ull);ST64(controller+8,(uintptr_t)flags_vt);
  // Both the old nominal IDs and the actual live 0/0 fields must admit this
  // exact caller/parent/embedded-controller identity.
  ST32(owner+0xe0,ids?3:0);ST32(owner+0xe4,ids?7:0);
  ST32(controller+0x18,bits(-1));ST32(controller+0x2c,1);
  ST32((uintptr_t)app+0x68,bits(1.f/30));ST32((uintptr_t)app+0x70,bits(1.f/30));
  *(uint32_t*)(constants+0x5ac)=bits(1);
  for(unsigned frame=0;frame<rate*2/5;++frame){
   tick=(frame+1)%(rate/30)==0;Cpu c={0};c.sp=(uintptr_t)(stack+sizeof stack);
   c.x[0]=controller;c.x[1]=owner;c.x[30]=ids==2?0x70001962c0ull:0x70001962c8ull;f_70001877d0(&c);
  }
  const unsigned expected=ids<2?12:rate*2/5;
  if(jobs!=expected)fprintf(stderr,"rate=%u ids=%u jobs=%u expected=%u\n",rate,ids,jobs,expected);
  assert(jobs==expected);assert(services>=rate*2/5*3);
  float phase;memcpy(&phase,(unsigned char*)(uintptr_t)(controller+0x30),4);assert(fabsf(phase-.4f)<.00001f);
 }
 puts("PASS: actual Class7 controller preserves 12 authored vector-job submissions and per-render flag services at 30/60/120/240, including live 0/0 IDs; wrong caller/parent/controller/offset retain fallback behaviour.");
}
'''
(a.output_dir/'callback.cpp').write_text(code)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v3',
    '-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(ROOT/'Source/imports/base/guest-timing/include'),
    str(a.output_dir/'callback.cpp'),'-o',str(a.output_dir/'callback.exe')],check=True)
result=subprocess.run([str(a.output_dir/'callback.exe')],capture_output=True,text=True)
(a.output_dir/'result.json').write_text(json.dumps(dict(passed=result.returncode==0,source=str(a.source),output=result.stdout,stderr=result.stderr,scope='Actual embedded-controller submission branch only; natural attack/transition timing remains separate.'),indent=2))
print(result.stdout+result.stderr,flush=True);result.check_returncode()
