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
void*guest(uint64_t a,size_t n,bool w){if(forbid_guest){fprintf(stderr,"FOREIGN_GUEST_ACCESS\n");abort();}for(auto&r:regions)if(a>=r.base&&a-r.base<=r.n&&n<=r.n-(a-r.base)){if(!suppress_ledger)(derived?derived_ledger:ledger).push_back({a,n,w});if(a>=0x7000719000ULL&&a<0x700071b000ULL)constant_reads.push_back(a);return r.data+a-r.base;}fprintf(stderr,"UNMAPPED %llx/%zu calls:",(unsigned long long)a,n);for(auto v:calls)fprintf(stderr," %llx",(unsigned long long)v);abort();}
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
#include "native_scripted_boss_camera.h"
extern "C" unsigned char* scripted_bridge_mem(uint64_t a){return (unsigned char*)guest(a,8,false);}
extern "C" uint64_t fixture_pub_clock(void);extern "C" float fixture_pub_progress(void);
extern "C" uint64_t catherine_announcement_frame_clock(void){return fixture_pub_clock();}
extern "C" float catherine_timing_progress(void){return fixture_pub_progress();}
void rt_udf(Cpu*,uint64_t){abort();}void f_700019f5c0(Cpu*);void f_700019f580(Cpu*);void rt_dispatch(Cpu*c){if(c->pc==0x700019f5c0ull){f_700019f5c0(c);return;}if(c->pc==0x700019f580ull){f_700019f580(c);return;}fprintf(stderr,"UNEXPECTED DISPATCH %llx\n",(unsigned long long)c->pc);abort();}

static bool presented=true;static uint64_t caller_guard=0x7000188f6cull,vt_guard=0x7000ac2e20ull;static uint32_t kind_guard=8,fp_guard=0;extern "C" int catherine_native_presentation_enabled(void){return presented;}

alignas(16)static unsigned char boss[0x640],victim[0x200],scale_[4],shared_[0x100],jobs_[0xa0*1000],table_[24],c950[4],c968[4],cbe0[4],ce00[4],ccac[4],rlegacy[1],framework_[4];
static unsigned allocated,constructed,clip_reads,logical_clock,retired;static std::vector<uint64_t> freed;static unsigned char motionvt[32],basisvt[8],num198[4],nume1c[4];static float clip;
struct Command{uint32_t xyz[3],period,flag;std::array<int,3>logical;unsigned tick;bool operator==(const Command&)const=default;};static std::vector<Command>commands,reference_commands;static std::vector<uint64_t>queue;
void f_700019be70(Cpu*c){calls.push_back(0x700019be70);c->x[0]=0x200000;}
void f_70001bfc90(Cpu*c){calls.push_back(0x70001bfc90);++clip_reads;memcpy(&c->v[0],&clip,4);}
void f_700009ce70(Cpu*c){calls.push_back(0x700009ce70);assert(c->x[0]==0xa0&&allocated<1000);c->x[0]=0x500000+0xa0*allocated++;}
void actual_constructor(Cpu*);void actual_append(Cpu*);void f_700019f4b0(Cpu*c){calls.push_back(0x700019f4b0);assert(c->x[1]==0x100000&&c->x[2]==0);commands.push_back({{VS32(0),VS32(1),VS32(2)},VS32(3),uint32_t(c->x[2])});commands.back().logical={get<int>(boss,0x518),get<int>(boss,0x51c),get<int>(boss,0x520)};commands.back().tick=logical_clock;++constructed;actual_constructor(c);}
void f_700024f960(Cpu*c){calls.push_back(0x700024f960);assert(c->x[0]==get<uint64_t>(boss,0x3e0)&&c->x[1]>=0x500000);queue.push_back(c->x[1]);actual_append(c);}

