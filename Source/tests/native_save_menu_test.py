"""Exercise effective Save-menu callbacks in controlled fixtures.

Reads Source callbacks and helper; no game, assets, or Build backups are required.
Outputs remain under Build unless --out is supplied. Authored reference runs with
high refresh and native presentation disabled. Native cases test real update,
derived entrance and post-render lifecycle with application/render stubs.
"""
from pathlib import Path
import argparse,hashlib,json,re,subprocess,sys,random,time

PREFACE = r"""
#include "cpu.h"
#include "simd.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <initializer_list>
static unsigned high=0,tick=1,legacy=0,native=1;
static float elapsed_dt=1.0f/30.0f;
static float pi_over_2=1.5707963705062866f;
static unsigned callbacks=0,curve_calls=0,post_calls=0;
alignas(16) static unsigned char card[0x100],app[0x100],stack_space[0x4000];
static uint64_t vtable[40];
static int32_t jump_table[7];
static unsigned char* memory(uint64_t p){
 if(p==0x7000d06360ull)return (unsigned char*)&legacy;
 if(p==0x70031cc1e8ull)return (unsigned char*)&elapsed_dt;
 if(p==0x7000719f70ull)return (unsigned char*)&pi_over_2;
 if(p>=0x700079fd00ull&&p<0x700079fd1cull)return (unsigned char*)jump_table+(p-0x700079fd00ull);
 if(p>=0x7000ae4940ull&&p<0x7000ae4940ull+sizeof vtable)return (unsigned char*)vtable+(p-0x7000ae4940ull);
 return (unsigned char*)(uintptr_t)p;
}
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#define LD8(p) (*(uint8_t*)memory(p))
#define LD16(p) (*(uint16_t*)memory(p))
#define LD32(p) (*(uint32_t*)memory(p))
#define LD64(p) (*(uint64_t*)memory(p))
#undef FN_ENTER
static void trace_entry(Cpu*,uint64_t p){if(p==0x700000ba40ull)++curve_calls;if(p==0x7000267ee0ull)++callbacks;if(p==0x7000000390ull)++post_calls;}
#define FN_ENTER(a) trace_entry(c,a)
int catherine_high_refresh_active(){return high;}
unsigned catherine_timing_tick(){return tick;}
static float fraction30=0;
float catherine_native_tick_fraction30(){return fraction30;}
int catherine_native_presentation_enabled(){return native;}
int catherine_phone_mail_panel_tick(uint64_t){return 1;}
void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void f_70005c8010(Cpu*c){float x=VSF32(0);float v=sinf(x);uint32_t bits;memcpy(&bits,&v,4);c->v[0]=bits;}
void rt_udf(Cpu*,uint64_t p){fprintf(stderr,"Unexpected udf %llx\n",(unsigned long long)p);abort();}
static float y(){float r;memcpy(&r,card+0x3c,4);return r;}
static void set_y(float f){memcpy(card+0x3c,&f,4);}

"""

CARD_ROUTE = r"""
void rt_dispatch(Cpu*c){switch(c->pc){
case 0x700001e250ull:return f_700001e250(c);
case 0x700001e310ull:return f_700001e310(c);
case 0x7000267ee0ull:return f_7000267ee0(c);
case 0x7000267fb0ull:return f_7000267fb0(c);
case 0x700001e450ull:return f_700001e450(c);
default:fprintf(stderr,"Unexpected dispatch %llx\n",(unsigned long long)c->pc);abort();}}
"""

PARENT_ROUTE = r"""
void f_700026d060(Cpu*);
void f_7000269390(Cpu*){abort();}
void f_7000278720(Cpu*){abort();}
void rt_dispatch(Cpu*c){switch(c->pc){
case 0x700026d060ull:++primary_count;if(c->sp!=expected_sp)++bad_sp;if(c->x[19]!=(uintptr_t)parent)++bad_owner;return f_700026d060(c);
case 0x7000270330ull:{++post_count;if(c->sp!=expected_sp)++bad_sp;if(c->x[19]!=(uintptr_t)parent)++bad_owner;if(c->x[0]!=(uintptr_t)parent)++bad_owner;uint64_t saved_sp=c->sp;c->sp-=32;ST64(c->sp,c->x[19]);ST64(c->sp+8,c->x[20]);c->x[19]=LD64(c->sp);c->x[20]=LD64(c->sp+8);c->sp=saved_sp;c->x[0]=1;return;}
case 0x9000000001ull:++launch_count;c->x[0]=1;return;
case 0x700001e250ull:return f_700001e250(c);
case 0x700001e310ull:return f_700001e310(c);
case 0x7000267ee0ull:return f_7000267ee0(c);
case 0x7000267fb0ull:return f_7000267fb0(c);
case 0x700001e450ull:return f_700001e450(c);
default:fprintf(stderr,"Unexpected dispatch %llx\n",(unsigned long long)c->pc);abort();}}
"""

