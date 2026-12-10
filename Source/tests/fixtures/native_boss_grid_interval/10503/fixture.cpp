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
void*guest(uint64_t a,size_t n,bool w){if(forbid_guest){fprintf(stderr,"FOREIGN_GUEST_ACCESS\n");abort();}for(auto&r:regions)if(a>=r.base&&a-r.base<=r.n&&n<=r.n-(a-r.base)){if(!suppress_ledger)(derived?derived_ledger:ledger).push_back({a,n,w});if(a>=0x7000719000ULL&&a<0x700071b000ULL)constant_reads.push_back(a);return r.data+a-r.base;}fprintf(stderr,"UNMAPPED %llx/%zu\n",(unsigned long long)a,n);for(auto q:calls)fprintf(stderr,"CALL %llx\n",(unsigned long long)q);for(size_t i=ledger.size()>12?ledger.size()-12:0;i<ledger.size();++i)fprintf(stderr,"MEM %llx %zu %d\n",(unsigned long long)ledger[i].address,ledger[i].n,ledger[i].write);abort();}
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
static double wall;static int axis;static unsigned tail_count;static std::vector<double>events;static std::vector<int>indices;static std::vector<std::array<uint32_t,8>>packets,reference_packets;static std::vector<int>reference_indices;static std::vector<std::vector<uint64_t>>reference_calls;
alignas(16)static unsigned char object_[0x88],grid_[0x400],boss_[0x600],fx_[0xd0],app_[0x100],component_[0x40],scale_[4],table_[20],k4_[4],threshold_[4],framework_[4],legacy_[1],context_[8],scale_pointer_[8];
#undef FN_ENTER
#define FN_ENTER(a) do{calls.push_back(a);if((a)==0x70001a49f0ULL){++tail_count;if(c->sp!=0x400790||c->x[0]!=0x100000){fprintf(stderr,"TAIL_FRAME_OR_OWNER_TRIPWIRE\n");abort();}}}while(0)
void rt_udf(Cpu*,uint64_t){abort();}void rt_dispatch(Cpu*){fprintf(stderr,"UNEXPECTED_DISPATCH\n");abort();}
void f_700019be70(Cpu*c){calls.push_back(0x700019be70);c->x[0]=0x200000;}
void f_700019beb0(Cpu*c){calls.push_back(0x700019beb0);c->x[0]=0x200000;}
void f_700009c1a0(Cpu*c){calls.push_back(0x700009c1a0);c->x[0]=0x300000;}
void f_700019c930(Cpu*c){calls.push_back(0x700019c930);c->x[0]=(axis&&int(c->x[2])==get<int>(object_,0x44)-1)?0:0xffffffffu;}
void f_700019d8b0(Cpu*c){calls.push_back(0x700019d8b0);c->x[0]=0xffffffffu;}
void f_700019e020(Cpu*c){calls.push_back(0x700019e020);c->x[0]=0x540000;}
void f_700008a930(Cpu*c){calls.push_back(0x700008a930);memcpy(guest(c->x[0],64,true),guest(c->x[1],64,false),64);}
void f_700008b170(Cpu*c){calls.push_back(0x700008b170);memcpy(guest(c->x[1]+16,16,true),guest(c->x[1]-16,16,false),16);}
void f_700019a4f0(Cpu*c){calls.push_back(0x700019a4f0);c->x[0]=0;}
void f_70001983b0(Cpu*c){calls.push_back(0x70001983b0);c->x[0]=0;}
void f_70001986f0(Cpu*c){calls.push_back(0x70001986f0);assert(c->x[1]==26);c->x[0]=0x510000;}
void f_7000198950(Cpu*c){calls.push_back(0x7000198950);assert(c->sp==0x400790&&c->x[1]==0x510000);packets.push_back({VS32(0),VS32(1),VS32(2),VS32(3),LD32(c->sp+0x10),LD32(c->sp+0x14),LD32(c->sp+0x18),LD32(c->sp+0x1c)});c->x[0]=0;}
void f_70005c8290(Cpu*){fprintf(stderr,"UNEXPECTED_NAN_SQRT\n");abort();}
void f_700008aa10(Cpu*c){calls.push_back(0x700008aa10);assert(c->x[0]==c->sp+0x30);}
#include "1a49f0.actual.c"
#include "1a1d80.actual.c"
#include "1a1d80.candidate.c"
static uint32_t bits(float f){uint32_t b;memcpy(&b,&f,4);return b;}
void setup(int direction){axis=direction;memset(object_,0,sizeof object_);memset(grid_,0,sizeof grid_);memset(boss_,0,sizeof boss_);memset(fx_,0,sizeof fx_);memset(app_,0,sizeof app_);memset(component_,0,sizeof component_);memset(globals,0,sizeof globals);memset(stack_,0,sizeof stack_);legacy_[0]=0;regions={{0x100000,object_,sizeof object_},{0x200000,grid_,sizeof grid_},{0x300000,app_,sizeof app_},{0x400000,stack_,sizeof stack_},{0x500000,boss_,sizeof boss_},{0x510000,fx_,sizeof fx_},{0x520000,scale_,4},{0x540000,component_,sizeof component_},{0x7000cc9080,context_,8},{0x7000ccac98,scale_pointer_,8},{0x7000d06360,legacy_,1},{0x70031cc1e8,framework_,4},{0x70007cb8b8,table_,20},{0x7000719be0,k4_,4},{0x700071a400,threshold_,4}};put<uint64_t>(context_,0,0x530000);put<uint64_t>(scale_pointer_,0,0x520000);put<float>(scale_,0,150);put<uint64_t>(object_,0x30,0x500000);put<int>(object_,0x40,10);put<int>(object_,0x44,100);put<int>(object_,0x48,50);put<uint32_t>(object_,0x6c,axis?3:2);put<float>(object_,0x70,.5f);put<float>(object_,0x74,1.5f);put<uint8_t>(object_,0x78,1);put<uint64_t>(object_,0x80,0x510000);put<uint32_t>(grid_,0x18c,2);for(int i=0;i<16;++i)put<float>(grid_,0x2d0+4*i,(i%5==0)?1.f:0.f);put<float>(component_,0x10,1500);put<float>(component_,0x14,15000);put<float>(component_,0x18,750);put<float>(app_,0x68,1.f/30);put<float>(app_,0x70,1.f/30);fixture_pub_reset();tail_count=0;events.clear();indices.clear();packets.clear();calls.clear();ledger.clear();wall=0;}
void go(const char*name,void(*fn)(Cpu*),int rate,const std::vector<float>&ds,bool native,int direction){setup(direction);high=native;bool ref=!strcmp(name,"original")&&rate==30&&!native;if(ref)reference_calls.clear();unsigned frames=0,logical=0;Cpu c{};while(wall<6.101){float dt=ds[frames%ds.size()];wall+=dt;put<uint32_t>(framework_,0,bits(dt));fixture_pub_publish(bits(dt));c.x[0]=0x100000;c.x[1]=1;c.sp=0x400800;int before=get<int>(object_,axis?0x48:0x44);size_t start=calls.size();fn(&c);int after=get<int>(object_,axis?0x48:0x44);if(after!=before){assert(after==before-1);events.push_back(wall);indices.push_back(after);}std::vector<uint64_t>w(calls.begin()+start,calls.end());if(ref)reference_calls.push_back(w);if(!strcmp(name,"candidate")&&(!native||fixture_pub_tick())){assert(logical<reference_calls.size());assert(w==reference_calls[logical++]);}++frames;}
 if(ref){reference_packets=packets;reference_indices=indices;}if(!strcmp(name,"candidate")){assert(packets==reference_packets);assert(indices==reference_indices);}assert(tail_count==frames);
 printf("{\"mode\":\"%s\",\"axis\":%d,\"fps\":%d,\"frames\":%u,\"tail\":%u,\"requests\":%zu,\"events\":[",name,axis,rate,frames,tail_count,packets.size());for(size_t i=0;i<events.size();++i)printf("%s%.9f",i?",":"",events[i]);printf("]}\n");}
