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

alignas(16) static unsigned char rootbytes[0x4000], app[0x100], stackbytes[0x2000];
alignas(16) static unsigned char taskbytes[0x100], worldbytes[0x700], stagebytes[0x700];
static unsigned char buffer[64], otherbuffer[64], resource[8], replacement_buffer[64];
static uint64_t task_holder=(uintptr_t)taskbytes, world_holder=(uintptr_t)worldbytes;
static uint64_t app_holder=(uintptr_t)app, task_global=(uintptr_t)&task_holder;
static uint64_t world_global=(uintptr_t)&world_holder, app_global=(uintptr_t)&app_holder;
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
static uint64_t host_stack_marker=0;
template<class T>static void traced_store(uint64_t p,T v){if(capture_writes)write_log.push_back({p,sizeof(T),(u128)v});*(T*)memory(p)=v;}
static std::vector<Write> logical_ledger(bool native) {
    std::vector<Write> out;
    for(auto& w:write_log) {
        if(w.address>=(uintptr_t)buffer&&w.address+w.size<=(uintptr_t)buffer+64)continue;
        if(native&&w.address>host_stack_marker-65536&&w.address+w.size<host_stack_marker+65536){assert(w.size==8);++private_writes;continue;}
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
#define FN_ENTER(a) ((void)0)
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
#include "native_babel_clear_ornament.h"
/* CURRENT_PRODUCER */

template<class T>static void put(unsigned char* p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
static uint64_t widget(){return(uintptr_t)rootbytes+0xa0;}
static uint64_t parameter(unsigned i){return widget()+0x88+(i/4)*0x1c0+(i%4)*0x70;}
static float lf(uint64_t p){uint32_t b=LD32(p);float f;memcpy(&f,&b,4);return f;}
static uint32_t fb(float f){uint32_t b;memcpy(&b,&f,4);return b;}
static Cpu cpu(){memset(stackbytes,0,sizeof stackbytes);Cpu c={};c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);rt_fpcr_sync(&c);return c;}
static void reset() {
    high=false;native_enabled=true;legacy=0;clock_override=false;forbid_world668=false;
    catherine_timing_publish(0);memset(rootbytes,0,sizeof rootbytes);memset(app,0,sizeof app);
    memset(taskbytes,0,sizeof taskbytes);memset(worldbytes,0,sizeof worldbytes);memset(stagebytes,0,sizeof stagebytes);
    put(taskbytes,0,taskclass+16);put(worldbytes,0,stageclass+16);put(worldbytes,0x668,(uintptr_t)stagebytes);
    put(stagebytes,0,stageclass+16);put(stagebytes,0x18,301u);put(stagebytes,0x1c,1u);
    put(rootbytes,0,0x7000ad9260ull);put(rootbytes,0x100,(uint8_t)4);put(rootbytes,0x3b38,(uintptr_t)resource);
    ST64(widget()+0x70,(uintptr_t)buffer);ST64(widget()+0x78,(uintptr_t)otherbuffer);
    ST32(widget()+0x80,16);ST32(widget()+0x84,4);put(app,0x64,1.f/30);
    for(unsigned i=0;i<64;++i){uint64_t o=parameter(i);ST32(o+0x38,0);ST32(o+0x44,fb(.07f+(i%9)*.025f));ST32(o+0x48,fb(.05f));ST32(o+0x4c,fb(.6f));ST32(o+0x60,fb(.03f));ST32(o+0x64,fb(.12f));ST32(o+0x68,fb(.5f));ST32(o+0x6c,fb(.9f));}
    memset(buffer,0,sizeof buffer);memset(otherbuffer,0,sizeof otherbuffer);rngstate=17;rngcalls=0;
    catherine_native_babel_clear_fresh(widget());
}
static void advance(float step){dt=step;catherine_timing_publish(fb(step));tick=actual_timing_tick();}
static Cpu producer(bool native) {Cpu c=cpu();c.x[0]=widget();c.x[30]=0x7000215b2cull;if(native)babel_current(&c);else babel_original(&c);assert(c.sp==(uintptr_t)(stackbytes+sizeof stackbytes));return c;}
static unsigned char oracle_byte(unsigned i,float fraction) {
    alignas(16) unsigned char clone[0x70];memcpy(clone,(void*)(uintptr_t)parameter(i),sizeof clone);
    if(lf(parameter(i)+0x44)>=lf(parameter(i)+0x4c)){++oracle_checks;return 0;}
    bool oldhigh=high,oldtick=tick;uint32_t oldstep=LD32((uintptr_t)app+0x64);auto oldrng=rngstate,oldcalls=rngcalls;
    high=false;tick=true;oracle_override=true;ST32((uintptr_t)app+0x64,fb(fraction*lf((uintptr_t)app+0x64)));
    Cpu c=cpu();c.x[0]=(uintptr_t)clone;c.x[30]=0x7000216050ull;f_70001f0410(&c);
    /* Independent Source-ordered scalar conversion; no candidate helper is called. */
    float v=lf((uintptr_t)clone+0x38);
    switch(i%4){case 0:v=v*4.f;v=v*.25f;v=v*255.f;break;case 1:v=v*3.f;v=v*.25f;v=v*255.f;break;case 2:v=v+v;v=v*.25f;v=v*255.f;break;default:v=v*.25f;v=v*255.f;break;}
    unsigned char out=(unsigned char)(unsigned)v;
    assert(oldrng==rngstate&&oldcalls==rngcalls);ST32((uintptr_t)app+0x64,oldstep);high=oldhigh;tick=oldtick;oracle_override=false;++oracle_checks;return out;
}
static void paired_frame(bool enabled) {
    std::array<unsigned char,sizeof rootbytes> before,after;
    std::array<unsigned char,sizeof stackbytes> gueststack;
    unsigned char oldbuffer[64],authored[64];memcpy(before.data(),rootbytes,sizeof rootbytes);memcpy(oldbuffer,buffer,64);
    auto r0=rngstate,n0=rngcalls;write_log.clear();capture_writes=true;Cpu old=producer(false);capture_writes=false;
    auto ledger=logical_ledger(false);memcpy(after.data(),rootbytes,sizeof rootbytes);memcpy(gueststack.data(),stackbytes,sizeof stackbytes);memcpy(authored,buffer,64);auto r1=rngstate,n1=rngcalls;
    memcpy(rootbytes,before.data(),sizeof rootbytes);memcpy(buffer,oldbuffer,64);rngstate=r0;rngcalls=n0;
    write_log.clear();host_stack_marker=(uintptr_t)&old;capture_writes=true;native_enabled=enabled;Cpu now=producer(true);capture_writes=false;
    assert(!memcmp(&old,&now,sizeof old));assert(!memcmp(after.data(),rootbytes,sizeof rootbytes));assert(!memcmp(gueststack.data(),stackbytes,sizeof stackbytes));assert(rngstate==r1&&rngcalls==n1);assert(ledger==logical_ledger(true));
    if(!enabled||!high||legacy)assert(!memcmp(authored,buffer,64));
    else {
        if(memcmp(authored,buffer,64)) {++changed_frames;if(!tick)++native_only_frames;}
        if(catherine_babel_clear.valid&&!catherine_babel_clear.armed)for(unsigned i=0;i<64;++i){unsigned idx=i/4+16*(i%4);float f=catherine_babel_clear.slots[i].fraction;assert(buffer[idx]==oracle_byte(i,f));}
    }
    ++frames;
}
static void setup(){reset();high=true;advance(1.f/30);producer(true);advance(1.f/60);producer(true);assert(catherine_babel_clear.valid&&!catherine_babel_clear.armed);}
static uint32_t get(){Cpu c=cpu();for(unsigned i=0;i<32;++i){c.x[i]=0x12340000+i;c.v[i]=(u128)(0xdead0000+i)<<64|(0xbeef0000+i);}Cpu original=c;std::array<unsigned char,sizeof rootbytes> old;memcpy(old.data(),rootbytes,sizeof rootbytes);auto r=rngstate,n=rngcalls;auto v=catherine_native_babel_clear_curve(&c,widget(),parameter(0),LD32(parameter(0)+0x38));assert(!memcmp(&c,&original,sizeof c));assert(!memcmp(old.data(),rootbytes,sizeof rootbytes));assert(r==rngstate&&n==rngcalls);++edges;return v;}
static void fallback(){assert(get()==LD32(parameter(0)+0x38));}
static void run_edges(){
    setup();assert(get()!=LD32(parameter(0)+0x38));
    setup();native_enabled=false;fallback();
    setup();high=false;fallback();
    setup();legacy=1;fallback();
    setup();put(rootbytes,0,0ull);fallback();
    setup();put(rootbytes,0x100,(uint8_t)0);fallback();
    setup();put(rootbytes,0x3b38,0ull);fallback();
    setup();ST32(widget()+0x80,15);fallback();
    setup();ST32(widget()+0x84,5);fallback();
    setup();ST64(widget()+0x70,0);fallback();
    setup();ST64(widget()+0x78,(uintptr_t)buffer);fallback();
    setup();put(taskbytes,0,0ull);fallback();
    setup();put(stagebytes,0,0ull);fallback();
    setup();put(worldbytes,0,0ull);forbid_world668=true;fallback();forbid_world668=false;assert(world_tripwire_reads==0);
    for(unsigned n:{1u,302u,501u,701u}){setup();put(stagebytes,0x18,n);fallback();}
    for(unsigned f:{0u,5u}){setup();put(stagebytes,0x1c,f);fallback();}
    for(unsigned f:{1u,2u,3u,4u}){setup();put(stagebytes,0x1c,f);if(f!=1)fallback();advance(1.f/60);producer(true);advance(1.f/60);producer(true);assert(get()!=LD32(parameter(0)+0x38));}
    setup();ST32(parameter(0)+0x44,0x7fc00000u);fallback();
    setup();ST32(parameter(0)+0x48,fb(-.1f));fallback();
    setup();ST32(parameter(0)+0x4c,0);fallback();
    setup();put(app,0x64,0.f);fallback();
    setup();put(app,0x64,0x7fc00000u);fallback();
    setup();{Cpu c=cpu();c.fpcr=0x400000;assert(catherine_native_babel_clear_curve(&c,widget(),parameter(0),1234)==1234);++edges;}
    for(uint32_t bad:{fb(-.1f),fb(.2f),0x7fc00000u}){setup();fake_clock=(actual_frame_clock()&0xffffffff00000000ull)+0x100000000ull+bad;clock_override=true;fallback();}
    setup();fake_clock=actual_frame_clock()+0x300000000ull;clock_override=true;fallback();
    setup();fake_clock=actual_frame_clock()-0x200000000ull;clock_override=true;fallback();
    setup();{auto v=get();advance(0);assert(get()==v);}
    setup();ST64(widget()+0x70,(uintptr_t)replacement_buffer);fallback();
    setup();put(rootbytes,0x3b38,(uintptr_t)replacement_buffer);fallback();
    setup();catherine_native_babel_clear_fresh(widget());fallback();assert(catherine_babel_clear.armed);
    setup();{Cpu c=cpu();auto saved=buffer[0];c.x[30]=0;catherine_native_babel_clear_buffer(&c,widget(),parameter(0),0,0);assert(buffer[0]==saved);++edges;}
}
int main(){
    for(unsigned fps:{30u,60u,120u,240u})for(bool enabled:{false,true}){
        reset();high=fps!=30;
        for(unsigned i=0;i<fps*3;++i){advance(1.f/fps);paired_frame(enabled);}
    }
    reset();high=true;
    for(unsigned i=0;i<300;++i){float step=i%19==0?0.f:(i%3==0?1.f/50:1.f/144);advance(step);paired_frame(true);}
    assert(changed_frames>500&&native_only_frames>500&&oracle_checks>10000);
    run_edges();assert(private_writes>0);
    printf("{\"passed\":true,\"actual_producer_frames\":%u,\"native_changed_frames\":%u,\"native_only_frames\":%u,\"actual_f0410_oracle_checks\":%u,\"edge_cases\":%u,\"private_stack_writes\":%u,\"cpu_gueststack_logical_rng_store_ledger_equal\":true}\n",frames,changed_frames,native_only_frames,oracle_checks,edges,private_writes);
}