REFERENCE_MAIN = r"""
int main(){high=0;native=0;
 const uint64_t base=(uintptr_t)card;
 const uint64_t dests[]={0x700001e298ull,0x700001e2acull,0x700001e2b8ull,0x700001e2c4ull,0x700001e2d0ull,0x700001e2dcull,0x700001e2e8ull};
 for(unsigned i=0;i<7;++i)jump_table[i]=(int32_t)(dests[i]-0x700079fd00ull);
 vtable[0x18/8]=0x700001e250ull;vtable[0x48/8]=0x700001e310ull;vtable[0x50/8]=0x7000267ee0ull;vtable[0x58/8]=0x7000267fb0ull;vtable[0x60/8]=0x700001e450ull;
 unsigned checks=0;
 printf("duration,variant,frame,age,phase,subphase,y,curve_calls\n");
 for(unsigned d:{8u,9u,10u})for(unsigned variant:{0u,1u}){
  memset(card,0,sizeof card);ST64(base,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=0xff;card[0x20]=variant;card[0x84]=d;set_y(-900.0f);
  callbacks=curve_calls=post_calls=0;Cpu c={0};const uint64_t sp=(uintptr_t)(stack_space+sizeof stack_space);c.sp=sp;
  unsigned first_motion=0,sub1=0,phase2=0;
  for(unsigned frame=0;frame<=d+4;++frame){
   if(frame){c.x[0]=base;f_700001e250(&c);assert(c.sp==sp);c.x[0]=base;f_7000000390(&c);assert(c.sp==sp);}
   unsigned age=LD32(base+8),phase=card[0x10],sub=card[0x11];
   printf("%u,%u,%u,%u,%u,%u,%.9g,%u\n",d,variant,frame,age,phase,sub,y(),curve_calls);
   if(!first_motion&&y()!=-900.0f)first_motion=frame;
   if(!sub1&&phase==1&&sub==1)sub1=frame;
   if(!phase2&&phase==2)phase2=frame;
   if(frame<=2)assert(y()==-900.0f);
   if(frame==d+2||frame==d+3)assert(y()==2.0f);
  }
  assert(first_motion==3&&sub1==d+2&&phase2==d+4);assert(y()==0.0f&&curve_calls==d+1&&post_calls==d+4);++checks;
 }
 fprintf(stderr,"PASS: %u actual update/derived-callback/post-render lifecycle cases; D+4 contract.\n",checks);
}
"""

NATIVE_MAIN = r"""
int main(){
 const uint64_t base=(uintptr_t)card;
 const uint64_t dests[]={0x700001e298ull,0x700001e2acull,0x700001e2b8ull,0x700001e2c4ull,0x700001e2d0ull,0x700001e2dcull,0x700001e2e8ull};
 for(unsigned i=0;i<7;++i)jump_table[i]=(int32_t)(dests[i]-0x700079fd00ull);
 vtable[0x18/8]=0x700001e250ull;vtable[0x48/8]=0x700001e310ull;vtable[0x50/8]=0x7000267ee0ull;vtable[0x58/8]=0x7000267fb0ull;vtable[0x60/8]=0x700001e450ull;
 unsigned cases=0,failures=0;
 printf("fps,duration,variant,reuse,pause,active_frames,end_time,expected_time,first_motion,sub1_frame,sub1_time,distinct_y,passed\n");
 for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned d:{8u,9u,10u})for(unsigned variant:{0u,1u})for(unsigned reuse:{0u,1u,2u})for(unsigned pause_test:{0u,1u,2u,3u}){
  high=fps>30;memset(card,0,sizeof card);memset(app,0,sizeof app);ST64(base,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=0xff;card[0x20]=variant;card[0x84]=d;
  const float initial=-900.0f+100.0f*reuse;set_y(initial);callbacks=curve_calls=post_calls=0;Cpu c={0};const uint64_t sp=(uintptr_t)(stack_space+sizeof stack_space);c.sp=sp;
  unsigned active_frames=0,first_motion=0,sub1=0,distinct_y=0,pause_left=0;bool paused_once=false,ok=true;float prior=initial;
  for(unsigned frame=1;frame<fps*2;++frame){
   bool do_pause=false;
   if(pause_test&&!paused_once&&card[0x10]==1&&card[0x11]==0&&LD16(base+0x54)>=2){paused_once=true;pause_left=fps/5;}
   if(pause_left){--pause_left;do_pause=true;}
   if(!do_pause)++active_frames;
   tick=do_pause?(pause_test==2):((active_frames*30/fps)>((active_frames-1)*30/fps));elapsed_dt=do_pause?(pause_test==3?.2f:0.0f):1.0f/fps;app[0x11]=do_pause&&pause_test!=3?4:0;fraction30=(float)((active_frames*30)%fps)/fps;
   unsigned char before[sizeof card];if(do_pause)memcpy(before,card,sizeof card);
   if(!(do_pause&&fps==30)){c.x[0]=base;f_700001e250(&c);assert(c.sp==sp);}
   if(!(do_pause&&fps==30)){c.x[0]=base;f_7000000390(&c);assert(c.sp==sp);}
   if(do_pause&&memcmp(before,card,sizeof card)){fprintf(stderr,"Pause mutation fps%u D%u variant%u reuse%u\n",fps,d,variant,reuse);ok=false;}
   if(y()!=prior){++distinct_y;prior=y();}
   if(!first_motion&&y()!=initial)first_motion=active_frames;
   if(!sub1&&card[0x10]==1&&card[0x11]==1)sub1=active_frames;
   if(card[0x10]==2)break;
  }
  double actual=(double)active_frames/fps,expected=(double)(d+4)/30.;
  if(card[0x10]!=2||y()!=0||fabs(actual-expected)>1.01/fps||!sub1||fabs((double)sub1/fps-(double)(d+2)/30.)>1.01/fps)ok=false;
  if(pause_test&&!paused_once)ok=false;
  if(fps>30&&distinct_y<=d+2)ok=false;
  printf("%u,%u,%u,%u,%u,%u,%.9f,%.9f,%u,%u,%.9f,%u,%u\n",fps,d,variant,reuse,pause_test,active_frames,actual,expected,first_motion,sub1,(double)sub1/fps,distinct_y,ok);
  ++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Lifecycle cases %u; failures %u.\n",cases,failures);return failures?1:0;
}
"""

