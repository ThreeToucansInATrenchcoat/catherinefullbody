#include "keyboard_mouse_policy.h"
#include "catherine_settings_win.h"
#include <cassert>
#include <cstdio>
using namespace nx::plat;
using namespace catherine;
int main(){
 unsigned checks=0;
 InputProfile profile;assert(profile.camera_preset==0);++checks;
 for(int movement=0;movement<3;++movement)for(int camera=0;camera<3;++camera){
  auto keys=default_keyboard(movement);
  if(!valid_camera_preset(camera,movement)){assert(!change_camera_preset(keys,movement,camera));++checks;continue;}
  assert(change_camera_preset(keys,movement,camera));assert(valid_keyboard(keys,movement,camera));checks+=2;
  for(unsigned pressed=0;pressed<258;++pressed){
   PadState pad{};keyboard_mouse_pad(pad,keys,[&](unsigned key){return key==pressed;},1234,-5678,camera);
   if(!camera){assert(pad.rx==1234&&pad.ry==-5678);}
   else{const auto look=camera_keys(camera);assert(pad.rx==(int(pressed==look[2])-int(pressed==look[0]))*kStickMax);assert(pad.ry==(int(pressed==look[1])-int(pressed==look[3]))*kStickMax);}
   ++checks;
  }
  PadState released{};keyboard_mouse_pad(released,keys,[](unsigned){return false;},30000,30000,camera);
  if(camera)assert(!released.rx&&!released.ry);++checks;
  if(camera){auto changed=keys;assert(!rebind_keyboard(changed,0,camera_keys(camera)[0],movement,camera));++checks;}
 }
 // Reset is shared by both platform menus and must restore mouse camera.
 for(int movement=0;movement<3;++movement)for(int camera=0;camera<3;++camera){
  if(!valid_camera_preset(camera,movement))continue;
  InputProfile changed;changed.movement_preset=movement;changed.camera_preset=camera;
  changed.keyboard=default_keyboard(movement);assert(change_camera_preset(changed.keyboard,movement,camera));
  changed.bindings=kIdentityBindings;changed.swap_sticks=true;
  reset_keyboard_controls(changed);
  assert(changed.camera_preset==0&&changed.keyboard==default_keyboard(movement));
  assert(changed.movement_preset==movement&&changed.bindings==kIdentityBindings&&changed.swap_sticks);++checks;
 }
 auto keys=default_keyboard();assert(rebind_keyboard(keys,0,100,0));assert(change_camera_preset(keys,0,2));assert(keys[0]!=100&&valid_keyboard(keys,0,2));checks+=3;
 std::printf("%u camera profile, full-stick, mouse exclusion, neutral release and reservation checks passed.\n",checks);
}
