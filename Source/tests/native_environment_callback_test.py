"""Exercise the real boss recovery callback against its 30 Hz response."""
from pathlib import Path
import json,re,subprocess,sys,argparse,os,shutil
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--preview',type=Path);ap.add_argument('--scripted-header',type=Path);a=ap.parse_args();R=a.root.resolve();out=R/'Build/native-motion/environment-callback-test';out.mkdir(parents=True,exist_ok=True)
sys.path.insert(0,str(R/'Source/tests/fixtures'));import native_rotation_extract as e
_,source=e.catalog()['700018d1d0'];start=source.index('void f_700018d1d0(Cpu *c) {');end=source.index('\nvoid ',start+20);actual=source[start:end]
callback=a.preview.read_text()if a.preview else actual
if a.preview:
 norm=lambda text:re.sub(r'\s+','',text)
 assert norm(callback.replace('    catherine_scripted_boss_camera_reset(x19);\n',''))==norm(actual),'Unreviewed recovery callback change'
code=r'''
#include "cpu.h"
#include "simd.h"
#include "app_elapsed.h"
#include "native_camera_response.h"
#include "native_byte_response.h"
#include "native_scripted_boss_camera.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <initializer_list>
static unsigned high,tick,legacy,brightness,finished;
static float dt;
static unsigned char constants[0x2000],globals[0x3000],fog[32],light[32],display[64];
static uint32_t rgb;
static int32_t phases[4];
static CatherineNativeByteResponse response{},brightness_response{};
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static uint8_t* mem(uint64_t p){
 if(p>=0x7000719000ull&&p<0x700071b000ull)return constants+p-0x7000719000ull;
 if(p>=0x7000cc9000ull&&p<0x7000ccc000ull)return globals+p-0x7000cc9000ull;
 if(p>=0x70007cb3f8ull&&p<0x70007cb408ull)return (uint8_t*)phases+p-0x70007cb3f8ull;
 if(p==0x70031cc1e8ull)return (uint8_t*)&dt;
 if(p==0x7000d06360ull)return (uint8_t*)&legacy;
 return (uint8_t*)(uintptr_t)p;
}
extern "C" unsigned char* scripted_bridge_mem(uint64_t p){return mem(p);}
extern "C" int catherine_native_presentation_enabled(void){return 0;}
extern "C" int fixture_env_high(void){return high;}
extern "C" int fixture_env_native(void){return 0;}
#undef LD8
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST32
#undef ST64
#undef ST128
#define LD8(p) (*(uint8_t*)mem(p))
#define LD32(p) (*(uint32_t*)mem(p))
#define LD64(p) (*(uint64_t*)mem(p))
#define LD128(p) (*(u128*)mem(p))
#define ST8(p,v) (*(uint8_t*)mem(p)=(uint8_t)(v))
#define ST32(p,v) (*(uint32_t*)mem(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)mem(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)mem(p)=(u128)(v))
extern "C" unsigned catherine_timing_tick(void){return tick;}
extern "C" int catherine_high_refresh_active(void){return high;}
int catherine_native_environment_active(void){return high;}
void catherine_native_environment_reset(uint64_t){response={};brightness_response={};}
uint32_t catherine_native_environment_rgb(uint64_t,uint32_t source,uint32_t green,uint32_t blue,uint32_t gain){
 float target[3]={1,0,0},g;memcpy(target+1,&green,4);memcpy(target+2,&blue,4);memcpy(&g,&gain,4);
 return catherine_native_byte_response(&response,source,target,g,dt);
}
uint32_t catherine_native_environment_brightness(uint64_t,uint32_t source,uint32_t target,uint32_t gain){
 float t[3]={target/255.f,target/255.f,target/255.f},g;memcpy(&g,&gain,4);
 uint32_t packed=(source&255)*0x10101u;
 return catherine_native_byte_response(&brightness_response,packed,t,g,dt)&255;
}
void catherine_native_actor_observe(uint64_t){}
void catherine_native_class9_observe(uint64_t,unsigned,uint64_t){}
void catherine_qa_native_boss_event(uint64_t,unsigned,unsigned,uint64_t){}
void rt_dispatch(Cpu*c){c->x[0]=0;}
void rt_udf(Cpu*,uint64_t){abort();}
#define lda8(p) LD8(p)
void f_70001bfc90(Cpu*c){c->v[0]=bits(0);}
void f_70001bfcc0(Cpu*c){c->x[0]=finished;}
void f_7000306c80(Cpu*c){ST32(c->x[0],rgb);}
void f_70003058c0(Cpu*c){rgb=LD32(c->x[0])&0xffffff;}
void f_7000061620(Cpu*c){display[0x31]=(uint8_t)brightness;c->x[0]=(uintptr_t)display;}
void f_7000063b70(Cpu*c){brightness=(unsigned)c->x[1];}
'''
handled={'f_70001bfc90','f_70001bfcc0','f_7000306c80','f_70003058c0','f_7000061620','f_7000063b70'}
for fn in sorted(set(re.findall(r'(f_[0-9a-f]+)\(c\)',callback))-handled):code+=f'void {fn}(Cpu*){{}}\n'
code+=callback+r'''
static void constant(unsigned offset,float value){ST32(0x7000719000ull+offset,bits(value));}
struct Sample {unsigned colour,brightness;float fog[3],light[3];};
static Sample reference[91];
int main(void){
 // Verified live game constants; external actor/audio/render services are stubbed.
 constant(0xa38,70);constant(0x1190,255);constant(0xc50,.1f);constant(0x968,1.f/3.f);
 constant(0x1d20,5.f/255.f);constant(0xd4c,.7f);constant(0x17d8,.4f);constant(0x1d90,.3f);
 const uint64_t targets[]={0x700018d2c0ull,0x700018d2e4ull,0x700018d380ull,0x700018d4dcull};
 for(unsigned i=0;i<4;i++)phases[i]=(int32_t)(targets[i]-0x70007cb3f8ull);
 ST64(0x7000ccaf50ull,(uintptr_t)fog);ST64(0x7000ccaf58ull,(uintptr_t)light);
 for(unsigned rate:{30u,60u,120u,240u}){
  alignas(16) unsigned char owner[0x700]={},stack[0x200]={};Cpu c={};uint64_t actor=(uintptr_t)owner;
  uint64_t task_vtable[8]={};ST64(actor+0x4d0,(uintptr_t)task_vtable);
  ST64(actor,0x7000ac2fd0ull);ST32(actor+0xe0,3);ST32(actor+0xe4,9);
  c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=actor;c.x[1]=0;c.x[30]=0x700018bd04ull;
  f_700018d1d0(&c);assert(LD32(actor+0x5e0)==0&&!(LD32(actor+0x14c)&2));
  // Isolate recovery properties after the native action reaches phase 3.
  ST32(actor+0x5e0,3);
  high=rate>30;dt=1.f/rate;rgb=0;brightness=0;finished=0;response={};brightness_response={};
  memset(fog,0,sizeof fog);memset(light,0,sizeof light);
  for(unsigned i=0;i<rate*3;i++){
   tick=(i+1)%(rate/30)==0;c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=actor;c.x[1]=2;c.x[30]=0x700018bd04ull;
   f_700018d1d0(&c);
   if(tick){
    unsigned index=(i+1)/(rate/30);Sample now{};now.colour=rgb;now.brightness=brightness;
    memcpy(now.fog,fog+8,12);memcpy(now.light,light+8,12);
    if(rate==30)reference[index]=now;
    else {
     for(unsigned channel=0;channel<3;channel++)assert(abs(int((now.colour>>(channel*8))&255)-int((reference[index].colour>>(channel*8))&255))<=1);
     if(abs(int(now.brightness)-int(reference[index].brightness))>1){fprintf(stderr,"Brightness differs: rate %u tick %u reference %u native %u\n",rate,index,reference[index].brightness,now.brightness);return 1;}
     for(unsigned j=0;j<3;j++){assert(fabs(now.fog[j]-reference[index].fog[j])<.00001);assert(fabs(now.light[j]-reference[index].light[j])<.00001);}
    }
   }
  }
  if(high){
   unsigned before=brightness,colour=rgb;unsigned char f[12],l[12];memcpy(f,fog+8,12);memcpy(l,light+8,12);
   dt=0;tick=0;c.x[0]=actor;c.x[1]=2;c.x[30]=0x700018bd04ull;f_700018d1d0(&c);
   assert(brightness==before&&rgb==colour&&!memcmp(f,fog+8,12)&&!memcmp(l,light+8,12));
  }
  dt=1.f/rate;finished=1;c.x[0]=actor;c.x[1]=2;c.x[30]=0x700018bd04ull;f_700018d1d0(&c);
  assert(LD32(actor+0x1a0)==2&&(LD32(actor+0x10)&8));
  c.x[0]=actor;c.x[1]=3;c.x[30]=0x700018bd04ull;f_700018d1d0(&c);
  assert((LD32(actor+0x14c)&2)&&!response.valid&&!brightness_response.valid);
 }
 puts("PASS: actual recovery callback RGB, brightness, fog and light match 90 authored boundaries at 30/60/120/240 FPS, including init, pause, completion and exit reset.");
}
'''
assert callback.count('catherine_scripted_boss_camera_reset(x19);')==1,'actual reset hook missing'
(out/'callback.cpp').write_text(code)
shutil.copyfile(Path(__file__).parent/'fixtures/native_environment_callback/scripted-storage.c',out/'scripted-storage.c')
shutil.copyfile(a.scripted_header or R/'Source/native-motion/native_scripted_boss_camera.h',out/'native_scripted_boss_camera.h')
sys.path.insert(0,str(R/'Source/tests/fixtures'));import native_rotation_extract as e
u=next(u for u in e.manifest['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c'));shutil.copyfile(e.effective(u),out/'publisher.c')
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
compiler=compiler if os.name=='nt'else os.environ.get('CC','clang')
cxx=compiler if os.name=='nt'else os.environ.get('CXX','clang++')
incs=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(R/'Source/native-motion'),'-I'+str(out),'-I'+str(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800')]
subprocess.run([compiler,'-std=c11','-O2',*incs,'-c',str(out/'scripted-storage.c'),'-o',str(out/'scripted-storage.obj')],check=True)
subprocess.run([compiler,'-std=c11','-O2','-Dcatherine_high_refresh_active=fixture_env_high','-Dcatherine_native_walk_sample=fixture_env_native','-Dcatherine_timing_tick=fixture_env_tick','-c',str(out/'publisher.c'),'-o',str(out/'publisher.obj')],check=True)
subprocess.run([cxx,'-std=c++20','-O2','-march=x86-64-v3',*incs,str(out/'callback.cpp'),str(out/'scripted-storage.obj'),str(out/'publisher.obj'),'-o',str(out/'callback.exe')],check=True)
subprocess.run([str(out/'callback.exe')],check=True)
