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
void*guest(uint64_t a,size_t n,bool w){if(a>=0x7000719000ull&&a<0x700071b000ull){bool known=false;for(uint64_t off:{0x7d0ull,0x968ull,0xe00ull,0x1a14ull,0x1bd0ull,0x1344ull,0x1ae4ull,0x12c4ull})known|=a==0x7000719000ull+off;if(!known||n!=4||w){fprintf(stderr,"UNKNOWN_CONSTANT %llx/%zu\n",(unsigned long long)a,n);abort();}}if(forbid_guest){fprintf(stderr,"FOREIGN_GUEST_ACCESS\n");abort();}for(auto&r:regions)if(a>=r.base&&a-r.base<=r.n&&n<=r.n-(a-r.base)){if(!suppress_ledger)(derived?derived_ledger:ledger).push_back({a,n,w});if(a>=0x7000719000ULL&&a<0x700071b000ULL)constant_reads.push_back(a);return r.data+a-r.base;}fprintf(stderr,"UNMAPPED %llx/%zu calls:",(unsigned long long)a,n);for(auto v:calls)fprintf(stderr," %llx",(unsigned long long)v);abort();}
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


alignas(16) static unsigned char boss[0x700],victim[0x400],pool[0xa0*1000],shared[0x100],scale[4],appholder[8],appdata[0x100],rootdata[0x3000],constants[0x2000],jumptable[20],legacybyte[1],framework[4];
static unsigned allocated,frame_,authored_,clip_reads;static bool presentation=true;extern "C" int catherine_native_presentation_enabled(void){return presentation;}static float clip_=0;
struct Command{unsigned frame,tick;uint64_t caller;uint32_t xyz[3],period;int coord;};static std::vector<Command>reference;static Cpu reference_cpu;static std::vector<unsigned char>reference_memory;static std::vector<Access>reference_access;static std::vector<uint64_t>reference_calls;static std::vector<Command>commands;
void f_700019be70(Cpu*c){calls.push_back(0x700019be70);c->x[0]=0x200000;}
void f_700019beb0(Cpu*c){calls.push_back(0x700019beb0);c->x[0]=0x200000;}
void f_70001bfc90(Cpu*c){calls.push_back(0x70001bfc90);++clip_reads;memcpy(&c->v[0],&clip_,4);}
void f_700009c1a0(Cpu*c){calls.push_back(0x700009c1a0);c->x[0]=0x300000;}
void f_700009ce70(Cpu*c){calls.push_back(0x700009ce70);assert(c->x[0]==0xa0&&allocated<1000);c->x[0]=0x500000+0xa0*allocated++;}
void f_700019f4b0(Cpu*c){calls.push_back(0x700019f4b0);commands.push_back({frame_,authored_,c->x[30],{VS32(0),VS32(1),VS32(2)},VS32(3),get<int>(boss,0x520)});}
void f_700024f960(Cpu*){calls.push_back(0x700024f960);}
void f_70001338b0(Cpu*){fprintf(stderr,"UNEXPECTED f_70001338b0\n");abort();}
void f_7000139ff0(Cpu*){fprintf(stderr,"UNEXPECTED f_7000139ff0\n");abort();}
void f_700013a110(Cpu*){fprintf(stderr,"UNEXPECTED f_700013a110\n");abort();}
void f_7000195d40(Cpu*){fprintf(stderr,"UNEXPECTED f_7000195d40\n");abort();}
void f_70001965b0(Cpu*){fprintf(stderr,"UNEXPECTED f_70001965b0\n");abort();}
void f_7000197350(Cpu*){fprintf(stderr,"UNEXPECTED f_7000197350\n");abort();}
void f_7000197550(Cpu*){fprintf(stderr,"UNEXPECTED f_7000197550\n");abort();}
void f_70001978d0(Cpu*){fprintf(stderr,"UNEXPECTED f_70001978d0\n");abort();}
void f_7000198270(Cpu*){fprintf(stderr,"UNEXPECTED f_7000198270\n");abort();}
void f_70001983b0(Cpu*){fprintf(stderr,"UNEXPECTED f_70001983b0\n");abort();}
void f_70001986f0(Cpu*){fprintf(stderr,"UNEXPECTED f_70001986f0\n");abort();}
void f_7000199650(Cpu*){fprintf(stderr,"UNEXPECTED f_7000199650\n");abort();}
void f_700019a330(Cpu*){fprintf(stderr,"UNEXPECTED f_700019a330\n");abort();}
void f_700019a4f0(Cpu*){fprintf(stderr,"UNEXPECTED f_700019a4f0\n");abort();}
void f_700019a790(Cpu*){fprintf(stderr,"UNEXPECTED f_700019a790\n");abort();}
void f_700019bed0(Cpu*){fprintf(stderr,"UNEXPECTED f_700019bed0\n");abort();}
void f_700019bef0(Cpu*){fprintf(stderr,"UNEXPECTED f_700019bef0\n");abort();}
void f_700019c930(Cpu*){fprintf(stderr,"UNEXPECTED f_700019c930\n");abort();}
void f_700019cca0(Cpu*){fprintf(stderr,"UNEXPECTED f_700019cca0\n");abort();}
void f_700019d890(Cpu*){fprintf(stderr,"UNEXPECTED f_700019d890\n");abort();}
void f_700022a650(Cpu*){fprintf(stderr,"UNEXPECTED f_700022a650\n");abort();}
void f_70005c83b0(Cpu*){fprintf(stderr,"UNEXPECTED f_70005c83b0\n");abort();}
void f_70005c83c0(Cpu*){fprintf(stderr,"UNEXPECTED f_70005c83c0\n");abort();}

