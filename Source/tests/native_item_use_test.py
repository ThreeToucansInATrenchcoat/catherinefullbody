"""Run the real item counter/update branch with stubbed event/effect services.

The native item event query and effect body are intentionally stubbed; live
paired item tests cover those services. This checks ordering and authored
counter/expiry coupling without gating the common presentation tail.
"""
from pathlib import Path
import json, subprocess

R = Path(__file__).resolve().parents[2]
T = R / 'Source/imports/timing-audit/frame-advance-audit-2026-11-20'
O = R / 'Build/native-motion/item-use-test'
O.mkdir(parents=True, exist_ok=True)
header = T / 'type6wait-candidate-1795238710428422200/p1_reaction_ticks.h'
(O / header.name).write_bytes(header.read_bytes())
(O / 'timing_clock.h').write_text('#pragma once\nunsigned catherine_timing_tick(void);int catherine_high_refresh_active(void);\n')
(O / 'npc_clock_scope.h').write_text('#pragma once\nint catherine_npc_clock_contains(uint64_t);\n')

def function(text, signature):
    a = text.index(signature)
    b = text.index('{', a) + 1
    depth = 1
    while depth:
        depth += (text[b] == '{') - (text[b] == '}')
        b += 1
    return text[a:b]

main8 = (T / 'type6wait-candidate-1795238710428422200/main8-type6wait.c').read_text()
head = main8.split('L_70001451a4:;', 1)[1].split('L_70001451f4:;', 1)[0]
# Creation item2 has a distinct21-visit clip and placement callback. Retain
# its actual counter/event prefix through that callback; later world mutation
# and attached-effect retirement are deliberately outside this fixture.
creation_head = main8.split('L_70001443d0:;', 1)[1].split('    { uint64_t ea = x20 + 0x608ull;', 1)[0]
# Keep every original item branch instruction, including the consume callback,
# state clearing and both common-tail destinations. Only unrelated labels stop.
tail = 'L_7000145318:;' + main8.split('L_7000145318:;', 1)[1].split('    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf', 1)[0]
counter = function((T / 'local-menus-1795343807102545300/main6-local-menus.c').read_text(), 'void f_7000138f80(Cpu *c)')
spatial_guard = function((R / 'Source/native-motion/direct_speed.cpp').read_text(), 'int catherine_native_walk_actor(uint64_t actor)')
cpu = (R / 'Source/imports/base/dev-start/runtime-nofn/cpu.h').read_text().split('typedef void (*GuestFn)')[0]
code = cpu + r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <atomic>
#include <unordered_map>
static std::unordered_map<uint64_t,uint64_t> m;
static unsigned high=1,tick=0,npc=0,legacy=0,age_calls,event_calls,effects,tails,busy,threshold=16;
static uint64_t actor;
static uint64_t LD64(uint64_t a){return m[a];}
static uint32_t LD32(uint64_t a){return uint32_t(m[a]);}
static uint8_t LD8(uint64_t a){return uint8_t(m[a]);}
static void ST32(uint64_t a,uint32_t v){m[a]=v;}
static void ST8(uint64_t a,uint8_t v){m[a]=v;if(a==0x700000)busy=v;}
unsigned catherine_timing_tick(){return tick;}
int catherine_high_refresh_active(){return high;}
int catherine_npc_clock_contains(uint64_t){return npc;}
#include "p1_reaction_ticks.h"
#define FN_ENTER(x) (++age_calls)
static int catherine_summon_clock_held(uint64_t){return 0;}
static std::atomic<bool> native_walk_active{true};
static int catherine_direct_character_active(){return 1;}
static int catherine_direct_character_actor(uint64_t){return 0;}
template<class T> static bool read(uint64_t a,T&v){auto i=m.find(a);if(i==m.end())return false;v=T(i->second);return true;}
'''+spatial_guard+r'''
static int catherine_native_walk_hold_age(uint64_t a){return catherine_native_walk_actor(a)&&!catherine_timing_tick();}
'''+counter+r'''
static void f_70001bfce0(Cpu*c){++event_calls;assert(c->x[2]==LD32(actor+0x17c));c->x[0]=c->x[2]>=threshold;}
static void f_700014bcd0(Cpu*c){assert(c->x[0]==actor);assert(LD32(actor+0x17c)==threshold);++effects;c->x[0]=1;}
static void f_700014b780(Cpu*c){assert(c->x[0]==actor);assert(LD32(actor+0x17c)==threshold);++effects;c->x[0]=1;}
static void f_70001af1a0(Cpu*c){c->x[0]=0;}
static void f_7000237d30(Cpu*){}
static void f_700009bed0(Cpu*c){c->x[0]=0x800000;}
struct Flags{unsigned ne;};
static unsigned fsub32(Flags*f,unsigned a,unsigned b){f->ne=a!=b;return a-b;}
enum{CC_NE};
static unsigned fc_sub32(Flags*f,int){return f->ne;}
static void update(Cpu*c){
 Flags F{};uint64_t x0=actor,x8=0,x9=0,x20=actor,x30=0,sp_=c->sp;
 if(LD32(actor+0x18c)==0x10000001)goto L_70001443d0;
'''+head+tail+'\nL_70001443d0:;\n'+creation_head+r'''
L_70001452a0:;
L_7000141960:;
L_700014196c:;
L_700014148c:;
 ++tails;return;
}
static void reset(unsigned player,unsigned item){
 m.clear();actor=player?0x200000:0x100000;
 m[actor]=0x7000abff90;m[actor+0xe0]=player;m[actor+0x240]=1;
 m[actor+0x18c]=item==2?0x10000001:0x40001;m[actor+0x190]=m[actor+0x178]=0;m[actor+0x5f0]=item;
 m[0x7000ccadf0]=0x300000;m[0x300000]=0x100000;m[0x300008]=0x200000;
 m[0x7000d06360]=0;m[0x70031cc1e8]=0x3c888889;
 m[0x7000cca5d8]=0x400000;m[0x400000]=0x500000;m[0x500668]=0x600000;
 m[0x600018]=501;m[0x60001c]=1;m[0x8002fa]=1;
 high=1;tick=npc=legacy=age_calls=event_calls=effects=tails=busy=0;threshold=item==2?21:16;
}
int main(){
 const unsigned items[]={2,4,5,6,7,21,25,26};unsigned cases=0;
 for(unsigned player:{0,1})for(unsigned item:items)for(unsigned fps:{30,60})for(unsigned native:{0,1}){
  reset(player,item);native_walk_active=native;Cpu c{};c.x[19]=0x700000;c.x[28]=actor+0x18c;
  high=fps==60;unsigned frames=0;
  while(!effects){tick=fps==30||((frames&1)!=0);unsigned prev=LD32(actor+0x17c);
   update(&c);++frames;assert(tails==frames);assert(frames<50);
   if(fps==60&&!tick){assert(LD32(actor+0x17c)==prev);assert(!effects);}
   if(!effects)assert(LD32(actor+0x18c)==(item==2?0x10000001:0x40001)&&busy==1);
  }
  assert(effects==1&&age_calls==threshold&&event_calls==threshold);
  assert(frames==threshold*(fps==60?2:1));if(item!=2)assert(!(LD32(actor+0x18c)&0x40001));++cases;
 }
 printf("PASS: %u real item-update/counter cases preserve event and consume ordering; common tail runs every frame.\n",cases);
}
'''
(O / 'fixture.cpp').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-I'+str(O),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(O/'fixture.cpp'),'-o',str(O/'fixture.exe')],check=True)
subprocess.run([str(O/'fixture.exe')],check=True)