struct Outcome{bool native;int phase,mode;Cpu cpu;std::vector<unsigned char>mem;std::vector<Access>reads;std::vector<uint64_t>call;std::vector<std::array<uint32_t,8>>request;unsigned tail;};
Outcome one(void(*fn)(Cpu*),bool native,bool leg,uint32_t dt,uint32_t appbits,int phase,int mode,uint32_t interval,uint32_t fpcr,int direction,uint32_t startup=0){setup(direction);put<uint32_t>(object_,0x68,startup);high=native;legacy_[0]=leg;put<uint32_t>(framework_,0,dt);put<uint32_t>(app_,0x68,appbits);put<uint32_t>(app_,0x70,appbits);put<int>(object_,0x6c,phase);put<uint32_t>(object_,0x70,interval);fixture_pub_publish(dt);Cpu c{};c.fpcr=fpcr;c.x[0]=0x100000;c.x[1]=mode;c.sp=0x400800;fn(&c);Outcome o{};o.native=native;o.phase=phase;o.mode=mode;o.cpu=c;o.reads=ledger;o.call=calls;o.request=packets;o.tail=tail_count;for(auto pair:std::vector<std::pair<unsigned char*,size_t>>{{object_,sizeof object_},{grid_,sizeof grid_},{boss_,sizeof boss_},{fx_,sizeof fx_},{app_,sizeof app_},{component_,sizeof component_},{globals,sizeof globals},{stack_,sizeof stack_},{framework_,4},{legacy_,1}})o.mem.insert(o.mem.end(),pair.first,pair.first+pair.second);return o;}
static unsigned exact_read_cases,one_fixed_read_cases;
void exact(const Outcome&a,const Outcome&b){assert(!memcmp(&a.cpu,&b.cpu,sizeof(Cpu)));assert(a.mem==b.mem);if(a.reads==b.reads){++exact_read_cases;}else{assert(a.native&&b.native&&a.mode==1&&a.phase>=1&&a.phase<=3&&b.reads.size()==a.reads.size()+1);bool matched=false;for(size_t i=0;i<b.reads.size();++i)if(b.reads[i].address==0x7000d06360ULL&&b.reads[i].n==1&&!b.reads[i].write){auto v=b.reads;v.erase(v.begin()+i);if(v==a.reads){matched=true;break;}}assert(matched);++one_fixed_read_cases;}assert(a.call==b.call);assert(a.request==b.request);assert(a.tail==b.tail);}
int main(int argc,char**argv){assert(argc==2);std::ifstream f(argv[1],std::ios::binary);f.read((char*)table_,20);f.read((char*)k4_,4);f.read((char*)threshold_,4);assert(f.gcount()==4);for(int direction:{0,1}){for(int fps:{30,60,120,240,1000}){go("original",original_job,fps,{1.f/fps},fps>30,direction);go("candidate",candidate_job,fps,{1.f/fps},fps>30,direction);}go("original",original_job,0,{.004f,.012f,.020f,.007f,.025f,.016f,.009f,.029f},true,direction);go("candidate",candidate_job,0,{.004f,.012f,.020f,.007f,.025f,.016f,.009f,.029f},true,direction);}
unsigned comparisons=0;for(int direction:{0,1})for(uint32_t fp:{0u,1u<<24,1u<<25,3u<<22})for(uint32_t dt:{bits(1.f/30),bits(1.f/60),bits(.001f),0u,bits(-.01f),0x7fc00000u,bits(.2f)})for(int mode:{0,1,2}){for(int policy:{0,1}){exact(one(original_job,policy,policy,dt,bits(1.f/30),direction?3:2,mode,bits(.5f),fp,direction),one(candidate_job,policy,policy,dt,bits(1.f/30),direction?3:2,mode,bits(.5f),fp,direction));++comparisons;}}
for(int direction:{0,1})for(uint32_t dt:{bits(-.01f),0x7fc00000u,0x7f800000u,bits(.2f)}){exact(one(original_job,true,false,dt,bits(1.f/30),direction?3:2,1,bits(.5f),0,direction),one(candidate_job,true,false,dt,bits(1.f/30),direction?3:2,1,bits(.5f),0,direction));++comparisons;}
for(int phase:{0,4})for(uint32_t dt:{bits(1.f/60),0u}){exact(one(original_job,true,false,dt,dt?bits(1.f/30):0,phase,1,bits(.5f),0,0),one(candidate_job,true,false,dt,dt?bits(1.f/30):0,phase,1,bits(.5f),0,0));++comparisons;}
for(int direction:{0,1})for(uint32_t dt:{bits(1.f/30),bits(1.f/60),0u,0x7fc00000u})for(int policy:{0,1}){exact(one(original_job,policy,policy,dt,bits(1.f/30),1,1,bits(.5f),0,direction),one(candidate_job,policy,policy,dt,bits(1.f/30),1,1,bits(.5f),0,direction));++comparisons;}
for(uint32_t dt:{bits(1.f/60),0u,0x7fc00000u,bits(.2f)}){exact(one(original_job,true,false,dt,dt?bits(1.f/30):0,2,1,bits(.5f),0,0,bits(.5f)),one(candidate_job,true,false,dt,dt?bits(1.f/30):0,2,1,bits(.5f),0,0,bits(.5f)));++comparisons;}
for(auto fn:{original_job,candidate_job}){auto x=one(fn,true,false,0,0,2,1,bits(.5f),0,0);assert(x.tail==1);assert(get<uint32_t>(object_,0x70)==bits(.5f));}
printf("{\"fullCPU_memory_stack_trace_fallback_cases\":%u,\"pause_positive_interval\":true,\"actual_tail_executed\":true}\n",comparisons);printf("{\"exact_read_trace_cases\":%u,\"one_fixed_legacy_byte_read_only_cases\":%u}\n",exact_read_cases,one_fixed_read_cases);}