void f_700024f980(Cpu*){abort();}
#include "7000197660.c"
#define f_70001731c0 original_attack
#include "actual.c"
#undef f_70001731c0
#define f_70001731c0 candidate_attack
#include "candidate.c"
#undef f_70001731c0
static uint32_t bits(float x){uint32_t y;memcpy(&y,&x,4);return y;}
void run(int fps,int zaxis,int finite,bool candidate){memset(boss,0,sizeof boss);memset(victim,0,sizeof victim);memset(rootdata,0,sizeof rootdata);allocated=clip_reads=0;commands.clear();calls.clear();ledger.clear();memset(pool,0,sizeof pool);memset(stack_,0,sizeof stack_);memset(appdata,0,sizeof appdata);memset(shared,0,sizeof shared);fixture_pub_reset();put<uint64_t>(boss,0,0x7000ac23d8);put<unsigned>(boss,0x148,1);regions={{0x100000,boss,sizeof boss},{0x200000,victim,sizeof victim},{0x300000,appdata,sizeof appdata},{0x400000,stack_,sizeof stack_},{0x500000,pool,sizeof pool},{0x600000,shared,sizeof shared},{0x610000,scale,4},{0x7000719000,constants,sizeof constants},{0x70007cad0c,jumptable,sizeof jumptable},{0x7000cc9000,rootdata,sizeof rootdata},{0x7000cca000,rootdata,sizeof rootdata},{0x7000d06360,legacybyte,1},{0x70031cc1e8,framework,4}};
put<uint64_t>(rootdata,0x80,0x600000);put<uint64_t>(rootdata,0x1c88,0x600000);put<uint64_t>(rootdata,0x1c98,0x610000);put<float>(scale,0,150);put<unsigned>(boss,0x510,1);put<unsigned>(victim,8,1000);put<unsigned char>(victim,0x18d,zaxis?0:8);if(zaxis){put<int>(victim,0xc,1000);put<int>(victim,0x10,1000);put<int>(boss,0x168,1000);}if(zaxis==2){put<int>(boss,0x164,10);put<int>(boss,0x524,10);put<int>(victim,0xc,0);}put<float>(appdata,0x68,1.f/30);put<float>(appdata,0x70,1.f/30);high=fps>30;authored_=0;
Cpu c{};for(frame_=0;frame_<unsigned((finite==2?fps*64/30:fps*(finite?2:4)));++frame_){clip_=finite?float(frame_)*30.f/fps:0;put<uint32_t>(framework,0,bits(1.f/fps));fixture_pub_publish(bits(1.f/fps));authored_+=fixture_pub_tick();c.x[0]=0x100000;c.x[1]=2;c.x[30]=0x70001729e8;c.sp=0x400800;(candidate?candidate_attack:original_attack)(&c);assert(get<unsigned>(boss,0x510)==1);}assert(allocated==commands.size());if(fps==30){std::vector<unsigned char>m;for(auto r:regions)m.insert(m.end(),r.data,r.data+r.n);if(!candidate){reference_cpu=c;reference_memory=m;reference_access=ledger;reference_calls=calls;}else{assert(!memcmp(&reference_cpu,&c,sizeof c));assert(reference_memory==m&&reference_access==ledger&&reference_calls==calls);}}assert(clip_reads==4*(finite==2?unsigned(fps*64/30):unsigned(fps*(finite?2:4))));if(!candidate&&fps==30)reference=commands;if(candidate){assert(commands.size()==reference.size());for(size_t i=0;i<commands.size();++i){assert(commands[i].tick==reference[i].tick&&commands[i].period==reference[i].period&&commands[i].coord==reference[i].coord);assert(!memcmp(commands[i].xyz,reference[i].xyz,12));}}for(auto v:commands){unsigned nz=0;for(auto b:v.xyz)nz+=b!=0;assert(nz==1);assert(v.xyz[0]==0||v.xyz[0]==bits(150.f));assert(v.xyz[1]==0||v.xyz[1]==bits(-150.f));assert(v.xyz[2]==0||v.xyz[2]==bits(150.f));assert(v.period==bits(v.xyz[0]?1.f/3:.5f));}printf("{\"fps\":%d,\"zaxis\":%s,\"commands\":%zu,\"frames\":[",fps,zaxis?"true":"false",commands.size());for(size_t i=0;i<commands.size();++i)printf("%s%u",i?",":"",commands[i].frame);puts("]}");for(unsigned axis=0;axis<3;++axis){printf("{\"axis\":%u,\"fps\":%d,\"frames\":[",axis,fps);bool first=true;for(auto v:commands)if(v.xyz[axis]){printf("%s%u",first?"":",",v.frame);first=false;}puts("]}");}}

