#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <array>
#include <cassert>
#include <string>
#include <fstream>
#include <thread>
#include <atomic>
#include <cmath>
#include <algorithm>
struct Region{uint64_t base;unsigned char*data;size_t n;};static std::vector<Region>regions;
struct Access{uint64_t address;size_t n;bool write;bool operator==(const Access&)const=default;};static std::vector<Access>ledger,derived_ledger;static bool suppress_ledger=false;static thread_local bool forbid_guest=false;
static std::vector<uint64_t>constant_reads;static std::vector<uint64_t>calls;static unsigned cues=0;static uint8_t legacy=0;static bool high=false,tick=true,native_enabled=false,derived=false;static uint64_t native_clock=1ULL<<32;
alignas(16)static unsigned char job[0xa0],effect[0xd0],app[0x100],player[0x400],manager[0x20],items[0x20],node[0x40],holder[8],worldholder[8],nativeworld[0x670],nativetask[0x10],nativewholder[8],nativetholder[8],settings[0x300],settingsholder[8],padchannels[0x88],display_[0x6500],stack_[0x1000],globals[0x3000],vts[0x200],constants_[16];
template<class T>void put(unsigned char*p,size_t o,T x){memcpy(p+o,&x,sizeof x);}template<class T>T get(unsigned char*p,size_t o){T x;memcpy(&x,p+o,sizeof x);return x;}
void*guest(uint64_t a,size_t n,bool w){if(forbid_guest){fprintf(stderr,"FOREIGN_GUEST_ACCESS\n");abort();}for(auto&r:regions)if(a>=r.base&&a-r.base<=r.n&&n<=r.n-(a-r.base)){if(!suppress_ledger)(derived?derived_ledger:ledger).push_back({a,n,w});if(a>=0x7000719000ULL&&a<0x700071b000ULL)constant_reads.push_back(a);return r.data+a-r.base;}fprintf(stderr,"UNMAPPED %llx/%zu\n",(unsigned long long)a,n);abort();}
#undef FN_ENTER
#define FN_ENTER(a) do{calls.push_back(a);if((a)==0x7000118790ULL)++cues;}while(0)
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
#define LD8(a) (*(uint8_t*)guest(a,1,false))
#define LD16(a) (*(uint16_t*)guest(a,2,false))
#define LD32(a) (*(uint32_t*)guest(a,4,false))
#define LD64(a) (*(uint64_t*)guest(a,8,false))
#define LD128(a) (*(u128*)guest(a,16,false))
#define ST8(a,v) (*(uint8_t*)guest(a,1,true)=(v))
#define ST16(a,v) (*(uint16_t*)guest(a,2,true)=(v))
#define ST32(a,v) (*(uint32_t*)guest(a,4,true)=(v))
#define ST64(a,v) (*(uint64_t*)guest(a,8,true)=(v))
#define ST128(a,v) (*(u128*)guest(a,16,true)=(v))

