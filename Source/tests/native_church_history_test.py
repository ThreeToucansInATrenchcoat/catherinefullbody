"""Verify the actual landing-camera transaction retires history in native scopes."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];out=R/'Build/native-motion/church-history-test';out.mkdir(parents=True,exist_ok=True)
header=R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/deadvisual-candidate-1795241340416418600/qualified-source/unit4/church_camera_transaction.h'
code=r'''
#include "cpu.h"
#include <assert.h>
#include <stdio.h>
static unsigned char root[0x9000];static uint64_t cell=(uintptr_t)root;
static unsigned field,story,presentation;static float dt;
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static uint64_t ld64(uint64_t p){return p==0x7000cca408ull?(uintptr_t)&cell:*(uint64_t*)(uintptr_t)p;}
static uint32_t ld32(uint64_t p){return p==0x70031cc1e8ull?bits(dt):*(uint32_t*)(uintptr_t)p;}
#undef LD64
#undef LD32
#undef LD8
#define LD64(p) ld64(p)
#define LD32(p) ld32(p)
#define LD8(p) ((uint64_t)(p)==0x7000d06360ull?0:*(uint8_t*)(uintptr_t)(p))
int catherine_high_refresh_active(void){return 1;}
unsigned catherine_timing_tick(void){return 0;}
int catherine_native_field_enabled(void){return field;}
int catherine_native_story_enabled(void){return story;}
int catherine_native_presentation_enabled(void){return presentation;}
uint64_t catherine_camera_render_clock(void){return 0;}
uint64_t catherine_announcement_frame_clock(void){return 123ull<<32;}
#include "church_camera_transaction.h"
int main(void){
 const uint64_t owner=(uintptr_t)root+0x8010;
 ST32(owner+0x64,7);ST32(owner+0x100,~0u);ST32(owner+0x6c,0x40800000);
 for(unsigned rate=30;rate<=240;rate*=2){
  dt=1.f/rate;
  for(unsigned scope=0;scope<3;++scope){
   field=scope==0;story=scope==1;presentation=scope==2;
   catherine_church_camera_history.owner=owner;catherine_church_camera_history.valid=1;
   CatherineChurchCameraTransaction tx;catherine_church_camera_begin(&tx,owner);
   assert(!tx.enabled&&!catherine_church_camera_history.valid);
   for(unsigned i=0;i<6;i++)ST32(owner+catherine_church_pose_offsets[i],bits(100.f+i));
   catherine_church_camera_end(&tx);
   for(unsigned i=0;i<6;i++)assert(LD32(owner+catherine_church_pose_offsets[i])==bits(100.f+i));
   assert(!catherine_church_camera_active);
  }
  field=story=presentation=0;CatherineChurchCameraTransaction legacy;catherine_church_camera_begin(&legacy,owner);
  assert(legacy.enabled);catherine_church_camera_end(&legacy);assert(!catherine_church_camera_active);
 }
 puts("PASS: actual landing-camera history is retired in native field/story/remaining scopes, current producer values survive and explicit legacy transactions remain available at 30/60/120/240 FPS.");
}
'''
(out/'callback.c').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c11','-O2','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(header.parent),str(out/'callback.c'),'-o',str(out/'callback.exe')],check=True)
subprocess.run([str(out/'callback.exe')],check=True)
