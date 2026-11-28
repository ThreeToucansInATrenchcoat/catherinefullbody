#include "cpu.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <unordered_map>
#undef LD64
#undef LD32
#undef ST32
static std::unordered_map<uint64_t,uint64_t> memory;
#define LD64(address) (memory[uint64_t(address)])
#define LD32(address) (uint32_t(memory[uint64_t(address)]))
#define ST32(address,value) (memory[uint64_t(address)]=uint32_t(value))
#include "catherine_camera_aspect.h"
static bool menu=false,registered=true,forgotten=false;
static constexpr uint64_t root=0x1000,camera=0x10000,view=0x20000;
extern "C" int catherine_ui_canvas_authored_menu(){return menu;}
extern "C" float catherine_resolution_camera_scale(uint64_t,unsigned,unsigned,uint64_t* owner){
 *owner=registered?view:0;return 1.f; // No new window resize event.
}
extern "C" void catherine_resolution_forget_camera(uint64_t){forgotten=true;}
extern "C" void catherine_resolution_track_camera(uint64_t,uint64_t,unsigned,unsigned){}
static uint32_t bits(float f){uint32_t v;memcpy(&v,&f,4);return v;}
static float lens(){uint32_t v=LD32(camera+0x19c);float f;memcpy(&f,&v,4);return f;}
int main(){
 memory[0x7000cc9498ull]=root;memory[view+0x290]=camera;
 memory[camera+0x190]=bits(5.f);memory[camera+0x194]=bits(5000.f);memory[camera+0x198]=bits(55.f);
 for(auto size:{std::pair{1680u,720u},{2560u,720u},{5671u,1440u},{1280u,720u}}){
  memory[root+0x6480]=size.first;memory[root+0x6484]=size.second;
  for(int frame=0;frame<3;++frame){
   // Native camera data is reapplied without changing the window dimensions.
   memory[camera+0x19c]=bits(16.f/9);memory[view+0x380]=bits(16.f/9);memory[camera+0x1a4]=4;
   catherine_window_camera_refresh(camera);
   assert(std::fabs(lens()-float(size.first)/size.second)<.000001f);
   assert(LD32(view+0x380)==LD32(camera+0x19c));
   if(size.first!=1280)assert(LD32(camera+0x1a4)==5);
   assert(LD32(camera+0x190)==bits(5.f) && LD32(camera+0x194)==bits(5000.f) && LD32(camera+0x198)==bits(55.f));
  }
  memory[camera+0x1a4]=0;catherine_window_camera_refresh(camera);assert(LD32(camera+0x1a4)==0);
 }
 registered=false;memory[camera+0x19c]=bits(1.f);
 catherine_window_camera_refresh(camera);assert(lens()==1.f); // A shadow/texture camera.
 // The cinematic main scene replaces its camera without a window-view ctor.
 memory[0x7000cced98ull]=0x30000;memory[0x30000+0x38]=0x40000;memory[0x40000+0x10]=camera;
 memory[root+0x6480]=2560;
 for(int frame=0;frame<3;++frame){
  memory[camera+0x19c]=bits(16.f/9);catherine_window_camera_refresh(camera);
  assert(std::fabs(lens()-32.f/9)<.000001f);
 }
 memory[root+0x6480]=1280;catherine_window_camera_refresh(camera);assert(std::fabs(lens()-16.f/9)<.000001f);
 memory[0x40000+0x10]=camera+64;memory[camera+0x19c]=bits(1.f);
 catherine_window_camera_refresh(camera);assert(lens()==1.f); // No stale scene ownership.
 menu=true;memory[root+0x6480]=2560;memory[root+0x6484]=720;
 catherine_window_camera_refresh(camera);assert(std::fabs(lens()-32.f/9)<.000001f);
 memory[root+0x6480]=1280;catherine_window_camera_refresh(camera);assert(std::fabs(lens()-16.f/9)<.000001f);
 menu=false;registered=true;memory[view+0x290]=camera+64;memory[camera+0x19c]=bits(1.f);
 catherine_window_camera_refresh(camera);assert(forgotten && lens()==1.f);
 puts("PASS: native lens resets and cinematic camera replacement repaired; menu aspect restores; offscreen cameras/FOV preserved");
}
