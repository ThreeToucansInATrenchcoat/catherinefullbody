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
#include "native_goal_ornament_constants.h"

alignas(16) static unsigned char rootbytes[0x11000], frontendbytes[0x6a40], app[0x100], stackbytes[0x2000];
alignas(16) static unsigned char taskbytes[0x100], worldbytes[0x700], stagebytes[0x700];
static unsigned char buffer[10][64], otherbuffer[10][64], resource[8], replacement_buffer[64];
static uint64_t task_holder=(uintptr_t)taskbytes, world_holder=(uintptr_t)worldbytes;
static uint64_t app_holder=(uintptr_t)app, task_global=(uintptr_t)&task_holder;
static uint64_t world_global=(uintptr_t)&world_holder, app_global=(uintptr_t)&app_holder, frontend_holder=(uintptr_t)frontendbytes,frontend_global=(uintptr_t)&frontend_holder;
static uint64_t taskclass=0x7000ad96a8ull, stageclass=0x7000ad96d0ull;
static bool high=false, native_enabled=true, tick=true, oracle_override=false;
static bool clock_override=false, forbid_world668=false;
static unsigned char legacy=0;
static float dt=1.f/30;
static uint64_t fake_clock=0;
static unsigned rngstate=17, rngcalls=0, oracle_checks=0, frames=0, changed_frames=0;
static unsigned native_only_frames=0, edges=0, private_writes=0, world_tripwire_reads=0;

static unsigned char* memory(uint64_t p) {
    if(forbid_world668 && p==world_holder+0x668) {++world_tripwire_reads;assert(false);}
    for(auto& k:goal_source_constants) if(p==k.address) return(unsigned char*)&k.bits;
    if(p>=0x70007ccbfcull&&p<0x70007ccc60ull) return(unsigned char*)goal_source_table+p-0x70007ccbfcull;
    if(p==0x7000ccb3b0ull)return(unsigned char*)&frontend_global;
    if(p==0x7000ccb640ull)return(unsigned char*)&task_global;
    if(p==0x7000cca5d8ull)return(unsigned char*)&world_global;
    if(p==0x7000ccb638ull)return(unsigned char*)&taskclass;
    if(p==0x7000ccb650ull)return(unsigned char*)&stageclass;
    if(p==0x7000cc9f98ull)return(unsigned char*)&app_global;
    if(p==0x7000d06360ull)return &legacy;
    if(p==0x70031cc1e8ull)return(unsigned char*)&dt;
    if(p<65536||(p>=0x7000000000ull&&p<0x7100000000ull)) {fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}
    return(unsigned char*)(uintptr_t)p;
}
struct Write {uint64_t address;unsigned size;u128 value;bool operator==(const Write& b)const{return address==b.address&&size==b.size&&value==b.value;}};
static std::vector<Write> write_log;
static bool capture_writes=false;
struct PrivateStack {uint64_t lo,hi;};
static std::vector<PrivateStack> private_stacks;
static void callback_entry(uint64_t address,const Cpu*c){
    if(!capture_writes||address!=0x70001f17d0ull)return;
    const bool guest=c->sp>=(uintptr_t)stackbytes&&c->sp<=(uintptr_t)stackbytes+sizeof stackbytes;
    /* Actual f17d0 saves exactly16bytes below its entry sp. Record that
       observed private invocation, never a broad host-address exclusion. */
    if(!guest)private_stacks.push_back({c->sp-16,c->sp});
}
template<class T>static void traced_store(uint64_t p,T v){if(capture_writes)write_log.push_back({p,sizeof(T),(u128)v});*(T*)memory(p)=v;}
static std::vector<Write> logical_ledger(bool native) {
    std::vector<Write> out;
    for(auto& w:write_log) {
        bool presentation=false;
        for(unsigned r=0;r<10;++r){const unsigned size=(r==0||r==2||r==3)?32:64;presentation|=w.address>=(uintptr_t)buffer[r]&&w.address+w.size<=(uintptr_t)buffer[r]+size;}
        if(presentation)continue;
        bool private_stack=false;
        if(native)for(const auto& range:private_stacks)private_stack|=w.address>=range.lo&&w.address+w.size<=range.hi;
        if(private_stack){assert(w.size==8);++private_writes;continue;}
        out.push_back(w);
    }
    return out;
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
#define ST8(p,v) traced_store<uint8_t>(p,(uint8_t)(v))
#define ST16(p,v) traced_store<uint16_t>(p,(uint16_t)(v))
#define ST32(p,v) traced_store<uint32_t>(p,(uint32_t)(v))
#define ST64(p,v) traced_store<uint64_t>(p,(uint64_t)(v))
#define ST128(p,v) traced_store<u128>(p,(u128)(v))
#undef FN_ENTER
#define FN_ENTER(a) callback_entry(a,c)
static int catherine_high_refresh_active(){return high;}
extern "C" unsigned actual_timing_tick(void);
extern "C" uint64_t actual_frame_clock(void);
extern "C" void catherine_timing_publish(uint32_t);
extern "C" float catherine_timing_progress(void);
static unsigned catherine_timing_tick(){return oracle_override?tick:actual_timing_tick();}
static uint64_t catherine_announcement_frame_clock(){return clock_override?fake_clock:actual_frame_clock();}
static int catherine_native_presentation_enabled(){return native_enabled;}
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}
void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void f_70002f38a0(Cpu*c){rngstate=1664525u*rngstate+1013904223u;c->x[0]=rngstate;++rngcalls;}
void f_70005c8010(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=sinf(a);memcpy(&c->v[0],&a,4);}
void f_70005c8020(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=cosf(a);memcpy(&c->v[0],&a,4);}
void rt_udf(Cpu*,uint64_t){abort();}
void rt_dispatch(Cpu*){abort();}
void f_70001f17d0(Cpu*);
/* The real campaign ornament observer must decline this typed Babel stage. */
#define CATHERINE_NATIVE_QA_IMPLEMENTATION
#include "native_qa_ornament.h"
#undef CATHERINE_NATIVE_QA_IMPLEMENTATION
/* SHARED_AND_ORIGINAL_CALLBACKS */
#include "native_colosseum_ornament.h"
/* CURRENT_PRODUCER */

