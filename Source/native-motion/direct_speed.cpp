
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include "C:/catherine/recomp/Source/platform/host_memory.h"
#include "C:/catherine/recomp/Source/imports/timing-audit/window-area-title-2026-11-18/window_area_title.h"
extern "C" unsigned catherine_timing_tick(void);
extern "C" int catherine_high_refresh_active(void);
extern "C" int catherine_direct_character_actor(uint64_t);
extern "C" int catherine_direct_character_active(void);
namespace {
template<class T>bool read(uint64_t p,T& value){return catherine_host_read(reinterpret_cast<const void*>(p),&value,sizeof value)!=0;}
}
extern "C" {
std::atomic<unsigned> native_walk_active{0};
std::atomic<unsigned> native_field_active{0};
std::atomic<uint64_t> native_field_owner{0},native_field_model{0},native_field_updates{0};
std::atomic<uint64_t> native_walk_frames{0},native_walk_updates{0};
std::atomic<uint32_t> native_walk_step_bits{0};
int catherine_native_walk_sample(void){
 static const bool enabled=[] {const char* p=std::getenv("CATHERINE_NATIVE_WALK");return !p||std::strcmp(p,"0");}();
 bool active=false,field=false;if(enabled){auto reader=[](uint64_t p,void* out,size_t n){return p>=0x10000&&n<=0x7fffffffffffULL&&p<=0x7fffffffffffULL-n&&catherine_host_read(reinterpret_cast<const void*>(p),out,n);};const auto area=catherine::window_area::current(reader);active=area.kind==catherine::window_area::Area::Puzzle;field=area.kind==catherine::window_area::Area::Pub||area.kind==catherine::window_area::Area::Landing;}
 native_field_active.store(field,std::memory_order_release);
 native_walk_active.store(active,std::memory_order_release);if(active)++native_walk_frames;return active;
}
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
uint64_t catherine_native_walk_enter(uint64_t actor){if(catherine_native_walk_actor(actor))++native_walk_updates;return 0;}
void catherine_native_walk_leave(uint64_t,uint64_t){}
uint32_t catherine_native_motion_step(uint64_t actor,uint32_t bits){
 if(!catherine_native_walk_actor(actor))return bits;
 float value,dt;uint32_t db;memcpy(&value,&bits,4);if(!read(0x70031cc1e8ULL,db))return bits;memcpy(&dt,&db,4);
 if(!std::isfinite(value))return bits;
 value*=dt*30.f;memcpy(&bits,&value,4);return bits;
}
int catherine_native_walk_hold_age(uint64_t actor){return catherine_native_walk_actor(actor)&&!catherine_timing_tick();}
int catherine_native_field_enabled(void){
 static const bool enabled=[] {const char* p=std::getenv("CATHERINE_NATIVE_FIELD");return p&&std::strcmp(p,"0");}();
 if(!enabled||!native_field_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;uint32_t bits=0;float dt=0;
 if(!read(0x7000d06360ULL,legacy)||(legacy&1)||!read(0x70031cc1e8ULL,bits))return 0;
 std::memcpy(&dt,&bits,4);return std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
void catherine_native_field_note(uint64_t owner,uint64_t model){
 if(!native_field_active.load(std::memory_order_acquire))return;
 native_field_owner.store(owner,std::memory_order_release);native_field_model.store(model,std::memory_order_release);
 if(catherine_native_field_enabled())++native_field_updates;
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
#include <array>
#include <algorithm>
namespace {
struct BlockMotion {
 uint64_t vt=0,model=0,owner=0,epoch=~0ULL,fall_epoch=~0ULL;
 std::array<uint32_t,7> key{};
 double phase=0;uint32_t counter=0,duration=0;bool phase_valid=false;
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
// Block 368 is the native transaction owner; 700 is the actor's reciprocal link.
// Use the live clip clock (including native playback speed), not a second timer.
bool interaction_owner(uint64_t block,uint64_t& actor){
 uint32_t state=0;uint64_t linked=0;
 return read(block+0x368,actor)&&actor&&catherine_native_walk_actor(actor)&&read(actor+0x18c,state)&&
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
}
extern "C" {
std::atomic<uint64_t> native_block_calls{0},native_block_phase_updates{0},native_block_fall_updates{0},native_block_last{0};
std::atomic<uint32_t> native_block_last_flags{0},native_block_last_phase{0};
int catherine_native_block_active(void){
 static const bool enabled=[](){const char*p=getenv("CATHERINE_NATIVE_BLOCKS");return !p||strcmp(p,"0");}();
 if(!enabled||!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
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
 uint64_t block=0,owner=0;uint32_t flags=0;
 if(!read(actor+0x700,block)||!block||!read(block+0xec,flags))return animation_done;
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
 if(flags&0xe2){native_block_last=p;native_block_last_flags=flags;}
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
 if(!b.phase_valid||b.key!=key||counter!=b.counter){b.phase=counter;b.counter=counter;b.key=key;b.phase_valid=true;b.epoch=~0ULL;b.owner=0;}
 b.duration=duration;
 uint64_t owner=0;if(interaction_owner(p,owner))b.owner=owner;
 uint64_t epoch=native_walk_frames.load(std::memory_order_relaxed);
 if(b.epoch!=epoch){
  double clip_phase=0;
  if(interaction_phase(p,duration,clip_phase))b.phase=(std::max)(b.phase,clip_phase);
  else b.phase+=double(block_dt())*30.;
  b.epoch=epoch;++native_block_phase_updates;
 }
 b.counter=unsigned(std::floor(b.phase+1e-6));float phase=float(b.phase);uint32_t bits;memcpy(&bits,&phase,4);native_block_last_phase=bits;return b.counter;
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
std::atomic<uint64_t> native_effect_updates{0},native_effect_last_owner{0};
std::atomic<uint64_t> qa_effect_job_updates{0},qa_effect_job_owner{0};
int catherine_native_effects_active(void){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_NATIVE_EFFECTS");return p&&strcmp(p,"0");}();
 if(!enabled||!native_walk_active.load(std::memory_order_acquire)||!catherine_high_refresh_active())return 0;
 uint8_t legacy=1;const float dt=block_dt();return read(0x7000d06360ULL,legacy)&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;
}
void catherine_native_effect_note(uint64_t owner){native_effect_last_owner=owner;++native_effect_updates;}
void catherine_effect_job_observe(uint64_t owner){
 static const bool enabled=[] {const char*p=getenv("CATHERINE_QA_NATIVE_EFFECTS");return p&&strcmp(p,"0");}();
 if(enabled){qa_effect_job_owner=owner;++qa_effect_job_updates;}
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
bool character_context(){if(!block_context())return false;if(character_stage!=block_stage||character_stage_id!=block_stage_id||character_floor!=block_floor){direct_characters.clear();publish_character_roster();character_stage=block_stage;character_stage_id=block_stage_id;character_floor=block_floor;}return true;}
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
void catherine_direct_character_forget(uint64_t p){turns.erase(p);if(direct_characters.erase(p))publish_character_roster();}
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
