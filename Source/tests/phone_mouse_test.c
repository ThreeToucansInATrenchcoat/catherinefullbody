#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static unsigned char memory[0x1000000];
#define AT(a) (memory+((uint64_t)(a)&0xffffff))
#define LD8(a) (*(uint8_t*)AT(a))
#define LD32(a) (*(uint32_t*)AT(a))
#define LD64(a) (*(uint64_t*)AT(a))
#define ST8(a,v) (LD8(a)=(v))
#define ST32(a,v) (LD32(a)=(v))
#define ST64(a,v) (LD64(a)=(v))
typedef struct { uint64_t x[32],v[32]; } Cpu;
#include "phone_mouse_pc.h"
static int mouse[8],owners,hidden,raw,down,brush_moves,sounds;
void catherine_menu_cursor_set(unsigned o,int v){if(v)owners|=o;else owners&=~o;}
int catherine_menu_cursor_visible(void){return owners!=0;}
void catherine_menu_navigation_set(unsigned o,int v){(void)o;(void)v;}
int catherine_pc_mouse(unsigned f){return f<8?mouse[f]:0;}
int catherine_config_setting(unsigned f,int v){if(f==PC_RAW_KEY)return raw;if(f==PC_CURSOR_HIDDEN)hidden=v&&!owners;return 0;}
void f_70002782c0(Cpu*c){(void)c;++sounds;}
void f_700007bf50(Cpu*c){assert(c->x[0]==0xff1493ffu);}
void f_7000010170(Cpu*c){(void)c;++down;}
void f_700000ffb0(Cpu*c){(void)c;assert(!"Wheel must use page navigation, not row navigation");}
void f_7000010cc0(Cpu*c){
    assert(c->x[1]<LD8(c->x[0]+0x6fc));++brush_moves;
    ST8(c->x[0]+0x5a4,c->x[1]);ST8(c->x[0]+0x5a6,c->x[1]);
}
static void put_float(uint64_t a,float value){uint32_t bits;memcpy(&bits,&value,4);ST32(a,bits);}
static void set_v(Cpu *c,unsigned reg,float value){uint32_t bits;memcpy(&bits,&value,4);c->v[reg]=bits;}
int main(void){
    const uint64_t owner=0x100000,list=owner+0x32fbe0,home=owner+0x344ad0,pad=0x900000;
    Cpu c={0};ST64(0x7000cc9070ull,pad);ST8(owner+0x10,5);ST32(home+8,2);
    mouse[4]=1;CatherinePhoneMouseFrame f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);
    assert(owners==64&&!hidden);
    mouse[0]=600;mouse[1]=585;++mouse[2];
    f=catherine_phone_mouse_begin(&c,owner);assert(LD8(home+0x14)==4);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    mouse[3]++;mouse[7]=1;ST32(pad,0x2000);ST32(pad+4,0x2000);ST32(pad+0x18,0x20);
    f=catherine_phone_mouse_begin(&c,owner);assert(!(LD32(pad)&0x2000));assert(LD32(pad+4)&0x2000);
    catherine_phone_mouse_end(&f);assert(LD32(pad)==0x2000&&LD32(pad+4)==0x2000&&LD32(pad+0x18)==0x20);
    // A held click cannot accept the newly opened list.
    ST8(owner+0x10,6);ST8(list+0x10,2);ST8(list+0x6fc,7);ST8(list+0x700,1);ST32(pad+4,0);
    f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    mouse[7]=0;f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);
    mouse[0]=600;mouse[1]=320;mouse[2]++;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD8(list+0x5a4)==1);assert(brush_moves==1);assert(LD8(list+0x18+0xc8+0x19)==1);assert(LD32(pad+4)&0x2000);catherine_phone_mouse_end(&f);
#ifdef NATIVE_TUTORIAL_LOCK_TEST
    // Use the game's own dimming routine rather than manufacturing its flag.
    ST8(list+0x18+0x10,2);ST8(list+0x18+0xc8+0x10,2);
    Cpu native={0};native.x[0]=list;native.x[1]=1;f_700000efd0(&native);
    assert(!LD8(list+0x700)&&LD8(list+0x18+0x18)==1&&LD8(list+0x18+0xc8+0x18)==1);