extern "C" unsigned fixture_pub_tick(void);extern "C" void fixture_pub_publish(uint32_t),fixture_pub_reset(void);extern "C" int fixture_pub_high(void){return high;}extern "C" int fixture_pub_native(void){return high;}
extern "C" int catherine_high_refresh_active(void){return high;}extern "C" unsigned catherine_timing_tick(void){return fixture_pub_tick();}
#include "app_elapsed.h"
void rt_udf(Cpu*,uint64_t){abort();}void rt_dispatch(Cpu*){fprintf(stderr,"UNEXPECTED DISPATCH\n");abort();}
static std::vector<std::vector<uint64_t>>reference_call_windows;static double wall;static int call_counter_start;static std::vector<std::array<uint32_t,8>>reference_args;static std::vector<uint32_t>reference_steps;static unsigned event_count,tail_count;static std::vector<double> event_times;static std::vector<uint32_t> event_steps;static std::vector<std::array<uint32_t,8>> event_args;
static unsigned char grid_[0x200],gridScale[4],constants20[20],constant4[4],rawlegacy[1],framework[4],object_[0x70],bosso_[0x600],fx_[0xd0],app_[0x100],rti_[8];
void f_700019beb0(Cpu*c){calls.push_back(0x700019beb0);c->x[0]=0x200000;}
void f_700009c1a0(Cpu*c){calls.push_back(0x700009c1a0);c->x[0]=0x300000;}
void f_7000138860(Cpu*c){calls.push_back(0x7000138860);c->x[0]=0;}
void f_700019be70(Cpu*c){calls.push_back(0x700019be70);if(c->x[30]==0x70001a26f4)++tail_count;c->x[0]=0x200000;}
void f_700019c930(Cpu*c){calls.push_back(0x700019c930);c->x[0]=0xffffffffu;}
void f_700019d8b0(Cpu*c){calls.push_back(0x700019d8b0);c->x[0]=0xffffffffu;}
void f_7000198880(Cpu*c){calls.push_back(0x7000198880);++event_count;event_times.push_back(wall);event_steps.push_back(get<uint32_t>(object_,0x5c));event_args.push_back({VS32(0),VS32(1),VS32(2),VS32(3),get<uint32_t>(stack_,c->sp-0x400000+0x30),get<uint32_t>(stack_,c->sp-0x400000+0x34),get<uint32_t>(stack_,c->sp-0x400000+0x38),get<uint32_t>(stack_,c->sp-0x400000+0x3c)});c->x[0]=0x600000;}
void f_700019e130(Cpu*c){calls.push_back(0x700019e130);c->x[0]=0;}
#define UNUSED(n) void f_7000##n(Cpu*){fprintf(stderr,"UNEXPECTED SERVICE "#n"\n");abort();}
UNUSED(196690) UNUSED(1983b0) UNUSED(1986f0) UNUSED(199ae0) UNUSED(19a4f0) UNUSED(19a5c0)
void f_700019d890(Cpu*c){calls.push_back(0x700019d890);c->x[0]=0xffffffffu;}
UNUSED(19d9e0) UNUSED(138630) UNUSED(19cdb0)
#include "1a1d80.actual.c"
#include "1a1d80.candidate.c"
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
void setup(){memset(object_,0,sizeof object_);memset(bosso_,0,sizeof bosso_);memset(fx_,0,sizeof fx_);memset(app_,0,sizeof app_);memset(stack_,0,sizeof stack_);memset(grid_,0,sizeof grid_);memset(globals,0,sizeof globals);memset(rawlegacy,0,1);regions={{0x100000,object_,sizeof object_},{0x200000,grid_,sizeof grid_},{0x300000,app_,sizeof app_},{0x400000,stack_,sizeof stack_},{0x500000,bosso_,sizeof bosso_},{0x510000,fx_,sizeof fx_},{0x520000,gridScale,4},{0x7000cca000,globals,sizeof globals},{0x7000cc9000,globals,sizeof globals},{0x7000d06360,rawlegacy,1},{0x70031cc1e8,framework,4},{0x70007cb874,constants20,20},{0x7000719c50,constant4,4}};
 put<uint64_t>(globals,0xc88,0x530000);put<uint64_t>(globals,0xc98,0x520000);put<uint64_t>(globals,0x80,0x530000);put<float>(gridScale,0,150);put<uint64_t>(object_,0x30,0x500000);put<uint32_t>(object_,0x58,2);put<uint32_t>(object_,0x5c,0);put<float>(object_,0x60,.1f);put<uint8_t>(object_,0x64,1);put<uint64_t>(object_,0x68,0x510000);put<int>(object_,0x40,10);put<int>(object_,0x44,5);put<int>(object_,0x48,5);for(auto off:{8,12,16})put<int>(grid_,off,1000);put<float>(app_,0x68,1.f/30);put<float>(app_,0x70,1.f/30);fixture_pub_reset();event_count=tail_count=0;event_times.clear();event_steps.clear();event_args.clear();calls.clear();ledger.clear();wall=0;}
void go(const char*name,void(*fn)(Cpu*),int rate,const std::vector<float>&ds,bool native){setup();high=native;unsigned frames=0,logical_index=0;bool reference=!strcmp(name,"original")&&rate==30&&!native;if(reference)reference_call_windows.clear();Cpu c{};while(wall<2.101){float dt=ds[frames%ds.size()];wall+=dt;put<uint32_t>(framework,0,bits(dt));fixture_pub_publish(bits(dt));c.x[0]=0x100000;c.x[1]=1;c.sp=0x400800;call_counter_start=get<int>(object_,0x5c);size_t call_start=calls.size();fn(&c);std::vector<uint64_t>w(calls.begin()+call_start,calls.end());if(reference)reference_call_windows.push_back(w);if(!strcmp(name,"candidate")&&(!native||fixture_pub_tick())){assert(logical_index<reference_call_windows.size());assert(w==reference_call_windows[logical_index++]);}++frames;}
 if(!strcmp(name,"original")&&rate==30&&!native){reference_args=event_args;reference_steps=event_steps;}if(!strcmp(name,"candidate")){assert(event_args==reference_args);assert(event_steps==reference_steps);}printf("{\"name\":\"%s\",\"rate\":%d,\"native\":%s,\"frames\":%u,\"tail_calls\":%u,\"counter\":%d,\"events\":[",name,rate,native?"true":"false",frames,tail_count,get<int>(object_,0x5c));for(size_t i=0;i<event_times.size();++i)printf("%s%.9f",i?",":"",event_times[i]);printf("]}\n");assert(frames==tail_count);}