struct Snapshot{Cpu cpu;std::vector<unsigned char>mem;std::vector<Command>cmd;std::vector<Access>access;unsigned reads,mxcsr;std::vector<uint64_t>calls;};
Snapshot once(bool candidate,unsigned context){int fps=60;int zaxis=1;
memset(boss,0,sizeof boss);memset(victim,0,sizeof victim);memset(rootdata,0,sizeof rootdata);allocated=clip_reads=0;commands.clear();calls.clear();ledger.clear();memset(pool,0,sizeof pool);memset(stack_,0,sizeof stack_);memset(appdata,0,sizeof appdata);memset(shared,0,sizeof shared);fixture_pub_reset();put<uint64_t>(boss,0,0x7000ac23d8);put<unsigned>(boss,0x148,1);regions={{0x100000,boss,sizeof boss},{0x200000,victim,sizeof victim},{0x300000,appdata,sizeof appdata},{0x400000,stack_,sizeof stack_},{0x500000,pool,sizeof pool},{0x600000,shared,sizeof shared},{0x610000,scale,4},{0x7000719000,constants,sizeof constants},{0x70007cad0c,jumptable,sizeof jumptable},{0x7000cc9000,rootdata,sizeof rootdata},{0x7000cca000,rootdata,sizeof rootdata},{0x7000d06360,legacybyte,1},{0x70031cc1e8,framework,4}};
put<uint64_t>(rootdata,0x80,0x600000);put<uint64_t>(rootdata,0x1c88,0x600000);put<uint64_t>(rootdata,0x1c98,0x610000);put<float>(scale,0,150);put<unsigned>(boss,0x510,1);put<unsigned>(victim,8,1000);put<unsigned char>(victim,0x18d,zaxis?0:8);if(zaxis){put<int>(victim,0xc,1000);put<int>(victim,0x10,1000);put<int>(boss,0x168,1000);}if(zaxis==2){put<int>(boss,0x164,10);put<int>(boss,0x524,10);put<int>(victim,0xc,0);}put<float>(appdata,0x68,1.f/30);put<float>(appdata,0x70,1.f/30);high=fps>30;authored_=0;

uint32_t dt=bits(1.f/60);Cpu c{};c.x[0]=0x100000;c.x[1]=2;c.x[30]=0x70001729e8;c.sp=0x400800;
if(context==0)high=false;if(context==1)presentation=false;if(context==2)c.x[30]=0;if(context==3)put<uint64_t>(boss,0,0x7000ac2e20);if(context==4)put<unsigned>(boss,0x148,8);if(context==5)c.fpcr=1u<<22;if(context==6)legacybyte[0]=1;if(context==7)dt=bits(.2f);if(context==8)dt=0x7fc00000;if(context==9)dt=bits(-.01f);if(context==10)c.x[1]=1;if(context>=11&&context<=13)put<unsigned>(boss,0x510,context-9);
put<uint32_t>(framework,0,dt);fixture_pub_publish(dt);authored_=fixture_pub_tick();frame_=0;clip_=0;ledger.clear();(candidate?candidate_attack:original_attack)(&c);Snapshot r{};r.cpu=c;r.calls=calls;r.cmd=commands;r.access=ledger;r.reads=clip_reads;r.mxcsr=_mm_getcsr();for(auto v:regions)r.mem.insert(r.mem.end(),v.data,v.data+v.n);presentation=true;legacybyte[0]=0;return r;}
void contexts(){for(unsigned i=0;i<14;++i){auto a=once(false,i),b=once(true,i);assert(!memcmp(&a.cpu,&b.cpu,sizeof(Cpu)));assert(a.mem==b.mem&&a.calls==b.calls&&a.reads==b.reads&&a.mxcsr==b.mxcsr&&a.cmd.size()==b.cmd.size());auto access=b.access;auto erase_one=[&](uint64_t address,size_t size){auto it=std::find_if(access.begin(),access.end(),[&](Access x){return !x.write&&x.address==address&&x.n==size;});assert(it!=access.end());access.erase(it);};if(i==3||i==4||(i>=6&&i<=9))erase_one(0x100000,8);if(i==4||(i>=6&&i<=9))erase_one(0x100148,4);if(i>=6&&i<=9)erase_one(0x7000d06360,1);if(i>=7&&i<=9)erase_one(0x70031cc1e8,4);assert(a.access==access);for(size_t j=0;j<a.cmd.size();++j){assert(a.cmd[j].tick==b.cmd[j].tick&&a.cmd[j].period==b.cmd[j].period&&!memcmp(a.cmd[j].xyz,b.cmd[j].xyz,12));}}puts("CONTEXTS 14 PASS");}


