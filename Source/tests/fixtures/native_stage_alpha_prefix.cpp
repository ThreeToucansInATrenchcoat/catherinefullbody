#include "cpu.h"
#include "qa_bar_msgwindow.h"
#define catherine_high_refresh_active fixture_native_bar_disabled
#define catherine_native_presentation_enabled fixture_native_bar_disabled
#include "native_bar_mode0.h"
#undef catherine_native_presentation_enabled
#undef catherine_high_refresh_active

#include "native_load_icon.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <array>
struct Memory {alignas(16) unsigned char cc[0x7000],constants[8192],stage[0x700],task[0x40],app[0x100],display[0x7000],fx[0xd0],fx0[0x60],fx2[0x60],batch[0xc0],quad[0x40],links[4][0x40],vertices[4][0x40],list[0x40],renderer[0x1600],stack[0x4000],out[6][1024],desc[88],packet[64],indices[12],submitted[64],saved[16],base[8];uint64_t worldh,taskh,vt0[8],vt2[8],vbase;uint32_t formats[256],counter,alloc,submits;unsigned char legacy;}m;

static uint64_t alpha_owned_lo,alpha_owned_hi;static unsigned alpha_owned_collisions;
struct AlphaOwnedQuadArray{uint64_t oldlo,oldhi;AlphaOwnedQuadArray(void*p,size_t bytes):oldlo(alpha_owned_lo),oldhi(alpha_owned_hi){alpha_owned_lo=(uintptr_t)p;alpha_owned_hi=alpha_owned_lo+bytes;}~AlphaOwnedQuadArray(){alpha_owned_lo=oldlo;alpha_owned_hi=oldhi;}};

