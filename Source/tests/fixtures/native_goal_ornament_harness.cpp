
#include "cpu.h"
#include "simd.h"
#include "app_elapsed.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <array>
#include <vector>
#include <algorithm>
#include "native_goal_ornament_constants.h"
alignas(16) static unsigned char rootbytes[0xdf60],root_holder[8],app_holder[8],seed[0x440],app[0x100],stackbytes[0x4000],buffer[40],otherbuffer[40],sprite[64],textureholder[24];
static unsigned char(&owner)[0x440]=*reinterpret_cast<unsigned char(*)[0x440]>(rootbytes+0x6a30);static uint64_t root_global=(uintptr_t)root_holder,app_global=(uintptr_t)app_holder;alignas(16)static unsigned char taskbytes[0x100],worldbytes[0x700],stagebytes[0x700],modebytes[8];static uint64_t task_holder=(uintptr_t)taskbytes,world_holder=(uintptr_t)worldbytes,task_global=(uintptr_t)&task_holder,world_global=(uintptr_t)&world_holder,mode_global=(uintptr_t)modebytes,taskclass=0x7000ad96a8ull,stageclass=0x7000ad96d0ull;
static bool high=false,tick=true;static uint8_t legacy=0;static float dt=1.f/30;
static unsigned rngstate=17,rngcalls=0;static unsigned writes=0,draws=0;
static bool forbid_world668=false;static unsigned world668_tripwire_reads=0;static unsigned char*memory(uint64_t p){if(forbid_world668&&p==world_holder+0x668){++world668_tripwire_reads;assert(!forbid_world668);}for(auto&k:goal_source_constants)if(p==k.address)return(unsigned char*)&k.bits;if(p>=0x70007ccbfcull&&p<0x70007ccc60ull)return(unsigned char*)goal_source_table+p-0x70007ccbfcull;if(p==0x7000ccb640ull)return(unsigned char*)&task_global;if(p==0x7000cca5d8ull)return(unsigned char*)&world_global;if(p==0x7000ccb628ull)return(unsigned char*)&mode_global;if(p==0x7000ccb638ull)return(unsigned char*)&taskclass;if(p==0x7000ccb650ull)return(unsigned char*)&stageclass;if(p==0x7000ccb3b0ull)return(unsigned char*)&root_global;if(p==0x7000cc9f98ull)return(unsigned char*)&app_global;if(p==0x7000d06360ull)return &legacy;if(p==0x70031cc1e8ull)return(unsigned char*)&dt;if(p<65536||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped guest %llx\n",(unsigned long long)p);abort();}return(unsigned char*)(uintptr_t)p;}

struct Write {uint64_t address;unsigned size;u128 value;bool operator==(const Write&b)const{return address==b.address&&size==b.size&&value==b.value;}};
static std::vector<Write>write_log;static bool capture_writes=false;static uint64_t host_stack_marker=0;static unsigned private_writes=0;
template<class T>static void traced_store(uint64_t p,T v){if(capture_writes)write_log.push_back(Write{p,sizeof(T),(u128)v});*(T*)memory(p)=v;}
static std::vector<Write>guest_ledger(bool native){std::vector<Write>out;for(auto&w:write_log){if(w.address>=(uintptr_t)buffer&&w.address+w.size<=(uintptr_t)buffer+40)continue;if(native&&w.address>host_stack_marker-65536&&w.address+w.size<host_stack_marker+65536){assert(w.size==8);++private_writes;continue;}out.push_back(w);}return out;}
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
#define ST8(p,v) traced_store<uint8_t>(p,(uint8_t)(v))
#define ST16(p,v) traced_store<uint16_t>(p,(uint16_t)(v))
#define ST32(p,v) traced_store<uint32_t>(p,(uint32_t)(v))
#define ST64(p,v) traced_store<uint64_t>(p,(uint64_t)(v))
#define ST128(p,v) traced_store<u128>(p,(u128)(v))
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
static int catherine_high_refresh_active(){return high;}
extern "C" unsigned actual_timing_tick(void);
extern "C" uint64_t actual_frame_clock(void);
extern "C" void catherine_timing_publish(uint32_t);
extern "C" float catherine_timing_progress(void);
static bool oracle_override=false,clock_override=false,native_enabled=true;static uint64_t fake_clock=0;
static unsigned catherine_timing_tick(){return oracle_override?tick:actual_timing_tick();}
static uint64_t catherine_announcement_frame_clock(){return clock_override?fake_clock:actual_frame_clock();}
static int catherine_native_presentation_enabled(){return native_enabled;}
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}

void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void f_70002f38a0(Cpu*c){rngstate=1664525u*rngstate+1013904223u;c->x[0]=rngstate;++rngcalls;}
void f_70005c8010(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=sinf(a);memcpy(&c->v[0],&a,4);}
void f_70005c8020(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=cosf(a);memcpy(&c->v[0],&a,4);}
void f_7000090600(Cpu*c){c->x[0]=1;}
void f_700008dca0(Cpu*c){c->x[0]=(uintptr_t)sprite;}
void f_700008ddb0(Cpu*c){c->x[0]=(uintptr_t)textureholder;}
void f_7000305b30(Cpu*c){c->x[0]=256;}
void f_7000305b40(Cpu*c){c->x[0]=128;}
struct Draw{uint64_t x[6];uint32_t v[8];unsigned char stack[68];};static std::vector<Draw>commands;
void f_700007cab0(Cpu*c){Draw d={};memcpy(d.x,c->x,sizeof d.x);for(unsigned i=0;i<8;++i)d.v[i]=(uint32_t)c->v[i];memcpy(d.stack,(void*)(uintptr_t)c->sp,sizeof d.stack);commands.push_back(d);++draws;}
void rt_udf(Cpu*,uint64_t){abort();}void rt_dispatch(Cpu*){abort();}
#include "native_qa_ornament.h"
extern "C" unsigned goal_qa_untouched(void);
static unsigned goal_qa_bridge_reads=0;
extern "C" unsigned char*goal_qa_memory(uint64_t p){++goal_qa_bridge_reads;return memory(p);}
extern "C" int goal_qa_high(void){return high;}
extern "C" int goal_qa_presentation(void){return native_enabled;}
extern "C" uint64_t goal_qa_clock(void){return catherine_announcement_frame_clock();}
void f_70001f17d0(Cpu*);
extern "C" void goal_qa_curve(Cpu*c){f_70001f17d0(c);}
/* SHARED_AND_ORIGINAL_CALLBACKS */
static float fraction=0;static unsigned derivedchecks=0;
static float lf(uint64_t p){float f;uint32_t b=LD32(p);memcpy(&f,&b,4);return f;}
static uint32_t fb(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static uint32_t derived(uint64_t o){
 float age=lf(o+0x44),start=lf(o+0x48),duration=lf(o+0x4c);float target=age+fraction*lf((uintptr_t)app+0x64);if(target>duration)target=duration;
 float span=duration-start,a=start+span*lf(0x700071a7d8ull),b=start+span*lf(0x7000719ba8ull);
 Cpu q={};alignas(16) unsigned char st[0x100];q.sp=(uintptr_t)(st+sizeof st);rt_fpcr_sync(&q);q.v[0]=fb(target);q.v[1]=fb(start);q.v[2]=fb(a);q.x[0]=1;f_70001f17d0(&q);uint32_t first=(uint32_t)q.v[0];q.v[0]=fb(target);q.v[1]=fb(b);q.v[2]=fb(duration);q.x[0]=1;f_70001f17d0(&q);float f1,f2;memcpy(&f1,&first,4);uint32_t second=(uint32_t)q.v[0];memcpy(&f2,&second,4);return fb(f1-f2);
}
static void oracle_check(uint64_t o,uint32_t value){
 float age=lf(o+0x44),duration=lf(o+0x4c);if(age>=duration){assert(value==0);return;}
 alignas(16) unsigned char clone[0x70];memcpy(clone,(void*)(uintptr_t)o,sizeof clone);uint32_t appold=LD32((uintptr_t)app+0x64);bool oldhigh=high,oldtick=tick;auto oldcalls=rngcalls,oldrng=rngstate;ST32((uintptr_t)app+0x64,fb(fraction*lf((uintptr_t)app+0x64)));high=false;tick=true;oracle_override=true;Cpu q={};alignas(16) unsigned char st[0x400];q.sp=(uintptr_t)(st+sizeof st);rt_fpcr_sync(&q);q.x[0]=(uintptr_t)clone;f_70001f0410(&q);assert(LD32((uintptr_t)clone+0x38)==value);assert(oldcalls==rngcalls&&oldrng==rngstate);ST32((uintptr_t)app+0x64,appold);high=oldhigh;tick=oldtick;oracle_override=false;++derivedchecks;
}
/* CURRENT_FAA80 */
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
static void reset(){
 memset(seed,0,sizeof seed);put(seed,0x38,1.f);put(seed,0x60,1u);put(seed,0x68,1.f);put(seed,0x74,2.f);
 for(unsigned i=0;i<8;++i){unsigned o=0x98+i*0x70;put(seed,o+0x4c,.6f);put(seed,o+0x64,lf(0x7000719be0ull));put(seed,o+0x68,.5f);put(seed,o+0x6c,lf(0x7000719714ull));}
high=false;catherine_timing_publish(0);memset(rootbytes,0,sizeof rootbytes);put(taskbytes,0,taskclass+0x10);put(worldbytes,0,stageclass+0x10);put(worldbytes,0x668,(uintptr_t)stagebytes);put(stagebytes,0,stageclass+0x10);put(stagebytes,0x18,2u);put(stagebytes,0x1c,1u);put(stagebytes,0x28,0u);put(modebytes,0,(uint16_t)0);put(root_holder,0,(uintptr_t)rootbytes);put(app_holder,0,(uintptr_t)app);put(rootbytes,0x10,(uintptr_t)sprite);put(rootbytes,0x64,2u);put(rootbytes,0x6a00,(uint64_t)0x7000ac80c0ull);put(rootbytes,0x6a18,(uint8_t)1);memcpy(owner,seed,sizeof owner);catherine_native_goal_enter((uintptr_t)owner);memset(app,0,sizeof app);memset(buffer,0,40);memset(otherbuffer,0,40);put(owner,0x80,(uintptr_t)buffer);put(owner,0x88,(uintptr_t)otherbuffer);put(owner,0x90,8u);put(owner,0x94,5u);put(app,0x64,1.f/30);put(sprite,32,0u);put(sprite,36,0u);put(sprite,40,256u);put(sprite,44,128u);put(textureholder,8,(uintptr_t)0x12345678);rngstate=17;rngcalls=0;draws=0;commands.clear();}
static Cpu cpu(){memset(stackbytes,0,sizeof stackbytes);Cpu c={};c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);rt_fpcr_sync(&c);return c;}
static Cpu producer(bool native=false){Cpu c=cpu();c.x[0]=(uintptr_t)owner;if(native)marker_native_preview(&c);else original_faa80(&c);assert(c.sp==(uintptr_t)(stackbytes+sizeof stackbytes));return c;}
static void consumer(){Cpu c=cpu();c.x[0]=(uintptr_t)(owner+0x80);c.x[1]=1;c.x[2]=0;c.x[3]=0xffffffffu;c.v[2]=0x3f800000;c.v[3]=0x3f800000;c.v[4]=0x3f800000;f_70001efd10(&c);assert(c.sp==(uintptr_t)(stackbytes+sizeof stackbytes));}
/* ORIGINAL_AND_CURRENT_INIT */
static unsigned edgecases=0;alignas(16)static unsigned char tiny_wrong_world[8],replacement_buffer[40],replacement_stage[0x700],replacement_task[0x100];
static void advance(float step){dt=step;catherine_timing_publish(fb(dt));tick=actual_timing_tick();}
static void setup_edges(){reset();high=true;native_enabled=true;legacy=0;clock_override=false;advance(1.f/30);producer(true);advance(1.f/60);producer(true);fraction=catherine_timing_progress();assert(fraction>.4f&&fraction<.6f);}
static uint32_t get(unsigned i=0){Cpu c=cpu();for(unsigned j=0;j<32;++j){c.x[j]=0x12340000+j;c.v[j]=(u128)(0xdead0000+j)<<64|(0xbeef0000+j);}c.fpcr=0;Cpu before=c;std::array<unsigned char,sizeof rootbytes> state;memcpy(state.data(),rootbytes,sizeof rootbytes);auto rng=rngstate,rc=rngcalls;auto value=catherine_native_goal_ornament_bits(&c,(uintptr_t)owner,(uintptr_t)(owner+0x98+i*0x70),LD32((uintptr_t)(owner+0x98+i*0x70)+0x38));assert(!memcmp(&c,&before,sizeof c));assert(!memcmp(state.data(),rootbytes,sizeof rootbytes));assert(rng==rngstate&&rc==rngcalls);++edgecases;return value;}
static uint32_t logical(){return LD32((uintptr_t)owner+0x98+0x38);}
static void fallback(){assert(get()==logical());}
static void paired_fallback_callback(){std::array<unsigned char,sizeof owner>a0;memcpy(a0.data(),owner,sizeof owner);std::array<unsigned char,40>b0;memcpy(b0.data(),buffer,40);auto r0=rngstate,n0=rngcalls;Cpu old=producer();std::array<unsigned char,sizeof owner>a1;memcpy(a1.data(),owner,sizeof owner);std::array<unsigned char,40>b1;memcpy(b1.data(),buffer,40);auto r1=rngstate,n1=rngcalls;memcpy(owner,a0.data(),sizeof owner);memcpy(buffer,b0.data(),40);rngstate=r0;rngcalls=n0;Cpu now=producer(true);assert(!memcmp(&old,&now,sizeof old));assert(!memcmp(owner,a1.data(),sizeof owner));assert(!memcmp(buffer,b1.data(),40));assert(rngstate==r1&&rngcalls==n1);++edgecases;}

static void ids_setup(unsigned n,unsigned f){reset();put(stagebytes,0x18,n);put(stagebytes,0x1c,f);high=true;native_enabled=true;legacy=0;clock_override=false;advance(1.f/30);producer(true);advance(1.f/60);producer(true);fraction=catherine_timing_progress();}
static void run_edges(){
 const unsigned caps[]={0,1,3,3,2,3,4,5,2,6,4};
 for(unsigned n=1;n<=10;++n){for(unsigned f=1;f<=caps[n];++f){ids_setup(n,f);assert(get()!=logical());}for(unsigned f:{0u,caps[n]+1}){ids_setup(n,f);fallback();}}
 for(unsigned n:{0u,11u,301u,501u,701u,702u,900u,901u}){ids_setup(n,1);fallback();}
 setup_edges();assert(get()!=logical());assert(catherine_goal_presentation.night==2&&catherine_goal_presentation.floor==1);
 put(stagebytes,0x18,3u);fallback();assert(catherine_goal_presentation.night==3&&catherine_goal_presentation.floor==1&&catherine_goal_presentation.armed);
 put(stagebytes,0x1c,2u);fallback();assert(catherine_goal_presentation.night==3&&catherine_goal_presentation.floor==2&&catherine_goal_presentation.armed);

 setup_edges();assert(get()!=logical());
 setup_edges();native_enabled=false;fallback();
 setup_edges();high=false;fallback();
 setup_edges();legacy=1;fallback();
 setup_edges();{Cpu c=cpu();c.fpcr=0x400000;Cpu before=c;assert(catherine_native_goal_ornament_bits(&c,(uintptr_t)owner,(uintptr_t)owner+0x98,logical())==logical());assert(!memcmp(&c,&before,sizeof c));++edgecases;}
 setup_edges();put(rootbytes,0x6a00,0ull);fallback();
 setup_edges();put(rootbytes,0x64,0u);fallback();
 setup_edges();put(rootbytes,0x6a18,(uint8_t)0);fallback();
 setup_edges();put(owner,0x60,0u);fallback();
 setup_edges();put(owner,0x90,7u);fallback();
 setup_edges();put(owner,0x94,6u);fallback();
 setup_edges();put(owner,0x80,0ull);fallback();
 setup_edges();put(owner,0x88,LD64((uintptr_t)owner+0x80));fallback();
 setup_edges();put(rootbytes,0x10,0ull);fallback();
 setup_edges();world_holder=(uintptr_t)tiny_wrong_world;forbid_world668=true;fallback();paired_fallback_callback();forbid_world668=false;assert(world668_tripwire_reads==0);world_holder=(uintptr_t)worldbytes;
 setup_edges();put(taskbytes,0,0ull);fallback();
 setup_edges();put(stagebytes,0,0ull);fallback();
 setup_edges();put(stagebytes,0x18,11u);fallback();
 setup_edges();put(stagebytes,0x1c,0u);fallback();
 /* Actual stage mode is one byte. Adjacent independent fields may be nonzero. */
 for(uint32_t neighbors:{0x04040000u,0x03ff0000u,0xffffff00u}){
  setup_edges();put(stagebytes,0x28,neighbors);assert(get()!=logical());
  put(stagebytes,0x28,neighbors|1u);fallback();
 }
 setup_edges();put(stagebytes,0x28,1u);fallback();
 setup_edges();put(modebytes,0,(uint16_t)1);fallback();
 setup_edges();put(owner,0x98+0x44,0x7fc00000u);fallback();
 setup_edges();put(owner,0x98+0x48,-1.f);fallback();
 setup_edges();put(owner,0x98+0x4c,0.f);fallback();
 setup_edges();put(app,0x64,0.f);fallback();
 setup_edges();put(app,0x64,0x7fc00000u);fallback();
 setup_edges();put(app,0x64,1.25f);assert(get()==0);
 setup_edges();{Cpu c=cpu();for(uint64_t o:{(uintptr_t)owner+0x97,(uintptr_t)owner+0x99,(uintptr_t)owner+0x98+8*0x70}){assert(catherine_native_goal_ornament_bits(&c,(uintptr_t)owner,o,0x12345678)==0x12345678);++edgecases;}}
 for(uint32_t bad:{0x7fc00000u,fb(-.01f),fb(.2f)}){setup_edges();fake_clock=(actual_frame_clock()&0xffffffff00000000ull)+0x100000000ull+bad;clock_override=true;fallback();}
 setup_edges();{auto value=get();advance(0.f);assert(get()==value);assert(LD32((uintptr_t)app+0x64)==fb(1.f/30));}
 setup_edges();{auto value=get();put(app,0x68,0.f);advance(1.f/120);assert(!actual_timing_tick());fraction=catherine_timing_progress();assert(get()==derived((uintptr_t)owner+0x98));assert(get()!=value);}
 setup_edges();fake_clock=actual_frame_clock()-0x200000000ull;clock_override=true;fallback();
 setup_edges();fake_clock=actual_frame_clock()+0x300000000ull;clock_override=true;fallback();
 setup_edges();put(owner,0x80,(uintptr_t)replacement_buffer);fallback();
 setup_edges();put(rootbytes,0x10,(uintptr_t)textureholder);fallback();
 setup_edges();put(owner,0x78,LD64((uintptr_t)owner+0x78)+8);fallback();
 setup_edges();memcpy(replacement_task,taskbytes,sizeof taskbytes);task_holder=(uintptr_t)replacement_task;fallback();task_holder=(uintptr_t)taskbytes;
 setup_edges();memcpy(replacement_stage,stagebytes,sizeof stagebytes);put(worldbytes,0x668,(uintptr_t)replacement_stage);fallback();
 setup_edges();catherine_native_goal_enter((uintptr_t)owner);fallback();
 /* Actual fresh f1fd010 hook compared against the actual original, including RNG,
    entire Cpu, source lifetime parameters, and early-return reuse. */
 setup_edges();put(owner,0x60,0u);std::array<unsigned char,sizeof owner> before;memcpy(before.data(),owner,sizeof owner);auto rc=rngcalls,rs=rngstate;Cpu a=cpu();a.x[0]=(uintptr_t)owner;a.x[1]=0x12345678;a.x[2]=1;original_fd010(&a);std::array<unsigned char,sizeof owner> baseline;memcpy(baseline.data(),owner,sizeof owner);auto brc=rngcalls,brs=rngstate;memcpy(owner,before.data(),sizeof owner);rngcalls=rc;rngstate=rs;Cpu b=cpu();b.x[0]=(uintptr_t)owner;b.x[1]=0x12345678;b.x[2]=1;marker_fresh_candidate(&b);assert(!memcmp(owner,baseline.data(),sizeof owner));assert(!memcmp(&a,&b,sizeof a));assert(brc==rngcalls&&brs==rngstate);assert(catherine_goal_presentation.armed&&!catherine_goal_presentation.valid);++edgecases;
 auto cache=catherine_goal_presentation;Cpu again=cpu();again.x[0]=(uintptr_t)owner;marker_fresh_candidate(&again);assert(!memcmp(&cache,&catherine_goal_presentation,sizeof cache));++edgecases;
 setup_edges();clock_override=true;fake_clock=actual_frame_clock();auto first=get();assert(get()==first);assert(get()==first);clock_override=false;
 fprintf(stderr,"edgecases:%u\n",edgecases);
}

int main(){unsigned char hostmarker;host_stack_marker=(uintptr_t)&hostmarker;run_edges();unsigned cases=0,held=0,changed=0,nativechanged=0,pzero=0;uint64_t cpu_x_mask=0,cpu_v_mask=0;
for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned pattern:{0u,1u}){reset();high=fps>30;double remainder=0;dt=1.f/fps;std::array<unsigned char,0x380>last={};bool have=false,started=false;for(unsigned frame=0;frame<fps*3;++frame){dt=(pattern?(frame%2?.6f:1.4f):1.f)/fps;catherine_timing_publish(fb(dt));tick=actual_timing_tick();if(tick)started=true;std::array<unsigned char,0x440> prior;memcpy(prior.data(),owner,sizeof owner);auto priorrng=rngstate,priorcalls=rngcalls;write_log.clear();capture_writes=true;Cpu bc=producer();auto baseledger=guest_ledger(false);capture_writes=false;std::array<unsigned char,sizeof stackbytes> basestack;memcpy(basestack.data(),stackbytes,sizeof stackbytes);std::array<unsigned char,0x440> baseline;memcpy(baseline.data(),owner,sizeof owner);auto baserng=rngstate,basecalls=rngcalls;std::array<unsigned char,40>basebuf;memcpy(basebuf.data(),buffer,40);commands.clear();consumer();auto basecmd=commands;memcpy(owner,prior.data(),sizeof owner);rngstate=priorrng;rngcalls=priorcalls;fraction=high&&started?catherine_timing_progress():0.f;write_log.clear();capture_writes=true;Cpu nc=producer(true);auto newledger=guest_ledger(true);capture_writes=false;assert(baseledger==newledger);for(unsigned j=0;j<32;++j){if(bc.x[j]!=nc.x[j])cpu_x_mask|=1ull<<j;if(bc.v[j]!=nc.v[j])cpu_v_mask|=1ull<<j;}assert(bc.x[0]==nc.x[0]&&bc.sp==nc.sp&&bc.pc==nc.pc&&bc.nzcv==nc.nzcv&&bc.fpcr==nc.fpcr&&bc.fpsr==nc.fpsr);for(unsigned j=19;j<=30;++j)assert(bc.x[j]==nc.x[j]);assert(!memcmp(&bc,&nc,sizeof(Cpu)));assert(!memcmp(basestack.data(),stackbytes,sizeof stackbytes));assert(!memcmp(owner,baseline.data(),sizeof owner));assert(rngstate==baserng&&rngcalls==basecalls);for(unsigned i=0;i<8;++i){auto o=(uintptr_t)(owner+0x98+i*0x70);Cpu check=cpu();auto value=catherine_native_goal_ornament_bits(&check,(uintptr_t)owner,o,LD32(o+0x38));if(value!=derived(o)){fprintf(stderr,"mismatch fps%u pattern%u frame%u i%u tick%u frac%g value%x expected%x valid%u armed%u slot%g age%g start%g dur%g\n",fps,pattern,frame,i,tick,fraction,value,derived(o),catherine_goal_presentation.valid,catherine_goal_presentation.armed,catherine_goal_presentation.slots[i].progress,lf(o+0x44),lf(o+0x48),lf(o+0x4c));abort();}oracle_check(o,value);if(fraction==0)assert(value==LD32(o+0x38));}commands.clear();consumer();assert(commands.size()==28);for(unsigned d=0;d<28;++d){for(unsigned j=0;j<4;++j)assert(((commands[d].x[j]^basecmd[d].x[j])&~0xffull)==0);for(unsigned j=4;j<6;++j)assert(commands[d].x[j]==basecmd[d].x[j]);assert(!memcmp(commands[d].v,basecmd[d].v,sizeof commands[d].v));assert(!memcmp(commands[d].stack,basecmd[d].stack,sizeof commands[d].stack));}if(fraction==0){assert(!memcmp(buffer,basebuf.data(),40));assert(commands.size()==basecmd.size()&&!memcmp(commands.data(),basecmd.data(),commands.size()*sizeof(Draw)));++pzero;}else if(memcmp(buffer,basebuf.data(),40))++nativechanged;commands.clear();std::array<unsigned char,0x380>orn;memcpy(orn.data(),owner+0x98,orn.size());if(have&&!tick){assert(orn==last);++held;}else ++changed;last=orn;have=true;auto n=commands.size();consumer();assert(commands.size()-n==28);++cases;}assert(rngcalls>0);}
printf("{\"passed\":true,\"actual_producer_and_texture_consumer_frames\":%u,\"nonauthored_ornament_byte_holds\":%u,\"other_frames\":%u,\"draws_per_frame\":28,\"progress_zero_exact_frames\":%u,\"native_buffer_changed_frames\":%u,\"independent_actual_f0410_oracle_checks\":%u,\"cpu_x_diff_mask\":%llu,\"cpu_v_diff_mask\":%llu}\n",cases,held,changed,pzero,nativechanged,derivedchecks,(unsigned long long)cpu_x_mask,(unsigned long long)cpu_v_mask);fprintf(stderr,"private_stack_write_ledger:%u\n",private_writes);assert(private_writes>0);assert(nativechanged>0&&pzero>0&&derivedchecks>0);assert(goal_qa_bridge_reads==0&&goal_qa_untouched());}