PARENT_MAIN = r"""
static void reset_parent(){
 memset(parent,0,sizeof parent);memset(app,0,sizeof app);uint64_t o=(uintptr_t)parent;ST64(o,0x7000ae4e30ull);parent[0x10]=4;parent[0x12]=parent[0x13]=255;float start=-1280.f;memcpy(parent+0xb6c,&start,4);
 for(unsigned i=0;i<5;++i)ST64(o+0x608+0xa0*i,0x7000ae4940ull);post_count=primary_count=launch_count=bad_sp=bad_owner=0;
}
static bool invoke_parent(Cpu*c){uint64_t save[32];memcpy(save,c->x,sizeof save);uint64_t sp=c->sp;c->x[0]=(uintptr_t)parent;expected_sp=sp-32;f_7000000280(c);bool ok=c->sp==sp;for(unsigned i:{19u,20u,29u,30u})if(c->x[i]!=save[i])ok=false;return ok;}
int main(){
 parent_vtable[0x18/8]=0x700026d060ull;parent_vtable[0x20/8]=0x7000270330ull;vtable[0xb0/8]=0x9000000001ull;
 unsigned failures=0,cases=0;
 for(unsigned mode=0;mode<4;++mode)for(unsigned tick_value:{0u,1u}){
  reset_parent();high=1;tick=tick_value;elapsed_dt=1.f/60;fraction30=0;Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);c.x[19]=0x191919;c.x[20]=0x202020;c.x[29]=0x292929;c.x[30]=0x303030;
  if(mode==1){ST32((uintptr_t)parent+8,3);parent[0x12]=5;}
  if(mode==2){ST32((uintptr_t)parent+8,3);parent[0x13]=1;}
  if(mode==3){ST32((uintptr_t)parent+8,3);elapsed_dt=.2f;}
  unsigned char before[sizeof parent];memcpy(before,parent,sizeof parent);bool ok=invoke_parent(&c);
  bool held=mode==3||!tick_value;
  if(post_count!=1||bad_sp||bad_owner)ok=false;
  if(held&&(primary_count!=0||memcmp(before,parent,sizeof parent)))ok=false;
  printf("edge mode%u tick%u post%u primary%u badsp%u badowner%u pass%u\n",mode,tick_value,post_count,primary_count,bad_sp,bad_owner,ok);++cases;if(!ok)++failures;
 }
 for(unsigned fps:{30u,60u,120u,240u,1000u}){
  reset_parent();high=fps>30;Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);c.x[19]=0x191919;c.x[20]=0x202020;c.x[29]=0x292929;c.x[30]=0x303030;bool ok=true;unsigned frame=0;
  for(frame=1;frame<fps;++frame){tick=(frame*30/fps)>((frame-1)*30/fps);fraction30=(float)((frame*30)%fps)/fps;elapsed_dt=1.f/fps;if(!invoke_parent(&c))ok=false;if(parent[0x10]==5)break;}
  double actual=(double)frame/fps;if(fabs(actual-10./30.)>1.01/fps||post_count!=frame||launch_count!=5||bad_sp||bad_owner)ok=false;
  printf("rate%u end%.9f post%u primary%u launches%u badsp%u badowner%u pass%u\n",fps,actual,post_count,primary_count,launch_count,bad_sp,bad_owner,ok);++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Parent lifecycle cases %u failures%u\n",cases,failures);return failures?1:0;
}
"""

