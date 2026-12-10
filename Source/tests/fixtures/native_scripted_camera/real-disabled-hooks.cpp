#include <atomic>
#include <map>
#include <array>
#include <algorithm>
#include "native_byte_response.h"
static unsigned disabled_hook_reads;
template<class T>bool read(uint64_t p,T&v){++disabled_hook_reads;memcpy(&v,mem(p),sizeof v);return true;}
bool block_identity(uint64_t p,uint64_t&vt,uint64_t&model){
 return p>=0x10000&&p<0x7ffffffff000ULL&&read(p,vt)&&vt>=0x7000000000ULL&&vt<0x7001000000ULL&&read(p+0x20,model)&&model>=0x10000&&model<0x7ffffffff000ULL;
}
float block_dt(){uint32_t b=0;float f=0;if(read(0x70031cc1e8ULL,b))memcpy(&f,&b,4);return f;}
struct NativeEnvironment {uint64_t model=0;CatherineNativeByteResponse rgb{},brightness{};uint64_t rgb_epoch=~0ULL,brightness_epoch=~0ULL;};
static std::map<uint64_t,NativeEnvironment> native_environments;
std::atomic<uint64_t> native_environment_updates{0},native_environment_owner{0};
std::atomic<uint32_t> native_environment_rgb{0};
std::atomic<unsigned> native_walk_active{0};
struct NativeActorRecord {uint64_t actor,vt,model,frame,updates;uint32_t category,subtype;float position[3];uint32_t padding;};
NativeActorRecord qa_native_actor_roster[256]{};std::atomic<uint64_t>qa_native_actor_sequence{0};std::atomic<unsigned>qa_native_actor_count{0};
std::atomic<uint64_t>qa_native_class9_calls{0},qa_native_class9_owner{0},qa_native_class9_caller{0},qa_native_class9_vt{0};std::atomic<unsigned>qa_native_class9_mode{0};
struct QaBossEvent{uint64_t owner,caller;uint32_t mode,event,state[5],phase,timer,flags;};QaBossEvent qa_native_boss_events[256]{};std::atomic<unsigned>qa_native_boss_event_count{0};
extern "C" {
void catherine_qa_native_boss_event(uint64_t owner,unsigned mode,unsigned event,uint64_t caller){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_BOSS_EVENTS");return p&&!strcmp(p,"1");}();
 if(!enabled)return;unsigned slot=qa_native_boss_event_count.load(std::memory_order_relaxed);if(slot>=256)return;
 QaBossEvent row{};row.owner=owner;row.caller=caller;row.mode=mode;row.event=event;
 if(!read(owner+0x190,row.state)||!read(owner+0x5e0,row.phase)||!read(owner+0x5e4,row.timer)||!read(owner+0x10,row.flags))return;
 qa_native_boss_events[slot]=row;qa_native_boss_event_count.store(slot+1,std::memory_order_release);
}
void catherine_native_class9_observe(uint64_t owner,unsigned mode,uint64_t caller){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_ACTORS");return p&&strcmp(p,"0");}();
 if(!enabled)return;uint64_t vt=0;read(owner,vt);
 qa_native_class9_owner=owner;qa_native_class9_mode=mode;qa_native_class9_caller=caller;qa_native_class9_vt=vt;++qa_native_class9_calls;
 catherine_qa_native_boss_event(owner,mode,0,caller);
}
void catherine_native_actor_observe(uint64_t actor){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_ACTORS");return p&&strcmp(p,"0");}();
 if(!enabled)return;
 uint64_t vt=0,model=0;uint32_t category=0,subtype=0;std::array<float,3> position{};
 if(!read(actor,vt)||vt<0x7000000000ULL||vt>=0x7001000000ULL||!read(actor+0x20,model)||!model||
    !read(actor+0xe0,category)||!read(actor+0xe4,subtype)||!read(model+0x5d0,position))return;
 for(float p:position)if(!std::isfinite(p))return;
 unsigned count=qa_native_actor_count.load(std::memory_order_relaxed),slot=0;
 while(slot<count&&qa_native_actor_roster[slot].actor!=actor)++slot;
 if(slot>=256)return;
 qa_native_actor_sequence.fetch_add(1,std::memory_order_acq_rel);
 auto& row=qa_native_actor_roster[slot];
 if(row.actor!=actor||row.vt!=vt||row.model!=model)row={actor,vt,model,0,0,category,subtype,{0,0,0},0};
 row.category=category;row.subtype=subtype;
 row.frame=catherine_announcement_frame_clock()>>32;++row.updates;
 std::copy(position.begin(),position.end(),row.position);
 if(slot==count)qa_native_actor_count.store(count+1,std::memory_order_relaxed);
 qa_native_actor_sequence.fetch_add(1,std::memory_order_release);
}
void catherine_native_environment_reset(uint64_t owner){native_environments.erase(owner);}
uint32_t catherine_native_environment_rgb(uint64_t owner,uint32_t source,uint32_t green_bits,uint32_t blue_bits,uint32_t gain_bits){
 uint64_t model=0,vt=0;if(!block_identity(owner,vt,model)||vt!=0x7000ac2fd0ULL)return source;
 uint64_t epoch=catherine_announcement_frame_clock()>>32;
 auto& state=native_environments[owner];
 // Constructor/exit reset owns lifetime; a callback gap can be a pause.
 if(state.model!=model)state=NativeEnvironment{model};
 if(state.rgb_epoch==epoch&&state.rgb.valid&&(source&0xffffffu)==state.rgb.published)return state.rgb.published;
 state.rgb_epoch=epoch;
 float target[3]={1,0,0},gain;memcpy(target+1,&green_bits,4);memcpy(target+2,&blue_bits,4);memcpy(&gain,&gain_bits,4);
 uint32_t value=catherine_native_byte_response(&state.rgb,source,target,gain,block_dt());
 native_environment_owner=owner;native_environment_rgb=value;++native_environment_updates;return value;
}
uint32_t catherine_native_environment_brightness(uint64_t owner,uint32_t source,uint32_t target,uint32_t gain_bits){
 uint64_t model=0,vt=0;if(source>255||target>255||!block_identity(owner,vt,model)||vt!=0x7000ac2fd0ULL)return source;
 const uint64_t epoch=catherine_announcement_frame_clock()>>32;
 auto& state=native_environments[owner];
 // Constructor/exit reset owns lifetime; a callback gap can be a pause.
 if(state.model!=model)state=NativeEnvironment{model};
 if(state.brightness_epoch==epoch&&state.brightness.valid&&(state.brightness.published&255u)==source)return source;
 state.brightness_epoch=epoch;
 float gain;memcpy(&gain,&gain_bits,4);const float normalised=target/255.f;
 const float targets[3]={normalised,normalised,normalised};
 return catherine_native_byte_response(&state.brightness,source*0x10101u,targets,gain,block_dt())&255u;
}
int catherine_native_effects_active(void){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_NATIVE_EFFECTS");return !p||strcmp(p,"0");}();
 if(!enabled||!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;const float dt=block_dt();return read(0x7000d06360ULL,legacy)&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
int catherine_native_environment_active(void){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_NATIVE_ENVIRONMENT");return !p||strcmp(p,"0");}();
 return enabled&&catherine_native_effects_active();
}
}
