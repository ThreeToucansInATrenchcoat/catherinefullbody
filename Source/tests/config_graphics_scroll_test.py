"""Exercise the actual Advanced Graphics wheel handler with controlled mouse input."""
from pathlib import Path
import json
import re
import subprocess

root = Path(__file__).resolve().parents[2]
header = (root / 'Source/imports/base/dev-start/generated/include/config_menu_pc.h').read_text()
start = header.index('static inline int pc_graphics_scroll_input(')
end = header.index('static inline enum CatherineConfigPointerInput pc_config_pointer_input(', start)
build = root / 'Build/config-graphics-scroll-test'
build.mkdir(parents=True, exist_ok=True)
source = build / 'scroll.c'
rows = int(re.search(r'PC_GRAPHICS_ROWS = (\d+)', header)[1])
source.write_text(r'''#include <assert.h>
#include <stdint.h>
enum { PC_GRAPHICS_ROWS=@ROWS@, PC_VISIBLE_GRAPHICS=6, CATHERINE_CONFIG_ADVANCED_DISPLAY=3 };
#include "pc_advanced_layout.h"
static struct {
 unsigned graphics_wheel,scroll,row,selected_tab;
 int graphics_wheel_pending,graphics_wheel_x,graphics_wheel_y;
 unsigned graphics_wheel_hover_lock;
} catherine_config_pc;
static int mouse[6]={1000,300,0,0,1,0};
static int catherine_pc_mouse(int field){return mouse[field];}
'''.replace('@ROWS@',str(rows)) + header[start:end] + r'''
static int tick(int delta,int moved,int clicked){
 mouse[5]=(int)((uint32_t)mouse[5]+(uint32_t)delta);
 return pc_graphics_scroll_input(moved,clicked);
}
int main(void){
 unsigned groups=0;
 for(unsigned row=0;row<PC_GRAPHICS_ROWS;++row)groups+=pc_graphics_group_start(row);
 assert(groups==2);
 assert(pc_graphics_group(6)==0 && pc_graphics_group(7)==1);
 for(unsigned scroll=0;scroll<=pc_graphics_max_scroll();++scroll){
  unsigned visible=pc_graphics_visible_rows(scroll);
  assert(visible>0 && visible<=PC_VISIBLE_GRAPHICS);
  assert(pc_graphics_row_offset(scroll,scroll+visible-1)<=535);
  if(scroll+visible<PC_GRAPHICS_ROWS)assert(pc_graphics_row_offset(scroll,scroll+visible)>535);
 }
 for(unsigned row=0;row<PC_GRAPHICS_ROWS;++row){
  for(unsigned initial=0;initial<=pc_graphics_max_scroll();++initial){
   unsigned scroll=pc_graphics_reveal(initial,row);
   assert(row>=scroll && row<scroll+pc_graphics_visible_rows(scroll));
  }
 }

 assert(tick(-60,0,0)==2 && catherine_config_pc.scroll==0);
 assert(tick(-60,0,0)==1 && catherine_config_pc.scroll==1);
 // Consecutive same-direction detents must not depend on raw-key release.
 assert(tick(-120,0,0)==1 && catherine_config_pc.scroll==2);
 assert(tick(-120,0,0)==1 && catherine_config_pc.scroll==3);
 // Keep scrolling from handing selection back to the stationary/jittering mouse.
 mouse[0]+=3;mouse[1]-=3;
 assert(tick(0,1,0)==2);
 assert(tick(0,0,0)==2);
 mouse[0]+=10;
 assert(tick(0,1,0)==0 && !catherine_config_pc.graphics_wheel_hover_lock);
 assert(tick(360,0,0)==1 && catherine_config_pc.scroll==2);
 assert(tick(0,0,0)==1 && catherine_config_pc.scroll==1);
 assert(tick(0,0,0)==1 && catherine_config_pc.scroll==0);
 assert(tick(0,0,1)==0 && !catherine_config_pc.graphics_wheel_hover_lock);
 // Bounds and rapid bursts retain valid visible selection.
 for(int i=0;i<10;++i)tick(-120,0,0);
 assert(catherine_config_pc.scroll==pc_graphics_max_scroll() && catherine_config_pc.row>=pc_graphics_max_scroll() && catherine_config_pc.row<PC_GRAPHICS_ROWS);
 for(int i=0;i<10;++i)tick(120,0,0);
 assert(catherine_config_pc.scroll==0 && catherine_config_pc.row<6);
 tick(-100000,0,0);
 assert(catherine_config_pc.graphics_wheel_pending==-2280);
 mouse[4]=0;tick(0,0,0);
 assert(catherine_config_pc.graphics_wheel_pending==0);
 mouse[4]=1;
 // Cumulative signed counter wrap does not lose a detent.
 catherine_config_pc.graphics_wheel=0x7ffffff0u;mouse[5]=(int)0x80000068u;
 assert(pc_graphics_scroll_input(0,0)==1);
 catherine_config_pc.graphics_wheel=0x80000020u;mouse[5]=(int)0x7fffffa8u;
 assert(pc_graphics_scroll_input(0,0)==1 && catherine_config_pc.scroll==1);
}
''')
manifest = json.loads((root / 'Source/build-manifest.json').read_text())
unit = next(u for u in manifest['units'] if u['source'].endswith('/catherine_refresh.cpp'))
clang = unit['command'][0].replace('clang++', 'clang')
exe = build / 'scroll.exe'
subprocess.run([clang, '-O2', '-I'+str(root/'Source/imports/base/dev-start/generated/include'), str(source), '-o', str(exe)], check=True)
subprocess.run([str(exe)], check=True)
print('PASS Advanced Graphics: partial/repeated/burst wheel steps, jitter lock, click/move unlock, limits and counter wrap')