JITTER_MAIN = r"""
int main(){
 const uint64_t base=(uintptr_t)card;const uint64_t dests[]={0x700001e298ull,0x700001e2acull,0x700001e2b8ull,0x700001e2c4ull,0x700001e2d0ull,0x700001e2dcull,0x700001e2e8ull};
 for(unsigned i=0;i<7;++i)jump_table[i]=(int32_t)(dests[i]-0x700079fd00ull);
 vtable[0x18/8]=0x700001e250ull;vtable[0x48/8]=0x700001e310ull;vtable[0x50/8]=0x7000267ee0ull;vtable[0x58/8]=0x7000267fb0ull;vtable[0x60/8]=0x700001e450ull;
 high=1;unsigned cases=0,failures=0;
 float patterns[7][16]={{.001f},{.0004f,.0017f,.0009f,.0005f,.0015f},{.0001f,.0001f,.0028f},{.000733f,.001231f,.000917f,.001511f}};
 const unsigned lengths[]={1,5,3,4,16,1,1};unsigned seed=17;
 for(unsigned i=0;i<16;++i){seed=seed*1664525u+1013904223u;patterns[4][i]=(.2f+(float)(seed%1600)/1000.f)/1000.f;}
 static const float python_random16[]={__PYTHON_RANDOM16_VALUES__};
 float random16[394];for(unsigned i=0;i<394;++i)random16[i]=i<275?.0006f:.0014f;uint32_t rng16=16;for(unsigned i=393;i>0;--i){rng16^=rng16<<13;rng16^=rng16>>17;rng16^=rng16<<5;unsigned j=rng16%(i+1);float z=random16[i];random16[i]=random16[j];random16[j]=z;}
 printf("pattern,offset,D,variant,phase0fraction,end_tick,sub1_tick,elapsed,first_dt,terminal_dt,max_curve_error,passed\n");
 for(unsigned pattern=0;pattern<7;++pattern)for(unsigned offset:{0u,1u,7u})for(unsigned d:{8u,9u,10u})for(unsigned variant:{0u,1u})for(double startfraction:{0.,.27,.73}){
  memset(card,0,sizeof card);memset(app,0,sizeof app);ST64(base,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=0xff;card[0x20]=variant;card[0x84]=d;set_y(-900.f);
  float authored_y[32];authored_samples(d,authored_y);Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);double remainder=startfraction,total=0,max_error=0;unsigned ticks=0,sub1_tick=0;float first_dt=0,terminal_dt=0;bool ok=true;
  for(unsigned frame=0;frame<3000;++frame){
   elapsed_dt=pattern==6?python_random16[frame]:(pattern==5?(frame<112?.0006f:(frame<506?random16[frame-112]:(frame==506?.0014f:.0006f))):patterns[pattern][(frame+offset)%lengths[pattern]]);total+=elapsed_dt;remainder+=(double)elapsed_dt*30.;tick=remainder>=1.;if(tick){remainder-=1.;++ticks;}fraction30=(float)remainder;
   c.x[0]=base;f_700001e250(&c);c.x[0]=base;f_7000000390(&c);
   if(ticks==2&&tick)first_dt=elapsed_dt;
   if(card[0x10]==1&&card[0x11]==0){
    double age=fmax(0.,fmin((double)d,total*30.-2.));unsigned lo=(unsigned)floor(age),hi=lo<d?lo+1:lo;double lower=fmin(authored_y[lo],authored_y[hi]),upper=fmax(authored_y[lo],authored_y[hi]);double error=fmax(0.,fmax(lower-y(),y()-upper));max_error=fmax(max_error,error);
    if(error>.003)ok=false;
   }
   if(!sub1_tick&&card[0x10]==1&&card[0x11]==1){sub1_tick=ticks;terminal_dt=elapsed_dt;}
   if(card[0x10]==2)break;
  }
  if(fabs(total-(double)(d+4)/30.)>(double)elapsed_dt+1e-6||y()!=0)ok=false;
  printf("%u,%u,%u,%u,%.2f,%u,%u,%.9f,%.9f,%.9f,%.9f,%u\n",pattern,offset,d,variant,startfraction,ticks,sub1_tick,total,first_dt,terminal_dt,max_error,ok);
  ++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Jitter lifecycle cases %u; failures %u.\n",cases,failures);return failures?1:0;
}
"""

REUSE_MAIN = r"""
int main(){
 const uint64_t base=(uintptr_t)card;const uint64_t dests[]={0x700001e298ull,0x700001e2acull,0x700001e2b8ull,0x700001e2c4ull,0x700001e2d0ull,0x700001e2dcull,0x700001e2e8ull};
 for(unsigned i=0;i<7;++i)jump_table[i]=(int32_t)(dests[i]-0x700079fd00ull);
 vtable[0x18/8]=0x700001e250ull;vtable[0x48/8]=0x700001e310ull;vtable[0x50/8]=0x7000267ee0ull;vtable[0x58/8]=0x7000267fb0ull;vtable[0x60/8]=0x700001e450ull;

 unsigned cases=0,failures=0;
 for(unsigned fps:{60u,120u,240u,1000u})for(unsigned duration:{8u,9u,10u})for(unsigned variant:{0u,1u}){
 high=1;elapsed_dt=1.f/fps;Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);
 auto init=[&](){memset(card,0,sizeof card);ST64(base,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=0xff;card[0x20]=variant;card[0x84]=duration;set_y(-900.f);};
 auto step=[&](unsigned authored_tick,unsigned absolute_frame){tick=authored_tick;fraction30=(float)((absolute_frame*30)%fps)/fps;c.x[0]=base;f_700001e250(&c);c.x[0]=base;f_7000000390(&c);};
 const unsigned t1=(fps+29)/30,t2=(2*fps+29)/30,t3=(3*fps+29)/30;
 init();step(1,t1);step(0,t1+1);step(1,t2);
 const bool early=LD32(base+8)==2&&LD16(base+0x54)==0;
 init();step(1,t3);step(0,t3+1);
 const bool ok=early&&y()==-900.f;
 printf("fps%u D%u variant%u early_fraction_fixture%u after_reuse_Y%.9g pass%u\n",fps,duration,variant,early,y(),ok);
 ++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Early-fraction reuse cases %u; failures %u.\n",cases,failures);
 return failures?1:0;
}
"""