void f_7000138860(Cpu*){fprintf(stderr,"UNEXPECTED 7000138860\n");abort();}
void f_7000195d40(Cpu*){fprintf(stderr,"UNEXPECTED 7000195d40\n");abort();}
void f_70001965b0(Cpu*){fprintf(stderr,"UNEXPECTED 70001965b0\n");abort();}
void f_7000197350(Cpu*){fprintf(stderr,"UNEXPECTED 7000197350\n");abort();}
void f_7000197550(Cpu*){fprintf(stderr,"UNEXPECTED 7000197550\n");abort();}
void f_7000197d80(Cpu*){fprintf(stderr,"UNEXPECTED 7000197d80\n");abort();}
void f_7000198270(Cpu*){fprintf(stderr,"UNEXPECTED 7000198270\n");abort();}
void f_70001983b0(Cpu*){fprintf(stderr,"UNEXPECTED 70001983b0\n");abort();}
void f_70001986f0(Cpu*){fprintf(stderr,"UNEXPECTED 70001986f0\n");abort();}
void f_70001997a0(Cpu*){fprintf(stderr,"UNEXPECTED 70001997a0\n");abort();}
void f_700019a4f0(Cpu*){fprintf(stderr,"UNEXPECTED 700019a4f0\n");abort();}
void f_700019a790(Cpu*){fprintf(stderr,"UNEXPECTED 700019a790\n");abort();}
void f_700019beb0(Cpu*){fprintf(stderr,"UNEXPECTED 700019beb0\n");abort();}
void f_700019bef0(Cpu*){fprintf(stderr,"UNEXPECTED 700019bef0\n");abort();}
void f_70001bfcc0(Cpu*){fprintf(stderr,"UNEXPECTED 70001bfcc0\n");abort();}
void f_700024f980(Cpu*){fprintf(stderr,"UNEXPECTED 700024f980\n");abort();}
void f_70005c83b0(Cpu*){fprintf(stderr,"UNEXPECTED 70005c83b0\n");abort();}
void f_70005c83c0(Cpu*){fprintf(stderr,"UNEXPECTED 70005c83c0\n");abort();}
void f_700009c1a0(Cpu*c){calls.push_back(0x700009c1a0);c->x[0]=0x700000;}
void f_700009ce90(Cpu*c){calls.push_back(0x700009ce90);assert(c->x[0]>=0x500000&&c->x[0]<0x500000+sizeof jobs_);assert(std::find(freed.begin(),freed.end(),c->x[0])==freed.end());freed.push_back(c->x[0]);++retired;}
#include "700024f8a0.c"
#include "700024f8c0.c"
#define f_700019f4b0 actual_constructor
#include "700019f4b0.c"
#undef f_700019f4b0
#define f_700024f960 actual_append
#include "700024f960.c"
#undef f_700024f960
#include "700019f580.c"
#include "700019f5c0.c"
#include "700024f900.c"
#include "700024fb80.c"
#include "7000197660.c"
#include "188fa0.original.c"
#include "188fa0.candidate.c"

