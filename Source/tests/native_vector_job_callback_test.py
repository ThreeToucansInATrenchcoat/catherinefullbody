"""Compare the actual additive vector-job callback, not a replacement formula.

Boss controller submissions construct these jobs. Submission cadence and live
job evaluation are different: calling the allocator on every render would create
extra jobs. This fixture audits elapsed evaluation, delay, easing and reuse.
"""
from pathlib import Path
import argparse
import hashlib
import json
import subprocess

ROOT = Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',type=Path,default=ROOT/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/class7-rgba-candidate-1795299338489666500/candidate/main12-boss-camera-presentation.c')
parser.add_argument('--output-dir',type=Path,default=ROOT/'Build/native-motion/vector-job-callback-test')
args=parser.parse_args();out=args.output_dir;out.mkdir(parents=True,exist_ok=True);source=args.source
text = source.read_text()
start = text.index('void f_700019f5c0(Cpu *c) {')
stop = text.index('\nvoid ', start+30)
callback = text[start:stop]

code = r'''
#include "cpu.h"
#include "simd.h"
#include "app_elapsed.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <array>
#include <vector>
static unsigned high,legacy,tick;
static float dt;
static unsigned char app[128],constants[8192];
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
#undef ST32
#define ST32(p,v) (*(uint32_t*)memory(p)=(uint32_t)(v))
int catherine_high_refresh_active(void){return high;}
unsigned catherine_timing_tick(void){return tick;}
void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void rt_udf(Cpu*,uint64_t){abort();}
'''+callback+r'''
struct Run {std::vector<std::array<float,3>> poses,phase_poses;std::vector<float> phase_clocks;unsigned fresh=0,completed=0,first_moving=0;float clock_error=0;};
static Run run(unsigned rate,unsigned ease,unsigned relative,float delay,float duration){
 // Reusing this same storage also exercises reconstruction without global
 // history. The live callback owns all phase and previous-increment fields.
 static unsigned char storage[0x100],target[0x40],stack[0x1000];
 memset(storage,0,sizeof storage);memset(target,0,sizeof target);
 Cpu c={0};const uint64_t job=(uintptr_t)storage,position=(uintptr_t)target;
 high=rate!=30;dt=1.f/rate;
 ST32((uintptr_t)app+0x68,bits(1.f/30));ST32((uintptr_t)app+0x70,bits(1.f/30));
 ST64(job+0x38,position);ST32(job+0x88,bits(delay));ST32(job+0x90,bits(duration));
 ST8(job+0x94,ease);ST8(job+0x95,relative);
 const float begin[3]={17,-11,43},end[3]={147,-52,218};
 for(unsigned axis=0;axis<3;++axis){
  ST32(position+0x10+axis*4,bits(begin[axis]));
  ST32(job+0x70+axis*8,bits(relative?end[axis]:end[axis]-begin[axis]));
  ST32(job+0x74+axis*8,bits(relative?end[axis]:end[axis]-begin[axis]));
 }
 // Initialization must still execute while paused, including storage reuse.
 ST8(job+0x40,1);ST32(job+0x8c,bits(99));
 dt=0;c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=job;c.x[1]=0;f_700019f5c0(&c);
 assert(LD8(job+0x40)==0&&LD32(job+0x8c)==0);dt=1.f/rate;
 Run result;std::array<float,3> previous={begin[0],begin[1],begin[2]};
 for(unsigned frame=0;frame<rate*4;++frame){
  tick=(frame+1)%(rate/30)==0;c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=job;c.x[1]=1;f_700019f5c0(&c);
  std::array<float,3> current;memcpy(current.data(),target+0x10,12);
  result.fresh+=current!=previous;if(current!=previous&&!result.first_moving)result.first_moving=frame+1;previous=current;
  float age;memcpy(&age,storage+0x8c,4);
  unsigned boundary=(unsigned)lroundf(fminf(duration,age)*30);
  // Float accumulation can differ by a few microseconds at two seconds.
  // Identify an authored boundary within 0.001 tick (33 microseconds), far
  // below the smallest native step; keep the spatial-error limit separate.
  if(boundary==result.phase_poses.size()+1&&fabsf(fminf(duration,age)*30-boundary)<.001f){result.phase_poses.push_back(current);result.phase_clocks.push_back(fminf(duration,age));result.clock_error=std::max(result.clock_error,fabsf(fminf(duration,age)-boundary/30.f));}
  if((frame+1)%(rate/30)==0)result.poses.push_back(current);
  const bool finished=c.x[0]!=0;if(!result.completed&&finished)result.completed=frame+1;
  if(!finished&&frame==(unsigned)((delay+duration*.5f)*rate)){
   unsigned char before[sizeof storage],output[sizeof target];
   memcpy(before,storage,sizeof storage);memcpy(output,target,sizeof target);
   const float elapsed=dt;dt=0;tick=0;ST32((uintptr_t)app+0x68,0);ST32((uintptr_t)app+0x70,0);
   for(unsigned pause=0;pause<100;++pause){c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=job;c.x[1]=1;f_700019f5c0(&c);}
   assert(!memcmp(before+0x88,storage+0x88,12));if(high){assert(!memcmp(before,storage,sizeof storage));assert(!memcmp(output,target,sizeof target));}for(unsigned axis=0;axis<3;++axis){float a,b;memcpy(&a,output+0x10+axis*4,4);memcpy(&b,target+0x10+axis*4,4);if(fabsf(a-b)>.001f)fprintf(stderr,"pause rate=%u ease=%u relative=%u axis=%u before=%.9g after=%.9g\n",rate,ease,relative,axis,a,b);assert(fabsf(a-b)<.001f);}dt=elapsed;ST32((uintptr_t)app+0x68,bits(1.f/30));ST32((uintptr_t)app+0x70,bits(1.f/30));
  }
  if(finished)break;
 }
 assert(result.completed);assert(result.fresh>rate*duration*.7);
 for(unsigned axis=0;axis<3;++axis)assert(fabsf(previous[axis]-end[axis])<.002f);
 return result;
}
int main(){
 // Live Stage 7 constant read independently at both 30/240 FPS.
 *(uint32_t*)(constants+0x1198)=bits(.05f);*(uint32_t*)(constants+0xe1c)=bits(.95f);
 unsigned cases=0;float worst=0,worst_clock=0;
 for(unsigned ease=0;ease<2;++ease)for(unsigned relative=0;relative<2;++relative)for(float delay:{0.f,.2f})for(float duration:{1.f/30,1.f,2.f}){
  const auto reference=run(30,ease,relative,delay,duration);
  for(unsigned rate:{60u,120u,240u}){
   const auto native=run(rate,ease,relative,delay,duration);worst_clock=std::max(worst_clock,native.clock_error);
   const float duration_error=fabsf(float(native.completed)/rate-float(reference.completed)/30);
   assert(duration_error<=1.f/30+.00001f);
   assert(fabsf(float(native.first_moving)/rate-float(reference.first_moving)/30)<=1.f/30+.00001f);
   const unsigned boundaries=(unsigned)lroundf(duration*30);
   if(reference.phase_poses.size()!=boundaries||native.phase_poses.size()!=boundaries)fprintf(stderr,"duration=%g delay=%g rate=%u ease=%u relative=%u phases=%zu/%zu expected=%u\n",duration,delay,rate,ease,relative,reference.phase_poses.size(),native.phase_poses.size(),boundaries);
   assert(reference.phase_poses.size()==boundaries&&native.phase_poses.size()==boundaries);
   for(unsigned i=0;i<boundaries;++i)for(unsigned axis=0;axis<3;++axis){
    float error=fabsf(reference.phase_poses[i][axis]-native.phase_poses[i][axis]);worst=std::max(worst,error);
    // Linear or cubic Bezier control points lie in [0,1], so the
    // derivative is bounded by three times this axis's total displacement.
    // Account only for the independently recorded float-clock difference;
    // retain a 0.001-unit arithmetic residual bound.
    const float spans[3]={130,41,175};
    const float clock_difference=fabsf(native.phase_clocks[i]-reference.phase_clocks[i]);
    const float limit=.001f+3*spans[axis]*clock_difference/duration;
    if(error>=limit)fprintf(stderr,"duration=%g rate=%u phase=%u error=%g clock=%g limit=%g\n",duration,rate,i,error,clock_difference,limit);
    assert(error<limit);
   }
   assert(native.fresh>reference.fresh*1.7);++cases;
  }
 }
 printf("PASS: %u actual vector-job comparisons at 30/60/120/240, linear/eased, absolute/relative, lifetimes of 1/30, 1 and 2 seconds, delayed, pause and storage reuse; maximum phase-aligned boundary error %.6f, clock error %.9fs\n",cases,worst,worst_clock);
}
'''
(out/'callback.cpp').write_text(code)
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-O2','-march=x86-64-v3',
               '-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),
               '-I'+str(ROOT/'Source/imports/base/guest-timing/include'),
               str(out/'callback.cpp'),'-o',str(out/'callback.exe')],check=True)
result=subprocess.run([str(out/'callback.exe')],capture_output=True,text=True)
(out/'result.json').write_text(json.dumps(dict(passed=result.returncode==0,source=str(source),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),easing_constants=[.05,.95],function='f_700019f5c0',output=result.stdout,stderr=result.stderr,scope='Actual vector-job evaluation only; natural boss submission/interruption phases remain separate.'),indent=2))
print(result.stdout+result.stderr,flush=True)
result.check_returncode()
