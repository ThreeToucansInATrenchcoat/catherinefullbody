"""Exercise the actual scalar callback while keeping authored expiry/RNG cadence."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];out=R/'Build/native-motion/scalar-callback-test';out.mkdir(parents=True,exist_ok=True)
p=R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/audiolifetime-candidate-1795208096580893900/main16-audiolifetime.c'
s=p.read_text();a=s.index('void f_7000252200(Cpu *c) {');b=s.index('\nvoid ',a+20);callback=s[a:b]
code=r'''
#include "cpu.h"
#include "simd.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static unsigned high,tick,legacy,completions,native_calls;
static float dt;
int catherine_high_refresh_active(void){return high;}
unsigned catherine_timing_tick(void){return tick;}
int catherine_native_visual_active(void){return high&&!legacy&&isfinite(dt)&&dt>=0&&dt<=.1f;}
uint32_t catherine_native_visual_step(uint64_t owner,uint32_t b){float f;memcpy(&f,&b,4);f*=dt*30;memcpy(&b,&f,4);++native_calls;return b;}
#undef LD8
#define LD8(a) ((uint64_t)(a)==0x7000d06360ull?legacy:*(uint8_t*)(uintptr_t)(a))
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
void f_7000252080(Cpu*c){++completions;ST32(c->x[0]+0x10,0);ST32(c->x[0]+0x30,bits(1));}
'''+callback+r'''
int main(void){
 for(unsigned rate=30;rate<=240;rate*=2){
  unsigned char row[0x80]={0};Cpu c={0};uint64_t object=(uintptr_t)row;
  ST32(object+0x30,bits(1));ST32(object+0x34,bits(1));ST32(object+0x38,30);
  high=rate>30;dt=1.f/rate;completions=native_calls=0;
  unsigned fresh=0;uint32_t prior=LD32(object+0x30);
  for(unsigned i=0;i<rate*2;++i){
   tick=(i+1)%(rate/30)==0;c.x[0]=object;f_7000252200(&c);
   unsigned steps=(i+1)/(rate/30),age=steps%30;
   assert(LD32(object+0x10)==age);assert(completions==steps/30);
   uint32_t value=LD32(object+0x30);float f;memcpy(&f,&value,4);fresh+=value!=prior;prior=value;
   if(tick)assert(fabsf(f-(1.f-age/30.f))<.00001f);
  }
  assert(completions==2&&fresh>=rate);if(high)assert(native_calls==rate*2);
  if(high){tick=0;dt=0;c.x[0]=object;uint32_t before=LD32(object+0x30);f_7000252200(&c);assert(LD32(object+0x30)==before&&LD32(object+0x10)==0);}
 }
 puts("PASS: actual scalar callback preserves two authored lifetimes/RNG resets, native values, counters and pause at 30/60/120/240 FPS.");
}
'''
(out/'callback.c').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-O2','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(out/'callback.c'),'-o',str(out/'callback.exe')],check=True)
subprocess.run([str(out/'callback.exe')],check=True)
