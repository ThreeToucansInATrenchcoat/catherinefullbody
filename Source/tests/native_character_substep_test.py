"""Run the actual native character substep through stage suspension/resume."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];out=R/'Build/native-motion/character-substep-test';out.mkdir(parents=True,exist_ok=True)
s=(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/guest-operation-review-2026-11-21/summon-actor-ages-candidate-1795275045683728200/main7.c').read_text();a=s.index('void catherine_direct_character_substep(Cpu*c){');b=s.index('\n}',a)+2;callback=s[a:b]
code=r'''
#include "cpu.h"
#include <assert.h>
#include <stdio.h>
#include <cstring>
#include <initializer_list>
static unsigned updates,list_calls;static uint64_t scope;static float dt;static double positions[2];
unsigned catherine_direct_character_list(uint64_t* actors,unsigned n){assert(n>=2);++list_calls;actors[0]=0x10000;actors[1]=0x20000;return 2;}
uint64_t catherine_npc_clock_enter(uint64_t actor){auto previous=scope;scope=actor;return previous;}
void catherine_npc_clock_leave(uint64_t previous){scope=previous;}
void f_70001410e0(Cpu*c){assert(scope==c->x[0]);positions[c->x[0]==0x10000?0:1]+=dt*30.;++updates;c->x[7]=12345;c->v[9]=0;}
'''+callback+r'''
int main(void){
 for(unsigned rate:{30u,60u,120u,240u}){
  alignas(16) unsigned char manager[64]{};Cpu cpu{};cpu.x[0]=(uintptr_t)manager;cpu.x[7]=99;cpu.v[9]=1234;const Cpu before=cpu;
  updates=list_calls=0;scope=0xabcdef;positions[0]=positions[1]=0;dt=1.f/rate;
  for(unsigned frame=0;frame<rate;frame++){
   const bool suspended=frame>=rate/3&&frame<2*rate/3;manager[0x31]=0x80|(suspended?16:0);
   const auto old_calls=list_calls;const auto old_updates=updates;
   catherine_direct_character_substep(&cpu);
   assert(!memcmp(&cpu,&before,sizeof cpu));assert(scope==0xabcdef);
   if(suspended){assert(updates==old_updates);assert(list_calls==old_calls);}
   else{assert(updates==old_updates+2);assert(list_calls==old_calls+1);}
  }
  assert(positions[0]>19.9&&positions[0]<20.1);assert(positions[0]==positions[1]);
 }
 puts("PASS: actual native character substep freezes under stage suspension, resumes without catch-up and preserves caller/NPC clock state at 30/60/120/240 FPS.");
}
'''
(out/'callback.cpp').write_text(code);compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(out/'callback.cpp'),'-o',str(out/'callback.exe')],check=True)
subprocess.run([str(out/'callback.exe')],check=True)