static unsigned selected=0;
static unsigned role_changes[10],role_held_changes[10];
static const unsigned offsets[10]={0xa0,0xa0,0x2b58,0x3a18,0xa8,0x1e70,0x3af8,0x58b8,0x7548,0x9458};
static unsigned width(unsigned r){return(r==0||r==2||r==3)?8:16;}
static uint64_t owner(unsigned r){return(uintptr_t)rootbytes+(r<4?0:0x5000);}
static uint64_t widget(unsigned r){return owner(r)+offsets[r];}
static uint64_t descriptor(unsigned r){return widget(r)+(r==1?0xa0:r<4?0x88:0x70);}
static uint64_t parameter(unsigned r,unsigned i){return widget(r)+(r<2?0xb8:r<4?0xa0:0x88)+i*0x70;}
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
static float lf(uint64_t p){float f;uint32_t v=LD32(p);memcpy(&f,&v,4);return f;}
static uint32_t fb(float f){uint32_t v;memcpy(&v,&f,4);return v;}
static Cpu cpu(){memset(stackbytes,0,sizeof stackbytes);Cpu c={};c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);rt_fpcr_sync(&c);return c;}
static void reset(){
 high=false;native_enabled=true;legacy=0;clock_override=false;forbid_world668=false;catherine_timing_publish(0);
 memset(rootbytes,0,sizeof rootbytes);memset(frontendbytes,0,sizeof frontendbytes);memset(app,0,sizeof app);memset(taskbytes,0,sizeof taskbytes);memset(worldbytes,0,sizeof worldbytes);memset(stagebytes,0,sizeof stagebytes);
 put(taskbytes,0,taskclass+16);put(worldbytes,0,stageclass+16);put(worldbytes,0x668,(uintptr_t)stagebytes);put(stagebytes,0,stageclass+16);put(stagebytes,0x18,501u);put(stagebytes,0x1c,1u);
 ST64((uintptr_t)frontendbytes+0x6a20,owner(0));ST64((uintptr_t)frontendbytes+0x6a28,owner(4));ST64(owner(0),0x7000ad4c08ull);ST64(owner(4),0x7000ad4cb0ull);ST64(owner(0)+0x4a10,(uintptr_t)resource);ST64(owner(4)+0xb8e8,(uintptr_t)resource);put(app,0x64,1.f/30);
 for(unsigned r=0;r<10;++r){uint64_t w=widget(r),d=descriptor(r);ST64(d,(uintptr_t)buffer[r]);ST64(d+8,(uintptr_t)otherbuffer[r]);ST32(d+0x10,width(r));ST32(d+0x14,4);ST8(w+(r<4?0x78:0x60),4);
  if(r!=1)for(unsigned i=0;i<(r==0?96:width(r)*4);++i){auto o=parameter(r,i);ST32(o+0x38,0);ST32(o+0x44,fb(.07f+(i%9)*.025f));ST32(o+0x48,fb(.05f));ST32(o+0x4c,fb(.6f));ST32(o+0x60,fb(.03f));ST32(o+0x64,fb(.12f));ST32(o+0x68,fb(.5f));ST32(o+0x6c,fb(.9f));}
  catherine_native_colosseum_fresh(w);
 }
 memset(buffer,0,sizeof buffer);memset(otherbuffer,0,sizeof otherbuffer);rngstate=17;rngcalls=0;
}
static void advance(float step){dt=step;catherine_timing_publish(fb(step));tick=actual_timing_tick();}
static Cpu producer(bool native){
 static void(*const originals[10])(Cpu*)={col_original_203e00,col_original_203e00,col_original_204000,col_original_204140,col_original_20a150,col_original_20a230,col_original_20a310,col_original_20a3f0,col_original_20a4d0,col_original_20a4d0};
 static void(*const currents[10])(Cpu*)={col_current_203e00,col_current_203e00,col_current_204000,col_current_204140,col_current_20a150,col_current_20a230,col_current_20a310,col_current_20a3f0,col_current_20a4d0,col_current_20a4d0};
 Cpu c=cpu();c.x[0]=widget(selected);(native?currents:originals)[selected](&c);assert(c.sp==(uintptr_t)(stackbytes+sizeof stackbytes));return c;
}
static unsigned oracle_byte(unsigned r,unsigned i,float fraction){
 auto o=parameter(r,i);if(lf(o+0x44)>=lf(o+0x4c)){++oracle_checks;return 0;}
 alignas(16)unsigned char clone[0x70];memcpy(clone,(void*)(uintptr_t)o,sizeof clone);auto oldstep=LD32((uintptr_t)app+0x64);auto oldrng=rngstate,oldcalls=rngcalls;bool oldhigh=high,oldtick=tick;
 high=false;tick=true;oracle_override=true;ST32((uintptr_t)app+0x64,fb(fraction*lf((uintptr_t)app+0x64)));Cpu c=cpu();c.x[0]=(uintptr_t)clone;f_70001f0410(&c);float v=lf((uintptr_t)clone+0x38)*255.f;unsigned out=(unsigned)v&255u;
 assert(oldrng==rngstate&&oldcalls==rngcalls);ST32((uintptr_t)app+0x64,oldstep);high=oldhigh;tick=oldtick;oracle_override=false;++oracle_checks;return out;
}
static void paired_frame(bool enabled){
 std::array<unsigned char,sizeof rootbytes> before,after;std::array<unsigned char,sizeof stackbytes> gueststack;
 unsigned char b0[sizeof buffer],b1[sizeof buffer];memcpy(before.data(),rootbytes,sizeof rootbytes);memcpy(b0,buffer,sizeof buffer);auto r0=rngstate,n0=rngcalls;
 write_log.clear();private_stacks.clear();capture_writes=true;Cpu old=producer(false);capture_writes=false;auto ledger=logical_ledger(false);memcpy(after.data(),rootbytes,sizeof rootbytes);memcpy(gueststack.data(),stackbytes,sizeof stackbytes);memcpy(b1,buffer,sizeof buffer);auto r1=rngstate,n1=rngcalls;
 memcpy(rootbytes,before.data(),sizeof rootbytes);memcpy(buffer,b0,sizeof buffer);rngstate=r0;rngcalls=n0;write_log.clear();private_stacks.clear();capture_writes=true;native_enabled=enabled;Cpu now=producer(true);capture_writes=false;
 assert(!memcmp(&old,&now,sizeof old));assert(!memcmp(after.data(),rootbytes,sizeof rootbytes));assert(!memcmp(gueststack.data(),stackbytes,sizeof stackbytes));assert(rngstate==r1&&rngcalls==n1);assert(ledger==logical_ledger(true));
 for(unsigned r=0;r<10;++r){const bool active=r==selected||(selected==0&&r==1);if(!active)assert(!memcmp(b1+r*64,buffer[r],64));if(width(r)==8)assert(!memcmp(b1+r*64+32,buffer[r]+32,32));}
 if(!enabled||!high||legacy)assert(!memcmp(b1,buffer,sizeof buffer));
 else{
  if(memcmp(b1,buffer,sizeof buffer)){++changed_frames;if(!tick)++native_only_frames;}
  for(unsigned r=selected;r<=selected+(selected==0);++r){if(memcmp(b1+r*64,buffer[r],width(r)*4)){++role_changes[r];if(!tick)++role_held_changes[r];}auto&s=catherine_colosseum_ornaments[r];if(!s.valid||s.armed)continue;for(unsigned i=0;i<width(r)*4;++i){assert(s.parameters[i].valid&&s.parameters[i].frame==(uint32_t)(actual_frame_clock()>>32));unsigned index=i/4+width(r)*(i%4);assert(buffer[r][index]==oracle_byte(r,i,s.parameters[i].fraction));}}
 }
 ++frames;
}
static void setup(){reset();high=true;advance(1.f/30);producer(true);advance(1.f/60);producer(true);assert(catherine_colosseum_ornaments[selected].valid&&!catherine_colosseum_ornaments[selected].armed);}
static uint32_t get(){Cpu c=cpu();for(unsigned i=0;i<32;++i){c.x[i]=0x12340000+i;c.v[i]=(u128)(0xdead0000+i)<<64|(0xbeef0000+i);}Cpu original=c;std::array<unsigned char,sizeof rootbytes> old;memcpy(old.data(),rootbytes,sizeof rootbytes);auto rng=rngstate,n=rngcalls;
 auto v=catherine_native_colosseum_curve(&c,selected,descriptor(selected),parameter(selected,0),0,0,LD32(parameter(selected,0)+0x38));assert(!memcmp(&c,&original,sizeof c));assert(!memcmp(old.data(),rootbytes,sizeof rootbytes));assert(rng==rngstate&&n==rngcalls);++edges;return v;}
