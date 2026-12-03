"""Check the shipped orbit-camera stage guards for campaign and Babel."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];header=R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/targetfov-candidate-1795226352084917200/qualified-source/unit6';out=R/'Build/puzzle-orbit-test';out.mkdir(exist_ok=True)
(out/'cpu.h').write_text('''#pragma once
#include <stdint.h>
#include <string.h>
uint64_t fixture_load(uint64_t,unsigned);
#define LD8(a) ((uint8_t)fixture_load(a,1))
#define LD32(a) ((uint32_t)fixture_load(a,4))
#define LD64(a) fixture_load(a,8)
''')
code=r'''
#include <assert.h>
#include <stdio.h>
#include "puzzle_orbit_clock.h"
static unsigned high=1,tick=0,legacy=0,mode=0,flags=0,stage_mode=1,id=301;
static uint64_t clock_value;
uint64_t fixture_load(uint64_t a,unsigned n){
 (void)n;
 switch(a){
 case 0x7000d06360ull:return legacy;
 case 0x7000ccaca0ull:return 0x1000;
 case 0x1000:return 0x2000;
 case 0x2000:return 0x7000abff40ull;
 case 0x2034:return mode;
 case 0x2010:return flags;
 case 0x7000cca5d8ull:return 0x3000;
 case 0x3000:return 0x4000;
 case 0x4668:return 0x5000;
 case 0x5018:return id;
 case 0x5028:return stage_mode;
 case 0x20a0:return 0;
 default:assert(!"Unexpected guest read");return 0;
 }
}
int catherine_high_refresh_active(void){return high;}
unsigned catherine_timing_tick(void){return tick;}
uint64_t catherine_camera_render_clock(void){return clock_value;}
int main(void){
 for(id=301;id<=304;++id){
  stage_mode=1;assert(catherine_puzzle_orbit_stage(0x2000,0x7000130580ull)==0x5000);
  assert(catherine_puzzle_orbit_hold(0x2000,0x5000));tick=1;
  assert(!catherine_puzzle_orbit_hold(0x2000,0x5000));tick=0;
  stage_mode=0;assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));
 }
 stage_mode=0;for(id=1;id<=10;++id)assert(catherine_puzzle_orbit_stage(0x2000,0x7000130580ull)==0x5000);
 for(id=11;id<=300;++id)assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));
 id=305;stage_mode=1;assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));
 id=301;for(mode=1;mode<=3;++mode)assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));mode=0;
 flags=2;assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));flags=0x800000;assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));flags=0;
 legacy=1;assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));legacy=0;
 high=0;assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130580ull));high=1;
 assert(!catherine_puzzle_orbit_stage(0x2000,0x7000130584ull));
 assert(!catherine_puzzle_orbit_stage(0x2100,0x7000130580ull));
 puts("Babel/campaign orbit eligibility, authored tick and camera-cut guards passed.");
}
'''
f=out/'orbit.c';f.write_text(code);exe=out/'orbit.exe';compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-O2','-I'+str(out),'-I'+str(header),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(f),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
