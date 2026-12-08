"""Exercise the actual Beta movement policy and its render-clock scope."""
from pathlib import Path
import json
import subprocess

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Build/native-motion/policy-test'
OUT.mkdir(parents=True,exist_ok=True)
source=(ROOT/'Source/native-motion/direct_speed.cpp').read_text()
original='template<class T>bool read(uint64_t p,T& value){return catherine_host_read(reinterpret_cast<const void*>(p),&value,sizeof value)!=0;}'
replacement='extern bool fixture_read(uint64_t,void*,size_t);\ntemplate<class T>bool read(uint64_t p,T& value){return fixture_read(p,&value,sizeof value);}'
assert original in source
source=source.replace(original,replacement).replace('C:/catherine/recomp/',ROOT.as_posix()+'/')
source=source.replace('catherine_host_read(reinterpret_cast<const void*>(p),out,n)','fixture_read(p,out,n)')
(OUT/'fixture-walk.cpp').write_text(source)
fixture=ROOT/'Source/tests/native-motion-fixtures/policy_fixture.cpp'
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS',
                '-I'+str(OUT),'-I'+str(ROOT/'Source/native-motion'),str(fixture),
                '-o',str(OUT/'policy.exe')],check=True)
subprocess.run([str(OUT/'policy.exe')],check=True)
subprocess.run([str(OUT/'policy.exe'),'field-default'],check=True)
subprocess.run([str(OUT/'policy.exe'),'field-disabled'],check=True)
subprocess.run([str(OUT/'policy.exe'),'effects-disabled'],check=True)
subprocess.run([str(OUT/'policy.exe'),'model-observer'],check=True)
subprocess.run([str(OUT/'policy.exe'),'model-resource'],check=True)
subprocess.run([str(OUT/'policy.exe'),'model-resource-disabled'],check=True)
subprocess.run([str(OUT/'policy.exe'),'story-default'],check=True)
subprocess.run([str(OUT/'policy.exe'),'story-disabled'],check=True)
for mode in ('presentation-default','presentation-disabled','presentation-walk-disabled','presentation-field-disabled','presentation-story-disabled'):
 subprocess.run([str(OUT/'policy.exe'),mode],check=True)
clock=ROOT/'Source/imports/timing-audit/boss-cadence-evidence/practical-rocket-camera-interpolation-release/timing-ticks.c'
code=clock.read_text()+r'''
#include <assert.h>
#include <stdio.h>
static int enabled=1;
int catherine_native_walk_sample(void){return enabled;}
int catherine_high_refresh_active(void){return 1;}
int main(void){float dt=1.f/240;uint32_t b;memcpy(&b,&dt,4);
 for(unsigned i=0;i<1000;i++){catherine_timing_publish(b);catherine_publish_puzzle_visual_actor();assert((uint32_t)catherine_animation_render_clock()==0);assert((uint32_t)catherine_camera_render_clock()==0);}
 enabled=0;catherine_timing_publish(b);catherine_publish_puzzle_visual_actor();assert(((uint32_t)catherine_animation_render_clock()&0x80000000u)!=0);
 puts("PASS: native pose/camera history retired; explicit comparison clock restored.");}
'''
(OUT/'scope.c').write_text(code)
subprocess.run([compiler,'-std=c11','-O2',str(OUT/'scope.c'),'-o',str(OUT/'scope.exe')],check=True)
subprocess.run([str(OUT/'scope.exe')],check=True)