static void fallback(){assert(get()==LD32(parameter(selected,0)+0x38));}
static void run_edges(){
 for(selected=0;selected<10;++selected){if(selected==1)continue;setup();assert(get()!=LD32(parameter(selected,0)+0x38));
  for(unsigned f=1;f<=11;++f){setup();put(stagebytes,0x1c,f);if(f!=1)fallback();advance(1.f/60);producer(true);advance(1.f/60);producer(true);assert(get()!=LD32(parameter(selected,0)+0x38));}
  setup();native_enabled=false;fallback();setup();high=false;fallback();setup();legacy=1;fallback();
  setup();ST64(owner(selected),0);fallback();setup();ST8(widget(selected)+(selected<4?0x78:0x60),0);fallback();setup();ST64(owner(selected)+(selected<4?0x4a10:0xb8e8),0);fallback();
  setup();ST32(descriptor(selected)+0x10,7);fallback();setup();ST32(descriptor(selected)+0x14,5);fallback();setup();ST64(descriptor(selected),0);fallback();setup();ST64(descriptor(selected)+8,LD64(descriptor(selected)));fallback();
  setup();put(taskbytes,0,0ull);fallback();setup();put(stagebytes,0,0ull);fallback();setup();put(worldbytes,0,0ull);forbid_world668=true;fallback();forbid_world668=false;assert(world_tripwire_reads==0);
  for(unsigned n:{1u,301u,502u,701u}){setup();put(stagebytes,0x18,n);fallback();}for(unsigned f:{0u,12u}){setup();put(stagebytes,0x1c,f);fallback();}
  setup();ST32(parameter(selected,0)+0x44,0x7fc00000u);fallback();setup();ST32(parameter(selected,0)+0x48,fb(-.1f));fallback();setup();ST32(parameter(selected,0)+0x4c,0);fallback();setup();put(app,0x64,0.f);fallback();setup();put(app,0x64,0x7fc00000u);fallback();
  setup();{Cpu c=cpu();c.fpcr=0x400000;assert(catherine_native_colosseum_curve(&c,selected,descriptor(selected),parameter(selected,0),0,0,1234)==1234);++edges;}
  for(uint32_t bad:{fb(-.1f),fb(.2f),0x7fc00000u}){setup();fake_clock=(actual_frame_clock()&0xffffffff00000000ull)+0x100000000ull+bad;clock_override=true;fallback();}
  setup();fake_clock=actual_frame_clock()+0x300000000ull;clock_override=true;fallback();setup();fake_clock=actual_frame_clock()-0x200000000ull;clock_override=true;fallback();
  setup();{auto v=get();advance(0);assert(get()==v);}setup();ST64(descriptor(selected),(uintptr_t)replacement_buffer);fallback();setup();ST64(owner(selected)+(selected<4?0x4a10:0xb8e8),(uintptr_t)replacement_buffer);fallback();
  setup();catherine_native_colosseum_fresh(widget(selected));fallback();assert(catherine_colosseum_ornaments[selected].armed);
 }
}
int main(){
 for(selected=0;selected<10;++selected){if(selected==1)continue;for(unsigned fps:{30u,60u,120u,240u})for(bool enabled:{false,true}){reset();high=fps!=30;for(unsigned i=0;i<fps*2;++i){advance(1.f/fps);paired_frame(enabled);}}
  reset();high=true;for(unsigned i=0;i<100;++i){advance(i%19==0?0.f:(i%3==0?1.f/50:1.f/144));paired_frame(true);}
 }
 assert(changed_frames>3000&&native_only_frames>3000&&oracle_checks>100000);for(unsigned r=0;r<10;++r){assert(role_changes[r]>100);assert(role_held_changes[r]>100);}run_edges();assert(private_writes>0);
 printf("{\"passed\":true,\"actual_producer_frames\":%u,\"native_changed_frames\":%u,\"native_only_frames\":%u,\"actual_f0410_oracle_checks\":%u,\"edge_cases\":%u,\"private_stack_writes\":%u,\"cpu_gueststack_logical_rng_store_ledger_equal\":true,\"each_of_ten_roles_changes_between_authored_ticks\":[",frames,changed_frames,native_only_frames,oracle_checks,edges,private_writes);
 for(unsigned r=0;r<10;++r)printf("%s%u",r?",":"",role_held_changes[r]);puts("]}");
}