AUTHORED_SAMPLES = r"""

static void authored_samples(unsigned duration,float*out){
 alignas(16) unsigned char storage[0x100]={};uint64_t p=(uintptr_t)storage+0x50;unsigned saved_high=high,saved_native=native;high=0;native=0;
 ST8(p,1);ST16(p+2,duration);float start=-900.f,target=2.f;memcpy(storage+0x50+12,&start,4);memcpy(storage+0x50+20,&target,4);
 Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);
 for(unsigned age=0;age<=duration;++age){ST16(p+4,age);c.x[0]=p;c.x[30]=0x7000267f68ull;f_700000ba40(&c);memcpy(out+age,storage+0x50+28,4);}
 high=saved_high;native=saved_native;
}
"""



# V2 owner-clock fixture adaptation. The global clock remains unrelated input;
# the acceptance oracle is elapsed time since the explicit phase-entry event.
PREFACE=PREFACE.replace('float catherine_native_tick_fraction30(){return fraction30;}', 'static uint32_t frame_epoch=1;\nuint64_t catherine_announcement_frame_clock(){uint32_t bits;memcpy(&bits,&elapsed_dt,4);return((uint64_t)frame_epoch<<32)|bits;}')
ENTRY_FIXTURE=r"""
static void phase_entry_fixture(uint64_t owner){
 ++frame_epoch;catherine_native_save_enter(owner);
 if(catherine_native_save_clock(owner)){
  assert(!catherine_native_save_tick(owner));assert(catherine_native_save_fraction(owner)==0.f);
  for(unsigned i=0;i<5;++i){assert(!catherine_native_save_tick(owner));assert(catherine_native_save_fraction(owner)==0.f);}
 }
}
"""
REFERENCE_MAIN=REFERENCE_MAIN.replace('set_y(-900.0f);','set_y(-900.0f);phase_entry_fixture(base);')
NATIVE_MAIN=NATIVE_MAIN.replace('set_y(initial);','set_y(initial);phase_entry_fixture(base);').replace('unsigned char before[sizeof card];','++frame_epoch;unsigned char before[sizeof card];')
JITTER_MAIN=JITTER_MAIN.replace('set_y(-900.f);','set_y(-900.f);phase_entry_fixture(base);').replace('c.x[0]=base;f_700001e250(&c);','++frame_epoch;c.x[0]=base;f_700001e250(&c);')
PARENT_MAIN=PARENT_MAIN.replace('high=1;tick=tick_value;elapsed_dt=1.f/60;','high=1;tick=tick_value;elapsed_dt=tick_value?1.f/30:1.f/60;').replace('unsigned char before[sizeof parent];','phase_entry_fixture((uintptr_t)parent);++frame_epoch;unsigned char before[sizeof parent];').replace('reset_parent();high=fps>30;Cpu','reset_parent();high=fps>30;phase_entry_fixture((uintptr_t)parent);Cpu').replace('if(!invoke_parent(&c))','++frame_epoch;if(!invoke_parent(&c))')

PARENT_MAIN=PARENT_MAIN.replace(' fprintf(stderr,"Parent lifecycle cases',r"""
 for(unsigned shift:{0u,1u,2u,3u}){
  reset_parent();high=1;phase_entry_fixture((uintptr_t)parent);Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);c.x[19]=0x191919;c.x[20]=0x202020;c.x[29]=0x292929;c.x[30]=0x303030;bool ok=true;unsigned frame=0;const float long_dt[]={.04f,.063f,.1f};
  for(frame=1;frame<30;++frame){elapsed_dt=shift==3?.1f:long_dt[(frame+shift)%3];tick=1;fraction30=.73f;++frame_epoch;if(!invoke_parent(&c))ok=false;if(parent[0x10]==5)break;}
  if(frame!=10||launch_count!=5||post_count!=frame||bad_sp||bad_owner)ok=false;
  printf("longframe shift%u renders%u post%u launches%u pass%u\n",shift,frame,post_count,launch_count,ok);++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Parent lifecycle cases""" )

