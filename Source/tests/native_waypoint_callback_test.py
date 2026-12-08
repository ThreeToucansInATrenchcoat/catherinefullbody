"""Compare the real puzzle-camera waypoint callback with its 30 Hz timing."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];out=R/'Build/native-motion/waypoint-callback-test';out.mkdir(parents=True,exist_ok=True)
s=(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/local-menus-1795343807102545300/main6-local-menus.c').read_text();a=s.index('void f_7000132e10(Cpu *c) {');b=s.index('\nvoid ',a+20);callback=s[a:b]
code=r'''
#include "cpu.h"
#include "simd.h"
#include <assert.h>
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include <initializer_list>
static unsigned high,tick,legacy;static float dt;
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
unsigned catherine_timing_tick(void){return tick;}
int catherine_high_refresh_active(void){return high;}
int catherine_native_camera_active(void){return high&&!legacy;}
uint32_t catherine_native_camera_step(uint32_t b){float f;memcpy(&f,&b,4);f*=dt*30;return bits(f);}
#undef LD8
#define LD8(p) ((uint64_t)(p)==0x7000d06360ull?legacy:*(uint8_t*)(uintptr_t)(p))
void f_7000138630(Cpu*){abort();}
void f_7000154c30(Cpu*){abort();}
void f_70005c8290(Cpu*){abort();}
void rt_udf(Cpu*,uint64_t){abort();}
'''+callback+r'''
static float value(uint64_t p){uint32_t b=LD32(p);float f;memcpy(&f,&b,4);return f;}
int main(void){
 struct PathCase {float distances[6];unsigned count;};
 const PathCase paths[]={{{20,20},2},{{100,200},2},{{150,300},2},{{17,38,100},3},{{123.5,92.75,333.125},3},{{1425,450,1425,450},4},{{0,1425,450,1425,450},5}};
 for(auto& path:paths){
  const auto& lengths=path.distances;
  float reference[400]{};unsigned reference_ticks=0,reference_fresh=0;
  for(unsigned rate:{30u,60u,120u,240u}){
   alignas(16) unsigned char owner[0x300]={},stack[0x100]={};Cpu c={};uint64_t object=(uintptr_t)owner;
   unsigned count=0;float x=0;ST32(object+0x1f8,bits(0));ST32(object+0x1fc,bits(0));
   for(unsigned point=0;point<path.count;++point){float length=lengths[point];x+=length;++count;ST32(object+0x1f8+count*16,bits(x));ST32(object+0x1fc+count*16,bits(0));}
   ST32(object+0x270,1);ST32(object+0x264,count);ST32(object+0x268,bits(lengths[0]));ST32(object+0x10,0x800);
   high=rate>30;dt=1.f/rate;unsigned frames=0,fresh=0,off_tick_fresh=0;float previous=0;
   while(LD32(object+0x10)&0x800){
    tick=(frames+1)%(rate/30)==0;c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=object;c.x[30]=0x700013127cull;
    f_7000132e10(&c);++frames;float position=value(object+0x1b0);
    fresh+=position!=previous;if(!tick)off_tick_fresh+=position!=previous;previous=position;
    assert(frames<rate*10);
    if(high&&frames==2){
     uint32_t phase=LD32(object+0x26c),index=LD32(object+0x260);float held=position;
     dt=0;unsigned saved_tick=tick;tick=0;c.x[0]=object;c.x[30]=0x700013127cull;f_7000132e10(&c);
     assert(LD32(object+0x26c)==phase&&LD32(object+0x260)==index&&value(object+0x1b0)==held);
     dt=1.f/rate;tick=saved_tick;
    }
    if(tick){unsigned index=frames/(rate/30);if(rate==30)reference[index]=position;else {float expected=reference[index<reference_ticks?index:reference_ticks];if(fabs(position-expected)>20.01){fprintf(stderr,"Waypoint position differs: first length %.4f rate %u tick %u ref %.6f native %.6f segment %u phase %.9f\n",lengths[0],rate,index,expected,position,LD32(object+0x260),value(object+0x26c));return 1;}}}
   }
   if(path.count>=4)printf("Waypoint count=%u rate=%u frames=%u seconds=%.6f\n",path.count,rate,frames,double(frames)/rate);
   assert(fabs(previous-x)<.001);
   if(rate==30){reference_ticks=frames;reference_fresh=fresh;}
   else {
    if(abs(int(frames)-int(reference_ticks*(rate/30)))>int(rate/30)){fprintf(stderr,"Waypoint duration differs at %u FPS: reference %u ticks native %u frames\n",rate,reference_ticks,frames);return 1;}
    if(fresh<reference_fresh*(rate/30)*.7||!off_tick_fresh){fprintf(stderr,"Waypoint stayed at authored cadence: %u FPS, %u native positions / %u reference\n",rate,fresh,reference_fresh);return 1;}
   }
  }
 }
 puts("PASS: real waypoint callback timing, endpoints, ordered handoff and fresh native positions at 30/60/120/240 FPS.");
}
'''
# Use the actual production step wrapper, including its non-finite handling.
production=(R/'Source/native-motion/direct_speed.cpp').read_text()
step=next(line for line in production.splitlines()if line.startswith('extern "C" uint32_t catherine_native_camera_step('))
code=code.replace('uint32_t catherine_native_camera_step(uint32_t b){float f;memcpy(&f,&b,4);f*=dt*30;return bits(f);}',
 'static bool read(uint64_t p,uint32_t& b){assert(p==0x70031cc1e8ull);b=bits(dt);return true;}\n'+step)
(out/'callback.cpp').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(out/'callback.cpp'),'-o',str(out/'callback.exe')],check=True)
subprocess.run([str(out/'callback.exe')],check=True)
