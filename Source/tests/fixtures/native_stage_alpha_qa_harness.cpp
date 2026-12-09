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
static unsigned accesses;static bool high;static unsigned options;
static unsigned char tiny_world[8],tiny_stage[8],tiny_task[8];static bool tiny_full[3];
extern "C" unsigned char* alpha_memory(uint64_t p){++accesses;const uint64_t bases[3]={0x51000000,0x52000000,0x53000000};unsigned char*backing[3]={tiny_world,tiny_stage,tiny_task};const char*names[3]={"world","stage","task"};for(unsigned k=0;k<3;++k)if(p>=bases[k]&&p<bases[k]+0x800){if(tiny_full[k]&&p-bases[k]<(k==2?sizeof m.task:sizeof m.stage))return (k==2?m.task:m.stage)+p-bases[k];if(p-bases[k]>=8){fprintf(stderr,"TRIPWIRE %s +0x%llx exceeds8-byte allocation\n",names[k],(unsigned long long)(p-bases[k]));fflush(stderr);abort();}return backing[k]+p-bases[k];}if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return m.cc+p-0x7000cc9000ull;if(p>=0x7000719000ull&&p<0x700071b000ull)return m.constants+p-0x7000719000ull;if(p==0x7000d06360ull)return &m.legacy;if(p<0x10000||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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

#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_alpha_disabled
#include "native_stage_alpha.h"
#include "qa_native_stage_alpha.h"
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled

static unsigned bits(float f){unsigned v;memcpy(&v,&f,4);return v;}
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
using Call=std::array<uint64_t,10>;static std::vector<Call>ledger;
static void note(Cpu*c,unsigned id){Call r={};r[0]=id;for(unsigned i=0;i<8;++i)r[i+1]=c->x[i];r[9]=c->x[30];ledger.push_back(r);}
void rt_udf(Cpu*,uint64_t){abort();}
void rt_dispatch(Cpu*c){note(c,1);if(c->pc==0x6001)c->x[0]=LD8(c->x[0]+0x28);else if(c->pc==0x6002)ST8(c->x[0]+0x28,c->x[1]);else abort();}
void f_700009d780(Cpu*c){note(c,2);c->x[0]=3;}
void f_70000f6320(Cpu*c){note(c,3);c->x[0]=0;}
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
static unsigned cases,cpubad,membad,ledgerbad,readoffbad,tracepairs,guards,packetbad,descriptorbad,indexbad,submissionbad,alpha_edits;
static bool enabled;static FILE*oraclefile;
static void pair(unsigned age,float opacity,int pipeline,unsigned fp,uint64_t lr,bool edit=false){reset(age,opacity,pipeline);auto alpha_edit=[&](){if(edit)for(unsigned k=0;k<4;++k)put(m.vertices[k],52,LD32((uintptr_t)m.vertices[k]+52)+1);};Memory before=m;Cpu a=initial(lr,fp);rt_fpcr_sync(&a);ledger.clear();unsigned n=accesses;update_old(&a);alpha_edit();draw(&a,false);unsigned oldreads=accesses-n;Memory want=m;auto wantcalls=ledger;
 m=before;Cpu b=initial(lr,fp);rt_fpcr_sync(&b);ledger.clear();n=accesses;uint64_t seq=qa_stage_alpha_sequence;update_new(&b);alpha_edit();draw(&b,true);unsigned newreads=accesses-n;++cases;alpha_edits+=edit;cpubad+=memcmp(&a,&b,sizeof a)!=0;membad+=memcmp(&m,&want,sizeof m)!=0;ledgerbad+=ledger!=wantcalls;packetbad+=memcmp(m.packet,want.packet,64)!=0;descriptorbad+=memcmp(m.desc,want.desc,88)!=0;indexbad+=memcmp(m.indices,want.indices,12)!=0;submissionbad+=memcmp(m.submitted,want.submitted,64)!=0;if(!enabled)readoffbad+=oldreads!=newreads;
 if(enabled&&m.counter>=1&&m.counter<20&&lr==0x70002219c4ull){assert(qa_stage_alpha_sequence==seq+2);auto&p=qa_stage_alpha_samples[(seq+1)%4096];auto&s=qa_stage_alpha_samples[(seq+2)%4096];assert(p.kind==1&&s.kind==2&&!p.status&&!s.status&&p.serial==s.serial&&p.creation_frame==p.frame&&s.creation_frame==s.frame&&p.age==m.counter&&p.packed_arg==s.packed_arg&&memcmp(p.vertices,s.vertices,64)==0&&memcmp(s.vertices,m.submitted,64)==0);for(unsigned k=0;k<4;++k)assert(p.source_vertices[k]==(uintptr_t)m.vertices[k]&&p.source_alpha_bits[k]==LD32((uintptr_t)m.vertices[k]+52)&&s.source_alpha_bits[k]==p.source_alpha_bits[k]);uint32_t v[4]={p.packed_arg,p.batch_alpha_bits,p.fpcr,edit};assert(fwrite(v,16,1,oraclefile)==1&&fwrite(s.source_alpha_bits,16,1,oraclefile)==1&&fwrite(s.vertices,64,1,oraclefile)==1);++tracepairs;}
 else assert(qa_stage_alpha_sequence==seq);
}
static void fake_alpha_inputs(Cpu*c){for(unsigned k=0;k<4;++k)catherine_qa_stage_alpha_vertex_alpha(c,(uintptr_t)m.batch,(uintptr_t)m.quad,k,(uintptr_t)m.vertices[k],LD32((uintptr_t)m.vertices[k]+52));}
static void guard_tests(){if(!enabled)return;auto begin=[](){catherine_qa_stage_alpha_begin(0x70002219c4ull,(uintptr_t)&m.counter,38,1);};auto tag=[](uint64_t lr=0x700005490cull){catherine_qa_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)m.quad,lr);};auto pack=[](){Cpu c={};c.x[30]=0x70000849d4ull;c.x[26]=6;fake_alpha_inputs(&c);catherine_qa_stage_alpha_pack(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,(uintptr_t)m.out[0],0);};auto submit=[](){Cpu c={};c.x[4]=(uintptr_t)m.out[1];c.x[5]=6;catherine_qa_stage_alpha_submit(&c,(uintptr_t)m.batch,(uintptr_t)m.out[0],4,0x70002de6b0ull);};
 for(unsigned mode=0;mode<21;++mode){catherine_timing_publish(bits(.016f));reset(3,1,0);const uint16_t indices[6]={0,1,2,2,3,0};memcpy(m.out[1],indices,12);uint64_t n=qa_stage_alpha_sequence;begin();tag();catherine_qa_stage_alpha_end();
 if(mode==0){tag(0x1234);pack();submit();assert(qa_stage_alpha_sequence==n);} // unrelated same pointer/size/colors invalidates
 if(mode==1){catherine_timing_publish(bits(.016f));pack();submit();assert(qa_stage_alpha_sequence==n);} // stale epoch
 if(mode==2){m.stage[0x28]=1;pack();submit();assert(qa_stage_alpha_sequence==n);} // byte mode
 if(mode==3){put(m.stage,0x494,2u);pack();submit();assert(qa_stage_alpha_sequence==n);} // concurrent Undo
 if(mode==4){++m.counter;pack();submit();assert(qa_stage_alpha_sequence==n);} // same-frame counter replacement
 if(mode==5){begin();begin();tag();pack();submit();assert(qa_stage_alpha_sequence==n);} // nested scope
 if(mode==6){pack();m.out[0][15]^=1;submit();assert(qa_stage_alpha_sequence==n+2&&qa_stage_alpha_samples[(n+2)%4096].status==1);} // actual sink mutation discriminates
 if(mode==7){pack();catherine_timing_publish(bits(.016f));submit();assert(qa_stage_alpha_sequence==n+1);} // queued late rejected
 if(mode==8){pack();tag(0x1234);submit();assert(qa_stage_alpha_sequence==n+1);} // reused primitive after packing
 if(mode==9){catherine_qa_stage_alpha_begin(0x1234,(uintptr_t)&m.counter,38,1);tag(0x1234);pack();submit();assert(qa_stage_alpha_sequence==n);} // unrelated equal values
 if(mode==10){m.stage[0x29]=0xff;pack();submit();assert(qa_stage_alpha_sequence==n+2);} // proves LD8 mode, notLD32
 if(mode==11){alignas(16) unsigned char quads[33][0x40]={};begin();for(unsigned k=0;k<33;++k){put(quads[k],0x10,4u);catherine_qa_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)quads[k],0x700005490cull);}tag();pack();submit();assert(qa_stage_alpha_sequence==n&&(qa_stage_alpha_faults&2));} // bounded overflow discards all tags
 if(mode==12){pack();pack();submit();assert(qa_stage_alpha_sequence==n+1);} // duplicate pack invalidates span
 if(mode==13){pack();Cpu c={};catherine_qa_stage_alpha_submit(&c,(uintptr_t)m.batch,(uintptr_t)m.out[0],3,0x70002de6b0ull);assert(qa_stage_alpha_sequence==n+1);} // truncated actual submit
 if(mode==14){begin();tag(0x1234);catherine_qa_stage_alpha_end();pack();submit();assert(qa_stage_alpha_sequence==n);} // unrelated equal-sized/equal-colored new primitive
 if(mode==15){catherine_qa_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);pack();submit();assert(qa_stage_alpha_sequence==n);} // reuse by an83fb0 caller outside7bf50
 if(mode==16){pack();m.out[1][0]=3;submit();assert(qa_stage_alpha_sequence==n+2&&qa_stage_alpha_samples[(n+2)%4096].status==2);} // correct color span but wrong referenced indices
 if(mode==17){Cpu c={};c.x[26]=6;c.x[30]=0x1234;catherine_qa_stage_alpha_pack(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,(uintptr_t)m.out[0],0);submit();assert(qa_stage_alpha_sequence==n);} // pack from unrelated caller
 if(mode==18){put(m.quad,0x10,3u);pack();submit();assert(qa_stage_alpha_sequence==n);} // sized ownership changed
 if(mode==19){Cpu c={};c.x[30]=0x70000849d4ull;c.x[26]=6;fake_alpha_inputs(&c);put(m.links[2],0x18,(uintptr_t)m.vertices[0]);catherine_qa_stage_alpha_pack(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,(uintptr_t)m.out[0],0);submit();assert(qa_stage_alpha_sequence==n);} // source linked vertex identity changed after per-LD samples
 if(mode==20){Cpu c={};c.x[30]=0x70000849d4ull;c.x[26]=6;for(unsigned k=0;k<3;++k)catherine_qa_stage_alpha_vertex_alpha(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,k,(uintptr_t)m.vertices[k],0);catherine_qa_stage_alpha_pack(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,(uintptr_t)m.out[0],0);submit();assert(qa_stage_alpha_sequence==n);} // incomplete per-LD scalar capture
 ++guards;}
}
static unsigned fence_checks;
static void fence_tests(const char*only=0){if(!enabled)return;const char*kinds[3]={"world","stage","task"};const char*phases[3]={"begin","pack","submit"};
 for(unsigned aba=0;aba<2;++aba)for(unsigned k=0;k<3;++k)for(unsigned phase=0;phase<3;++phase){char name[64];snprintf(name,sizeof name,"%s%s-%s",aba?"aba-":"",kinds[k],phases[phase]);if(only&&strcmp(only,name))continue;
  catherine_timing_publish(bits(.016f));reset(3,1,0);memset(tiny_world,0,8);memset(tiny_stage,0,8);memset(tiny_task,0,8);memset(tiny_full,0,sizeof tiny_full);const uint16_t idx[6]={0,1,2,2,3,0};memcpy(m.out[1],idx,12);uint64_t n=qa_stage_alpha_sequence;
  auto replace=[&](){if(k==0)m.worldh=0x51000000;if(k==1)put(m.stage,0x668,(uint64_t)0x52000000);if(k==2)m.taskh=0x53000000;};
  if(aba){replace();tiny_full[k]=phase!=0;}else if(phase==0)replace();catherine_qa_stage_alpha_begin(0x70002219c4ull,(uintptr_t)&m.counter,38,1);catherine_qa_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)m.quad,0x700005490cull);catherine_qa_stage_alpha_end();
  if(phase==1){if(aba)tiny_full[k]=false;else replace();}Cpu c={};c.x[30]=0x70000849d4ull;c.x[26]=6;fake_alpha_inputs(&c);catherine_qa_stage_alpha_pack(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,(uintptr_t)m.out[0],0);
  if(phase==2){if(aba)tiny_full[k]=false;else replace();}c.x[4]=(uintptr_t)m.out[1];c.x[5]=6;catherine_qa_stage_alpha_submit(&c,(uintptr_t)m.batch,(uintptr_t)m.out[0],4,0x70002de6b0ull);
  assert(qa_stage_alpha_sequence==n+(phase==2?1:0));++fence_checks;}
}
int main(){const char*e=getenv("CATHERINE_QA_STAGE_ALPHA");enabled=e&&e[0]&&e[0]!='0';if(const char*only=getenv("ALPHA_TRIPWIRE")){fence_tests(only);printf("{\"tiny8_safe_checks\":%u}\n",fence_checks);return fence_checks!=1;}
 oraclefile=fopen("alpha-source-cases.bin","wb");assert(oraclefile);for(unsigned fps:{30u,60u,120u})for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u,0xc00000u})for(unsigned age=0;age<20;++age)for(float opacity:{1.f,.5f,0.01f})for(int pipeline:{0,1}){high=fps!=30;catherine_timing_publish(bits(1.f/fps));pair(age,opacity,pipeline,fp,0x70002219c4ull);}
 for(unsigned i=0;i<20;++i){high=true;catherine_timing_publish(bits(.016f));pair(i,1,0,0,0x7000123456ull);}for(int pipeline:{0,1}){high=true;catherine_timing_publish(bits(.016f));pair(3,.01f,pipeline,0,0x70002219c4ull,true);}assert(!qa_stage_alpha_faults);guard_tests();fence_tests();
 assert(qa_stage_alpha_epoch==2*qa_stage_alpha_sequence);for(uint64_t n=qa_stage_alpha_sequence>4096?qa_stage_alpha_sequence-4095:1;n<=qa_stage_alpha_sequence;++n){const auto&r=qa_stage_alpha_samples[n%4096];assert(r.sequence==n&&r.version==2&&r.creation_frame==r.frame);}
 fclose(oraclefile);printf("{\"cases\":%u,\"CPU\":%u,\"memory\":%u,\"ledger\":%u,\"packet64\":%u,\"descriptor88\":%u,\"index12\":%u,\"submitted64\":%u,\"QAoff_extra_read_mismatches\":%u,\"trace_pairs\":%u,\"guard_controls\":%u,\"tiny8_safe_checks\":%u,\"source_alpha_edit_cases\":%u,\"ring_sequence\":%llu,\"fault_control_bits\":%llu}\n",cases,cpubad,membad,ledgerbad,packetbad,descriptorbad,indexbad,submissionbad,readoffbad,tracepairs,guards,fence_checks,alpha_edits,(unsigned long long)qa_stage_alpha_sequence,(unsigned long long)qa_stage_alpha_faults);return cpubad||membad||ledgerbad||readoffbad;}