int schedule_main(int argc,char**argv){assert(argc==2);std::ifstream f(argv[1],std::ios::binary);f.read((char*)constants20,20);f.read((char*)constant4,4);assert(f.gcount()==4);for(int fps:{30,60,120,240,1000}){go("original",original_job,fps,{1.f/fps},fps>30);go("candidate",candidate_job,fps,{1.f/fps},fps>30);}go("original",original_job,0,{.004f,.012f,.020f,.007f,.025f,.016f,.009f,.029f},true);go("candidate",candidate_job,0,{.004f,.012f,.020f,.007f,.025f,.016f,.009f,.029f},true);return 0;}

struct Outcome{Cpu cpu;std::vector<unsigned char>memory;std::vector<Access>access;std::vector<uint64_t>call;std::vector<std::array<uint32_t,8>>arguments;unsigned events,tail;};
Outcome one(void(*fn)(Cpu*),bool native,bool leg,uint32_t dt,uint32_t appbits,int phase,int mode,uint32_t interval,uint32_t fpcr,uint8_t renderflag=1){setup();put<uint8_t>(object_,0x64,renderflag);high=native;rawlegacy[0]=leg;put<uint32_t>(framework,0,dt);put<uint32_t>(app_,0x68,appbits);put<uint32_t>(app_,0x70,appbits);put<int>(object_,0x58,phase);put<uint32_t>(object_,0x60,interval);fixture_pub_publish(dt);Cpu c{};c.fpcr=fpcr;c.x[0]=0x100000;c.x[1]=mode;c.sp=0x400800;call_counter_start=get<int>(object_,0x5c);fn(&c);Outcome o{};o.cpu=c;o.access=ledger;o.call=calls;o.arguments=event_args;o.events=event_count;o.tail=tail_count;
for(auto pair:std::vector<std::pair<unsigned char*,size_t>>{{object_,sizeof object_},{bosso_,sizeof bosso_},{fx_,sizeof fx_},{app_,sizeof app_},{grid_,sizeof grid_},{globals,sizeof globals},{stack_,sizeof stack_},{framework,4},{rawlegacy,1}})o.memory.insert(o.memory.end(),pair.first,pair.first+pair.second);return o;}
static void exact(const Outcome&a,const Outcome&b){assert(!memcmp(&a.cpu,&b.cpu,sizeof(Cpu)));assert(a.memory==b.memory);assert(a.access==b.access);assert(a.call==b.call);assert(a.arguments==b.arguments);assert(a.events==b.events&&a.tail==b.tail);}
int main(int argc,char**argv){schedule_main(argc,argv);unsigned exact_cases=0;for(uint32_t fp:{0u,1u<<24,1u<<25,3u<<22})for(uint32_t dt:{bits(1.f/30),bits(1.f/60),bits(.001f),0u,bits(-.01f),0x7fc00000u,bits(.2f)})for(int mode:{0,1,2}){exact(one(original_job,false,false,dt,bits(1.f/30),2,mode,bits(.1f),fp),one(candidate_job,false,false,dt,bits(1.f/30),2,mode,bits(.1f),fp));++exact_cases;exact(one(original_job,true,true,dt,bits(1.f/30),2,mode,bits(.1f),fp),one(candidate_job,true,true,dt,bits(1.f/30),2,mode,bits(.1f),fp));++exact_cases;}
for(uint32_t dt:{bits(-.01f),0x7fc00000u,0x7f800000u,bits(.2f)}){exact(one(original_job,true,false,dt,bits(1.f/30),2,1,bits(.1f),0),one(candidate_job,true,false,dt,bits(1.f/30),2,1,bits(.1f),0));++exact_cases;}
for(int phase:{3,4})for(uint32_t dt:{bits(1.f/60),0u}){exact(one(original_job,true,false,dt,dt?bits(1.f/30):0,phase,1,bits(.2f),0),one(candidate_job,true,false,dt,dt?bits(1.f/30):0,phase,1,bits(.2f),0));++exact_cases;}
for(auto fn:{original_job,candidate_job}){auto p=one(fn,true,false,0,0,2,1,bits(.1f),0);assert(p.events==0&&p.tail==1);assert(get<uint32_t>(object_,0x60)==bits(.1f));}
auto no_render_tail=one(candidate_job,true,false,bits(1.f/60),bits(1.f/30),2,1,bits(.1f),0,0);assert(no_render_tail.tail==0);
 printf("{\"fallback_fullCPU_memory_stack_calls_exact_cases\":%u,\"pause_positive_interval_hold\":true,\"other_phases_unchanged\":true}\n",exact_cases);return 0;}
