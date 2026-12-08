"""Exercise the actual clone clock and movement gate against a mocked guest world."""
from pathlib import Path
import json,re,subprocess

root=Path(__file__).resolve().parents[2]
unit=root/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/guest-operation-review-2026-11-21/summon-actor-ages-candidate-1795275045683728200'
source=(unit/'main7.c').read_text()
gate=re.search(r'// Keep active actions busy[^\n]*\n\s*if \((.*?)\) \{\s*ST8',source,re.S)[1]
code=r'''
#include <cassert>
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <iostream>
static std::unordered_map<uint64_t,uint8_t> guest;
static void put(uint64_t p,uint64_t v,unsigned n=8){for(unsigned i=0;i<n;++i)guest[p+i]=uint8_t(v>>(8*i));}
static void* guest_copy(void* out,const void* in,size_t n){
 auto* b=static_cast<uint8_t*>(out);auto p=reinterpret_cast<uint64_t>(in);
 for(size_t i=0;i<n;++i)b[i]=guest[p+i];return out;
}
static unsigned tick=0;static int high=1;
extern "C" unsigned catherine_timing_tick(){return tick;}
extern "C" int catherine_high_refresh_active(){return high;}
#define _Thread_local thread_local
#define memcpy guest_copy
#include "summon_actor_clock.c"
#undef memcpy
struct Context {uint64_t x[32]{};};
static bool catherine_hold_puzzle_action_step(uint64_t,uint64_t){return false;}
static bool catherine_native_walk_actor(uint64_t){return false;}
static bool movement_held(uint64_t actor,unsigned steps=1){
 Context context;Context* c=&context;c->x[20]=steps;uint64_t x19=actor;
 return GATE;
}
constexpr uint64_t holder=0x10000,manager=0x20000,stage=0x30000,controller=0x40000,wrapper=0x50000,actor=0x60000;
static void setup(){
 guest.clear();put(0x7000cca5d8,holder);put(holder,manager);put(manager+0x668,stage);
 put(stage+0x18,10,4);put(stage+0x1c,4,4);put(stage+0x5d0,controller);
 put(controller+8,1,2);put(controller+10,1,2);put(controller+16,wrapper);
 put(wrapper,0x7000ac05c0);put(wrapper+8,actor);put(wrapper+16,2,2);put(wrapper+20,0,2);
 put(actor,0x7000abff90);put(actor+0xe0,9,4);put(actor+0x23c,8,4);
 catherine_summon_clock_forget(wrapper);catherine_summon_clock_leave(0);tick=0;high=1;
}
int main(){
 // Render-rate changes must leave one second of clone movement at 30 steps.
 for(unsigned fps:{30u,60u,120u,240u}){
  setup();unsigned steps=0;
  for(unsigned frame=0;frame<fps;++frame){
   tick=(frame%(fps/30))==0;auto prior=catherine_summon_clock_enter(wrapper,actor);
   steps+=!movement_held(actor);catherine_summon_clock_leave(prior);
  }
  assert(steps==30);
 }
 setup();auto prior=catherine_summon_clock_enter(wrapper,actor);
 assert(movement_held(actor));assert(!movement_held(actor+0x1000));assert(!movement_held(actor,2));
 tick=1;assert(!movement_held(actor));tick=0;
 high=0;assert(!movement_held(actor));high=1;
 put(0x7000d06360,1,1);assert(!movement_held(actor));put(0x7000d06360,0,1);
 // A nested unrelated update must not inherit a clone's timing domain.
 auto nested=catherine_summon_clock_enter(wrapper,actor+0x1000);assert(!movement_held(actor));
 catherine_summon_clock_leave(nested);assert(movement_held(actor));
 catherine_summon_clock_leave(prior);assert(!movement_held(actor));
 // Reject stale/destructing wrappers, wrong stages, NPCs and replaced controller slots.
 for(unsigned bad=0;bad<12;++bad){
  setup();
  switch(bad){
   case 0:put(stage+0x18,9,4);break;case 1:put(stage+0x1c,3,4);break;
   case 2:put(stage+0x28,1,1);break;case 3:put(actor+0xe0,1,4);break;
   case 4:put(actor,0x7000ac46e0);break;case 5:put(wrapper+16,3,2);break;
   case 6:put(wrapper+20,0xffff,2);break;case 7:put(controller+10,6,2);break;
   case 8:put(controller+16,wrapper+0x1000);break;case 9:put(wrapper+8,actor+0x1000);break;
   case 10:put(controller+8,0,2);break;case 11:put(0x7000cca5d8,0);break;
  }
  prior=catherine_summon_clock_enter(wrapper,actor);assert(!movement_held(actor));catherine_summon_clock_leave(prior);
 }
 setup();prior=catherine_summon_clock_enter(wrapper,actor);assert(movement_held(actor));
 catherine_summon_clock_forget(wrapper);assert(!movement_held(actor));catherine_summon_clock_leave(prior);
 std::cout<<"Clone movement: 30 authored steps at 30/60/120/240 FPS; ownership, nesting, teardown and legacy paths passed.\n";
}
'''.replace('GATE',gate)
out=root/'Build/summon-movement-test';out.mkdir(exist_ok=True)
fixture=out/'test.cpp';fixture.write_text(code,encoding='utf-8')
compiler=json.loads((root/'Source/build-manifest.json').read_text())['linker'];exe=out/'test.exe'
subprocess.run([compiler,'-std=c++17','-O2','-I'+str(unit),'-I'+str(root/'Source/imports/base/guest-timing/include'),str(fixture),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
