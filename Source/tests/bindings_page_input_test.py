"""Run the real binding-page input handler against controlled menu input."""
from pathlib import Path
import json, subprocess
R=Path(__file__).resolve().parents[2]
header=(R/'Source/imports/base/dev-start/generated/include/config_menu_pc.h').read_text()
start=header.index('static inline enum CatherineConfigPcInput pc_bindings_input(')
end=header.index('static inline enum CatherineConfigPcInput catherine_config_pc_input(',start)
handler=header[start:end]
a=header.index('static inline int pc_binding_buttons_held(');b=header.index('static inline void pc_bindings_open(',a)
held=header[a:b]
a=header.index('static inline void pc_bindings_discard(');b=header.index('static inline void pc_bindings_confirm(',a)
discard=header[a:b]
start=header.rfind('static struct {',0,header.index('} catherine_bindings_ui;'))
state=header[start:header.index('} catherine_bindings_ui;',start)+len('} catherine_bindings_ui;')]
prefix=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include "config_pc_host.h"
#include "config_bindings_ui.h"
#include "pc_dialogs.h"
struct Cpu { uint64_t x[32]{}; };
enum CatherineConfigPcInput { CATHERINE_CONFIG_INPUT_HANDLED };
enum { CATHERINE_CONFIG_CONFIRM=1<<13,CATHERINE_CONFIG_UP=1<<4,CATHERINE_CONFIG_RIGHT=1<<5,CATHERINE_CONFIG_DOWN=1<<6,CATHERINE_CONFIG_LEFT=1<<7 };
static struct { unsigned capturing; const char* notice; } catherine_config_pc;
static unsigned catherine_pc_display_dialog,catherine_pc_question;
static unsigned edge,repeat,keys,pads,dirty,question,sounds,back_sounds,dialog_ready,dialog_result,reset_keyboard,reset_controller,captured;
static int mouse[8];
static uint32_t LD32(uint64_t address){return address==104?edge:0;}
static unsigned catherine_config_pc_repeat(uint64_t,uint64_t){return repeat;}
static float catherine_config_pc_float(uint64_t){return 1.f/60;}
int catherine_pc_mouse(unsigned f){return mouse[f];}
int catherine_config_setting(unsigned f,int change){
 if(f==PC_RAW_KEY)return keys;if(f==PC_RAW_PAD)return pads;if(f==PC_BINDINGS_DIRTY)return dirty;
 if(change){if(f==PC_RESET_KEYBOARD)++reset_keyboard;else if(f==PC_RESET_BINDINGS)++reset_controller;else if(f>=PC_BINDING&&f<PC_RESET_BINDINGS)captured=change;}
 return change?1:0;
}
static unsigned pc_config_arrow_at(unsigned,unsigned){return 0;}
static unsigned pc_bindings_footer_at(int x,int y){return y>=960&&x>=1200?(x<1500?1:2):0;}
static void f_70000729d0(Cpu*){}
static void f_7000072a70(Cpu*c){c->x[0]=dialog_ready;}
static void f_7000072b10(Cpu*c){c->x[0]=dialog_result;}
static void f_7000277ff0(Cpu*c){if(c->x[0]==0xbbb)++back_sounds;else{assert(c->x[0]==0xbba);++sounds;}}
static void catherine_menu_pointer_sound(Cpu*c){Cpu call=*c;call.x[0]=0xbba;f_7000277ff0(&call);}
"""
helpers=r"""
static void pc_bindings_close(){catherine_bindings_ui.open=0;}
static void pc_bindings_confirm(){}
static void pc_bindings_question(Cpu*,unsigned q){question=q;catherine_bindings_ui.dialog=q;}
static void pc_bindings_cancel_display_save(){}
static CatherineConfigPcInput pc_bindings_commit_save(){return CATHERINE_CONFIG_INPUT_HANDLED;}
static Cpu cpu;
static void frame(){pc_bindings_input(&cpu,0,100);}
static void fresh(){std::memset(&catherine_bindings_ui,0,sizeof catherine_bindings_ui);std::memset(mouse,0,sizeof mouse);edge=repeat=keys=pads=dirty=question=sounds=back_sounds=dialog_ready=dialog_result=reset_keyboard=reset_controller=captured=0;catherine_bindings_ui.open=1;catherine_bindings_ui.focus.row[0]=1;}
int main(){
 fresh();edge=1<<13;keys=32;frame();assert(catherine_bindings_ui.capturing==1&&!question);
 edge=keys=0;frame();pads=1<<10;catherine_bindings_ui.focus.column=1;frame();assert(captured==11&&!question);
 fresh();pads=1<<10;edge=1<<13;frame();assert(question==CATHERINE_PC_QUESTION_SAVE_BINDINGS&&!catherine_bindings_ui.capturing);
 fresh();pads=1<<11;frame();assert(!catherine_bindings_ui.open&&!question&&back_sounds==1);frame();assert(back_sounds==1);
 fresh();keys=8;frame();assert(!catherine_bindings_ui.open&&back_sounds==1);frame();assert(back_sounds==1);
 fresh();keys=2;frame();assert(!catherine_bindings_ui.open&&back_sounds==1);frame();assert(back_sounds==1);
 fresh();mouse[4]=1;mouse[3]=1;mouse[0]=1300;mouse[1]=1000;frame();assert(!catherine_bindings_ui.open&&back_sounds==1);frame();assert(back_sounds==1);
 fresh();dirty=1;pads=1<<11;frame();assert(question==CATHERINE_PC_QUESTION_DISCARD_BINDINGS&&back_sounds==0);
 pads=0;dialog_ready=1;frame();assert(!catherine_bindings_ui.open&&back_sounds==1);
 fresh();dirty=1;keys=8;frame();dialog_ready=1;dialog_result=1;frame();assert(catherine_bindings_ui.open&&back_sounds==0);
 fresh();keys=27;edge=1<<13;frame();assert(question==CATHERINE_PC_QUESTION_SAVE_BINDINGS);
 fresh();keys=8;dirty=1;frame();assert(question==CATHERINE_PC_QUESTION_DISCARD_BINDINGS);
 fresh();keys=16;edge=1<<14;frame();assert(catherine_bindings_ui.open&&!question);
 fresh();keys=17;edge=1<<15;frame();assert(!reset_keyboard&&!reset_controller);
 fresh();catherine_bindings_ui.focus.footer=2;keys=32;edge=1<<13;frame();assert(!question&&!catherine_bindings_ui.capturing);
 fresh();mouse[4]=1;mouse[3]=1;mouse[0]=1700;mouse[1]=1000;frame();assert(question==CATHERINE_PC_QUESTION_SAVE_BINDINGS);
 for(unsigned column=0;column<2;++column){
  fresh();catherine_bindings_ui.focus.column=column;catherine_bindings_ui.focus.row[column]=catherine_binding_rows(column)-1;
  edge=1<<13;frame();assert(sounds==1&&catherine_bindings_ui.wait_release);
  frame();assert(sounds==1);assert(column?reset_controller==1:reset_keyboard==1);
  auto& f=catherine_bindings_ui.focus;f.footer=0;catherine_binding_move(&f,1);assert(f.footer==2);
  for(unsigned direction:{2u,3u,2u,3u}){catherine_binding_move(&f,direction);assert(f.footer==1||f.footer==2);}
 }
}
"""
# initializer-list range loops require this standard header.
code='#include <initializer_list>\n'+prefix+'\n'+held+'\n'+state+'\n'+helpers[:helpers.index('static Cpu cpu;')]+'\n'+discard+'\n'+handler+'\n'+helpers[helpers.index('static Cpu cpu;'):]
D=R/'Build/bindings-page/input-test';D.mkdir(parents=True,exist_ok=True)
(D/'test.cpp').write_text(code)
m=json.loads((R/'Source/build-manifest.json').read_text())
subprocess.run([m['linker'],'-std=c++17','-O2','-I'+str(R/'Source/imports/base/guest-timing/include'),str(D/'test.cpp'),'-o',str(D/'test.exe')],check=True)
subprocess.run([str(D/'test.exe')],check=True)
print('PASS binding edit/capture, separate save/discard, one reset cue per press, one back cue on keyboard/controller/mouse discard, confirmed discard, no cue on declined discard')
