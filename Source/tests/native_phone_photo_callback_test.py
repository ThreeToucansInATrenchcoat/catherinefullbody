"""Test the real phone-photo slide callback and its resource handoffs."""
from pathlib import Path
import json,re,subprocess,sys,hashlib
root=Path(__file__).resolve().parents[2];source=Path(sys.argv[1])if len(sys.argv)>1 else root/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/phone-state5-unit-1795295619356223200/candidate/main0-phone-recurrence.c';out=root/'Build/native-motion/phone-photo-callback-test';out.mkdir(exist_ok=True)
s=source.read_text();start=s.index('void f_70000093f0(Cpu *c) {');stop=s.index('\nvoid ',start+30);callback=s[start:stop]
code=r'''#include "cpu.h"
#include "simd.h"
#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <initializer_list>
static unsigned high,tick,legacy,services,handoffs,enabled;static float dt;
static unsigned char settings[0x80],constants[0x2000];static uint64_t settings_ptr=(uintptr_t)settings;
static int32_t table[6];
static unsigned char* memory(uint64_t p){
 if(p==0x7000d06360ull)return (unsigned char*)&legacy;
 if(p==0x70031cc1e8ull)return (unsigned char*)&dt;
 if(p==0x7000cc9060ull)return (unsigned char*)&settings_ptr;
 if(p>=0x700079f040ull&&p<0x700079f058ull)return (unsigned char*)table+p-0x700079f040ull;
 if(p>=0x7000719000ull&&p<0x700071b000ull)return constants+p-0x7000719000ull;
 return (unsigned char*)(uintptr_t)p;
}
#undef LD8
#undef LD32
#undef LD64
#define LD8(p) (*(uint8_t*)memory(p))
#define LD32(p) (*(uint32_t*)memory(p))
#define LD64(p) (*(uint64_t*)memory(p))
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
int catherine_high_refresh_active(){return high;}
unsigned catherine_timing_tick(){return tick;}
int catherine_native_presentation_enabled(){return enabled;}
void f_7000009750(Cpu*){++services;}
void f_7000009640(Cpu*){++handoffs;}
void rt_dispatch(Cpu*){abort();}
'''
for name in sorted(set(re.findall(r'(f_[0-9a-f]+)\(c\)',callback))):
 if name not in ('f_7000009750','f_7000009640'):code+='void '+name+'(Cpu*){abort();}\n'
code+='#include "native_ui_slide.h"\n'+callback+r'''
int main(){
 uint64_t addresses[6]={0x7000009438ull,0x7000009424ull,0x700000949cull,0x7000009424ull,0x7000009544ull,0x70000095acull};
 for(unsigned i=0;i<6;++i)table[i]=(int32_t)(addresses[i]-0x700079f040ull);
 ST32((uintptr_t)constants+0xf68,bits(-544));ST32((uintptr_t)constants+0x89c,bits(544));
 alignas(16) unsigned char owner[0x500],stack[0x1000],resources[3][0x80];
 for(unsigned use_native:{0u,1u})for(unsigned rate:{30u,60u,120u,240u,1000u})for(unsigned direction:{4u,5u})for(float initial_velocity:{0.f,50.f,80.f}){
  memset(owner,0,sizeof owner);memset(settings,0,sizeof settings);services=handoffs=0;enabled=use_native;high=rate>30;dt=1.f/rate;
  const uint64_t p=(uintptr_t)owner;
  ST32(p,direction);ST32(p+0x434,bits(initial_velocity));ST64(p+0x418,(uintptr_t)resources[0]);ST64(p+0x420,(uintptr_t)resources[1]);ST64(p+0x428,(uintptr_t)resources[2]);
  auto run=[&](){Cpu c={0};c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=p;f_70000093f0(&c);};
  // Normal resource polling continues while the application is paused.
  float previous=0;unsigned fresh=0,frames=0,extra_services=0;bool paused=false;dt=0;tick=0;settings[0x37]=1;
  for(unsigned i=0;i<5;++i){run();assert(!LD32(p+0x430)&&LD32(p+0x434)==bits(initial_velocity)&&LD32(p)==direction);}
  settings[0x37]=0;dt=1.f/rate;
  while(LD32(p)==direction){
   if(!paused&&frames>=rate/15){
    paused=true;const auto before_p=LD32(p+0x430),before_v=LD32(p+0x434);settings[0x37]=1;
    for(unsigned k=0;k<5;++k){run();++extra_services;assert(LD32(p+0x430)==before_p&&LD32(p+0x434)==before_v&&!handoffs);}
    settings[0x37]=0;
    if(high&&enabled){dt=0;tick=0;for(unsigned k=0;k<5;++k){run();++extra_services;assert(LD32(p+0x430)==before_p&&LD32(p+0x434)==before_v&&!handoffs);}dt=1.f/rate;}
   }
   ++frames;tick=frames*30/rate!=(frames-1)*30/rate;run();float position;uint32_t b=LD32(p+0x430);memcpy(&position,&b,4);
   if(LD32(p)==direction){fresh+=position!=previous;previous=position;assert(fabs(position)<=544.001f);}
   assert(frames<rate);
  }
  printf("native=%u rate=%u direction=%u frames=%u fresh=%u services=%u\n",enabled,rate,direction,frames,fresh,services);fflush(stdout);
  assert(LD32(p)==3&&handoffs==1&&LD32(p+0x430)==0&&services==frames+5+extra_services&&paused);
  unsigned nominal=0;float reference_position=0,reference_velocity=initial_velocity;
  while(reference_position<544){reference_velocity+=3;reference_position+=reference_velocity;++nominal;}
  assert(fabs(double(frames)/rate-double(nominal)/30)<=1./rate+.00001);
  assert(LD64(p+0x418)==(uintptr_t)resources[direction==4?2:1]);
  if(rate>30&&enabled)assert(fresh>(nominal-1)*rate/60);else assert(fresh==nominal-1);
 }
 puts("PASS: actual carousel callback retains authored handoff and resource polling with native position/velocity updates.");
}
'''
(out/'callback.cpp').write_text(code);compiler=json.loads((root/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-std=c++20','-O2','-march=x86-64-v3','-I'+str(root/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(root/'Source/native-motion'),str(out/'callback.cpp'),'-o',str(out/'callback.exe')],check=True)
r=subprocess.run([str(out/'callback.exe')],capture_output=True,text=True);print(r.stdout+r.stderr,flush=True);(out/'result.json').write_text(json.dumps(dict(passed=r.returncode==0,stdout=r.stdout,stderr=r.stderr,source=str(source),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),kernel_sha256=hashlib.sha256((root/'Source/native-motion/native_ui_slide.h').read_bytes()).hexdigest(),scope='Actual photo slide callback and pointer handoffs; natural invocation and rendering require separate live acceptance.'),indent=2));r.check_returncode()
