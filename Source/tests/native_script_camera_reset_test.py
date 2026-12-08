"""Exercise the actual script-camera sequence constructor and clock lifetime."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];out=R/'Build/native-motion/script-camera-reset-test';out.mkdir(parents=True,exist_ok=True)
s=(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/mf14-guest-root-units-1795326299055484900/main4-middlefloor-pure-phases/candidate/main4-middlefloor-pure-phases.c').read_text()
a=s.index('void f_70000d7610(Cpu *c) {');b=s.index('\nvoid ',a+20);callback=s[a:b]
code=r'''
#include "cpu.h"
#include "simd.h"
#include "native_script_camera.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <initializer_list>
static CatherineNativeScriptCamera native_script_camera;
alignas(16) static unsigned char task[0x400],sentinel[0x20],vtable[0x10];
static uint64_t fixture_ld64(uint64_t p){
 if(p==0x7000cc9080ull)return (uintptr_t)vtable;
 if(p==0x7000cc9658ull)return (uintptr_t)sentinel;
 return *(uint64_t*)(uintptr_t)p;
}
#undef LD64
#define LD64(p) fixture_ld64(p)
void f_700008bdb0(Cpu*c){c->x[0]=(uintptr_t)task;}
void rt_dispatch(Cpu*c){c->x[0]=(uintptr_t)sentinel;}
void rt_udf(Cpu*,uint64_t){abort();}
'''+callback+r'''
int main(){
 for(unsigned rate:{30u,60u,120u,240u}){
  alignas(16) unsigned char owner[0x60]{},stack[0x100]{};Cpu cpu{};
  const auto address=(uintptr_t)owner;
  cpu.x[0]=address;cpu.x[19]=19;cpu.x[20]=20;cpu.x[29]=29;cpu.x[30]=30;cpu.sp=(uintptr_t)(stack+sizeof stack);
  *(uint64_t*)task=(uintptr_t)vtable;*(uint64_t*)vtable=123;
  double phase=0;
  assert(catherine_native_script_phase(&native_script_camera,address,2,25,200,0,10,1.f/rate,&phase));
  assert(catherine_native_script_phase(&native_script_camera,address,2,25,200,0,11,1.f/rate,&phase));
  assert(phase>0);
  // The real constructor must invalidate even when a new sequence reuses row 0.
  const auto oldsp=cpu.sp;f_70000d7610(&cpu);assert(!native_script_camera.valid);
  assert(cpu.sp==oldsp&&cpu.x[19]==19&&cpu.x[20]==20&&cpu.x[29]==29&&cpu.x[30]==30);
  assert(LD32(address+0x4c)==0);
  assert(catherine_native_script_phase(&native_script_camera,address,2,25,200,0,12,1.f/rate,&phase)&&phase==0);
  // A different owner's construction cannot reset the active camera.
  cpu.x[0]=address+1;catherine_native_script_reset(&native_script_camera,cpu.x[0]);assert(native_script_camera.valid);
 }
 puts("PASS: actual camera sequence construction resets fractional script lifetime, including same-row reuse, at 30/60/120/240 FPS.");
}
'''
(out/'callback.cpp').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/native-motion'),str(out/'callback.cpp'),'-o',str(out/'callback.exe')],check=True)
subprocess.run([str(out/'callback.exe')],check=True)
