"""The real walking/camera sampler must retire history even during scope overlap."""
from pathlib import Path
import json
import subprocess

ROOT = Path(__file__).resolve().parents[2]
out = ROOT/'Build/native-motion/walking-history-test'
out.mkdir(parents=True, exist_ok=True)
header = ROOT/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/walknative60-candidate-1795250092504619400/qualified-source/unit3/walking_position_sample.h'
code = r'''
#include "cpu.h"
#include <assert.h>
#include <stdio.h>
static unsigned char root[0x1000],wrapper[64],model[0x1000];
static uint64_t cell=(uintptr_t)root,clock_value;
static unsigned reads,field,presentation;
static float dt;
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static uint64_t ld64(uint64_t p){++reads;return p==0x7000cca2c8ull?(uintptr_t)&cell:*(uint64_t*)(uintptr_t)p;}
static uint32_t ld32(uint64_t p){++reads;return p==0x70031cc1e8ull?bits(dt):*(uint32_t*)(uintptr_t)p;}
#undef LD64
#undef LD32
#undef LD8
#define LD64(p) ld64(p)
#define LD32(p) ld32(p)
#define LD8(p) ((uint64_t)(p)==0x7000d06360ull?0:*(uint8_t*)(uintptr_t)(p))
int catherine_native_field_enabled(void){return field;}
int catherine_native_presentation_enabled(void){return presentation;}
int catherine_high_refresh_active(void){return 1;}
unsigned catherine_timing_tick(void){return 0;}
uint64_t catherine_camera_render_clock(void){return clock_value;}
uint64_t catherine_announcement_frame_clock(void){return 123ull<<32;}
#include "walking_position_sample.h"
int main(void){
 const uint64_t owner=(uintptr_t)root+0x90;
 ST64(owner-0x10,0x70009f74b0ull);ST64(owner,0x70009f6ae0ull);
 ST64(owner+0x10,(uintptr_t)wrapper);ST64((uintptr_t)wrapper,0x70009f0000ull);
 ST32(owner+0xa0,0x40400000);ST32(owner+0xa4,0x40000000);ST32(owner+0xa8,0x40400000);
 for(unsigned rate=30;rate<=240;rate*=2){
  dt=1.f/rate;field=presentation=0;clock_value=0x80000000ull|bits(.5f);
  CatherineWalkingSample legacy;catherine_walking_begin(&legacy,owner,0x70000b7d40ull);assert(legacy.enabled);
  CatherineWalkingHistory* h=legacy.history;
  h->owner=owner;h->root_class=LD64(owner-0x10);h->child_class=LD64(owner);
  h->wrapper=(uintptr_t)wrapper;h->wrapper_class=LD64((uintptr_t)wrapper);h->model=(uintptr_t)model;h->epoch=123;h->valid=h->model_valid=1;
  for(unsigned i=0;i<3;++i){h->last_model_position[i]=bits(100.f+i);ST32((uintptr_t)model+0x5d0+4*i,h->last_model_position[i]);}
  uint32_t output[3];assert(catherine_bar_walk_camera_position(owner-0x10,output));
  for(unsigned i=0;i<3;++i)assert(output[i]==h->last_model_position[i]);
  // Two live roots can make typed field admission temporarily unknown. Global
  // presentation retirement must still bypass this clock-independent sampler.
  presentation=1;field=0;clock_value=0;unsigned before=reads;
  assert(!catherine_bar_walk_camera_position(owner-0x10,output)&&reads==before);
  CatherineWalkingSample native;catherine_walking_begin(&native,owner,0x70000b7d40ull);
  assert(!native.enabled&&!h->valid&&reads==before);
  assert(LD32((uintptr_t)model+0x5d0)==bits(100.f));
  presentation=0;field=1;h->valid=1;before=reads;
  catherine_walking_begin(&native,owner,0x70000b7d40ull);assert(!native.enabled&&!h->valid&&reads==before);
 }
 puts("PASS: real walking/camera history retires in remaining native scopes; legacy output and current model values are preserved at 30/60/120/240 FPS.");
}
'''
(out/'callback.c').write_text(code)
compiler = json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler, '-std=c11', '-O2',
                '-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),
                '-I'+str(ROOT/'Source/imports/base/guest-timing/include'),
                '-I'+str(header.parent), str(out/'callback.c'), '-o', str(out/'callback.exe')], check=True)
subprocess.run([str(out/'callback.exe')], check=True)