void pause_test(){once(true,99);Cpu c{};auto step=[&](uint32_t dt){put<uint32_t>(framework,0,dt);fixture_pub_publish(dt);c.x[0]=0x100000;c.x[1]=2;c.x[30]=0x70001729e8;c.sp=0x400800;candidate_attack(&c);};step(bits(1.f/60));step(0);std::vector<unsigned char>before(boss,boss+sizeof boss),jobs(pool,pool+sizeof pool);unsigned count=allocated,reads=clip_reads;auto fpsr=c.fpsr;unsigned mxcsr=_mm_getcsr();for(unsigned i=0;i<100;++i)step(0);assert(before==std::vector<unsigned char>(boss,boss+sizeof boss)&&jobs==std::vector<unsigned char>(pool,pool+sizeof pool));assert(count==allocated&&reads+400==clip_reads&&fpsr==c.fpsr&&mxcsr==_mm_getcsr());puts("PAUSE 100 PASS");}
int main(int argc,char**argv){assert(argc==2);std::ifstream f(argv[1],std::ios::binary);for(size_t off:{0x7d0,0x968,0xe00,0x1a14,0x1bd0,0x1344,0x1ae4,0x12c4})f.read((char*)constants+off,4);f.read((char*)jumptable,sizeof jumptable);assert(f);for(int finite:{0,1,2})for(int z:{0,1,2})for(bool candidate:{false,true})for(int fps:{30,60,120,240}){printf("FINITE %d AXISCASE %d CANDIDATE %d\n",finite,z,candidate);run(fps,z,finite,candidate);}contexts();pause_test();std::sort(constant_reads.begin(),constant_reads.end());constant_reads.erase(std::unique(constant_reads.begin(),constant_reads.end()),constant_reads.end());for(auto a:constant_reads)printf("CONSTANT %llx\n",(unsigned long long)a);return 0;}
