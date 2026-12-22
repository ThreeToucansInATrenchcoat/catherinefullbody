
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <array>
#include <algorithm>
#include <map>
#include <mutex>
#include "native_story_scope.h"
#include "C:/catherine/recomp/Source/platform/host_memory.h"
#include "C:/catherine/recomp/Source/imports/timing-audit/window-area-title-2026-11-18/window_area_title.h"
extern "C" unsigned catherine_timing_tick(void);
extern "C" uint64_t catherine_announcement_frame_clock(void);
extern "C" uint64_t catherine_camera_render_clock(void);
extern "C" int catherine_high_refresh_active(void);
extern "C" int catherine_direct_character_actor(uint64_t);
extern "C" int catherine_direct_character_active(void);
extern "C" void catherine_native_field_observe(uint64_t,uint64_t);
extern "C" void catherine_qa_native_field_phase(uint64_t,uint64_t);
namespace {
#ifdef _WIN32
// Same guarantee as catherine_host_read (an unreadable or stale guest address
// returns false instead of faulting), without a ReadProcessMemory system call
// per field. The block/walk guards issue thousands of these per frame on large
// stages. The copy is reached through an opaque pointer so the call site stays
// an SEH-protected call (the compiler cannot prove it nounwind and drop the
// handler); only memory faults are handled, anything else keeps propagating.
__declspec(noinline) int native_guarded_copy(const void*address,void*out,size_t size){memcpy(out,address,size);return 1;}
int (*volatile native_guarded_copy_entry)(const void*,void*,size_t)=native_guarded_copy;
int native_read_fault(unsigned long code){
 return code==EXCEPTION_ACCESS_VIOLATION||code==EXCEPTION_IN_PAGE_ERROR||code==STATUS_GUARD_PAGE_VIOLATION?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH;
}
int native_guarded_read(const void*address,void*out,size_t size){
 __try{return native_guarded_copy_entry(address,out,size);}
 __except(native_read_fault(GetExceptionCode())){return 0;}
}
int guarded_host_read(const void*address,void*out,size_t size){
 static const bool enabled=[] {const char*p=std::getenv("CATHERINE_NATIVE_GUARDED_READ");return !p||std::strcmp(p,"0");}();
 return enabled?native_guarded_read(address,out,size):catherine_host_read(address,out,size);
}
#else
int guarded_host_read(const void*address,void*out,size_t size){return catherine_host_read(address,out,size);}
#endif
template<class T>bool read(uint64_t p,T& value){return guarded_host_read(reinterpret_cast<const void*>(p),&value,sizeof value)!=0;}
}
extern "C" {
std::atomic<unsigned> native_walk_active{0};
std::atomic<unsigned> native_field_active{0};
std::atomic<unsigned> native_performance_scene{0};
std::atomic<unsigned> native_story_active{0},native_presentation_active{0};
std::atomic<uint64_t> native_field_owner{0},native_field_model{0},native_field_updates{0};
std::atomic<uint64_t> native_walk_frames{0},native_walk_updates{0};
std::atomic<uint32_t> native_walk_step_bits{0};
int catherine_native_walk_sample(void){
 static const bool enabled=[] {const char* p=std::getenv("CATHERINE_NATIVE_WALK");return !p||std::strcmp(p,"0");}();
 unsigned performance_scene=0;
 bool active=false,field=false;if(enabled){auto reader=[](uint64_t p,void* out,size_t n){return p>=0x10000&&n<=0x7fffffffffffULL&&p<=0x7fffffffffffULL-n&&catherine_host_read(reinterpret_cast<const void*>(p),out,n);};const auto area=catherine::window_area::current(reader,true);active=area.kind==catherine::window_area::Area::Puzzle;field=area.kind==catherine::window_area::Area::Pub||area.kind==catherine::window_area::Area::Landing;performance_scene=area.kind==catherine::window_area::Area::Pub?1:active&&area.stage==9&&area.floor==6?2:0;}
 native_performance_scene.store(performance_scene,std::memory_order_release);
 native_field_active.store(field,std::memory_order_release);
 native_walk_active.store(active,std::memory_order_release);if(active)++native_walk_frames;
 // Field producers publish live current-state motion under their separate flag.
 // Retire all render-pose history for that scope without admitting field actors
 // into puzzle-only collision and block code.
 static const bool native_field=[] {const char*p=std::getenv("CATHERINE_NATIVE_FIELD");return !p||std::strcmp(p,"0");}();
 // Scripted model/clip producers already evaluate native elapsed time. Their
 // live event scope must also retire old renderer/camera pose histories.
 static const bool native_story=[] {const char*p=std::getenv("CATHERINE_NATIVE_STORY");return !p||std::strcmp(p,"0");}();
 const bool story=enabled&&native_story&&!active&&!field&&catherine::native_motion::story_scope(
  [](uint64_t p,void*out,size_t n){return catherine_host_read(reinterpret_cast<const void*>(p),out,n)!=0;});
 native_story_active.store(story,std::memory_order_release);
 // Beta's remaining title/menu/transition models already use elapsed SDK
 // producers. Retire presentation history there too; this does not admit any
 // untyped actor into puzzle/field logic. Scope overrides retain comparison paths.
 static const bool native_all=[] {const char*p=getenv("CATHERINE_NATIVE_ALL_SCOPES");return !p||strcmp(p,"0");}();
 const bool retire=active||(field&&native_field)||story||(enabled&&native_all&&native_field&&native_story);
 native_presentation_active.store(retire,std::memory_order_release);return retire;
}
int catherine_beta_performance_scene(void){return int(native_performance_scene.load(std::memory_order_acquire));}
int catherine_native_presentation_enabled(void){return native_presentation_active.load(std::memory_order_acquire)!=0;}
// Subtitle visibility must also work when high-refresh motion is disabled.
int catherine_story_scene_active(void){
 return catherine::native_motion::story_scope(
  [](uint64_t p,void*out,size_t n){return catherine_host_read(reinterpret_cast<const void*>(p),out,n)!=0;});
}
int catherine_native_story_enabled(void){return native_story_active.load(std::memory_order_acquire)!=0;}
int catherine_native_walk_actor(uint64_t actor){
 if(!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active()||actor<0x10000||actor>0x7ffffffff000ULL)return 0;
 uint32_t dt_bits=0;float dt=0;if(!read(0x70031cc1e8ULL,dt_bits))return 0;std::memcpy(&dt,&dt_bits,4);if(!std::isfinite(dt)||dt<0||dt>.1f)return 0;
 uint64_t registry=0,registered=0,vt=0;uint32_t state=0,state2=0,action=0,steps=0;uint8_t legacy=1;
 if(!read(0x7000d06360ULL,legacy)||(legacy&1)||!read(0x7000ccadf0ULL,registry)||!registry||!read(registry,registered)||!read(actor,vt))return 0;
 bool player=registered==actor;
 if(!player&&catherine_direct_character_active()){uint64_t p2=0;player=read(registry+8,p2)&&p2==actor;}
 if(player){static const bool enabled=[](){const char*p=getenv("CATHERINE_DIRECT_PLAYER");return !p||strcmp(p,"0");}();if(!enabled||vt!=0x7000abff90ULL)return 0;}else if(!catherine_direct_character_actor(actor))return 0;
 if(!read(actor+0x18c,state)||!read(actor+0x190,state2)||!read(actor+0x178,action)||!read(actor+0x240,steps)||steps!=1)return 0;
 // Spatial action families shared by players and native puzzle characters, including ice and hanging directions.
 const uint32_t core=state&0x7fffffffU;
 switch(core){case 1:case 5:case 0xb:case 0x11:case 0x21:case 0xc1:case 0x101:case 0x281:case 0x401:case 0x801:case 0x1001:case 0x2001:case 0x4081:case 0x8081:case 0x10001:case 0x010000c1: return 1;default:return 0;}

}
void catherine_qa_native_player_motion(uint64_t,unsigned);
void catherine_native_fall_lifetime(uint64_t);
uint64_t catherine_native_walk_enter(uint64_t actor){catherine_native_fall_lifetime(actor);catherine_qa_native_player_motion(actor,0);if(catherine_native_walk_actor(actor))++native_walk_updates;return 0;}
void catherine_native_walk_leave(uint64_t actor,uint64_t){catherine_qa_native_player_motion(actor,1);}
uint32_t catherine_native_motion_step(uint64_t actor,uint32_t bits){
 if(!catherine_native_walk_actor(actor))return bits;
 float value,dt;uint32_t db;memcpy(&value,&bits,4);if(!read(0x70031cc1e8ULL,db))return bits;memcpy(&dt,&db,4);
 if(!std::isfinite(value))return bits;
 value*=dt*30.f;memcpy(&bits,&value,4);return bits;
}
int catherine_native_walk_hold_age(uint64_t actor){return catherine_native_walk_actor(actor)&&!catherine_timing_tick();}
int catherine_native_field_enabled(void){
 static const bool enabled=[] {const char* p=std::getenv("CATHERINE_NATIVE_FIELD");return !p||std::strcmp(p,"0");}();
 if(!enabled||!native_field_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;uint32_t bits=0;float dt=0;
 if(!read(0x7000d06360ULL,legacy)||(legacy&1)||!read(0x70031cc1e8ULL,bits))return 0;
 std::memcpy(&dt,&bits,4);return std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
void catherine_native_field_note(uint64_t owner,uint64_t model){
 if(!native_field_active.load(std::memory_order_acquire))return;
 native_field_owner.store(owner,std::memory_order_release);native_field_model.store(model,std::memory_order_release);
 if(catherine_native_field_enabled())++native_field_updates;
 catherine_native_field_observe(owner,model);
 catherine_qa_native_field_phase(owner,model);
}
}

// Filename-loaded models do not have numeric IDs. QA keeps their actual load
// path together with a model lifetime and the SDK object that was bound to it.
// All of this is opt-in; no guest data or production resource policy is changed.
namespace {
bool qa_models_enabled(){static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_MODELS");return p&&!strcmp(p,"1");}();return enabled;}
struct QaModelResource {uint64_t serial=0,sdk=0,request=0;bool pending=false;char path[256]{};};
std::mutex qa_model_resource_mutex;
std::map<uint64_t,QaModelResource> qa_model_resources;
uint64_t qa_model_resource_serial=0;
}
extern "C" {
struct QaModelResourceRecord {uint64_t sequence,serial,model,frame,kind;char path[256];};
static_assert(sizeof(QaModelResourceRecord)==296);
__attribute__((used)) QaModelResourceRecord qa_native_model_resources[2048]{};
__attribute__((used)) unsigned qa_native_model_record_stride=112;
__attribute__((used)) unsigned qa_native_model_record_capacity=32768;
std::atomic<uint64_t> qa_native_model_resource_sequence{0},qa_native_model_resource_count{0};
// kind: 0=birth, 1=request, 2=retire, 3=SDK bound, 4=completed request released.
void catherine_qa_native_model_resource(uint64_t model,uint64_t value,unsigned kind){
 if(!qa_models_enabled()||!model||kind>4)return;
 char path[256]{};bool valid=false;
 if(kind==1&&value){
  for(unsigned i=0;i<sizeof path;++i){unsigned char ch=0;if(!read(value+i,ch))break;
   if(!ch){valid=i!=0;break;}if(ch<32||ch>126)break;path[i]=char(ch);
  }
 }
 std::lock_guard<std::mutex> guard(qa_model_resource_mutex);
 if(qa_model_resource_serial==UINT64_MAX){qa_model_resources.clear();return;}
 if(qa_model_resources.size()>65536)qa_model_resources.clear();
 QaModelResourceRecord row{};row.model=model;row.frame=catherine_announcement_frame_clock()>>32;row.kind=kind;
 if(kind==0||kind==2){qa_model_resources.erase(model);row.serial=++qa_model_resource_serial;}
 else if(kind==1){
  QaModelResource next{};next.serial=++qa_model_resource_serial;next.pending=valid;
  if(valid)memcpy(next.path,path,sizeof path);qa_model_resources[model]=next;
  row.serial=next.serial;memcpy(row.path,next.path,sizeof row.path);
 }else{
  auto it=qa_model_resources.find(model);uint64_t actual=0,request=0;
  if(it!=qa_model_resources.end()){
   auto& state=it->second;
   if(kind==4&&!state.pending&&state.sdk&&read(model+0x468,actual)&&actual==state.sdk&&read(model+0x10,request)&&!request){
    state.request=0;row.serial=state.serial;memcpy(row.path,state.path,sizeof row.path);
   }else if(kind==3&&value&&read(model+0x468,actual)&&actual==value&&read(model+0x10,request)&&state.path[0]&&((state.pending&&request)||(!state.pending&&state.sdk==value&&state.request==request))){
    state.sdk=value;state.request=request;state.pending=false;row.serial=state.serial;memcpy(row.path,state.path,sizeof row.path);
   }else qa_model_resources.erase(it);
  }
 }
 auto count=qa_native_model_resource_count.load(std::memory_order_relaxed);row.sequence=count+1;
 qa_native_model_resource_sequence.fetch_add(1,std::memory_order_acq_rel);
 qa_native_model_resources[count%2048]=row;qa_native_model_resource_count.store(count+1,std::memory_order_relaxed);
 qa_native_model_resource_sequence.fetch_add(1,std::memory_order_release);
}
}
namespace {
uint64_t qa_model_resource_identity(uint64_t model){
 std::lock_guard<std::mutex> guard(qa_model_resource_mutex);auto it=qa_model_resources.find(model);uint64_t sdk=0,request=0;
 if(it==qa_model_resources.end()||it->second.pending||!it->second.sdk||!read(model+0x468,sdk)||sdk!=it->second.sdk||!read(model+0x10,request)||request!=it->second.request)return 0;
 return it->second.serial;
}
}

// Optional common model publications cover scripted actors outside the puzzle
// and field registries. This records producer data only; it never changes poses.
extern "C" {
struct QaNativeModel {uint64_t sequence,model,vt,caller,frame;uint32_t ids[4];float position[3],rotation[4];uint32_t clip;float elapsed,delta;uint64_t render_clock,resource_serial;};
static_assert(sizeof(QaNativeModel)==112);
__attribute__((used)) QaNativeModel qa_native_model_records[32768]{};
__attribute__((used)) std::atomic<uint64_t> qa_native_model_sequence{0},qa_native_model_count{0};
void catherine_qa_native_model_observe(uint64_t model,uint64_t caller){
 if(!qa_models_enabled()||qa_native_model_record_stride!=sizeof(QaNativeModel)||qa_native_model_record_capacity!=32768)return;
 QaNativeModel row{};row.model=model;row.caller=caller;row.frame=catherine_announcement_frame_clock()>>32;
 if(!read(model,row.vt)||row.vt<0x7000000000ULL||row.vt>=0x7001000000ULL||
    !read(model+0x5a0,row.ids)||!read(model+0x5d0,row.position)||!read(model+0x5f0,row.rotation))return;
 for(float value:row.position)if(!std::isfinite(value))return;
 for(float value:row.rotation)if(!std::isfinite(value))return;
 uint64_t parent=0,ctrl=0,entries=0;uint16_t slot=0,index=0;uint32_t clip=~0u;
 row.clip=~0u;
 if(read(model+0x468,parent)&&parent&&read(parent+0x70,ctrl)&&ctrl&&read(ctrl+0x66,slot)&&slot<4&&
    read(ctrl+0x24+slot*16,index)&&index<4096&&read(ctrl+8,entries)&&entries&&
    read(ctrl+0x20,clip)&&read(entries+index*32+4,row.elapsed)&&
    std::isfinite(row.elapsed)&&row.elapsed>=0&&row.elapsed<3600)row.clip=clip;
 uint32_t bits=0;read(0x70031cc1e8ULL,bits);memcpy(&row.delta,&bits,4);
 row.render_clock=catherine_camera_render_clock();row.resource_serial=qa_model_resource_identity(model);
 const auto count=qa_native_model_count.load(std::memory_order_relaxed);row.sequence=count+1;
 qa_native_model_sequence.fetch_add(1,std::memory_order_acq_rel);
 qa_native_model_records[count%32768]=row;qa_native_model_count.store(count+1,std::memory_order_relaxed);
 qa_native_model_sequence.fetch_add(1,std::memory_order_release);
}
}

// Owned-process actor inventory. It observes the actual stage update entry,
// including bosses outside the ordinary sheep/block collection lists.
namespace {
struct NativeActorRecord {
 uint64_t actor,vt,model,frame,updates;
 uint32_t category,subtype;
 float position[3];uint32_t padding;
};
static_assert(sizeof(NativeActorRecord)==64);
}
extern "C" {
__attribute__((used)) NativeActorRecord qa_native_actor_roster[256]{};
std::atomic<uint64_t> qa_native_actor_sequence{0};
std::atomic<unsigned> qa_native_actor_count{0};
__attribute__((used)) std::atomic<uint64_t> qa_native_class9_calls{0},qa_native_class9_owner{0},qa_native_class9_caller{0},qa_native_class9_vt{0};
__attribute__((used)) std::atomic<unsigned> qa_native_class9_mode{0};
struct QaBossEvent {uint64_t owner,caller;uint32_t mode,event,state[5],phase,timer,flags;};
static_assert(sizeof(QaBossEvent)==56);
__attribute__((used)) QaBossEvent qa_native_boss_events[256]{};
__attribute__((used)) std::atomic<unsigned> qa_native_boss_event_count{0};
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
// Opt-in coherent player publications, including logical state transitions.
// The before/after records share the producer thread; external QA can distinguish
// a changed action from asynchronous model/clip reads without altering gameplay.
struct QaPlayerMotion {
 uint64_t sequence,actor,model,frame;
 uint32_t event,state,flags,action,age,steps,clip,tick;
 float position[3],velocity[3],fall_step,clip_time,delta;
 int32_t grid[3];
};
static_assert(sizeof(QaPlayerMotion)==112);
__attribute__((used)) QaPlayerMotion qa_native_player_motion_records[4096]{};
__attribute__((used)) std::atomic<uint64_t> qa_native_player_motion_sequence{0},qa_native_player_motion_count{0};
void catherine_qa_native_player_motion(uint64_t actor,unsigned event){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_PLAYER_MOTION");return p&&!strcmp(p,"1");}();
 static const bool characters=[] {const char*p=getenv("CATHERINE_QA_NATIVE_CHARACTER_MOTION");return p&&!strcmp(p,"1");}();
 if(!enabled&&!characters)return;
 uint64_t registry=0,registered[2]{},vt=0;
 if(!read(0x7000ccadf0ULL,registry)||!registry||!read(registry,registered)||!read(actor,vt))return;
 const bool player=(actor==registered[0]||actor==registered[1])&&vt==0x7000abff90ULL;
 if(!player){uint64_t getter=0;uint32_t steps=0;
  // This observer also runs on the 30 FPS reference, where native admission
  // is intentionally off. Qualify the common actor layout, not its native flag.
  if(!characters||vt<0x7000000000ULL||vt>=0x7001000000ULL||!read(vt+0x60,getter)||getter!=0x70001bf390ULL||
     !read(actor+0x240,steps)||steps!=1)return;
 }else if(!enabled)return;
 QaPlayerMotion row{};row.actor=actor;row.event=event;row.frame=catherine_announcement_frame_clock()>>32;row.tick=catherine_timing_tick();
 if(!read(actor+0x20,row.model)||!row.model||!read(actor+0x18c,row.state)||!read(actor+0x190,row.flags)||
    !read(actor+0x178,row.action)||!read(actor+0x17c,row.age)||!read(actor+0x240,row.steps)||
    !read(row.model+0x5d0,row.position)||!read(actor+0x160,row.velocity)||!read(actor+0x188,row.fall_step)||
    !read(actor+0x138,row.grid)||!read(0x70031cc1e8ULL,row.delta))return;
 uint64_t parent=0,ctrl=0,entries=0;uint16_t slot=0,index=0;row.clip=UINT32_MAX;
 if(read(row.model+0x468,parent)&&parent&&read(parent+0x70,ctrl)&&ctrl&&read(ctrl+0x66,slot)&&slot<4&&
    read(ctrl+0x24+16*slot,index)&&index<4096&&read(ctrl+8,entries)&&entries){
  read(ctrl+0x20,row.clip);read(entries+32*uint64_t(index)+4,row.clip_time);
 }
 const auto count=qa_native_player_motion_count.load(std::memory_order_relaxed);row.sequence=count+1;
 qa_native_player_motion_sequence.fetch_add(1,std::memory_order_acq_rel);
 qa_native_player_motion_records[count%4096]=row;
 qa_native_player_motion_count.store(count+1,std::memory_order_relaxed);
 qa_native_player_motion_sequence.fetch_add(1,std::memory_order_release);
}
// Capture component, published model and clip clock on the producer thread.
// External readers use the sequence counter, rather than mixing live frames.
struct QaFieldPhase {uint64_t owner,model,frame;float position[3],component[3],target[3];uint32_t clip;float elapsed,delta;};
static_assert(sizeof(QaFieldPhase)==72);
__attribute__((used)) QaFieldPhase qa_native_field_phase{};
__attribute__((used)) std::atomic<uint64_t> qa_native_field_phase_sequence{0};
void catherine_qa_native_field_phase(uint64_t owner,uint64_t model){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_FIELD_PHASE");return p&&!strcmp(p,"1");}();
 if(!enabled)return;
 QaFieldPhase row{};row.owner=owner;row.model=model;row.frame=catherine_announcement_frame_clock()>>32;
 uint64_t parent=0,ctrl=0,entries=0;uint16_t slot=0,index=0;
 if(!read(model+0x5d0,row.position)||!read(owner+0x30,row.component)||!read(owner+0x50,row.target)||!read(0x70031cc1e8ULL,row.delta)||
    !read(model+0x468,parent)||!parent||!read(parent+0x70,ctrl)||!ctrl||
    !read(ctrl+0x66,slot)||slot>=4||!read(ctrl+0x24+slot*16,index)||index>=4096||
    !read(ctrl+8,entries)||!entries||!read(ctrl+0x20,row.clip)||!read(entries+index*32+4,row.elapsed))return;
 if(!std::isfinite(row.elapsed)||row.elapsed<0||row.elapsed>=3600)return;
 for(float f:row.position)if(!std::isfinite(f))return;
 for(float f:row.component)if(!std::isfinite(f))return;
 qa_native_field_phase_sequence.fetch_add(1,std::memory_order_acq_rel);
 qa_native_field_phase=row;
 qa_native_field_phase_sequence.fetch_add(1,std::memory_order_release);
}
struct NativeFieldRecord {uint64_t owner,vt,model,frame,updates;uint32_t ids[4];float position[3],target[3],yaw;uint32_t padding;};
static_assert(sizeof(NativeFieldRecord)==88);
__attribute__((used)) NativeFieldRecord qa_native_field_roster[256]{};
__attribute__((used)) std::atomic<uint64_t> qa_native_field_sequence{0};
__attribute__((used)) std::atomic<unsigned> qa_native_field_count{0};
void catherine_native_field_observe(uint64_t owner,uint64_t model){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_FIELDS");return p&&strcmp(p,"0");}();
 if(!enabled)return;NativeFieldRecord next{};next.owner=owner;next.model=model;
 if(!read(owner,next.vt)||!read(model+0x5a0,next.ids)||!read(model+0x5d0,next.position)||
    !read(owner+0x50,next.target)||!read(owner+0xb0,next.yaw))return;
 for(float f:next.position)if(!std::isfinite(f))return;
 unsigned count=qa_native_field_count.load(std::memory_order_relaxed),slot=0;
 while(slot<count&&qa_native_field_roster[slot].owner!=owner)++slot;
 if(slot>=256)return;
 qa_native_field_sequence.fetch_add(1,std::memory_order_acq_rel);
 auto& row=qa_native_field_roster[slot];
 next.frame=catherine_announcement_frame_clock()>>32;next.padding=native_field_active.load(std::memory_order_acquire);
 next.updates=(row.owner==owner&&row.model==model&&row.vt==next.vt)?row.updates+1:1;
 row=next;if(slot==count)qa_native_field_count.store(count+1,std::memory_order_relaxed);
 qa_native_field_sequence.fetch_add(1,std::memory_order_release);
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
}

extern "C" {
std::atomic<uint64_t> native_camera_owner{0},native_camera_calls{0},native_camera_updates{0};
std::atomic<unsigned> native_camera_layout{0};
int catherine_native_camera_active(void){
 static const bool enabled=[] {const char* p=std::getenv("CATHERINE_NATIVE_CAMERA");return !p||std::strcmp(p,"0");}();
 if(!enabled||!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
 uint32_t bits=0;uint8_t legacy=1;float dt;
 if(!read(0x7000d06360ULL,legacy)||(legacy&1)||!read(0x70031cc1e8ULL,bits))return 0;
 std::memcpy(&dt,&bits,4);return std::isfinite(dt)&&dt>=0.f&&dt<=.1f;
}
void catherine_native_camera_note(uint64_t owner,unsigned layout){
 if(!native_walk_active.load(std::memory_order_acquire))return;
 native_camera_owner.store(owner,std::memory_order_release);native_camera_layout.store(layout);++native_camera_calls;
 if(catherine_native_camera_active())++native_camera_updates;
}
}

extern "C" uint32_t catherine_native_camera_step(uint32_t bits){if(!catherine_native_camera_active())return bits;float value,dt;uint32_t db;memcpy(&value,&bits,4);if(!read(0x70031cc1e8ULL,db))return bits;memcpy(&dt,&db,4);if(!std::isfinite(value))return bits;value*=dt*30.f;memcpy(&bits,&value,4);return bits;}

#include <map>
#include "native_byte_response.h"
#include "native_fall_impulse.h"
#include <array>
#include <algorithm>
#include <map>
#include <mutex>
namespace {
struct BlockMotion {
 uint64_t vt=0,model=0,owner=0,epoch=~0ULL,fall_epoch=~0ULL;
 std::array<uint32_t,7> key{};
 double phase=0;uint32_t counter=0,duration=0;bool phase_valid=false;
 uint8_t linked_group=0;int32_t linked_cell_y=0;bool linked_freefall=false;
};
std::map<uint64_t,BlockMotion> blocks;
struct TurnMotion {uint64_t model=0,epoch=~0ULL;uint32_t angle=0,duration=0,counter=0;double phase=0;float step=0;};
std::map<uint64_t,TurnMotion> turns;
uint64_t block_stage=0;uint32_t block_stage_id=0,block_floor=0;
bool block_context(){
 uint64_t holder=0,manager=0,stage=0;uint32_t id=0,floor=0;
 if(!read(0x7000cca5d8ULL,holder)||!holder||!read(holder,manager)||!manager||!read(manager+0x668,stage)||!stage||!read(stage+0x18,id)||!read(stage+0x1c,floor))return false;
 if(stage!=block_stage||id!=block_stage_id||floor!=block_floor){blocks.clear();turns.clear();block_stage=stage;block_stage_id=id;block_floor=floor;}
 return true;
}
bool block_identity(uint64_t p,uint64_t&vt,uint64_t&model){
 return p>=0x10000&&p<0x7ffffffff000ULL&&read(p,vt)&&vt>=0x7000000000ULL&&vt<0x7001000000ULL&&read(p+0x20,model)&&model>=0x10000&&model<0x7ffffffff000ULL;
}
bool linked_block_identity(uint64_t p,const BlockMotion&b,uint32_t&flags){
 uint64_t vt=0,model=0,model_vt=0;
 return b.linked_group&&block_identity(p,vt,model)&&vt==0x7000ac0c40ULL&&vt==b.vt&&model==b.model&&
        read(model,model_vt)&&model_vt==0x70009f5a10ULL&&read(p+0xec,flags);
}
// Native group membership is removed from blocks as they leave the grid. Keep
// only its authored cell offset for that fall lifetime, never rendered poses.
// A linked piece can mix continuous freefall below the grid with one-cell
// settling above it; these must consume the same freshly evaluated transform.
void linked_block_note(uint64_t p,BlockMotion&b,uint32_t flags){
 if((block_stage_id!=701&&block_stage_id!=702)||b.vt!=0x7000ac0c40ULL){b.linked_group=0;return;}
 uint8_t group=0;int32_t cell_y=0;
 if(!read(p+0xf0,group)||!read(p+0x10c,cell_y))return;
 if(group&&group!=b.linked_group){b.linked_group=group;b.linked_cell_y=cell_y;b.linked_freefall=false;}
 if(!b.linked_group)return;
 if(flags&0x80u)b.linked_freefall=true;
 bool falling=false;
 for(const auto&[other,state]:blocks){uint32_t f=0;
  if(state.linked_group==b.linked_group&&linked_block_identity(other,state,f)&&(f&0xa0u)){falling=true;break;}
 }
 if(falling)return;
 const uint8_t completed=b.linked_group;
 for(auto&[other,state]:blocks){uint32_t f=0;uint8_t current=0;int32_t y=0;
  if(state.linked_group==completed&&linked_block_identity(other,state,f)&&read(other+0xf0,current)&&read(other+0x10c,y)){
   state.linked_group=current;state.linked_cell_y=y;state.linked_freefall=false;
  }
 }
}
bool linked_block_position(uint64_t p,const BlockMotion&b,std::array<float,3>&position){
 if((block_stage_id!=701&&block_stage_id!=702)||!b.linked_group)return false;
 uint32_t flags=0;if(!linked_block_identity(p,b,flags)||(flags&0x42u))return false;
 const BlockMotion*anchor=nullptr;uint64_t anchor_p=0;
 for(const auto&[other,state]:blocks){uint32_t f=0;
  if(state.linked_group!=b.linked_group||!state.linked_freefall||state.linked_cell_y>=b.linked_cell_y||
     !linked_block_identity(other,state,f)||(f&0x42u))continue;
  if(!anchor||state.linked_cell_y<anchor->linked_cell_y){anchor=&state;anchor_p=other;}
 }
 if(!anchor)return false;
 uint64_t scale_holder=0;float scale=0,anchor_y=0;
 if(!read(0x7000ccac98ULL,scale_holder)||!scale_holder||!read(scale_holder,scale)||
    !std::isfinite(scale)||scale<=0||scale>10000||!read(anchor->model+0x5d4,anchor_y)||
    !std::isfinite(anchor_y)||!read(b.model+0x5d0,position))return false;
 const int64_t cells=int64_t(b.linked_cell_y)-anchor->linked_cell_y;
 if(cells<=0||cells>128)return false;
 position[1]=anchor_y+float(cells)*scale;
 // In Remix 34 a late push can catch the upper cells while the bottom
 // of the piece is already falling outside the grid. A stationary cell
 // must finish at its committed height even if the old anchor keeps falling.
 if((flags&0xe3u)==1u){
  int32_t y=0;
  if(!read(p+0x10c,y))return false;
  if(y>=0)position[1]=float(y)*scale;
 }
 for(float value:position)if(!std::isfinite(value))return false;
 // Both identities must still match after the transform reads.
 return linked_block_identity(anchor_p,*anchor,flags)&&linked_block_identity(p,b,flags);
}
// Block 368 is the native transaction owner; 700 is the actor's reciprocal link.
// Use the live clip clock (including native playback speed), not a second timer.
bool rapunzel_authored_slide(uint64_t block){
 uint32_t kind=0;return (block_stage_id==701||block_stage_id==702)&&read(block+0xe0,kind)&&kind==4;
}
bool interaction_owner(uint64_t block,uint64_t& actor){
 uint32_t state=0;uint64_t linked=0;
 // Rapunzel kind4 deliberately keeps sliding after its short effort clip and
 // releases the actor first. Preserve that authored duration/unlock ordering.
 return !rapunzel_authored_slide(block)&&read(block+0x368,actor)&&actor&&catherine_native_walk_actor(actor)&&read(actor+0x18c,state)&&
        (state==5||state==0xb)&&read(actor+0x700,linked)&&linked==block;
}
bool interaction_phase(uint64_t block,unsigned duration,double& phase){
 uint64_t actor=0,model=0,parent=0,ctrl=0,entries=0,lengths=0;uint16_t slot=0,index=0;uint32_t clip=0;float seconds=0,length=0;
 if(!interaction_owner(block,actor)||!read(actor+0x20,model)||!model||!read(model+0x468,parent)||!parent||
    !read(parent+0x70,ctrl)||!ctrl||!read(ctrl+0x66,slot)||slot>3||!read(ctrl+0x24+slot*16,index)||
    !read(ctrl+8,entries)||!entries||!read(entries+uint64_t(index)*32+4,seconds)||!std::isfinite(seconds)||seconds<0||seconds>30)return false;
 if(!read(ctrl+0x20,clip)||clip>=4096||!read(actor+0xd8,lengths)||!lengths||!read(lengths+uint64_t(clip)*4,length)||!std::isfinite(length)||length<=0||length>30)return false;
 phase=double(seconds)/double(length)*duration;return true;
}
// The stage defers spatial-map publication until its next topology pass.
// Logical block coordinates can already be committed while the old cell still
// points at it. Do not let a new climb plan consume that stale occupancy.
bool interaction_grid_ready(uint64_t block){
 uint64_t holder=0,manager=0,grid=0;std::array<int32_t,3> from{},to{};
 if(!read(0x7000ccac90ULL,holder)||!holder||!read(holder,manager)||!manager||!read(manager+0x78260,grid)||!grid||
    !read(block+0x120,from)||!read(block+0x108,to))return true;
 if(from==to)return true;
 auto cell=[&](const std::array<int32_t,3>&p){auto wrap=[](int32_t n,int m){int r=n%m;return r<0?r+m:r;};
  return grid+0x38+uint64_t(wrap(p[1],48))*0x2800+uint64_t(wrap(p[2],16))*0x280+uint64_t(wrap(p[0],16))*0x28;};
 uint64_t old_owner=0,new_owner=0;uint32_t flags=0;
 if(!read(cell(from)+0x18,old_owner)||!read(cell(to)+0x18,new_owner)||!read(cell(to)+0x10,flags))return true;
 return old_owner!=block&&new_owner==block&&(flags&1);
}
float block_dt(){uint32_t b=0;float f=0;if(read(0x70031cc1e8ULL,b))memcpy(&f,&b,4);return f;}
bool block_render_paused(){
 uint64_t holder=0,task=0,klass=0,vt=0;uint32_t phase=0;
 return read(0x7000ccb640ULL,holder)&&holder&&read(holder,task)&&task&&
        read(0x7000ccb638ULL,klass)&&klass&&read(task,vt)&&vt==klass+16&&
        read(task+8,phase)&&phase==34;
}
}
extern "C" {
std::atomic<uint64_t> native_block_calls{0},native_block_phase_updates{0},native_block_fall_updates{0},native_block_last{0};
std::atomic<uint32_t> native_block_last_flags{0},native_block_last_phase{0};
int catherine_native_block_active(void){
 static const bool enabled=[](){const char*p=getenv("CATHERINE_NATIVE_BLOCKS");return !p||strcmp(p,"0");}();
 if(!enabled||!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active()||block_render_paused())return 0;
 uint8_t legacy=1;const float dt=block_dt();return read(0x7000d06360ULL,legacy)&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;
}

unsigned catherine_native_turn_step(uint64_t p,unsigned bits){
 if(!catherine_native_walk_actor(p)||!block_context())return bits;
 uint64_t vt=0,model=0;uint32_t count=0,duration=0,angle=0;
 if(!block_identity(p,vt,model)||!read(p+0x87c,count)||!read(p+0x880,duration)||!read(p+0x118,angle)||!duration)return bits;
 auto& t=turns[p];
 if(t.model!=model||t.duration!=duration||t.angle!=angle||t.counter!=count){t={};t.model=model;t.duration=duration;t.angle=angle;t.counter=count;t.phase=count;t.epoch=~0ULL;}
 const uint64_t epoch=native_walk_frames.load(std::memory_order_relaxed);
 if(t.epoch!=epoch){t.step=float((std::min)((std::max)(0.,double(duration)-t.phase),double(block_dt())*30.));t.phase+=t.step;t.epoch=epoch;}
 float value;memcpy(&value,&bits,4);value*=t.step;memcpy(&bits,&value,4);return bits;
}
unsigned catherine_native_turn_advance(uint64_t p,unsigned count){
 auto it=turns.find(p);if(!catherine_native_walk_actor(p)||it==turns.end())return count+1;
 auto&t=it->second;t.counter=unsigned(std::floor(t.phase+1e-6));return t.counter;
}
unsigned catherine_native_interaction_ready(uint64_t actor,unsigned animation_done){
 if(!animation_done||!catherine_native_block_active()||!catherine_native_walk_actor(actor))return animation_done;
 if(!block_context())return animation_done;
 uint64_t block=0,owner=0;uint32_t flags=0;
 if(!read(actor+0x700,block)||!block||!read(block+0xec,flags))return animation_done;
 if(rapunzel_authored_slide(block))return animation_done;
 if(!interaction_owner(block,owner)||owner!=actor){
  auto it=blocks.find(block);uint64_t vt=0,model=0;
  if(it==blocks.end()||it->second.owner!=actor||!block_identity(block,vt,model)||vt!=it->second.vt||model!=it->second.model)return animation_done;
 }
 return !(flags&2)&&interaction_grid_ready(block)?animation_done:0;
}
void catherine_native_block_forget(uint64_t p){blocks.erase(p);}
void catherine_native_block_note(uint64_t p){
 if(!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active()||!block_context())return;
 uint64_t vt=0,model=0;if(!block_identity(p,vt,model))return;
 auto&b=blocks[p];if(b.vt!=vt||b.model!=model){b=BlockMotion{};b.vt=vt;b.model=model;}
 ++native_block_calls;uint32_t flags=0;read(p+0xec,flags);
 linked_block_note(p,b,flags);
 if(flags&0xe2){native_block_last=p;native_block_last_flags=flags;}
}
unsigned catherine_native_block_group_list(uint64_t*out,unsigned cap){
 if(!catherine_native_block_active()||!block_context()||(block_stage_id!=701&&block_stage_id!=702))return 0;
 unsigned n=0;for(auto&[p,b]:blocks){uint32_t flags=0;if(linked_block_identity(p,b,flags))linked_block_note(p,b,flags);}
 for(const auto&[p,b]:blocks){std::array<float,3> position{};if(n<cap&&linked_block_position(p,b,position))out[n++]=p;}
 return n;
}
unsigned catherine_native_block_group_position(uint64_t p,uint32_t*out){
 if(!out||!catherine_native_block_active()||!block_context())return 0;
 const auto it=blocks.find(p);std::array<float,3> position{};
 if(it==blocks.end()||!linked_block_position(p,it->second,position))return 0;
 memcpy(out,position.data(),sizeof position);return 1;
}
unsigned catherine_native_block_list(uint64_t*out,unsigned cap){
 if(!catherine_native_block_active()||!block_context())return 0;
 unsigned n=0;for(auto it=blocks.begin();it!=blocks.end();){uint64_t vt=0,model=0;uint32_t flags=0;
  if(!block_identity(it->first,vt,model)||vt!=it->second.vt||model!=it->second.model||!read(it->first+0xec,flags)){it=blocks.erase(it);continue;}
  if((flags&0xe2)&&n<cap)out[n++]=it->first;++it;
 }return n;
}
unsigned catherine_native_block_advance(uint64_t p,unsigned counter,unsigned duration){
 if(!catherine_native_block_active())return counter+1;
 catherine_native_block_note(p);auto it=blocks.find(p);if(it==blocks.end())return counter+1;
 auto&b=it->second;std::array<uint32_t,7> key{};for(unsigned i=0;i<3;i++){read(p+0x108+4*i,key[i]);read(p+0x138+4*i,key[i+3]);}read(p+0xec,key[6]);key[6]&=0x100000a2;
 const bool fresh=!b.phase_valid||b.key!=key||counter!=b.counter;
 if(fresh){b.phase=counter;b.counter=counter;b.key=key;b.phase_valid=true;b.epoch=~0ULL;b.owner=0;}
 // A one-cell settling transaction performs its first full authored step in
 // the same ordered call that creates it. Starting that call with only a
 // render fraction adds a simulation tick to every cell in a falling column.
 // Subsequent visual steps stay fractional; commits still use the stage tick.
 const bool settling=duration==10&&(key[6]&0xa2u)==0x20u;
 // A Rapunzel push can move both a linked piece and independent blocks
 // resting on it (Remix 22). Publish all their cells in the ordered stage
 // pass, or one block can overwrite a neighbour before it vacates the cell.
 // Keep the separate long-slide clock for kind 4.
 const bool rapunzel_move=(block_stage_id==701||block_stage_id==702)&&
                          (key[6]&2u)&&!rapunzel_authored_slide(p);
 const bool tick_commit=settling||rapunzel_move;
 const bool first_tick=fresh&&tick_commit&&catherine_timing_tick()&&block_dt()>0.f;
 b.duration=duration;
 uint64_t owner=0;if(interaction_owner(p,owner))b.owner=owner;
 uint64_t epoch=native_walk_frames.load(std::memory_order_relaxed);
 if(b.epoch!=epoch){
  double clip_phase=0;
  if(!rapunzel_move&&interaction_phase(p,duration,clip_phase))b.phase=(std::max)(b.phase,clip_phase);
  else b.phase+=first_tick?1.:double(block_dt())*30.;
  if(tick_commit&&catherine_timing_tick()&&block_dt()>0.f)++b.counter;
  b.epoch=epoch;++native_block_phase_updates;
 }
 // Settling topology follows authored ticks, not rounded fractional drawing
 // time. A tiny elapsed-time deficit must not postpone a whole falling column.
 if(!tick_commit)b.counter=unsigned(std::floor(b.phase+1e-6));float phase=float(b.phase);uint32_t bits;memcpy(&bits,&phase,4);native_block_last_phase=bits;return b.counter;
}
unsigned catherine_native_block_phase(uint64_t p,unsigned counter){
 auto it=blocks.find(p);float phase=it!=blocks.end()&&it->second.phase_valid?float((std::min)(it->second.phase,double(it->second.duration))):float(counter);unsigned b;memcpy(&b,&phase,4);return b;
}
unsigned catherine_native_block_step(uint64_t p,unsigned bits){
 if(!catherine_native_block_active())return bits;
 catherine_native_block_note(p);auto it=blocks.find(p);if(it==blocks.end())return bits;
 auto&b=it->second;uint64_t epoch=native_walk_frames.load(std::memory_order_relaxed);float speed;memcpy(&speed,&bits,4);if(!std::isfinite(speed))return 0;
 if(b.fall_epoch==epoch)return 0;b.fall_epoch=epoch;speed*=block_dt()*30.f;memcpy(&bits,&speed,4);++native_block_fall_updates;return bits;
}
struct NativeFallImpulse {uint64_t model=0,epoch=~0ULL;CatherineNativeFallImpulse impulse{};uint32_t result=0;};
static std::map<uint64_t,NativeFallImpulse> native_fall_impulses;
void catherine_native_fall_lifetime(uint64_t owner){
 auto found=native_fall_impulses.find(owner);if(found==native_fall_impulses.end())return;
 uint32_t state=0,action=0;
 if(!read(owner+0x18c,state)||!read(owner+0x178,action)||action!=11u||
    ((state&0x7fffffffU)!=0x801u&&(state&0x7fffffffU)!=0x1400001u))native_fall_impulses.erase(found);
}

uint32_t catherine_native_fall_step(uint64_t owner,uint32_t bits){
 catherine_qa_native_player_motion(owner,2);
 uint64_t vt=0,model=0;uint32_t state=0,flags=0,action=0;
 if(!catherine_native_walk_actor(owner)||!block_identity(owner,vt,model)||vt!=0x7000abff90ULL||
    !read(owner+0x18c,state)||!read(owner+0x190,flags)||!read(owner+0x178,action)||
    (state&0x7fffffffU)!=0x801u||(flags&~1u)!=0||action!=11u)return catherine_native_motion_step(owner,bits);
 const uint64_t epoch=catherine_announcement_frame_clock()>>32;
 auto& saved=native_fall_impulses[owner];
 if(saved.model!=model)saved={model,~0ULL,{}};
 if(saved.epoch==epoch)return saved.result;
 float source;memcpy(&source,&bits,4);
 const float result=catherine_native_fall_impulse(&saved.impulse,source,block_dt());
 saved.epoch=epoch;memcpy(&saved.result,&result,4);return saved.result;
}
std::atomic<uint64_t> native_effect_updates{0},native_effect_last_owner{0};
std::atomic<uint64_t> qa_effect_job_updates{0},qa_effect_job_owner{0},qa_effect_job_caller{0};
std::atomic<uint64_t> native_script_camera_updates{0},native_script_camera_owner{0};
std::atomic<uint32_t> native_script_camera_mode{0},native_script_camera_phase{0};
std::atomic<uint64_t> qa_native_script_camera_owner{0},qa_native_script_camera_calls{0};
void catherine_native_script_camera_observe(uint64_t owner){
 static const bool qa=[] {const char*p=getenv("CATHERINE_QA_NATIVE_CAMERA");return p&&strcmp(p,"0");}();
 if(qa){qa_native_script_camera_owner=owner;++qa_native_script_camera_calls;}
}
int catherine_native_script_camera_active(void){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_NATIVE_SCRIPT_CAMERAS");return !p||strcmp(p,"0");}();
 if(!enabled||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;float dt=block_dt();return read(0x7000d06360ULL,legacy)&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
void catherine_native_script_camera_note(uint64_t owner,unsigned mode,float phase){
 native_script_camera_owner=owner;native_script_camera_mode=mode;uint32_t b;memcpy(&b,&phase,4);native_script_camera_phase=b;++native_script_camera_updates;
}
struct NativeEnvironment {uint64_t model=0;CatherineNativeByteResponse rgb{},brightness{};uint64_t rgb_epoch=~0ULL,brightness_epoch=~0ULL;};
static std::map<uint64_t,NativeEnvironment> native_environments;
std::atomic<uint64_t> native_environment_updates{0},native_environment_owner{0};
std::atomic<uint32_t> native_environment_rgb{0};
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
// The recovery callback also publishes a byte-valued display brightness.
// Preserve its authored rounding, rather than rounding every fractional step.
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
std::atomic<uint64_t> native_scalar_updates{0},native_scalar_owner{0};
int catherine_native_visual_active(void){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_NATIVE_VISUALS");return !p||strcmp(p,"0");}();
 if(!enabled||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;float dt=block_dt();return read(0x7000d06360ULL,legacy)&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
uint32_t catherine_native_visual_step(uint64_t owner,uint32_t bits){
 if(!catherine_native_visual_active())return bits;
 float value;memcpy(&value,&bits,4);if(!std::isfinite(value))return bits;
 value*=block_dt()*30.f;memcpy(&bits,&value,4);native_scalar_owner=owner;++native_scalar_updates;return bits;
}
int catherine_native_environment_active(void){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_NATIVE_ENVIRONMENT");return !p||strcmp(p,"0");}();
 return enabled&&catherine_native_effects_active();
}
void catherine_native_effect_note(uint64_t owner){native_effect_last_owner=owner;++native_effect_updates;}
struct NativeEffectRecord {uint64_t sequence,owner,caller,parent,model;uint32_t elapsed,duration;float before[4],target[4],after[4];};
static_assert(sizeof(NativeEffectRecord)==96);
__attribute__((used)) NativeEffectRecord qa_native_effect_records[1024]{};
__attribute__((used)) std::atomic<uint64_t> qa_native_effect_sequence{0},qa_native_effect_count{0};
void catherine_effect_job_observe(uint64_t owner,uint64_t caller,uint64_t before){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_EFFECTS");return p&&strcmp(p,"0");}();
 if(enabled){
  NativeEffectRecord row{};row.owner=owner;row.caller=caller;
  if(!read(owner+0x30,row.parent)||!read(owner+0x68,row.model)||!row.model||
     !read(owner+0x38,row.elapsed)||!read(owner+0x3c,row.duration)||
     !read(before,row.before)||!read(owner+0x50,row.target)||!read(row.model+0x628,row.after))return;
  qa_native_effect_sequence.fetch_add(1,std::memory_order_acq_rel);
  uint64_t count=qa_native_effect_count.load(std::memory_order_relaxed);row.sequence=count+1;
  qa_native_effect_records[count%1024]=row;
  qa_native_effect_count.store(count+1,std::memory_order_relaxed);
  qa_native_effect_sequence.fetch_add(1,std::memory_order_release);
  qa_effect_job_owner=owner;qa_effect_job_caller=caller;++qa_effect_job_updates;
 }
}
}

extern "C" {
__attribute__((used)) std::atomic<unsigned> direct_character_roster_count{0};
__attribute__((used)) uint64_t direct_character_roster[256]{};
}
namespace {
struct DirectCharacter {uint64_t vt=0,model=0,epoch=~0ULL;};
std::map<uint64_t,DirectCharacter> direct_characters;
void publish_character_roster(){uint64_t registry=0,p1=0,p2=0;read(0x7000ccadf0ULL,registry);if(registry){read(registry,p1);read(registry+8,p2);}unsigned n=0;for(const auto&entry:direct_characters)if(entry.first!=p1&&entry.first!=p2&&n<256)direct_character_roster[n++]=entry.first;direct_character_roster_count.store(n,std::memory_order_release);}
uint64_t character_stage=0;uint32_t character_stage_id=0,character_floor=0;
bool character_context(){if(!block_context())return false;if(character_stage!=block_stage||character_stage_id!=block_stage_id||character_floor!=block_floor){direct_characters.clear();native_fall_impulses.clear();publish_character_roster();character_stage=block_stage;character_stage_id=block_stage_id;character_floor=block_floor;}return true;}
bool direct_character_valid(uint64_t p,const DirectCharacter&c){uint64_t vt=0,model=0;return block_identity(p,vt,model)&&vt==c.vt&&model==c.model;}
}
extern "C" {
std::atomic<uint64_t> direct_character_calls{0},direct_character_updates{0},direct_character_last{0};
std::atomic<uint64_t> direct_character_last_vtable{0};
int catherine_direct_character_active(void){
 static const bool enabled=[](){const char*p=getenv("CATHERINE_DIRECT_CHARACTERS");return !p||strcmp(p,"0");}();
 if(!enabled||!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;float dt=block_dt();return read(0x7000d06360ULL,legacy)&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
void catherine_direct_character_forget(uint64_t p){turns.erase(p);native_fall_impulses.erase(p);if(direct_characters.erase(p))publish_character_roster();}
void catherine_direct_character_note(uint64_t p){
 if(!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active()||!character_context())return;
 uint64_t vt=0,model=0,getter=0;if(!block_identity(p,vt,model)||!read(vt+0x60,getter)||getter!=0x70001bf390ULL)return;
 auto&entry=direct_characters[p];
 if(entry.vt!=vt||entry.model!=model){entry={vt,model,~0ULL};publish_character_roster();}
 entry.epoch=native_walk_frames.load(std::memory_order_relaxed);++direct_character_calls;
}
int catherine_direct_character_actor(uint64_t p){
 if(!catherine_direct_character_active()||!character_context())return 0;
 auto it=direct_characters.find(p);return it!=direct_characters.end()&&direct_character_valid(p,it->second);
}
unsigned catherine_direct_character_list(uint64_t*out,unsigned cap){
 if(!catherine_direct_character_active()||!character_context())return 0;
 uint64_t registry=0,p1=0,p2=0;if(read(0x7000ccadf0ULL,registry)&&registry){read(registry,p1);read(registry+8,p2);}
 unsigned n=0;bool changed=false;for(auto it=direct_characters.begin();it!=direct_characters.end();){
  if(!direct_character_valid(it->first,it->second)){it=direct_characters.erase(it);changed=true;continue;}
  uint64_t p=it->first;if(p!=p1&&p!=p2&&it->second.epoch!=native_walk_frames.load(std::memory_order_relaxed)&&catherine_native_walk_actor(p)&&n<cap){it->second.epoch=native_walk_frames.load(std::memory_order_relaxed);out[n++]=p;direct_character_last=p;direct_character_last_vtable=it->second.vt;++direct_character_updates;}
  ++it;
 }if(changed)publish_character_roster();return n;
}
}
