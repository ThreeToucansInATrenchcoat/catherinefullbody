
#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <array>
#include <cassert>
alignas(16) static unsigned char constants[8192],pagecc[4096],paged0[4096],page9f[4096],owner[0xd0],display[0x6600],app[0x100],textureholder[16],stackbytes[0x4000];
static bool high=false, tick=true;static uint8_t legacy=0;static float progress=0,dt=1.f/30;
static bool native_enabled=true;static unsigned epoch=10;
static unsigned rngstate=17,rngcalls=0,kind=0;static std::array<unsigned char,48> payload;
static unsigned char* memory(uint64_t p){
 if(p>=0x7000719000ull&&p<0x700071b000ull)return constants+p-0x7000719000ull;
 if(p>=0x7000cc9000ull&&p<0x7000cca000ull)return pagecc+p-0x7000cc9000ull;
 if(p>=0x7000d02000ull&&p<0x7000d03000ull)return paged0+p-0x7000d02000ull;
 if(p>=0x70009f5000ull&&p<0x70009f6000ull)return page9f+p-0x70009f5000ull;
 if(p==0x7000d06360ull)return &legacy;
 return (unsigned char*)(uintptr_t)p;
}
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#undef ST128
#define LD8(p) (*(uint8_t*)memory(p))
#define LD16(p) (*(uint16_t*)memory(p))
#define LD32(p) (*(uint32_t*)memory(p))
#define LD64(p) (*(uint64_t*)memory(p))
#define LD128(p) (*(u128*)memory(p))
#define ST8(p,v) (*(uint8_t*)memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)memory(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)memory(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)memory(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)memory(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
static int catherine_high_refresh_active(){return high;}
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}
extern "C" unsigned catherine_timing_tick(void);
extern "C" void catherine_timing_publish(uint32_t);
extern "C" float catherine_timing_progress(void);
extern "C" uint64_t catherine_announcement_frame_clock(void);
extern "C" uint64_t catherine_camera_render_clock(void);
// Actual producer-clock API is linked from the current C timing publisher.
void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void f_70002f38a0(Cpu*c){rngstate=1664525u*rngstate+1013904223u;c->x[0]=rngstate;++rngcalls;}
void f_70005c8010(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=sinf(a);memcpy(&c->v[0],&a,4);}
void f_70002d3990(Cpu*c){kind=8;memcpy(payload.data(),memory(c->x[0]),48);}
void f_70002d3170(Cpu*c){kind=1;memcpy(payload.data(),memory(c->x[0]),28);}
void f_70002d3830(Cpu*c){kind=7;memcpy(payload.data(),memory(c->x[0]),20);}
void rt_dispatch(Cpu*){abort();}void rt_udf(Cpu*,uint64_t){abort();}
template<class T>static void put(unsigned char*p,unsigned off,T v){memcpy(p+off,&v,sizeof v);}

int catherine_native_presentation_enabled(void){return native_enabled;}
#include "native_distortion_uv.h"
#include "native_undo_filter.h"
CatherineUndoFilterDerived catherine_native_undo_filter_state = {};
#define CATHERINE_TASK_FILTER_QA_IMPLEMENTATION 1
#include "native_task_filter_qa.h"
#undef CATHERINE_TASK_FILTER_QA_IMPLEMENTATION
CatherineTaskFilterDerived catherine_native_task_filter_state = {};
#include "native_boss_feedback_split.h"
#include "qa_native_boss_feedback.h"
/* ACTUAL_CALLBACKS */
struct State{std::array<unsigned char,36> globals;unsigned rng,rngstate,kind;std::array<unsigned char,48> output;};
static unsigned qa_draws=0;
static State call(bool candidate){memset(stackbytes,0,sizeof stackbytes);payload.fill(0);kind=0;Cpu c={};c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);c.x[0]=(uintptr_t)owner;rt_fpcr_sync(&c);if(candidate)f_700008c0a0(&c);else f_original(&c);assert(c.sp==(uintptr_t)(stackbytes+sizeof stackbytes));
 if(candidate){const bool qa=getenv("CATHERINE_QA_NATIVE_DISTORTION")&&strcmp(getenv("CATHERINE_QA_NATIVE_DISTORTION"),"0");
  if(qa&&kind==8){++qa_draws;assert(qa_native_distortion_sequence==qa_draws&&qa_native_distortion_epoch==2ull*qa_draws);const auto&r=qa_native_distortion_samples[qa_draws%4096];assert(r.sequence==qa_draws&&r.owner==(uintptr_t)owner&&r.frame==catherine_announcement_frame_clock());assert(!memcmp(r.payload,payload.data(),48));assert(r.authored_tick==tick&&r.app_step_bits==*(uint32_t*)(app+((app[0x10]&1)?0x70:0x68)));assert(r.logical[0]==LD32(0x7000d022e0ull)&&r.logical[1]==LD32(0x7000d022e4ull)&&r.logical[2]==LD32(0x70009f5c38ull));}
  if(!qa)assert(!qa_native_distortion_sequence&&!qa_native_distortion_epoch);
 }
 State s={};memcpy(s.globals.data(),paged0+0x2dc,20);memcpy(s.globals.data()+20,page9f+0xc38,12);s.rng=rngcalls;s.rngstate=rngstate;s.kind=kind;s.output=payload;return s;}
