"""Run the production shared skip handler through its native eligibility cases."""
from pathlib import Path
import json,re,subprocess
R=Path(__file__).resolve().parents[2];D=R/'Build/fast-skip-handler-test';D.mkdir(exist_ok=True)
s=(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/event-movie-fade-boundary-1795293775599735300/candidate/main1-gesture-stage-skip.c').read_text()
a=s.index('void f_7000053f80(Cpu *c) {');b=s.index('\nvoid ',a+1);body=s[a:b]
names=set(re.findall(r'(f_7000[0-9a-f]+)\(c\)',body))
code=r'''#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"
volatile int g_fnprof;
static int enabled,sounds;static uint64_t sound;
void fnprof_hit(uint64_t a,uint64_t b,uint64_t c){abort();}
void rt_dispatch(Cpu*c){c->x[0]=0;}
void rt_udf(Cpu*c,uint64_t pc){abort();}
int catherine_high_refresh_active(void){return 0;}
int catherine_timing_tick(void){return 1;}
int catherine_fast_cutscene_skip(void){return enabled;}
'''
for name in names:
 code+='void '+name+'(Cpu*c){'+('sound=c->x[0];++sounds;' if name=='f_7000277ff0' else '')+'c->x[0]=0;}\n'
code+=body+r'''
static uint64_t slot(unsigned off){return LD64(0x7000cc9000ull+off);}
static void setup(unsigned bits,int paused,int blocked,int forbidden){
 unsigned slots[]={0x70,0x850,0x858,0x860,0x868,0x888,0x8c8,0x8d0,0x8d8,0x8e0,0x8e8,0x8f0,0x8f8};
 for(unsigned i=0;i<sizeof(slots)/sizeof(slots[0]);++i){uint64_t address=0x7003f00000ull+32*i;ST64(0x7000cc9000ull+slots[i],address);memset((void*)(uintptr_t)address,0,32);}
 ST32(slot(0x70)+4,bits);ST8(slot(0x860),paused);ST8(slot(0x8c8),blocked);ST8(slot(0x8d8),forbidden);
 ST64(slot(0x8e0),0x7003f02000ull);ST64(0x7003f02000ull,0x7003f03000ull);sounds=0;sound=0;
}
static int run(int mode){Cpu c={0};c.x[0]=mode;c.sp=0x7003fff000ull;f_7000053f80(&c);return (int)c.x[0];}
int main(){
 assert(VirtualAlloc((void*)0x7000000000ull,0x4000000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE)==(void*)0x7000000000ull);
 enabled=1;setup(0x8000,0,0,0);assert(run(0)==1);assert(sounds==1&&sound==0xbc6);assert(LD32(slot(0x850))==1&&LD32(slot(0x8d0))==1);assert(!LD8(slot(0x860))&&!LD8(slot(0x858)));
 enabled=0;setup(0x8000,0,0,0);assert(!run(0)&&!sounds&&!LD32(slot(0x8d0)));
 enabled=0;setup(0x8000,1,0,0);assert(run(0)==1&&sound==0xbc6);
 enabled=1;setup(0x8000,0,1,0);assert(!run(0)&&!sounds);
 setup(0x8000,0,0,1);assert(!run(0)&&!sounds);
 setup(0x8000,0,0,0);assert(!run(1)&&!sounds);
 setup(0,0,0,0);assert(!run(0)&&!sounds);
 setup(8,0,0,0);assert(run(0)==1&&sound!=0xbc6&&LD8(slot(0x860)));
 puts("PASS: direct/paused skip, disabled toggle, native skip locks, unavailable scenes, no input, pause button and original Skipped sound event.");
}
'''
(D/'handler.c').write_text(code,encoding='utf8')
j=json.loads((R/'Source/build-manifest.json').read_text())
subprocess.run([j['compiler'],'-O2','-I'+str(R/'Source/imports/reference/runtime'),str(D/'handler.c'),'-o',str(D/'handler.exe')],check=True)
subprocess.run([str(D/'handler.exe')],check=True)