PARENT_ROUTE=PARENT_ROUTE.replace('return f_700026d060(c);','if(parent[0x10]!=4){c->x[0]=1;return;}return f_700026d060(c);')
PARENT_MAIN=PARENT_MAIN.replace(' fprintf(stderr,"Parent lifecycle cases',r"""
 {
  const uint64_t destinations[]={0x700001e298ull,0x700001e2acull,0x700001e2b8ull,0x700001e2c4ull,0x700001e2d0ull,0x700001e2dcull,0x700001e2e8ull};for(unsigned i=0;i<7;++i)jump_table[i]=(int32_t)(destinations[i]-0x700079fd00ull);vtable[0x48/8]=0x700001e310ull;vtable[0x50/8]=0x7000267ee0ull;vtable[0x58/8]=0x7000267fb0ull;vtable[0x60/8]=0x700001e450ull;high=1;native=1;elapsed_dt=.01f;memset(card,0,sizeof card);uint64_t o=(uintptr_t)card;ST64(o,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=255;card[0x84]=9;set_y(-900.f);phase_entry_fixture(o);++frame_epoch;assert(catherine_native_save_fraction(o)>.29f);
  card[0x10]=0;card[0x12]=1;card[0x13]=255;ST32(o+8,5);Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);++frame_epoch;c.x[0]=o;f_7000000390(&c);bool ok=card[0x10]==1&&LD32(o+8)==0&&!catherine_native_save_tick(o)&&catherine_native_save_fraction(o)==0.f;
  c.x[0]=o;f_700001e250(&c);c.x[0]=o;f_7000000390(&c);ok=ok&&LD32(o+8)==0&&catherine_native_save_fraction(o)==0.f;
  elapsed_dt=1.f/30;++frame_epoch;c.x[0]=o;f_700001e250(&c);c.x[0]=o;f_7000000390(&c);ok=ok&&LD32(o+8)==1;printf("stale card0-to1 phasehook pass%u\n",ok);++cases;if(!ok)++failures;
 }
 {
  reset_parent();high=1;native=1;elapsed_dt=.01f;uint64_t o=(uintptr_t)parent;phase_entry_fixture(o);++frame_epoch;assert(catherine_native_save_fraction(o)>.29f);parent[0x10]=3;parent[0x12]=4;ST32(o+8,2);Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);c.x[19]=0x191919;c.x[20]=0x202020;c.x[29]=0x292929;c.x[30]=0x303030;++frame_epoch;bool ok=invoke_parent(&c)&&parent[0x10]==4&&LD32(o+8)==0&&!catherine_native_save_tick(o)&&catherine_native_save_fraction(o)==0.f;
  ok=ok&&invoke_parent(&c)&&LD32(o+8)==0&&catherine_native_save_fraction(o)==0.f;elapsed_dt=1.f/30;++frame_epoch;ok=ok&&invoke_parent(&c)&&LD32(o+8)==1;printf("stale parent3-to4 phasehook pass%u\n",ok);++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Parent lifecycle cases""" )
# A local clock cannot be advanced by faking isolated global ticks. Drive real
# frame intervals until the first fractional curve state exists, then reuse.
REUSE_MAIN=REUSE_MAIN[:REUSE_MAIN.index(' unsigned cases=0,failures=0;')]+r"""
 unsigned cases=0,failures=0;
 for(unsigned fps:{60u,120u,240u,1000u})for(unsigned duration:{8u,9u,10u})for(unsigned variant:{0u,1u}){
 high=1;elapsed_dt=1.f/fps;Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);
 auto init=[&](){memset(card,0,sizeof card);ST64(base,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=0xff;card[0x20]=variant;card[0x84]=duration;set_y(-900.f);phase_entry_fixture(base);};
 auto step=[&](){++frame_epoch;c.x[0]=base;f_700001e250(&c);c.x[0]=base;f_7000000390(&c);};
 init();unsigned n=0;while(LD32(base+8)<2&&n++<fps)step();bool early=LD32(base+8)==2&&LD16(base+0x54)==0;
 init();n=0;while(LD32(base+8)<1&&n++<fps)step();step();bool ok=early&&y()==-900.f;
 printf("fps%u D%u variant%u early%u Y%.9g pass%u\n",fps,duration,variant,early,y(),ok);++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Early-fraction reuse cases %u; failures %u.\n",cases,failures);return failures?1:0;
}
"""

