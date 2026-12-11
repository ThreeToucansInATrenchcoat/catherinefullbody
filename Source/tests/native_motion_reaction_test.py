"""Exercise the actual reaction guards, including optional modes and player two."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/reaction-test';OUT.mkdir(parents=True,exist_ok=True)
header=ROOT/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/type6wait-candidate-1795238710428422200/p1_reaction_ticks.h'
# Only the authored clock and sparse guest-memory accessor are replaced.
# The production guards and player registration policy compile unmodified.
(OUT/'p1_reaction_ticks.h').write_bytes(header.read_bytes())
(OUT/'timing_clock.h').write_text('#pragma once\nunsigned catherine_timing_tick(void);int catherine_high_refresh_active(void);\n')
(OUT/'npc_clock_scope.h').write_text('#pragma once\nint catherine_npc_clock_contains(uint64_t);\n')
code=r'''
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
static unsigned high=1,tick=0,npc=0,legacy=0,stage_id=2,floor_id=1,mode=0;
static uint64_t registry[2]={0x100000,0x200000},vt=0x7000abff90ull;
static uint32_t actor_id=0,steps=1,state=1,state2=0x40,action=12,item=0;
uint64_t rd64(uint64_t p){
 if(p==0x7000ccadf0ull)return 0x300000;
 if(p==0x300000)return registry[0];if(p==0x300008)return registry[1];
 if(p==0x7000cca5d8ull)return 0x400000;if(p==0x400000)return 0x500000;
 if(p==0x500668)return 0x600000;
 if(p==0x100000||p==0x200000)return vt;
 return 0;
}
uint32_t rd32(uint64_t p){
 if(p==0x600018)return stage_id;if(p==0x60001c)return floor_id;
 uint64_t off=p-(actor_id==1?0x200000:0x100000);
 if(off==0xe0)return actor_id;if(off==0x240)return steps;
 if(off==0x18c)return state;if(off==0x190)return state2;
 if(off==0x178)return action;if(off==0x5f0)return item;
 return 0;
}
uint8_t rd8(uint64_t p){return p==0x7000d06360ull?legacy:p==0x600028?mode:0;}
#define LD64(p) rd64(p)
#define LD32(p) rd32(p)
#define LD8(p) rd8(p)
unsigned catherine_timing_tick(void){return tick;}
int catherine_high_refresh_active(void){return high;}
int catherine_npc_clock_contains(uint64_t a){(void)a;return npc;}
#include "p1_reaction_ticks.h"
int main(void){
 typedef int(*Guard)(uint64_t);
 const Guard guards[]={catherine_hold_p1_reaction_counter,catherine_hold_p1_motion7c_counter,
  catherine_hold_p1_contact_counter,catherine_hold_p1_action15_counter,
  catherine_hold_p1_itemuse_counter,catherine_hold_p1_peer_wait,catherine_hold_p1_type6_wait};
 const uint32_t states[]={1,0x81,0x400001,0x200001,0x10000001,1,1};
 const uint32_t states2[]={0x40,0x10002000,0,0,0,0x4000,0x400};
 const uint32_t actions[]={12,UINT32_MAX,12,21,0,12,13};
 unsigned checks=0;
 for(unsigned g=0;g<7;g++)for(actor_id=0;actor_id<2;actor_id++){
  const uint64_t actor=actor_id==1?0x200000:0x100000;
  state=states[g];state2=states2[g];action=actions[g];item=1;
  for(stage_id=0;stage_id<800;stage_id++)for(floor_id=0;floor_id<72;floor_id++){
   unsigned expected=(stage_id>=1&&stage_id<=10)||
    (stage_id==301&&floor_id>=1&&floor_id<=4)||(stage_id==501&&floor_id>=1&&floor_id<=11)||
    ((stage_id==701||stage_id==702)&&floor_id>=1&&floor_id<=68);
   assert(guards[g](actor)==expected);checks++;
  }
  stage_id=501;floor_id=1;
  high=0;assert(!guards[g](actor));high=1;
  tick=1;assert(!guards[g](actor));tick=0;
  npc=1;assert(!guards[g](actor));npc=0;
  legacy=1;assert(!guards[g](actor));legacy=0;
  steps=2;assert(!guards[g](actor));steps=1;
  vt=0;assert(!guards[g](actor));vt=0x7000abff90ull;
  registry[actor_id]=0;assert(!guards[g](actor));registry[actor_id]=actor;
  mode=1;assert(guards[g](actor)==(g<5));mode=0;
  if(g==2){action=13;assert(guards[g](actor));action=14;assert(!guards[g](actor));action=actions[g];}
 }
 // All native f14b9b0 item-use branches that select clips 0x42..0x45
 // share state 0x40001 and the f1bfce0 age/event eligibility check. Types
 // 6/21/25/26 must not consume at twice the authored speed at 60 FPS.
 stage_id=501;floor_id=1;state=0x40001;state2=0;action=0;
 for(actor_id=0;actor_id<2;actor_id++){
  const uint64_t actor=actor_id?0x200000:0x100000;
  for(item=0;item<32;item++){
   const unsigned accepted=item==4||item==5||item==6||item==7||item==21||item==25||item==26;
   assert(catherine_hold_p1_itemuse_counter(actor)==accepted);checks++;
   state=0x10000001;assert(catherine_hold_p1_itemuse_counter(actor)==(item==1||item==2));state=0x40001;
   state=1;assert(!catherine_hold_p1_itemuse_counter(actor));state=0x40001;
   high=0;assert(!catherine_hold_p1_itemuse_counter(actor));high=1;
   tick=1;assert(!catherine_hold_p1_itemuse_counter(actor));tick=0;
   npc=1;assert(!catherine_hold_p1_itemuse_counter(actor));npc=0;
   legacy=1;assert(!catherine_hold_p1_itemuse_counter(actor));legacy=0;
   stage_id=0;assert(!catherine_hold_p1_itemuse_counter(actor));stage_id=501;
   stage_id=801;assert(!catherine_hold_p1_itemuse_counter(actor));stage_id=501;
   if(!accepted)continue;
   unsigned age=0,frames=0;high=1;
   while(age<16){tick=frames&1u;age+=!catherine_hold_p1_itemuse_counter(actor);frames++;}
   assert(frames==32); // 32 / 60 seconds == the authored 16 / 30 seconds.
   high=0;tick=0;age=0;frames=0;
   while(age<16){age+=!catherine_hold_p1_itemuse_counter(actor);frames++;}
   assert(frames==16);high=1;
   state2=1;assert(!catherine_hold_p1_itemuse_counter(actor));state2=0;
   state=1;assert(!catherine_hold_p1_itemuse_counter(actor));state=0x40001;
   registry[actor_id]=0;assert(!catherine_hold_p1_itemuse_counter(actor));registry[actor_id]=actor;
  }
 }
 printf("PASS: %u reaction guard cases, both players, optional floor bounds, authored item age and typed/registered/NPC/mode guards.\n",checks);
}
'''
(OUT/'test.c').write_text(code)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c11','-O2','-I'+str(OUT),'-I'+str(ROOT/'Source/imports/base/guest-timing/include'),str(OUT/'test.c'),'-o',str(OUT/'test.exe')],check=True)
subprocess.run([str(OUT/'test.exe')],check=True)