#endif
    // Tutorial: the second card is dimmed/locked, not merely already read.
    ST8(list+0x700,0);ST8(list+0x5a4,0);ST8(list+0x18+0x18,1);ST8(list+0x18+0xc8+0x18,1);
    const int old_brush=brush_moves,old_sounds=sounds;
    mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);
    assert(LD8(list+0x5a4)==0&&brush_moves==old_brush&&sounds==old_sounds);
    assert(!(LD32(pad+4)&0x2000));catherine_phone_mouse_end(&f);
    mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);
    assert(LD8(list+0x5a4)==0&&brush_moves==old_brush&&sounds==old_sounds);
    assert(!(LD32(pad+4)&0x2000));catherine_phone_mouse_end(&f);
    // Direct page scrolling must not bypass the same tutorial lock.
    ST8(list+0x6fb,16);mouse[5]-=120;
    f=catherine_phone_mouse_begin(&c,owner);assert(down==0&&!catherine_phone_mouse.wheel_pending);catherine_phone_mouse_end(&f);
    mouse[5]+=120;catherine_phone_mouse.wheel=mouse[5];
    // Clicking the pulsing first message still accepts it.
    mouse[1]=215;mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);
    assert(LD32(pad+4)&0x2000);catherine_phone_mouse_end(&f);
    ST8(list+0x5fa,2);mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(!(LD32(pad+4)&0x2000));catherine_phone_mouse_end(&f);
    ST8(list+0x5fa,1);
    // A stale locked selection cannot be accepted through the footer either.
    ST8(list+0x18+0xc8+0x18,2);ST8(list+0x5a4,1);mouse[0]=650;mouse[1]=980;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(!(LD32(pad+4)&0x2000));catherine_phone_mouse_end(&f);
    // When the tutorial unlocks it, normal hover/click behavior returns.
    ST8(list+0x700,1);ST8(list+0x5fa,0);ST8(list+0x18+0xc8+0x18,0);ST8(list+0x5a4,0);mouse[0]=600;mouse[1]=320;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD8(list+0x5a4)==1&&(LD32(pad+4)&0x2000));catherine_phone_mouse_end(&f);
    // The tutorial also owns navigation through global flags even when the
    // list has enabled itself again. Hover must not redirect an automatic Enter.
    ST64(0x7000cc9060ull,0x880000);ST8(list+0x700,1);ST8(list+0x5fa,0);
    ST8(list+0x5a4,0);ST8(list+0x18+0xc8+0x18,1);
    for(unsigned flag=0x52;flag<=0x53;++flag){
        ST8(0x880000+flag,1);mouse[0]=600;mouse[1]=320;mouse[2]++;
        const int moves_before=brush_moves,sound_before=sounds;
#ifdef NATIVE_TUTORIAL_LOCK_TEST
        Cpu guard={0};f_7000027470(&guard);assert(guard.x[0]==1);
#endif
        // First hover without a confirmation: global tutorial ownership alone
        // must keep the required first message selected.
        f=catherine_phone_mouse_begin(&c,owner);
        assert(LD8(list+0x5a4)==0&&brush_moves==moves_before);catherine_phone_mouse_end(&f);
        mouse[2]++;
        ST32(pad+4,0x2000u); // The tutorial's native confirmation, no mouse click.
        f=catherine_phone_mouse_begin(&c,owner);
        assert(LD8(list+0x5a4)==0&&brush_moves==moves_before&&sounds==sound_before);
        assert(LD32(pad+4)&0x2000u);catherine_phone_mouse_end(&f);ST32(pad+4,0);
        mouse[5]-=120;f=catherine_phone_mouse_begin(&c,owner);
        assert(down==0&&!catherine_phone_mouse.wheel_pending);catherine_phone_mouse_end(&f);
        mouse[5]+=120;catherine_phone_mouse.wheel=mouse[5];
        ST8(0x880000+flag,0);
    }
    // Even without tutorial flags, a hover cannot redirect a pending Enter.
    catherine_phone_mouse.wheel_hover_lock=0;mouse[2]++;ST32(pad+4,0x2000u);
    f=catherine_phone_mouse_begin(&c,owner);assert(LD8(list+0x5a4)==0&&(LD32(pad+4)&0x2000u));catherine_phone_mouse_end(&f);ST32(pad+4,0);
    // Release the tutorial: the same hovered read message is selectable again.
    mouse[0]+=20;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);
    assert(LD8(list+0x5a4)==1);catherine_phone_mouse_end(&f);
    ST8(list+0x18+0xc8+0x18,0);
    mouse[0]=1800;mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    ST8(list+0x6fb,16);
    mouse[0]=600;mouse[5]=-120;f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);assert(down==1);
    // Wheel jitter must not select the row beneath the mouse, even if the
    // native list passes through its movement phase between detents.
    ST8(list+0x6fd,7);ST8(list+0x10,4);mouse[0]+=2;mouse[2]++;mouse[5]-=240;
    f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);assert(LD8(list+0x5a4)==1&&down==1);
    ST8(list+0x10,2);f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);assert(down==2);
    // Reversing the wheel cancels pending downward movement and requests Page Up.
    ST8(list+0x6fd,9);mouse[5]+=120;f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);
    assert(down==2&&LD8(list+0x6fe)==2&&LD8(list+0x12)==4);
    // At the top, Up must not wrap to the end of the mailbox.
    ST8(list+0x6fd,0);ST8(list+0x5a4,0);ST8(list+0x12,255);mouse[5]+=240;
    f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);assert(LD8(list+0x12)==255&&!catherine_phone_mouse.wheel_pending);
    // Deliberate motion restores hover; an explicit click always takes over.
    mouse[0]+=20;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);assert(LD8(list+0x5a4)==1);
    mouse[6]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)&0x4000);catherine_phone_mouse_end(&f);
    // A native notice above the phone owns the click; don't touch rows behind it.
    ST64(0x7000cc9f98ull,0x800000);ST64(0x800000,0x810000);ST8(0x810011,4);
    mouse[0]=600;mouse[1]=440;mouse[2]++;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(!f.changed&&LD8(list+0x5a4)==1);catherine_phone_mouse_end(&f);
    assert(owners==64&&!hidden);ST8(0x810011,0);
    ST8(owner+0x10,7);ST8(owner+0x11,1);ST8(owner+0x330370,2);ST64(owner+0x330378,0x820000);
    f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);
    mouse[0]=420;mouse[1]=980;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x8000u);catherine_phone_mouse_end(&f);
    mouse[0]=650;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x1000u);catherine_phone_mouse_end(&f);
    ST8(0x820002,2);mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    // Reading the body is equivalent to Reply, but awards are not messages.
    ST8(0x820002,0);mouse[0]=600;mouse[1]=800;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x8000u);catherine_phone_mouse_end(&f);
    ST8(0x820002,2);mouse[1]=900;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    const uint64_t manager=owner+0x330360,choices=manager+0x250;
    ST8(owner+0x10,9);ST8(manager+0x11,0);ST8(manager+0x14,2);ST32(manager+0x28c,0xff);
    f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);
    mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    put_float(0x700071a8a8ull,85);put_float(0x70007195b4ull,121);
    c.x[0]=choices;set_v(&c,0,130);set_v(&c,1,241);
    // Ignore blank space for multiple answers, including a raw LMB confirm.
    ST8(manager+0x298,1);ST8(choices+0x14,1);ST8(choices+0x16,3);catherine_phone_mouse_reply_layout(&c);raw=1;ST32(pad+4,0x2000u);mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);ST32(pad+4,0);raw=0;
    // Hover follows native selection; a stationary mouse doesn't steal keys.
    mouse[1]=650;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(choices+0x15)==2&&!LD32(pad+4));catherine_phone_mouse_end(&f);
    ST8(choices+0x15,1);f=catherine_phone_mouse_begin(&c,owner);assert(LD8(choices+0x15)==1);catherine_phone_mouse_end(&f);
    mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(choices+0x15)==2&&LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    // Later fragments shift the entire choice group by one or several lines.
    ST8(manager+0x1ac,1);set_v(&c,1,273);catherine_phone_mouse_reply_layout(&c);
    mouse[1]=610;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(choices+0x15)==0);catherine_phone_mouse_end(&f);
    mouse[1]=705;mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(choices+0x15)==2&&LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    ST8(manager+0x1ac,2);mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    set_v(&c,1,241);catherine_phone_mouse_reply_layout(&c);
    // The gap between option strips is also empty space.
    mouse[1]=582;mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    mouse[0]=650;mouse[1]=980;mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    // Exactly one answer may be accepted by clicking the body anywhere.
    ST8(choices+0x16,1);ST8(choices+0x15,0);catherine_phone_mouse_reply_layout(&c);mouse[1]=800;mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    // Neither typing nor a native reply confirmation modal accepts body clicks.
    ST32(manager+0x28c,0);mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    ST32(manager+0x28c,0xff);ST8(manager+0x11,1);mouse[3]++;
    f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    mouse[6]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x4000u);catherine_phone_mouse_end(&f);
    // The final Send confirmation owns Yes/No independently of reply choices.
    ST8(manager+0x11,0);ST8(manager+0x224,4);ST8(manager+0x225,1);ST32(manager+8,8);
    c.x[0]=manager+0x210;set_v(&c,0,197);set_v(&c,1,160);catherine_phone_mouse_send_layout(&c);
    mouse[0]=600;mouse[1]=310;mouse[2]++;int send_sounds=sounds;
    f=catherine_phone_mouse_begin(&c,owner);assert(LD8(manager+0x225)==0&&!LD32(pad+4)&&sounds==send_sounds+1);catherine_phone_mouse_end(&f);
    ST8(manager+0x225,1);f=catherine_phone_mouse_begin(&c,owner);assert(LD8(manager+0x225)==1);catherine_phone_mouse_end(&f);
    mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(manager+0x225)==0&&LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    mouse[1]=355;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(manager+0x225)==1);catherine_phone_mouse_end(&f);
    mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    mouse[1]=500;mouse[3]++;raw=1;ST32(pad+4,0x2000u);
    f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4)&&LD8(manager+0x225)==1);catherine_phone_mouse_end(&f);raw=0;ST32(pad+4,0);
    ST8(manager+0x224,0);
    // Footer targets match drawn geometry, sound once on entry, and ignore blanks.
    const uint64_t footer=owner+0x344d00;
    ST8(footer+0x10,1);ST8(footer+0x15,1);put_float(footer+0x1c,370);put_float(footer+0x20,637);
    c.x[0]=footer;set_v(&c,0,0);set_v(&c,1,0);catherine_phone_mouse_footer_layout(&c,1);
    mouse[0]=650;mouse[1]=980;mouse[2]++;int sound_before=sounds;
    f=catherine_phone_mouse_begin(&c,owner);assert(catherine_phone_mouse.footer_hover==2&&sounds==sound_before+1);catherine_phone_mouse_end(&f);
    f=catherine_phone_mouse_begin(&c,owner);assert(sounds==sound_before+1);catherine_phone_mouse_end(&f);
    mouse[0]=420;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);assert(!catherine_phone_mouse.footer_hover);catherine_phone_mouse_end(&f);
    // The movie view-mode popup owns its two native rows, including blank-space protection.
    ST8(owner+0x10,6);ST8(list+0x10,9);const uint64_t dialog=list+0x720;
    ST8(dialog+0x10,2);ST32(dialog+8,8);ST8(dialog+0x51,0x12);put_float(dialog+0x38,210);put_float(dialog+0x3c,250);
    f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);
    mouse[0]=600;mouse[1]=490;mouse[2]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD8(dialog+0x50)==1);catherine_phone_mouse_end(&f);
    mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(LD32(pad+4)==0x2000u);catherine_phone_mouse_end(&f);
    mouse[1]=800;mouse[3]++;f=catherine_phone_mouse_begin(&c,owner);assert(!LD32(pad+4));catherine_phone_mouse_end(&f);
    ST8(owner+0x10,16);f=catherine_phone_mouse_begin(&c,owner);catherine_phone_mouse_end(&f);assert(!owners&&hidden);
    puts("Phone pointer: hover, click, page isolation, exact input restoration, outside clicks, wheel, reply body, deliberate answer selection, back and cursor lifecycle passed.");
}