static unsigned accesses;static bool high;static unsigned options;static bool presentation=true,special=false,frame_override=false,progress_override=false;static unsigned root_kind=3;static uint64_t frame_value;static uint32_t progress_value;
static unsigned char tiny_world[8],tiny_stage[8],tiny_task[8];static bool tiny_full[3];
extern "C" unsigned char* alpha_memory(uint64_t p){++accesses;if(alpha_owned_hi){if(p==alpha_owned_lo-1||p==alpha_owned_hi){fprintf(stderr,"OWNED_QUAD_BOUNDARY %llx span[%llx,%llx)\n",(unsigned long long)p,(unsigned long long)alpha_owned_lo,(unsigned long long)alpha_owned_hi);abort();}if(p>=alpha_owned_lo&&p<alpha_owned_hi){if(p>=0x7000000000ull&&p<0x7100000000ull){if(!alpha_owned_collisions){FILE*diag=fopen("owned-quad-array-addresses.log","a");if(diag){fprintf(diag,"ACTUAL_QUAD_ARRAY_COLLISION access%llx span[%llx,%llx)\n",(unsigned long long)p,(unsigned long long)alpha_owned_lo,(unsigned long long)alpha_owned_hi);fclose(diag);}}++alpha_owned_collisions;}return(unsigned char*)(uintptr_t)p;}}const uint64_t bases[3]={0x51000000,0x52000000,0x53000000};unsigned char*backing[3]={tiny_world,tiny_stage,tiny_task};const char*names[3]={"world","stage","task"};for(unsigned k=0;k<3;++k)if(p>=bases[k]&&p<bases[k]+0x800){if(tiny_full[k]&&p-bases[k]<(k==2?sizeof m.task:sizeof m.stage))return (k==2?m.task:m.stage)+p-bases[k];if(p-bases[k]>=8){fprintf(stderr,"TRIPWIRE %s +0x%llx exceeds8-byte allocation\n",names[k],(unsigned long long)(p-bases[k]));fflush(stderr);abort();}return backing[k]+p-bases[k];}if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return m.cc+p-0x7000cc9000ull;if(p>=0x7000719000ull&&p<0x700071b000ull)return m.constants+p-0x7000719000ull;if(p==0x7000d06360ull)return &m.legacy;if(p<0x10000||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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
#define LD8(p) (*(uint8_t*)alpha_memory(p))
#define LD16(p) (*(uint16_t*)alpha_memory(p))
#define LD32(p) (*(uint32_t*)alpha_memory(p))
#define LD64(p) (*(uint64_t*)alpha_memory(p))
#define LD128(p) (*(u128*)alpha_memory(p))
#define ST8(p,v) (*(uint8_t*)alpha_memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)alpha_memory(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)alpha_memory(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)alpha_memory(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)alpha_memory(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(x) ((void)0)
extern "C" int harness_high(){return high;}
extern "C" int harness_native(){return 1;}
extern "C" void catherine_timing_publish(uint32_t);
extern "C" unsigned catherine_timing_tick(void);
extern "C" float catherine_timing_progress(void);
extern "C" uint64_t catherine_announcement_frame_clock(void);
static int catherine_high_refresh_active(){return high;}
#include "qa_stage_alpha.h"
extern "C" int harness_presentation(){return presentation;}
extern "C" uint64_t harness_alpha_frame(){return frame_override?frame_value:catherine_announcement_frame_clock();}
extern "C" float harness_alpha_progress(){if(!progress_override)return catherine_timing_progress();float f;memcpy(&f,&progress_value,4);return f;}
#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_presentation
#define catherine_announcement_frame_clock harness_alpha_frame
#define catherine_timing_progress harness_alpha_progress
#include "native_stage_alpha.h"
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled
#undef catherine_announcement_frame_clock
#undef catherine_timing_progress
#include "qa_native_stage_alpha.h"
extern "C" uint32_t harness_real_native_alpha_bits_qa(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t,uint32_t,CatherineNativeAlphaDecision*);

static unsigned bits(float f){unsigned v;memcpy(&v,&f,4);return v;}
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
using Call=std::array<uint64_t,10>;static std::vector<Call>ledger;
static void note(Cpu*c,unsigned id){Call r={};r[0]=id;for(unsigned i=0;i<8;++i)r[i+1]=c->x[i];r[9]=c->x[30];ledger.push_back(r);}
void rt_udf(Cpu*,uint64_t){abort();}
void rt_dispatch(Cpu*c){note(c,1);if(c->pc==0x6001)c->x[0]=LD8(c->x[0]+0x28);else if(c->pc==0x6002)ST8(c->x[0]+0x28,c->x[1]);else abort();}
void f_700009d780(Cpu*c){note(c,2);c->x[0]=root_kind;}
void f_70000f6320(Cpu*c){note(c,3);c->x[0]=special;}
void f_700009c1a0(Cpu*c){note(c,4);c->x[0]=(uintptr_t)m.app;}
void f_700008b6a0(Cpu*c){note(c,5);c->x[0]=c->x[1]==0?(uintptr_t)m.fx0:c->x[1]==2?(uintptr_t)m.fx2:c->x[1]==3?(uintptr_t)m.fx:0;}
void f_7000061620(Cpu*c){note(c,6);c->x[0]=(uintptr_t)m.fx0;}
void f_700008c7d0(Cpu*c){note(c,7);}
void catherine_native_task_filter_note(uint64_t,uint32_t,uint32_t,uint64_t,unsigned){}
void f_700007b270(Cpu*c){note(c,8);c->x[0]=(uintptr_t)m.batch;}
void f_700029b2e0(Cpu*c){note(c,9);assert(c->x[1]==1||c->x[1]==4);c->x[0]=c->x[1]==1?(uintptr_t)m.list:(uintptr_t)m.links[0];}
void f_700029ae50(Cpu*c){note(c,19);ST64(c->x[0]+8,c->x[1]);}
void f_7000308600(Cpu*c){note(c,10);c->x[0]=(uintptr_t)m.renderer;}
void f_70002d8db0(Cpu*c){note(c,11);assert(m.alloc<6&&c->x[1]<=1024);c->x[0]=(uintptr_t)m.out[m.alloc++];}
void f_70002ea590(Cpu*c){note(c,12);}
void f_70002de4c0(Cpu*){abort();}void f_70002de360(Cpu*){abort();}
void f_70002ef4f0(Cpu*c){note(c,13);}void f_70002ef8c0(Cpu*c){note(c,14);}void f_70002eb850(Cpu*c){note(c,15);}
void f_70002fd9a0(Cpu*c){note(c,16);memcpy(alpha_memory(c->x[0]),alpha_memory(c->x[1]),c->x[2]);}
void f_700032b2dc(Cpu*c){note(c,17);ST64(c->x[1],0);}
void f_70002eb020(Cpu*c){note(c,18);memcpy(m.packet,alpha_memory(c->x[1]),64);uint64_t desc=LD64(c->x[1]);memcpy(m.desc,alpha_memory(desc),88);assert(LD64(desc+0x18)==16&&LD64(desc+0x20)==64&&LD32(desc+0x48)==6);memcpy(m.submitted,alpha_memory(m.vbase+LD64(desc+0x10)),64);memcpy(m.indices,alpha_memory(m.vbase+LD64(desc+0x38)),12);++m.submits;}

void catherine_native_task_filter_reset(){}
static uint32_t captured_argument;static uint64_t producer_fpcr;
static void harness_native_begin(const Cpu*c,uint64_t lr,uint64_t counter,uint32_t arg,unsigned ordinary){captured_argument=arg;producer_fpcr=c->fpcr;catherine_native_stage_alpha_begin(c,lr,counter,arg,ordinary);}
struct Trace{uint64_t frame;uint32_t age,p,fpcr,argument,original,returned,raw_alpha,opacity,scope,qualified,applied,reason,native_argument,serial;};
static FILE*decision_file;static uint64_t decision_cursor;static std::vector<CatherineNativeStageAlphaSample>expected_decisions;static std::vector<Trace>traces;static unsigned helper_cpu_bad,helper_host_bad;static bool scope_setup=true;
static uint32_t harness_native_bits(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t word,uint32_t raw,uint32_t opacity,CatherineNativeAlphaDecision*requested){
 Cpu before=*c;unsigned host=_mm_getcsr();CatherineNativeAlphaDecision d={};uint32_t out=harness_real_native_alpha_bits_qa(c,batch,quad,ordinal,vertex,word,raw,opacity,&d);helper_cpu_bad+=memcmp(c,&before,sizeof before)!=0;helper_host_bad+=host!=_mm_getcsr();
 uint64_t frame=harness_alpha_frame();uint32_t dt=(uint32_t)frame,pbits;float p=harness_alpha_progress();memcpy(&pbits,&p,4);
 bool scope=scope_setup&&high&&presentation&&!m.legacy&&m.counter>=1&&m.counter<=19&&!(c->fpcr&0xc00000u)&&c->fpcr==producer_fpcr&&(frame>>32)&&dt<=0x3dcccccdu&&(EXPECT_ZERO_VALID||dt>0)&&pbits<=0x3f800000u&&opacity>=0x00800000u&&opacity<=0x3f800000u;
 const char*decision_mode=getenv("CATHERINE_QA_NATIVE_STAGE_ALPHA");
 if(decision_mode&&!strcmp(decision_mode,"1")){
  const uint64_t provenance=catherine_qa_stage_alpha_provenance(frame,batch,quad,ordinal,vertex);
  if(provenance){CatherineNativeStageAlphaSample r={};r.frame=frame;r.after_frame=frame;r.batch=batch;r.quad=quad;r.source_vertex=vertex;r.caller=c->x[30];r.ordinal=ordinal;r.provenance_serial=provenance;
   r.original_word=word;r.returned_word=out;r.source_alpha_bits=raw;r.opacity_bits=opacity;r.decision_frame=d.frame;r.decision_serial=d.serial;r.age=d.age;r.progress_bits=d.progress_bits;r.native_argument=d.native_argument;r.qualified=d.qualified;r.applied=d.applied;r.reason=d.reason;r.fpcr=c->fpcr;r.version=1;expected_decisions.push_back(r);
  }
 }
 traces.push_back({frame,m.counter,pbits,(uint32_t)c->fpcr,captured_argument,word,out,raw,opacity,scope,d.qualified,d.applied,d.reason,d.native_argument,(uint32_t)d.serial});if(requested)*requested=d;return out;
}
extern "C" uint32_t catherine_native_stage_alpha_bits_qa(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t word,uint32_t raw,uint32_t opacity,CatherineNativeAlphaDecision*requested){
 return harness_native_bits(c,batch,quad,ordinal,vertex,word,raw,opacity,requested);
}
static void flush_native_decisions(){
 const uint64_t epoch=__atomic_load_n(&qa_native_stage_alpha_epoch,__ATOMIC_ACQUIRE),last=__atomic_load_n(&qa_native_stage_alpha_sequence,__ATOMIC_ACQUIRE);
 assert(!(epoch&1)&&!qa_native_stage_alpha_faults&&last>=decision_cursor&&last-decision_cursor<=4096&&last-decision_cursor==expected_decisions.size());
 for(uint64_t n=decision_cursor+1;n<=last;++n){auto expected=expected_decisions[n-decision_cursor-1];expected.sequence=n;const auto&actual=qa_native_stage_alpha_samples[n%4096];assert(!memcmp(&expected,&actual,sizeof actual));assert(fwrite(&actual,sizeof actual,1,decision_file)==1);}
 assert(epoch==__atomic_load_n(&qa_native_stage_alpha_epoch,__ATOMIC_ACQUIRE));decision_cursor=last;expected_decisions.clear();
}
/* ACTUAL_CALLBACKS */
static void reset(unsigned age,float opacity,int pipeline){memset(&m,0,sizeof m);memset(m.stack,0xcd,sizeof m.stack);m.worldh=(uintptr_t)m.stage;m.taskh=(uintptr_t)m.task;
 put(m.cc,0x15d8,(uintptr_t)&m.worldh);put(m.cc,0x2640,(uintptr_t)&m.taskh);put(m.cc,0x2650,(uint64_t)0x7000ad96d0ull);put(m.cc,0x2638,(uint64_t)0x7000ad96a8ull);put(m.stage,0,(uint64_t)0x7000ad96e0ull);put(m.stage,0x668,(uintptr_t)m.stage);put(m.stage,0x18,2u);put(m.task,0,(uint64_t)0x7000ad96b8ull);put(m.task,8,10u);
 put(m.cc,0x900,(uintptr_t)&m.counter);m.counter=age;put(m.cc,0x498,(uintptr_t)m.display);put(m.display,0x6480,1280u);put(m.display,0x6484,720u);put(m.app,0x30,(uintptr_t)m.fx);put(m.cc,0x488,(uintptr_t)&m.worldh);m.vbase=(uintptr_t)m.out[0];put(m.display,0x6210,(uintptr_t)&m.vbase);put(m.cc,0x5f60,(uintptr_t)m.formats);
 put(m.fx0,0,(uintptr_t)m.vt0);put(m.fx2,0,(uintptr_t)m.vt2);m.vt0[4]=m.vt2[4]=0x6002;m.vt0[5]=m.vt2[5]=0x6001;m.fx0[0x28]=m.fx2[0x28]=1;
 for(unsigned i=0;i<7;++i)put(m.cc,0x908+8*i,(uintptr_t)(m.saved+i));put(m.cc,0x938,(uintptr_t)m.base);put(m.cc,0x940,(uintptr_t)(m.base+4));put(m.base,0,-30.f);put(m.cc,0x5d98,(uintptr_t)m.renderer);
 const unsigned cs[][2]={{0xea4,0x44870000},{0x1190,0x437f0000},{0x1270,0x44f00000},{0x1590,0x4b7fffff},{0x1950,0x42200000}};for(auto&v:cs)put(m.constants,v[0],v[1]);
 put(m.cc,0xe58,(uintptr_t)&m.vbase);put(m.cc,0xe40,(uintptr_t)&m.vbase);put(m.batch,0x28,(uintptr_t)m.list);put(m.list,0x18,(uintptr_t)m.quad);put(m.batch,0x50,opacity);put(m.batch,0xb0,pipeline?0u:~0u);put(m.quad,8,(uintptr_t)m.links[0]);put(m.quad,0x10,4u);put(m.quad,0x24,6u);
 for(unsigned i=0;i<4;++i){put(m.links[i],0x18,(uintptr_t)m.vertices[i]);put(m.links[i],0x30,i==3?0ull:(uint64_t)(uintptr_t)m.links[i+1]);}
}
static Cpu initial(uint64_t lr,unsigned fp){Cpu c={};for(unsigned i=0;i<31;++i)c.x[i]=0x12340000+i;for(unsigned i=0;i<32;++i)c.v[i]=((u128)(0x56780000+i)<<64)|(0x123456780000ull+i);c.sp=(uintptr_t)(m.stack+sizeof m.stack);c.x[30]=lr;c.fpcr=fp;return c;}
static void draw(Cpu*c,bool candidate){c->x[0]=(uintptr_t)m.batch;c->x[1]=3;c->x[30]=0x700007d39cull;m.alloc=0;if(candidate)draw_new(c);else draw_old(c);}