PREFACE=PREFACE.replace('static uint64_t vtable[40];','static uint64_t app_indirect=(uintptr_t)app,app_global=(uintptr_t)&app_indirect;\nstatic uint64_t vtable[40];').replace('if(p==0x7000d06360ull)','if(p==0x7000cc9f98ull)return (unsigned char*)&app_global;\n if(p==0x7000d06360ull)')
NATIVE_MAIN=NATIVE_MAIN.replace('pause_test:{0u,1u,2u,3u}','pause_test:{0u,1u,2u,3u,4u,5u}').replace('pause_left=fps/5;','pause_left=pause_test>=4?7:fps/5;').replace('(pause_test==2):','(pause_test==2||pause_test>=4):').replace('(pause_test==3?.2f:0.0f)','(pause_test==3?.2f:(pause_test==4?.016f:(pause_test==5?.033f:0.0f)))').replace('++frame_epoch;unsigned char before[sizeof card];','float held_fraction=catherine_native_save_fraction(base);++frame_epoch;unsigned char before[sizeof card];').replace('if(do_pause&&memcmp(before,card,sizeof card))','if(do_pause&&fps>30&&(catherine_native_save_tick(base)||catherine_native_save_fraction(base)!=held_fraction))ok=false;\n   if(do_pause&&memcmp(before,card,sizeof card))')
PARENT_MAIN=PARENT_MAIN.replace(' fprintf(stderr,"Parent lifecycle cases',r"""
 for(float paused_dt:{.016f,.033f}){
  reset_parent();high=1;native=1;elapsed_dt=1.f/60;phase_entry_fixture((uintptr_t)parent);Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);c.x[19]=0x191919;c.x[20]=0x202020;c.x[29]=0x292929;c.x[30]=0x303030;bool ok=true,paused=false;unsigned active=0,frames=0;
  while(frames++<100){
   if(!paused&&LD32((uintptr_t)parent+8)>=3){paused=true;unsigned char before[sizeof parent];memcpy(before,parent,sizeof parent);float held=catherine_native_save_fraction((uintptr_t)parent);app[0x11]=4;elapsed_dt=paused_dt;tick=1;
    for(unsigned n=0;n<7;++n){++frame_epoch;if(!invoke_parent(&c)||memcmp(before,parent,sizeof parent)||catherine_native_save_tick((uintptr_t)parent)||catherine_native_save_fraction((uintptr_t)parent)!=held)ok=false;}
    app[0x11]=0;
   }
   elapsed_dt=1.f/60;++frame_epoch;++active;if(!invoke_parent(&c))ok=false;if(parent[0x10]==5)break;
  }
  if(!paused||active!=20||post_count!=27||launch_count!=5||bad_sp||bad_owner)ok=false;printf("parent positive-pause dt%.3f active%u posts%u launches%u pass%u\n",paused_dt,active,post_count,launch_count,ok);++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Parent lifecycle cases""" )
PURE_PAUSE_MAIN=r"""
int main(){
 const uint64_t base=(uintptr_t)card;const uint64_t dests[]={0x700001e298ull,0x700001e2acull,0x700001e2b8ull,0x700001e2c4ull,0x700001e2d0ull,0x700001e2dcull,0x700001e2e8ull};for(unsigned i=0;i<7;++i)jump_table[i]=(int32_t)(dests[i]-0x700079fd00ull);vtable[0x48/8]=0x700001e310ull;vtable[0x50/8]=0x7000267ee0ull;vtable[0x58/8]=0x7000267fb0ull;vtable[0x60/8]=0x700001e450ull;
 high=native=1;unsigned cases=0,failures=0;
 for(float paused_dt:{.016f,.033f})for(unsigned variant:{0u,1u}){
  unsigned char control[sizeof card];float control_fraction=0;bool ok=true;
  for(unsigned trial:{0u,1u}){
   memset(card,0,sizeof card);memset(app,0,sizeof app);ST64(base,0x7000ae4940ull);card[0x10]=1;card[0x12]=card[0x13]=255;card[0x20]=variant;card[0x84]=9;set_y(-900.f);elapsed_dt=1.f/60;phase_entry_fixture(base);Cpu c={0};c.sp=(uintptr_t)(stack_space+sizeof stack_space);unsigned steps=0;
   while(LD32(base+8)<3&&steps++<30){++frame_epoch;c.x[0]=base;f_700001e250(&c);c.x[0]=base;f_7000000390(&c);}
   if(trial){unsigned char before[sizeof card];memcpy(before,card,sizeof card);float held=catherine_native_save_fraction(base);app[0x11]=4;elapsed_dt=paused_dt;tick=1;for(unsigned i=0;i<7;++i){++frame_epoch;c.x[0]=base+0x50;c.x[30]=0x7000267f68ull;f_700000ba40(&c);if(c.x[0]!=1||memcmp(before,card,sizeof card)||catherine_native_save_tick(base)||catherine_native_save_fraction(base)!=held)ok=false;}app[0x11]=0;}
   elapsed_dt=1.f/60;++frame_epoch;c.x[0]=base+0x50;c.x[30]=0x7000267f68ull;f_700000ba40(&c);
   if(!trial){memcpy(control,card,sizeof card);control_fraction=catherine_native_save_fraction(base);}else if(memcmp(control,card,sizeof card)||catherine_native_save_fraction(base)!=control_fraction)ok=false;
  }
  printf("pure helper positive-pause dt%.3f variant%u pass%u\n",paused_dt,variant,ok);++cases;if(!ok)++failures;
 }
 fprintf(stderr,"Pure-helper positive pause cases %u failures%u\n",cases,failures);return failures?1:0;
}
"""
CARD_NAMES=['f_7000000280','f_7000000390','f_700000ba40','f_700001e250','f_700001e310','f_700001e450','f_7000267ee0','f_7000267fb0']

def root_path():
 for p in Path(__file__).resolve().parents:
  if (p/'Source/build-manifest.json').is_file():return p
 raise RuntimeError('Cannot locate repository root containing Source/build-manifest.json')

def extract(text,name):
 start=text.index('void '+name+'(Cpu *c) {');end=text.index('\nvoid ',start+30)
 return text[start:end]

