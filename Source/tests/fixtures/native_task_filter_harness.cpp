#include "cpu.h"
#include "qa_stage_alpha.h"

#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_alpha_disabled
#include "native_stage_alpha.h"
#include "qa_native_stage_alpha.h"
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled

#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <array>
#include <vector>
#include <cassert>
alignas(16) static unsigned char constants[8192];
struct Memory {alignas(16) unsigned char cc[0x4000],nf[0x1000],ty[0x1000],stage[0x700],effect[0xd0],app[0x100],profile[0x40],player[0x200],stack[0x4000],display[0x6600],textureholder[16],other_task[0x700];unsigned char counter[4],saved[16],base[8],task[0x40],fx0[0x50],fx2[0x50];uint64_t taskh,vt0[8],vt2[8];uint64_t sh,ph,ah;unsigned char blocked,legacy;}m;
static bool high=true,native=true,alternate=false,owner_present=true;static uint64_t frame_fault;static int progress_fault=-1;static float progress_value;static unsigned accesses;
static unsigned char* mem(uint64_t p){++accesses;if(p>=0x7000719000ull&&p<0x700071b000ull){unsigned off=(unsigned)(p-0x7000719000ull);if(off!=0xea4&&off!=0x1190&&off!=0x1270&&off!=0x1590&&off!=0x1950){fprintf(stderr,"undeclared source constant %x\n",off);abort();}return constants+off;}if(p>=0x7000cc9000ull&&p<0x7000ccd000ull)return m.cc+p-0x7000cc9000ull;if(p>=0x70009f5000ull&&p<0x70009f6000ull)return m.nf+p-0x70009f5000ull;if(p>=0x7000d02000ull&&p<0x7000d03000ull)return m.ty+p-0x7000d02000ull;if(p==0x7000d06360ull)return &m.legacy;if(p==(uintptr_t)m.profile+0x4f0504)return &m.blocked;if(p<0x10000ull||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"Unmapped guest read %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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
#define LD8(p) (*(uint8_t*)mem(p))
#define LD16(p) (*(uint16_t*)mem(p))
#define LD32(p) (*(uint32_t*)mem(p))
#define LD64(p) (*(uint64_t*)mem(p))
#define LD128(p) (*(u128*)mem(p))
#define ST8(p,v) (*(uint8_t*)mem(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)mem(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)mem(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)mem(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)mem(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(x) ((void)0)
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}
extern "C" void catherine_timing_publish(uint32_t);
extern "C" unsigned catherine_timing_tick(void);
extern "C" float catherine_timing_progress(void);
extern "C" uint64_t catherine_announcement_frame_clock(void);
extern "C" uint64_t catherine_camera_render_clock(void);
static int catherine_high_refresh_active(){return high;}
extern "C" int catherine_native_presentation_enabled(){return native;}
static float helper_progress(){return progress_fault<0?catherine_timing_progress():progress_fault==0?NAN:progress_fault==1?-1.f:progress_fault==2?1.1f:progress_value;}
static uint64_t helper_frame(){return frame_fault?frame_fault:catherine_announcement_frame_clock();}
extern "C" unsigned char* harness_memory(uint64_t p){return mem(p);}
extern "C" unsigned harness_access_count(){return accesses;}
extern "C" void harness_qa_finish();
extern "C" float harness_progress(){return helper_progress();}
extern "C" uint64_t harness_frame(){return helper_frame();}
extern "C" uint32_t harness_shader_bits(const Cpu*,uint64_t,uint32_t);
#define catherine_timing_progress helper_progress
#define catherine_announcement_frame_clock helper_frame
#include "native_task_filter.h"
#undef catherine_timing_progress
#undef catherine_announcement_frame_clock
#include "native_distortion_uv.h"
/* Test-only adapter for the parameter edge suite. The authored field is set by
   fixture setup; production keeps the old ST32 and calls note separately. */
static uint32_t catherine_native_undo_fog(Cpu*c,uint64_t st,uint64_t fx,uint32_t old,unsigned fresh){ST32(fx+0x40,old);catherine_native_undo_filter_note(st,fx,LD32(st+0x498),old,fresh);return harness_shader_bits(c,fx,old);}

using Call=std::array<uint64_t,16>;static std::vector<Call> ledger;
static void note(Cpu*c,unsigned id){Call a={};a[0]=id;for(unsigned i=0;i<8;++i)a[i+1]=c->x[i];for(unsigned i=0;i<4;++i)a[i+9]=(uint32_t)c->v[i];a[13]=c->x[30];a[14]=c->pc;a[15]=c->fpcr;ledger.push_back(a);}
static unsigned root_kind=3;static bool special=false;static unsigned drawkind;
static std::array<unsigned char,28>packet;static FILE*packetfile;static bool capture_candidate;
void f_7000061620(Cpu*c){note(c,11);c->x[0]=(uintptr_t)m.fx0;}
void f_700008c7d0(Cpu*c){note(c,12);}
void f_700009d780(Cpu*c){note(c,1);c->x[0]=root_kind;}
void f_70000f6320(Cpu*c){note(c,2);c->x[0]=special;}
void f_700007bf50(Cpu*c){note(c,3);}
void f_700009c1a0(Cpu*c){note(c,4);c->x[0]=(uintptr_t)m.app;}
void f_700008b6a0(Cpu*c){note(c,5);c->x[0]=c->x[1]==0?(uintptr_t)m.fx0:c->x[1]==2?(uintptr_t)m.fx2:c->x[1]==3?(uintptr_t)m.effect:0;}
void rt_dispatch(Cpu*c){note(c,6);if(c->pc==0x6001)c->x[0]=LD8(c->x[0]+0x28);else if(c->pc==0x6002)ST8(c->x[0]+0x28,c->x[1]);else abort();}
void rt_udf(Cpu*,uint64_t){abort();}
void f_70002f38a0(Cpu*c){note(c,7);c->x[0]=17;}
void f_70005c8010(Cpu*c){float v;memcpy(&v,&c->v[0],4);v=sinf(v);memcpy(&c->v[0],&v,4);}
void f_70002d3170(Cpu*c){note(c,8);drawkind=1;memcpy(packet.data(),mem(c->x[0]),28);if(capture_candidate&&packetfile)fwrite(packet.data(),28,1,packetfile);}
void f_70002d3990(Cpu*c){note(c,9);drawkind=8;memcpy(packet.data(),mem(c->x[0]),28);}
void f_70002d3830(Cpu*c){note(c,10);drawkind=7;memcpy(packet.data(),mem(c->x[0]),20);}
#include "native_boss_feedback_split.h"
#include "qa_native_boss_feedback.h"
/* ACTUAL_CALLBACKS */
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
static unsigned cases,cpu_bad,mem_bad,ledger_bad,visual_bad,changed,alpha_calls,terminal_cases,edges,edge_bad;
static uint64_t caller=0x70002219c4ull;
static Cpu initial(unsigned fp=0){Cpu c={};for(unsigned i=0;i<31;++i)c.x[i]=0x12340000u+i;for(unsigned i=0;i<32;++i)c.v[i]=((u128)(0x121234340000ull+i)<<64)|(0x565678780000ull+i);c.sp=(uintptr_t)(m.stack+sizeof m.stack);c.x[30]=caller;c.fpcr=fp;return c;}
static void reset(){memset(&m,0,sizeof m);memset(m.stack,0xcd,sizeof m.stack);m.sh=(uintptr_t)m.stage;m.ah=(uintptr_t)m.app;m.taskh=(uintptr_t)m.task;
 put(m.cc,0x488,(uintptr_t)&m.sh);put(m.cc,0xf10,(uintptr_t)m.textureholder);put(m.cc,0x498,(uintptr_t)m.display);put(m.display,0x6480,1280u);put(m.display,0x6484,720u);put(m.cc,0x15d8,(uintptr_t)&m.sh);put(m.cc,0xf98,(uintptr_t)&m.ah);put(m.cc,0x2638,(uint64_t)0x7000ad96a8ull);put(m.cc,0x2640,(uintptr_t)&m.taskh);put(m.cc,0x2650,(uint64_t)0x7000ad96d0ull);
 put(m.stage,0,(uint64_t)0x7000ad96e0ull);put(m.stage,0x668,(uintptr_t)m.stage);put(m.stage,0x18,2u);put(m.stage,0x494,0u);put(m.task,0,(uint64_t)0x7000ad96b8ull);put(m.task,8,10u);put(m.effect,0,(uint64_t)0x70009f5b38ull);put(m.effect,0x58,(unsigned char)1);put(m.nf,0xb88,(uint64_t)0x700008c0a0ull);
 put(m.fx0,0,(uintptr_t)m.vt0);put(m.fx2,0,(uintptr_t)m.vt2);m.vt0[4]=m.vt2[4]=0x6002;m.vt0[5]=m.vt2[5]=0x6001;m.fx0[0x28]=m.fx2[0x28]=1;
 put(m.cc,0x900,(uintptr_t)m.counter);for(unsigned i=0;i<7;++i)put(m.cc,0x908+i*8,(uintptr_t)(m.saved+i));put(m.cc,0x938,(uintptr_t)m.base);put(m.cc,0x940,(uintptr_t)(m.base+4));put(m.base,0,-30.f);put(m.base,4,0.f);
 put(m.app,0x30,(uintptr_t)m.effect);put(m.app,0x68,1.f/30);put(m.app,0x70,1.f/30);root_kind=3;special=false;native=true;caller=0x70002219c4ull;progress_fault=-1;frame_fault=0;catherine_native_undo_filter_state={};catherine_native_task_filter_state={};high=false;catherine_timing_publish(bits(1.f/30));high=true;}
static void init_pair(){Memory input=m;Cpu a=initial();ledger.clear();rt_fpcr_sync(&a);f_init_original(&a);Memory expected=m;auto calls=ledger;
 m=input;Cpu b=initial();ledger.clear();rt_fpcr_sync(&b);f_init_candidate(&b);if(memcmp(&a,&b,sizeof a))++cpu_bad;if(memcmp(&m,&expected,sizeof m))++mem_bad;if(calls!=ledger)++ledger_bad;++cases;}
static float oracle_p;static unsigned oracle_age;static bool oracle_valid;
static void frame(float dt,unsigned fp=0,bool producer=true){catherine_timing_publish(bits(dt));Memory input=m;Cpu a=initial(fp);ledger.clear();rt_fpcr_sync(&a);if(producer)f_update_original(&a);Memory expected=m;auto calls=ledger;
 m=input;Cpu b=initial(fp);ledger.clear();rt_fpcr_sync(&b);if(producer)f_update_candidate(&b);if(memcmp(&a,&b,sizeof a))++cpu_bad;if(memcmp(&m,&expected,sizeof m))++mem_bad;if(calls!=ledger)++ledger_bad;for(auto&v:ledger)alpha_calls+=v[0]==3;
 const unsigned age=LD32((uintptr_t)m.counter);uint32_t want=LD32((uintptr_t)m.effect+0x40);float p=helper_progress();bool active=caller==0x70002219c4ull&&high&&native&&!m.legacy&&!(fp&0xc00000)&&!(root_kind==13&&special)&&age>=1&&age<=19&&m.task[8]==10&&LD32((uintptr_t)m.stage+0x494)==0&&m.stage[0x28]==0&&LD32((uintptr_t)m.stage+0x18)>=1&&LD32((uintptr_t)m.stage+0x18)<=10&&std::isfinite(p)&&p>=0&&p<=1;
 if(active){bool same=oracle_valid&&oracle_age==age;float step;memcpy(&step,m.app+((m.app[0x10]&1)?0x70:0x68),4);bool freeze=!std::isfinite(dt)||dt<=0||dt>.1f||!producer;
 if(freeze)p=same?oracle_p:0;else if(same&&p<oracle_p)p=oracle_p;oracle_valid=true;oracle_age=age;oracle_p=p;if(p>0){float coord=(float)age+p;if(coord>20)coord=20;want=bits(coord/30.f);}}
 else oracle_valid=false;
 Memory predraw=m;Cpu da=initial(fp);da.x[0]=(uintptr_t)m.effect;ledger.clear();drawkind=0;packet.fill(0);capture_candidate=false;rt_fpcr_sync(&da);f_draw_original(&da);Memory old=m;auto oldp=packet;auto oldcalls=ledger;unsigned oldkind=drawkind;
 m=predraw;Cpu db=initial(fp);db.x[0]=(uintptr_t)m.effect;ledger.clear();drawkind=0;packet.fill(0);capture_candidate=true;rt_fpcr_sync(&db);f_draw_candidate(&db);capture_candidate=false;Memory now=m;
 if(memcmp(&da,&db,sizeof da))++cpu_bad;if(oldcalls!=ledger)++ledger_bad;if(oldkind!=drawkind)++mem_bad;
 if(drawkind==1){uint32_t got;memcpy(&got,packet.data()+8,4);if(got!=want){++visual_bad;if(visual_bad<5)fprintf(stderr,"visual age%u got%x want%x p%g dt%g\n",age,got,want,p,dt);}uint32_t oldbits;memcpy(&oldbits,oldp.data()+8,4);changed+=got!=oldbits;for(unsigned i=0;i<25;++i)if((i<8||i>=12)&&oldp[i]!=packet[i])++mem_bad;const unsigned off=sizeof(m.stack)-0x90+8;memcpy(now.stack+off,old.stack+off,4);}
 if(memcmp(&now,&old,sizeof now))++mem_bad;if(age>=(root_kind==13&&special?40u:20u)){++terminal_cases;assert(!m.effect[0x28]&&m.effect[0x58]==1&&LD64((uintptr_t)m.effect+0x38)==0);}++cases;}

static uint32_t pure(Cpu*c,unsigned age,float p,unsigned fresh=0,float dt=.001f,unsigned ordinary=1,uint64_t lr=0x70002219c4ull){
 if(fresh)catherine_native_task_filter_reset();put(m.counter,0,age);m.effect[0x28]=1;put(m.effect,0x40,(float)age/30.f);progress_fault=3;progress_value=p;catherine_timing_publish(bits(dt));
 catherine_native_task_filter_note((uintptr_t)m.effect,age,LD32((uintptr_t)m.effect+0x40),lr,ordinary);unsigned kind=99;Cpu before=*c;Memory memory=m;uint32_t got=catherine_native_task_filter_shader_bits(c,(uintptr_t)m.effect,LD32((uintptr_t)m.effect+0x40),&kind);if(memcmp(c,&before,sizeof before)||memcmp(&m,&memory,sizeof m))(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);++edges;return got;
}
static void parameter_edges(){
 for(unsigned age=1;age<=19;++age)for(float p:{0.f,std::nextafter(0.f,1.f),.000001f,.25f,.5f,std::nextafter(1.f,0.f),1.f})for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u,0x800000u,0xc00000u}){
 reset();Cpu c=initial(fp);rt_fpcr_sync(&c);uint32_t got=pure(&c,age,p,1);float value;memcpy(&value,&got,4);double analytic=(double(age)+double(p))/30.;if(fp&0xc00000){if(got!=bits((float)age/30.f))(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);}else if((p==0&&got!=bits((float)age/30.f))||fabs(double(value)-analytic)>(std::ldexp(1.,-20)/30.+std::ldexp(1.,-25)))(fprintf(stderr,"analytic age%u p%.9g fp%x got%.12g expected%.12g delta%.12g\n",age,p,fp,value,analytic,double(value)-analytic),++edge_bad);
 }
 reset();Cpu c=initial();rt_fpcr_sync(&c);uint32_t old=bits(3.f/30),held=pure(&c,3,.8f,1);
 if(pure(&c,3,.1f)!=held)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 put(m.app,0x68,0.f);held=pure(&c,3,.95f);if(held!=bits((3.f+.95f)/30.f))(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 m.app[0x10]=1;put(m.app,0x70,0.f);held=pure(&c,3,.99f);if(held!=bits((3.f+.99f)/30.f))(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 put(m.app,0x70,.016f);m.app[0x11]=4;held=pure(&c,3,1.f);if(held!=bits(4.f/30.f))(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);m.app[0x11]=0;
 for(float dt:{0.f,-.001f,NAN,.2f})if(pure(&c,3,0.f,0,dt)!=held)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 if(pure(&c,3,.1f,1)==held)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 // Actual reset callback plus same-coordinate ABA, then a new note.
 held=pure(&c,3,.8f,1);init_pair();if(pure(&c,3,.1f)==held)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 unsigned kind=99;held=pure(&c,3,.8f,1);auto call=[&](){++edges;return catherine_native_task_filter_shader_bits(&c,(uintptr_t)m.effect,LD32((uintptr_t)m.effect+0x40),&kind);};
 // Current Undo cancellation and stale-fade resurrection prevention.
 put(m.stage,0x494,2u);if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);put(m.stage,0x494,0u);if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 held=pure(&c,3,.8f,1);put(m.effect,0x40,1.2345f);if(call()!=bits(1.2345f))(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 held=pure(&c,3,.8f,1);put(m.effect,0x38,.25f);if(call()!=old)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 held=pure(&c,3,.8f,1);put(m.task,8,42u);if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);put(m.task,8,10u);if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 held=pure(&c,3,.8f,1);m.taskh=0;if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);m.taskh=(uintptr_t)m.task;
 held=pure(&c,3,.8f,1);m.sh=0;if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);m.sh=(uintptr_t)m.stage;
 held=pure(&c,3,.8f,1);frame_fault=(1ull<<32)|bits(.001f);if(call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);frame_fault=0;
 for(unsigned bad=0;bad<3;++bad){held=pure(&c,3,.8f,1);progress_fault=bad;if(call()!=old)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);}progress_fault=3;
 // Ordinary-duration and unknown-LR rejection is before new guest reads.
 for(unsigned ordinary:{0u,1u}){unsigned n=accesses;catherine_native_task_filter_note((uintptr_t)m.effect,3,old,ordinary?0x7000123456ull:0x70002219c4ull,ordinary);++edges;if(accesses!=n||call()!=old||kind!=0)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);}
 // A p0 fade is still a qualified fade; never identify selection by bit change.
 pure(&c,3,0.f,1);if(harness_shader_bits(&c,(uintptr_t)m.effect,old)!=old)(fprintf(stderr,"p0 QA adapter failure\n"),++edge_bad);if(call()!=old||kind!=2)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 held=pure(&c,3,.8f,1);put(m.stage,0,(uint64_t)0x7000123450ull);if(call()!=old)(fprintf(stderr,"wrongworldtype\n"),++edge_bad);put(m.stage,0,(uint64_t)0x7000ad96e0ull);
 held=pure(&c,3,.8f,1);put(m.task,0,(uint64_t)0x7000123450ull);if(call()!=old)(fprintf(stderr,"wrongtasktype\n"),++edge_bad);put(m.task,0,(uint64_t)0x7000ad96b8ull);
 held=pure(&c,3,.8f,1);put(m.effect,0,(uint64_t)0x7000123450ull);if(call()!=old)(fprintf(stderr,"wrongeffecttype\n"),++edge_bad);put(m.effect,0,(uint64_t)0x70009f5b38ull);
 held=pure(&c,3,.8f,1);put(m.counter,0,4u);if(call()!=old)(fprintf(stderr,"counterchanged\n"),++edge_bad);put(m.counter,0,3u);if(call()!=old)(fprintf(stderr,"counterstaleresurrect\n"),++edge_bad);
 held=pure(&c,3,.6f,1);for(unsigned i=0;i<8;++i){progress_value=.95f;catherine_timing_publish(bits(.016f));if(call()!=held)(fprintf(stderr,"stoppedproducerdrift\n"),++edge_bad);}if(pure(&c,3,.1f)!=held)(fprintf(stderr,"resumeBackward\n"),++edge_bad);if(pure(&c,3,.8f)==held)(fprintf(stderr,"resumeNoAdvance\n"),++edge_bad);
 // Existing valid Undo route takes priority when current worldUndo is2.
 reset();put(m.stage,0x494,2u);put(m.stage,0x498,3u);m.effect[0x28]=1;put(m.effect,0x40,1.8f);progress_fault=3;progress_value=.5f;catherine_timing_publish(bits(.016f));catherine_native_undo_filter_note((uintptr_t)m.stage,(uintptr_t)m.effect,3,bits(1.8f),1);if(call()!=bits(2.1f)||kind!=1)(fprintf(stderr,"edge line %d\n",__LINE__),++edge_bad);
 progress_fault=-1;
}
int main(){packetfile=fopen("packets.bin","wb");assert(packetfile);// Source-owned constants: guest719ea4=1080,71a190=255,71a270=1920,
 //71a590=16777215,71a950=40. No asset file/page is loaded.
 const uint32_t source_constants[][2]={{0xea4,0x44870000u},{0x1190,0x437f0000u},{0x1270,0x44f00000u},{0x1590,0x4b7fffffu},{0x1950,0x42200000u}};
 for(const auto&v:source_constants)memcpy(constants+v[0],&v[1],4);
 for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u,0x800000u,0xc00000u}){reset();high=fps!=30;oracle_valid=false;init_pair();for(unsigned n=0;n<fps;++n)frame(1.f/fps,fp);}
 for(unsigned n=0;n<32;++n){reset();oracle_valid=false;init_pair();for(unsigned k=0;k<160;++k)frame((1+(k*17+n*7)%27)*.001f);}
 for(uint64_t lr:{0x7000222270ull,0x70000d5ed0ull,0x7000056764ull,0x70000f66b4ull,0x7000123456ull}){reset();caller=lr;oracle_valid=false;init_pair();for(unsigned n=0;n<80;++n)frame(1.f/60);}
 for(unsigned option=0;option<7;++option){reset();oracle_valid=false;init_pair();if(option==0)native=false;if(option==1)m.legacy=1;if(option==2)put(m.stage,0x494,2u);if(option==3)put(m.task,8,42u);if(option==4)put(m.stage,0x28,(unsigned char)1);if(option==5)put(m.stage,0x18,11u);if(option==6){root_kind=13;special=true;}for(unsigned n=0;n<80;++n)frame(1.f/60);}
 // Actual callbacks keep advancing counter under gameplay selected-step0/apphold.
 for(unsigned policy=0;policy<3;++policy){reset();oracle_valid=false;init_pair();if(policy==0)put(m.app,0x68,0.f);if(policy==1){m.app[0x10]=1;put(m.app,0x70,0.f);}if(policy==2)m.app[0x11]=4;for(unsigned n=0;n<80;++n)frame(1.f/60);}
 // Producer stops while draw and global publisher continue; freeze parameters only.
 for(unsigned policy=0;policy<3;++policy){reset();oracle_valid=false;init_pair();for(unsigned n=0;n<8;++n)frame(1.f/60);if(policy==0)put(m.app,0x68,0.f);if(policy==1)m.app[0x11]=4;for(unsigned n=0;n<9;++n)frame(1.f/60,0,false);put(m.app,0x68,1.f/30);m.app[0x11]=0;for(unsigned n=0;n<45;++n)frame(1.f/60);}
 parameter_edges();
 fclose(packetfile);harness_qa_finish();
 printf("{\"cases\":%u,\"CPU\":%u,\"memory\":%u,\"ledger\":%u,\"visual\":%u,\"changed\":%u,\"alpha_calls\":%u,\"terminal\":%u,\"edge_cases\":%u,\"edge_mismatches\":%u}\n",cases,cpu_bad,mem_bad,ledger_bad,visual_bad,changed,alpha_calls,terminal_cases,edges,edge_bad);return cpu_bad||mem_bad||ledger_bad||visual_bad||edge_bad?2:0;}
