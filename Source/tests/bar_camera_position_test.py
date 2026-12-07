"""Check the bar's presented camera target and mouse speed/hold boundaries."""
from pathlib import Path
import json, subprocess

R = Path(__file__).resolve().parents[2]
H = R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/walknative60-candidate-1795250092504619400/qualified-source/unit3'
camera = (R/'Source/imports/base/guest-timing/include/camera_filter_clock.h').read_text()
weight = camera[camera.index('static uint32_t catherine_camera_filter_weight'):camera.index('#include "menu_mouse_pc.h"')]
target = camera[camera.index('static uint32_t catherine_mouse_camera_target'):camera.index('static uint32_t catherine_campaign_mouse_axis')]
code = r'''
#include "cpu.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static unsigned char root[0x9000],wrapper[64],model[0x700];
static uint64_t cell;
static unsigned high=1,legacy=0,epoch=7,mouse=1;
static unsigned native_field=0;
int catherine_native_field_enabled(void){return native_field;}
static float delta=1.f/240;
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static uint64_t read64(uint64_t a){
 if(a==0x7000cca2c8ull)return (uintptr_t)&cell;
 uint64_t v;memcpy(&v,(void*)(uintptr_t)a,8);return v;
}
static uint32_t read32(uint64_t a){
 if(a==0x70031cc1e8ull)return bits(delta);
 uint32_t v;memcpy(&v,(void*)(uintptr_t)a,4);return v;
}
#undef LD8
#undef LD32
#undef LD64
#define LD8(a) ((uint64_t)(a)==0x7000d06360ull?legacy:*(uint8_t*)(uintptr_t)(a))
#define LD32(a) read32((uint64_t)(a))
#define LD64(a) read64((uint64_t)(a))
int catherine_high_refresh_active(void){return high;}
uint64_t catherine_announcement_frame_clock(void){return (uint64_t)epoch<<32;}
uint64_t catherine_camera_render_clock(void){return 0;}
#include "walking_position_sample.h"
static int catherine_mouse_camera_hold(void){return mouse;}
''' + weight + target + r'''
int main(void){
 cell=(uintptr_t)root;const uint64_t actor=cell+0x80;
 ST64(actor,0x70009f74b0ull);ST64(actor+0x10,0x70009f6ae0ull);
 ST64(actor+0x20,(uintptr_t)wrapper);ST64((uintptr_t)wrapper,123);
 CatherineWalkingHistory *h=&catherine_walking_histories[0];
 *h=(CatherineWalkingHistory){.owner=actor+0x10,.root_class=LD64(actor),
 .child_class=LD64(actor+0x10),.wrapper=(uintptr_t)wrapper,.wrapper_class=123,
 .model=(uintptr_t)model,.epoch=epoch,.valid=1,.model_valid=1};
 for(unsigned i=0;i<3;++i){h->last_model_position[i]=bits(20.f+i);ST32((uintptr_t)model+0x5d0+4*i,h->last_model_position[i]);}
 uint32_t out[3]={0};
 assert(catherine_bar_walk_camera_position(actor,out));
 assert(!memcmp(out,h->last_model_position,sizeof out));
 assert(!catherine_bar_walk_camera_position(actor+8,out));
 assert(!catherine_bar_walk_camera_position(actor,0));
 high=0;assert(!catherine_bar_walk_camera_position(actor,out));high=1;
 legacy=1;assert(!catherine_bar_walk_camera_position(actor,out));legacy=0;
 ++epoch;assert(!catherine_bar_walk_camera_position(actor,out));--epoch;
 ST64(actor+0x20,0);assert(!catherine_bar_walk_camera_position(actor,out));ST64(actor+0x20,(uintptr_t)wrapper);
 ST64((uintptr_t)wrapper,124);assert(!catherine_bar_walk_camera_position(actor,out));ST64((uintptr_t)wrapper,123);
 ST32((uintptr_t)model+0x5d0,bits(99));assert(!catherine_bar_walk_camera_position(actor,out));
 ST32((uintptr_t)model+0x5d0,h->last_model_position[0]);
 h->last_model_position[0]=bits(NAN);ST32((uintptr_t)model+0x5d0,bits(NAN));assert(!catherine_bar_walk_camera_position(actor,out));
 native_field=1;CatherineWalkingSample native_sample;
 catherine_walking_begin(&native_sample,actor+0x10,0x70000b7d40ull);
 assert(!native_sample.enabled&&!h->valid);
 native_field=0;
 for(unsigned fps=30;fps<=240;fps*=2){
  delta=1.f/fps;high=fps>30;float gain=catherine_camera_gain(.2f);
  for(int direction=-1;direction<=1;direction+=2){
   float previous=0;
   for(unsigned frame=0;frame<fps;++frame){
    uint32_t b=catherine_mouse_camera_target(bits(previous),bits(direction*5.08f),gain,5.08f);
    float t;memcpy(&t,&b,4);float next=previous+(t-previous)*gain;
    assert(fabsf(next-previous)<=5.08f*.2f*30.f*delta+.00001f);
    assert(fabsf(next)<=5.08001f);previous=next;
   }
   uint32_t b=catherine_mouse_camera_target(bits(previous),bits(0),gain,5.08f);
   assert(b==bits(previous));
  }
 }
 puts("Bar camera: exact rendered target, stale/changed model guards, no recenter and full-stick mouse speed cap passed at 30/60/120/240 FPS.");
}
'''
out=R/'Build/bar-camera-fix/test';out.mkdir(parents=True,exist_ok=True)
fixture=out/'camera.c';fixture.write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-O2','-I'+str(R/'Source/imports/reference/runtime'),
 '-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(H),str(fixture),'-o',str(out/'camera.exe')],check=True)
subprocess.run([str(out/'camera.exe')],check=True)