static uint32_t bits_(float f){uint32_t v;memcpy(&v,&f,4);return v;}
void setup_(){memset(boss,0,sizeof boss);memset(victim,0,sizeof victim);memset(shared_,0,sizeof shared_);memset(globals,0,sizeof globals);memset(jobs_,0,sizeof jobs_);memset(stack_,0,sizeof stack_);allocated=constructed=clip_reads=logical_clock=retired=0;freed.clear();commands.clear();queue.clear();calls.clear();ledger.clear();rlegacy[0]=0;
regions={{0x100000,boss,sizeof boss},{0x200000,victim,sizeof victim},{0x300000,scale_,4},{0x400000,stack_,sizeof stack_},{0x500000,jobs_,sizeof jobs_},{0x600000,shared_,sizeof shared_},{0x7000cc9000,globals,sizeof globals},{0x7000cca000,globals,sizeof globals},{0x70007cb310,table_,24},{0x700071a950,c950,4},{0x7000719968,c968,4},{0x7000719be0,cbe0,4},{0x7000719e00,ce00,4},{0x7000719cac,ccac,4},{0x7000d06360,rlegacy,1},{0x70031cc1e8,framework_,4},{0x700000,app,sizeof app},{0x7000ac3fb0,motionvt,32},{0x700071a198,num198,4},{0x7000719e1c,nume1c,4}};
put<uint64_t>(globals,0x80,0x600000);put<uint64_t>(globals,0x1c98,0x300000);put<float>(scale_,0,150);put<uint64_t>(boss,0,vt_guard);put<uint32_t>(boss,0x148,kind_guard);put<uint32_t>(boss,0x508,1);put<int>(boss,0x518,0);put<int>(boss,0x51c,0);put<int>(boss,0x520,0);put<int>(boss,0x530,1002);put<int>(boss,0x534,1000);put<int>(boss,0x538,1003);put<uint64_t>(globals,0x2058,0x7000ac3fa0);put<uint64_t>(globals,0x27d0,0x7000adf2d0);put<float>(app,0x68,1.f/30);put<float>(app,0x70,1.f/30);put<uint64_t>(motionvt,0x10,0x700019f580);put<uint64_t>(motionvt,0x18,0x700019f5c0);fixture_pub_reset();}
static Cpu reference_cpu;static std::vector<unsigned char>reference_memory;static std::vector<Access>reference_access;static std::vector<uint64_t>reference_calls;void go_(int fps,bool candidate,bool finite=false){setup_();if(finite){put<int>(boss,0x530,10);put<int>(boss,0x534,12);put<int>(boss,0x520,0);put<int>(boss,0x538,14);}high=fps>30;float dt=1.f/fps;Cpu c{};for(int i=0;i<fps;++i){clip=float(i+1)*30.f/fps;put<uint32_t>(framework_,0,bits_(dt));fixture_pub_publish(bits_(dt));logical_clock+=fixture_pub_tick();c.x[0]=0x100000;c.x[1]=2;c.x[30]=0x7000188f6c;c.sp=0x400800;(candidate?candidate_attack:original_attack)(&c);c.x[0]=0x1003d8;c.sp=0x400800;f_700024fb80(&c);}
assert(allocated==constructed&&commands.size()==constructed);assert(queue.size()+1==constructed);for(auto &v:commands){unsigned nz=0;for(auto b:v.xyz)nz+=b!=0;assert(nz==1);assert((v.period==get<uint32_t>(c968,0)||v.period==get<uint32_t>(cbe0,0)));assert(v.flag==0);}assert(clip_reads==unsigned(fps)*3);for(unsigned i=0;i<allocated;++i)assert(get<uint64_t>(jobs_,0xa0*i+0x38)==0x1003f0);
if(fps==30&&!candidate)reference_commands=commands;if(candidate){assert(commands==reference_commands);assert(constructed==(finite?31u:90u));assert(get<int>(boss,0x518)==(finite?8:30)&&get<int>(boss,0x51c)==(finite?12:30)&&get<int>(boss,0x520)==(finite?11:30));}else assert(constructed==(finite?31u:unsigned(fps)*3));
printf("{\"candidate\":%s,\"fps\":%d,\"grid\":[%d,%d,%d],\"queued_jobs\":%u,\"clip_reads\":%u}\n",candidate?"true":"false",fps,get<int>(boss,0x518),get<int>(boss,0x51c),get<int>(boss,0x520),constructed,clip_reads);std::array<float,3>before_drain{get<float>(boss,0x400),get<float>(boss,0x404),get<float>(boss,0x408)};unsigned drained=0;while(get<uint64_t>(boss,0x3e0)&&drained<unsigned(fps)){fixture_pub_publish(bits_(dt));c.x[0]=0x1003d8;c.sp=0x400800;f_700024fb80(&c);++drained;}assert(!get<uint64_t>(boss,0x3e0)&&retired==allocated&&get<uint32_t>(boss,0x508)==1);unsigned max_ulp=0;for(unsigned a=0;a<3;++a){float expect=150.f*(finite?(a==0?8:a==1?12:11):(candidate?30:fps));uint32_t actual=bits_(get<float>(boss,0x400+4*a)),wanted=bits_(expect);unsigned ulp=actual>wanted?actual-wanted:wanted-actual;max_ulp=std::max(max_ulp,ulp);assert(ulp<=2);}printf("{\"finite\":%s,\"before_drain\":[%.9g,%.9g,%.9g],\"drain_frames\":%u,\"max_ULP_after_drain\":%u}\n",finite?"true":"false",before_drain[0],before_drain[1],before_drain[2],drained,max_ulp);if(fps==30){std::vector<unsigned char>snapshot;for(auto r:regions)snapshot.insert(snapshot.end(),r.data,r.data+r.n);if(!candidate){reference_cpu=c;reference_memory=snapshot;reference_access=ledger;reference_calls=calls;}else{assert(!memcmp(&c,&reference_cpu,sizeof(Cpu)));assert(snapshot==reference_memory&&ledger==reference_access&&calls==reference_calls);}}printf("{\"motion_target\":[%.9g,%.9g,%.9g],\"retired\":%u,\"allocated\":%u}\n",get<float>(boss,0x400),get<float>(boss,0x404),get<float>(boss,0x408),retired,allocated);}
\
struct Snapshot{Cpu cpu;std::vector<unsigned char>mem;std::vector<Access>access;std::vector<uint64_t>call;std::vector<Command>cmd;unsigned allocated,constructed,reads,mxcsr;};\
Snapshot one_(bool candidate,bool active,bool leg,uint32_t dt,int phase,int mode){setup_();high=active;rlegacy[0]=leg;put<uint32_t>(framework_,0,dt);put<int>(boss,0x508,phase);clip=5;fixture_pub_publish(dt);Cpu c{};c.x[0]=0x100000;c.x[1]=mode;c.x[30]=caller_guard;c.sp=0x400800;c.fpcr=fp_guard; (candidate?candidate_attack:original_attack)(&c);Snapshot a{};a.cpu=c;a.access=ledger;a.call=calls;a.cmd=commands;a.allocated=allocated;a.constructed=constructed;a.reads=clip_reads;a.mxcsr=_mm_getcsr();for(auto z:regions)a.mem.insert(a.mem.end(),z.data,z.data+z.n);return a;}\
void fallback_(){unsigned n=0;for(bool native:{false,true})for(bool leg:{false,true})for(uint32_t dt:{bits_(1.f/30),bits_(1.f/60),0u,bits_(-.01f),bits_(.2f),0x7fc00000u})for(int phase:{1,6}){if(native&&!leg&&(dt==bits_(1.f/60)||dt==0u))continue;auto a=one_(false,native,leg,dt,phase,2),b=one_(true,native,leg,dt,phase,2);assert(!memcmp(&a.cpu,&b.cpu,sizeof(Cpu)));assert(a.mem==b.mem&&a.call==b.call&&a.cmd==b.cmd&&a.allocated==b.allocated&&a.constructed==b.constructed&&a.reads==b.reads&&a.mxcsr==b.mxcsr);auto fixed=[](std::vector<Access> x){x.erase(std::remove_if(x.begin(),x.end(),[](Access q){return !q.write&&(q.address==0x7000d06360ull||q.address==0x70031cc1e8ull||q.address==0x100000ull||q.address==0x100148ull);}),x.end());return x;};auto count_read=[](const std::vector<Access>&v,uint64_t addr){unsigned n=0;for(auto q:v)if(!q.write&&q.address==addr)++n;return n;};assert(count_read(b.access,0x100000ull)-count_read(a.access,0x100000ull)==unsigned(native&&phase==1));assert(count_read(b.access,0x100148ull)-count_read(a.access,0x100148ull)==unsigned(native&&phase==1));assert(count_read(b.access,0x7000d06360ull)-count_read(a.access,0x7000d06360ull)==unsigned(native&&phase==1));assert(count_read(b.access,0x70031cc1e8ull)-count_read(a.access,0x70031cc1e8ull)==unsigned(native&&!leg&&phase==1));assert(fixed(a.access)==fixed(b.access));if(!native||phase!=1)assert(a.access==b.access);++n;}printf("{\"fallback_fullCPU_stack_guestmem_calls_commands_MXCSR\":%u,\"only_extra_reads\":\"one VT8B/kind4B/legacy1B/framework4B read in eligible phase1 native guard\"}\\n",n);}\
\
void contexts_(){unsigned n=0;for(unsigned k=0;k<7;++k){presented=k!=0;caller_guard=k==1?0:0x7000188f6cull;vt_guard=k==2?0x7000ac2fd0ull:0x7000ac2e20ull;kind_guard=k==3?9:8;fp_guard=k>=4?(k-3)<<22:0;auto a=one_(false,true,false,bits_(1.f/60),1,2),b=one_(true,true,false,bits_(1.f/60),1,2);assert(!memcmp(&a.cpu,&b.cpu,sizeof(Cpu)));assert(a.mem==b.mem&&a.call==b.call&&a.cmd==b.cmd&&a.allocated==b.allocated&&a.constructed==b.constructed&&a.reads==b.reads&&a.mxcsr==b.mxcsr);auto filtered=[](std::vector<Access>v){v.erase(std::remove_if(v.begin(),v.end(),[](Access q){return !q.write&&(q.address==0x100000ull||q.address==0x100148ull);}),v.end());return v;};assert(filtered(a.access)==filtered(b.access));assert(b.access.size()-a.access.size()==(k==2?1u:k==3?2u:0u));++n;}presented=true;caller_guard=0x7000188f6cull;vt_guard=0x7000ac2e20ull;kind_guard=8;fp_guard=0;printf("{\"unknown_context_fullfallback\":%u}\\n",n);}\
\
void pause_(){setup_();high=true;clip=5;Cpu c{};auto step=[&](float dt){put<uint32_t>(framework_,0,bits_(dt));fixture_pub_publish(bits_(dt));logical_clock+=fixture_pub_tick();c.x[0]=0x100000;c.x[1]=2;c.x[30]=0x7000188f6c;c.sp=0x400800;candidate_attack(&c);c.x[0]=0x1003d8;c.sp=0x400800;f_700024fb80(&c);};step(1.f/30);step(0);std::vector<unsigned char>before(boss,boss+sizeof boss);std::vector<unsigned char>pool(jobs_,jobs_+sizeof jobs_);unsigned a=allocated,r=retired,reads=clip_reads;uint32_t fpsr=c.fpsr,mxcsr=_mm_getcsr();for(unsigned i=0;i<100;++i)step(0);assert(std::vector<unsigned char>(boss,boss+sizeof boss)==before&&std::vector<unsigned char>(jobs_,jobs_+sizeof jobs_)==pool);assert(allocated==a&&retired==r&&clip_reads==reads+300&&c.fpsr==fpsr&&_mm_getcsr()==mxcsr);printf("{\"paused_frames\":100,\"whole_owner_job_pool_holds\":true,\"common_clip_reads\":300}\\n");}\
int main(int argc,char**argv){assert(argc==2);std::ifstream f(argv[1],std::ios::binary);for(auto ptr:{table_,c950,c968,cbe0,ce00,ccac,num198,nume1c}){size_t n=ptr==table_?24:4;f.read((char*)ptr,n);assert(size_t(f.gcount())==n);}for(int fps:{30,60,120,240}){go_(fps,false);go_(fps,true);}for(int fps:{30,60,120,240}){go_(fps,false,true);go_(fps,true,true);}fallback_();contexts_();pause_();return 0;}