def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--root',type=Path);parser.add_argument('--main0',type=Path);parser.add_argument('--main16',type=Path);parser.add_argument('--helper',type=Path);parser.add_argument('--out',type=Path);args=parser.parse_args();root=(args.root or root_path()).resolve();out=(args.out or root/('Build/native-motion/native-save-menu-test-'+str(time.time_ns()))).resolve();out.mkdir(parents=True,exist_ok=False)
 manifest=json.loads((root/'Source/build-manifest.json').read_text());sources={}
 for short in ['main0','main16']:
  units=[u for u in manifest['units']if Path(u['source']).name.startswith(short+'-') or Path(u['source']).name==short+'.c']
  if len(units)!=1:raise RuntimeError((short,[u['source']for u in units]))
  recorded=units[0]['source'].replace('\\','/');suffix=recorded.split('/Source/',1)[1];sources[short]=root/'Source'/suffix
 if args.main0:sources['main0']=args.main0.resolve()
 if args.main16:sources['main16']=args.main16.resolve()
 source_text={k:p.read_text()for k,p in sources.items()};helper=(args.helper or root/'Source/native-motion/native_save_tween.h').resolve();helper_snapshot=out/'native_save_tween.snapshot.h';helper_snapshot.write_bytes(helper.read_bytes())
 functions={n:extract(source_text['main16'if n in ['f_7000267ee0','f_7000267fb0','f_700026d060']else'main0'],n)for n in CARD_NAMES+['f_700026d060']}
 report={'test_script_sha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),'sources':{str(p):hashlib.sha256(p.read_bytes()).hexdigest()for p in sources.values()},'helper_sha256':hashlib.sha256(helper_snapshot.read_bytes()).hexdigest(),'callbacks':{n:hashlib.sha256(f.encode()).hexdigest()for n,f in functions.items()},'cases':{},'scope':'Controlled callback fixtures. Actual Source callbacks/helper. Application query, native clock publisher, post-render resources and rendering are bounded stubs; this does not replace live game acceptance.'}
 scenarios=[('authored-reference',REFERENCE_MAIN,False),('native-lifecycle',NATIVE_MAIN,False),('parent-lifecycle',PARENT_MAIN,True),('uneven-frame-times',AUTHORED_SAMPLES+JITTER_MAIN,False),('early-address-reuse',REUSE_MAIN,False),('positive-pause-pure-helper',PURE_PAUSE_MAIN,False)]
 for name,body,is_parent in scenarios:
  folder=out/name;folder.mkdir(exist_ok=True);pre=PREFACE;names=CARD_NAMES
  if is_parent:
   names=['f_7000000280','f_700000ba40','f_700026d060']
   pre=pre.replace('static uint64_t vtable[40];','static uint64_t vtable[40],parent_vtable[40];\nalignas(16) static unsigned char parent[0xc00];\nstatic uint64_t expected_sp;static unsigned post_count,primary_count,launch_count,bad_sp,bad_owner;')
   pre=pre.replace('if(p==0x7000d06360ull)','if(p>=0x7000ae4e30ull&&p<0x7000ae4e30ull+sizeof parent_vtable)return (unsigned char*)parent_vtable+(p-0x7000ae4e30ull);\n if(p==0x7000d06360ull)')
  declarations='\n'.join('void '+n+'(Cpu*);'for n in names)
  route=PARENT_ROUTE if is_parent else CARD_ROUTE
  # Parent route contains unrelated card dispatch arms; keep their declarations/definitions for link correctness.
  if is_parent:names=CARD_NAMES+['f_700026d060'];declarations='\n'.join('void '+n+'(Cpu*);'for n in names)
  code=pre+'\n#include "'+helper_snapshot.as_posix()+'"\n'+declarations+'\n'+route+'\n'+'\n'.join(functions[n]for n in names)+'\n'+ENTRY_FIXTURE+'\n'+body
  # Python replacement text contains actual source newlines, never shell escapes.
  rng_python=random.Random(16);code=code.replace('__PYTHON_RANDOM16_VALUES__',','.join(str(rng_python.choice([.0006,.0008,.0012,.0014]))+'f'for _ in range(1000)))
  cpp=folder/'fixture.cpp';exe=folder/'fixture.exe';cpp.write_text(code);case_sha=hashlib.sha256(cpp.read_bytes()).hexdigest()
  cmd=[manifest['compiler'],'-std=c++20','-O2','-march=x86-64-v3','-fno-strict-aliasing','-I'+str(root/'Source/imports/base/dev-start/runtime-nofn'),str(cpp),'-o',str(exe)]
  build=subprocess.run(cmd,capture_output=True,text=True);(folder/'compile.log').write_text(build.stdout+build.stderr)
  if build.returncode:report['cases'][name]={'fixture_sha256':case_sha,'passed':False,'compile_error':build.stderr};continue
  run=subprocess.run([str(exe)],capture_output=True,text=True);(folder/'stdout.txt').write_text(run.stdout);(folder/'stderr.txt').write_text(run.stderr);report['cases'][name]={'fixture_sha256':case_sha,'passed':run.returncode==0,'returncode':run.returncode,'summary':run.stderr.strip()};print(name,report['cases'][name]['summary'],flush=True)
 report['passed']=all(x['passed']for x in report['cases'].values());(out/'result.json').write_text(json.dumps(report,indent=2));return 0 if report['passed']else 1

if __name__=='__main__':sys.exit(main())