static void reset(float phaseinc,float increment=.034999989f){memset(pagecc,0,sizeof pagecc);memset(paged0,0,sizeof paged0);memset(page9f,0,sizeof page9f);memset(owner,0,sizeof owner);memset(app,0,sizeof app);put(pagecc,0x498,(uintptr_t)display);put(pagecc,0xf10,(uintptr_t)textureholder);put(textureholder,0,(uintptr_t)0x12345678);put(owner,0,(uint64_t)0x70009f5b38ull);put(page9f,0xb88,(uint64_t)0x700008c0a0ull);put(owner,0x58,(uint8_t)1);put(owner,0x68,0x80ffffffu);put(owner,0x70,6.f);put(owner,0x74,phaseinc);put(owner,0x78,.500000954f);put(owner,0x7c,increment);put(app,0x68,1.f/30);put(app,0x70,1.f/30);rngstate=17;rngcalls=0;legacy=0;native_enabled=true;epoch+=10;}
static float loadf(unsigned char*p){float f;memcpy(&f,p,4);return f;}
static void predict(std::array<unsigned char,48>&p,unsigned offset,float counter){float r=loadf(owner+0x78);float q=counter*r;float a=q/r;a=a+(-.5f);a=a+a;a=a*a;float e=1.f-a;memcpy(p.data()+offset,&q,4);memcpy(p.data()+offset+4,&e,4);}
static unsigned cases=0,changed=0,ledgerbad=0,payloadbad=0;static FILE*tracefile;
static void testframe(const char*name,bool expect_native,bool freeze){
 uint32_t dtbits;memcpy(&dtbits,&dt,4);catherine_timing_publish(dtbits);tick=catherine_timing_tick();progress=catherine_timing_progress();epoch=(unsigned)(catherine_announcement_frame_clock()>>32);
 assert((uint32_t)catherine_camera_render_clock()==0); // native history remains retired
 const bool setup_reset=LD32(0x7000d022dcull)!=LD32((uintptr_t)owner+0x7c);

 unsigned char d[4096],g[4096];memcpy(d,paged0,4096);memcpy(g,page9f,4096);unsigned calls=rngcalls,rng=rngstate;
 auto original=call(false);memcpy(paged0,d,4096);memcpy(page9f,g,4096);rngcalls=calls;rngstate=rng;auto actual=call(true);
 if(original.globals!=actual.globals||original.rng!=actual.rng||original.rngstate!=actual.rngstate||original.kind!=actual.kind){++ledgerbad;fprintf(stderr,"ledger %s frame%u\n",name,epoch);}
 auto expected=original.output;
 // Independent presentation oracle: source-ordered scalar operations, holding the prior
 // parameter only for an unchanged logical base during frozen/resumed progress.
 static bool valid=false;static unsigned prior_epoch=0;static float base[2],value[2],lastprogress[2];
 bool fresh=setup_reset||!valid||epoch-prior_epoch>1;float increment=loadf(owner+0x7c);
 if(expect_native&&actual.kind==8){for(unsigned i=0;i<2;++i){float b=loadf(i?page9f+0xc38:paged0+0x2e4);float p=freeze?0:progress;
   bool unchanged=!fresh&&memcmp(&b,base+i,4)==0; if(tick&&!freeze)unchanged=false;
   float v=b;if(unchanged&&freeze)v=value[i];else{if(unchanged&&p<lastprogress[i])p=lastprogress[i];if(p>0&&increment!=0){float delta=increment*p;v=b+delta;}if(increment>=0&&b<=1&&v>1)v=1;lastprogress[i]=p;}
   base[i]=b;value[i]=v;predict(expected,i?16:0,v);
  }
  // Independent source-ordered alpha oracle, based on the original callback's
  // post-authored phase. No helper cache or rendered-pose state is consulted.
  static float phase_base=0,phase_value=0,phase_progress=0;
  const float pb=loadf(paged0+0x2e0),pi=loadf(owner+0x74);float pp=freeze?0:progress;
  const bool samephase=!fresh&&memcmp(&pb,&phase_base,4)==0;
  float phase=pb;
  if(samephase&&freeze)phase=phase_value;
  else {if(samephase&&pp<phase_progress)pp=phase_progress;if(pp>0&&pi!=0){float delta=pi*pp;phase=pb+delta;}phase_progress=pp;}
  float alpha=sinf(phase);alpha=loadf(owner+0x70)*alpha;alpha=alpha+(float)owner[0x6b];
  if(alpha<0)alpha=0;else if(alpha>255)alpha=255;
  expected[0x27]=(uint8_t)(unsigned)alpha;
  phase_base=pb;phase_value=phase;
  valid=true;prior_epoch=epoch;}
 if(expected!=actual.output){++payloadbad;if(payloadbad<10)fprintf(stderr,"payload %s epoch%u p%g tick%d frozen%d\n",name,epoch,progress,tick,freeze);}
 changed+=actual.output!=original.output;++cases;
 fprintf(tracefile,"{\"scenario\":\"%s\",\"epoch\":%u,\"tick\":%s,\"progress\":%.9g,\"rng\":%u,\"changed\":%s}\n",name,epoch,tick?"true":"false",progress,actual.rng,actual.output!=original.output?"true":"false");
 fprintf(tracefile,"{\"epoch_raw\":%u,\"original_payload\":\"",epoch);for(auto b:original.output)fprintf(tracefile,"%02x",b);fprintf(tracefile,"\",\"candidate_payload\":\"");for(auto b:actual.output)fprintf(tracefile,"%02x",b);fprintf(tracefile,"\",\"logical_globals\":\"");for(auto b:actual.globals)fprintf(tracefile,"%02x",b);fprintf(tracefile,"\"}\n");
}
int main(int argc,char**argv){assert(argc==2);
 // The callback reads only these two standard float constants from guest RO data.
 put(constants,0x1190,0x437f0000u); //255.0f at guest71a190
 put(constants,0x1590,0x4b7fffffu); //16777215.0f at guest71a590
 tracefile=fopen(argv[1],"w");assert(tracefile);
 for(float phase:{0.f,.07f,-.12f,1.25f,1000.f})for(unsigned subdivisions:{1u,2u,4u,8u,34u}){
  reset(phase);high=subdivisions>1;dt=1.f/(30*subdivisions);
  for(unsigned i=0;i<120*subdivisions;++i){++epoch;tick=i%subdivisions==0;progress=float(i%subdivisions)/subdivisions;testframe("fixed",high,false);}
 }
 for(unsigned reuse=0;reuse<4;++reuse){reset(std::array<float,4>{.07f,-.12f,1.25f,1000.f}[reuse]);high=true;float elapsed=0;unsigned authored=0;
  for(unsigned i=0;i<1800;++i){++epoch;dt=i%2?.0014f:.0006f;elapsed+=dt*30;tick=elapsed>=1;if(tick){elapsed-=1;++authored;}progress=elapsed;
   bool pause=i>=210&&i<240;bool invalid=i>=420&&i<430;bool longframe=i>=650&&i<655;
   if(pause){dt=0;put(app,0x68,0.f);}else put(app,0x68,1.f/30);
   if(invalid)dt=NAN;if(longframe)dt=.2f;
   testframe("uneven-pause-invalid-long-reuse",true,pause||invalid||longframe);
  }
 }
 for(unsigned mode=0;mode<4;++mode){reset(.07f);high=true;dt=1.f/60;if(mode==0)high=false;if(mode==1)legacy=1;if(mode==2)native_enabled=false;
  for(unsigned i=0;i<90;++i){++epoch;tick=(i%2)==0;progress=tick?0:.5f;testframe("overrides",mode==3,false);}
 }
 // Actual callback period setup at fractional entry, selector+70, cap threshold,
 // texture fingerprint changes, paused repeated epoch, and native lifetime gaps.
 for(float phase_edge:{.07f,-.12f,1.25f,1000.f})for(unsigned edge=0;edge<7;++edge){reset(phase_edge);high=true;dt=1.f/60;tick=false;progress=.73f;++epoch;testframe("fractional-initialization",true,false);
  for(unsigned j=0;j<24;++j){++epoch;tick=j%2==0;progress=tick?0:.5f;
   if(edge==0&&j==5)put(owner,0x7c,.049f);
   if(edge==1){app[0x10]=1;put(app,0x68,0.f);put(app,0x70,1.f/30);}
   if(edge==2&&j==5){put(paged0,0x2e4,.99f);put(page9f,0xc38,.999f);}
   if(edge==3&&j==5)put(textureholder,0,(uintptr_t)0x76543210);
   if(edge==4&&j==5)epoch+=5;
   if(edge==5&&j==5){put(owner,0x7c,.071f);progress=.13f;}
   testframe("period-selector-cap-texture-lifetime",true,false);
  }
 }
 // Consecutive authored wraps keep logical base bits zero: nevertheless each
 // valid authored interval starts at progress0, independently of base equality.
 reset(0,1.25f);high=true;dt=1.f/60;
 for(unsigned i=0;i<30;++i){++epoch;tick=i%2==0;progress=tick?0:.5f;testframe("consecutive-wrap-inc1.25",true,false);}
 // Exact1000Hz publisher-shaped schedule; no rounded subdivision substitution.
 reset(0);high=true;double accumulator=0;
 for(unsigned i=0;i<4000;++i){++epoch;dt=.001f;accumulator+=(double)dt*30;tick=accumulator>=1;if(tick)accumulator-=1;progress=(float)accumulator;testframe("1000Hz",true,false);}
 fclose(tracefile);printf("{\"cases\":%u,\"changed_native_payloads\":%u,\"logical_rng_mismatches\":%u,\"payload_mismatches\":%u,\"passed\":%s}\n",cases,changed,ledgerbad,payloadbad,ledgerbad||payloadbad?"false":"true");return ledgerbad||payloadbad?2:0;
}
