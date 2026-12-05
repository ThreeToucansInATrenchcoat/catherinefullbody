#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static unsigned char memory[0x1000000];
#define AT(a) (memory+((uint64_t)(a)&0xffffff))
#define LD8(a) (*(uint8_t*)AT(a))
#define LD16(a) (*(uint16_t*)AT(a))
#define LD32(a) (*(uint32_t*)AT(a))
#define LD64(a) (*(uint64_t*)AT(a))
#define ST8(a,v) (LD8(a)=(v))
#define ST32(a,v) (LD32(a)=(v))
#define ST64(a,v) (LD64(a)=(v))
typedef struct { uint64_t x[32],sp,v[32],pc; } Cpu;
static void rt_dispatch(Cpu*c){(void)c;assert(!"Unexpected native dispatch in mouse geometry test");}
#include "puzzle_pause_mouse.h"
#include "landing_mouse_pc.h"
#include "rapunzel_pause_mouse.h"
#include "rapunzel_title_mouse.h"
#include "pc_question_mouse.h"
unsigned catherine_pc_display_dialog,catherine_pc_question;
int catherine_config_pc_is_open(void){return 0;}
void catherine_config_pc_question_pointer_consumed(void){}
void f_7000072ef0(Cpu*c){}
void f_70002f38a0(Cpu*c){c->x[0]=75;}
static int mouse[8],raw,owners,hidden,sounds,skip_enabled;
static uint64_t confirmation_model, cursor_model, confirmation_brush;
int catherine_pc_mouse(unsigned f){return f<8?mouse[f]:0;}
int catherine_config_setting(unsigned f,int v){if(f==PC_RAW_KEY)return raw;if(f==PC_CURSOR_HIDDEN)hidden=v&&!owners;return 0;}
static unsigned navigation_owners, marker_layer;
void catherine_menu_navigation_set(unsigned o,int v){if(v)navigation_owners|=o;else navigation_owners&=~o;}
void catherine_menu_cursor_set(unsigned o,int v){if(v)owners|=o;else owners&=~o;}
int catherine_menu_cursor_visible(void){return owners!=0;}
void f_7000277ff0(Cpu*c){++sounds;}
void f_700008fd00(Cpu*c){assert(c->x[0] && c->x[1]==0x17 && (c->x[3]==0x36 || c->x[3]==0x37));marker_layer=(unsigned)c->x[3];}
void f_7000278010(Cpu*c){assert(!c->x[0]&&!c->x[1]&&!c->x[2]);++sounds;}
void f_700021a0e0(Cpu*c){c->x[0]=skip_enabled;}
void f_70001af290(Cpu*c){c->x[0]=1;}
void f_700021a310(Cpu*c){}
void f_7000088650(Cpu*c){
    if (c->x[1]<0x10000) {
        const char *name=(const char*)AT(c->x[1]);
        c->x[0]=strcmp(name,"Cursor")==0 ? cursor_model :
                strncmp(name,"Cursor_",7)==0 ? confirmation_brush : confirmation_model;
    }
    else c->x[0]=c->x[1];
}
void f_700007ff60(Cpu*c){
    /* The projection scratch lies below the input handler's stack frame. */
    assert(c->sp==0x10000-0x60);
    assert(c->x[1]==c->sp && c->x[2]==c->sp+0x30 && c->x[3]==1);
    float x=catherine_menu_float(c->x[1]+0x10);
    float y=catherine_menu_float(c->x[1]+0x14)-catherine_menu_float(c->x[1]+0x18);
    const uint64_t render=LD64(0x7000cc9498ull);
    if(render) {
        const unsigned w=LD32(render+0x6480),h=LD32(render+0x6484);
        if(w && h)x=960.f+(x-960.f)*((float)h*16.f/((float)w*9.f));
    }
    uint32_t bits;memcpy(&bits,&x,4);ST32(c->x[2]+8,bits);
    memcpy(&bits,&y,4);ST32(c->x[2]+12,bits);c->x[0]=1;
}
static void putf(uint64_t a,float f){uint32_t b;memcpy(&b,&f,4);ST32(a,b);}
static void node(uint64_t n,float x,float y,uint64_t parent){
    ST64(n+8,parent);putf(n+0xa0,x);putf(n+0xa4,y);putf(n+0xbc,1);
    for(unsigned i=0;i<3;++i)putf(n+0xc0+4*i,1);
}
int main(void){
    Cpu c={0};c.sp=0x10000;uint32_t pressed;
    CatherineMenuPointer p={0};mouse[7]=1;raw=1;mouse[3]=1;
    catherine_menu_pointer_show(&p,1,1);assert(owners==1&&!hidden);
    pressed=0x2000;assert(!(catherine_menu_pointer_poll(&p,&pressed)&2)&&!pressed);
    mouse[7]=0;raw=0;catherine_menu_pointer_poll(&p,&pressed);
    mouse[3]++;mouse[7]=1;raw=1;pressed=0x2000;
    assert((catherine_menu_pointer_poll(&p,&pressed)&2)&&!pressed);
    catherine_menu_cursor_set(2,1);catherine_menu_pointer_show(&p,1,0);assert(owners==2&&!hidden);
    catherine_menu_cursor_set(2,0);
    mouse[7]=0;raw=0;catherine_menu_pointer_show(&p,1,1);catherine_menu_pointer_show(&p,1,0);assert(hidden);

    const uint64_t menu=0x20000;
    catherine_menu_pointer_show(&catherine_landing_pointer,2,1);
    mouse[4]=1;mouse[0]=960;mouse[1]=342;mouse[2]++;
    assert(!catherine_landing_mouse(&c,menu,0,0));assert(LD32(menu+0x298)==1);
    mouse[3]++;assert(catherine_landing_mouse(&c,menu,0,0)&0x2000);
    mouse[0]=100;mouse[3]++;assert(!(catherine_landing_mouse(&c,menu,0x2000,0)&0x2000));
    mouse[6]++;assert(catherine_landing_mouse(&c,menu,0,0)&0x4000);

    /* A painted No edge lies above the midpoint between the field labels. */
    putf(0x70007b3e20ull+4*10,1);
    ST32(menu+0x328,1);ST32(menu+0x338,1);ST32(menu+0x340,10);ST32(menu+0x348,75);
    mouse[0]=865;mouse[1]=400;mouse[2]++;mouse[3]++;
    assert(catherine_landing_mouse(&c,menu,0,1)&0x2000);
    assert(LD32(menu+0x328)==1);
    mouse[0]=960;mouse[1]=386;mouse[2]++;
    assert(!catherine_landing_mouse(&c,menu,0,1));
    assert(LD32(menu+0x328)==0);

    /* Return-to-title uses the shared native question, not the field widget's
     * own question. Its selected paint reaches above the inactive Yes band. */
    const uint64_t question=0x72000;
    const unsigned question_type=0x25;
    ST32(question+0xc,question_type);
    LD16(0x70007a1210ull+question_type*0x14+4)=2;
    LD16(0x70007a1210ull+question_type*0x14+0xa)=1;
    putf(question+0x5c,49);
    putf(0x70007a1990ull+4*10,1);
    ST32(question+0xec,1);ST32(question+0xfc,1);
    ST32(question+0x10c,10);ST32(question+0x11c,75);
    assert(catherine_pc_question_mouse_row(question,872,399)==1);
    assert(catherine_pc_question_mouse_row(question,960,386)==0);
    assert(catherine_pc_question_mouse_row(question,800,399)==-1);
    ST32(question+0xe8,60);
    catherine_pc_question_mouse_begin();
    mouse[0]=872;mouse[1]=399;mouse[2]++;mouse[3]++;
    assert(catherine_pc_question_mouse_input(&c,question,0)==0x2000);
    assert(LD32(question+0xec)==1);

    const uint64_t title = 0x73000, chooser = title + 0x330;
    ST32(title+0x1c,18);ST32(title+0x35c,16);ST32(title+0x348,16);
    ST32(chooser+0x1c,4);ST32(chooser+0x20,8);
    catherine_rap_title_update(title,18);assert(owners&16);
    mouse[0]=1172;mouse[1]=613;mouse[2]++;mouse[3]++;
    assert(!catherine_rap_title_input(title,0x2000)); /* upper limit */
    assert(!catherine_rap_stage_direction(chooser,0));
    mouse[1]=691;mouse[2]++;mouse[3]++;
    assert(!catherine_rap_title_input(title,0));
    assert(!catherine_rap_stage_direction(chooser+128,0));
    assert(catherine_rap_stage_direction(chooser,0)==8);
    assert(!catherine_rap_stage_direction(chooser,0)); /* consumed once */
    ST32(title+0x35c,15);mouse[1]=613;mouse[2]++;mouse[3]++;
    assert(!catherine_rap_title_input(title,0));assert(catherine_rap_stage_direction(chooser,0)==4);
    mouse[0]=1650;mouse[1]=220;mouse[2]++;mouse[3]++;
    assert(catherine_rap_title_input(title,0)==0x4000);
    /* A replacement card is interactive before another mouse move occurs. */
    mouse[0]=1600;mouse[1]=101;mouse[7]=0;
    ST32(title+0x1c,14);catherine_rap_title_update(title,14);
    assert(catherine_rap_title_hover==RAP_PRIMARY);
    assert(!catherine_rap_title_input(title,0));
    assert(catherine_rap_title_hover==RAP_PRIMARY);
    c.x[20]=0x75000;catherine_rap_title_mark(&c,title);assert(marker_layer==0x37);
    mouse[1]=220;assert(!catherine_rap_title_input(title,0));
    assert(catherine_rap_title_hover==RAP_QUIT);
    mouse[3]++;assert(catherine_rap_title_input(title,0)==0x4000);

    mouse[1]=101;mouse[2]++;mouse[3]++;assert(catherine_rap_title_input(title,0)==0x1000);
    ST32(title+0x1c,10);catherine_rap_title_update(title,10);
    mouse[2]++;mouse[3]++;assert(catherine_rap_title_input(title,0)==0x2000);
    c.x[20]=0x75000;catherine_rap_title_mark(&c,title);assert(marker_layer==0x36);
    catherine_rap_title_update(0,0);assert(!(owners&16));

    /* Drive each side of the arcade pause frame and the two Continue choices.
     * The same native row owns both the highlighted sprite and confirmation. */
    uint64_t rap = 0x70000, cont = 0x71000;
    ST32(rap+0x30,2);catherine_rapunzel_pause_watch(rap,C_RAP_PAUSE);
    assert(owners&32);
    for (int r=0;r<3;++r) for (int side=0;side<2;++side) {
        ST32(rap+0xc,(r+1)%3);mouse[0]=side?1211:728;mouse[1]=403+42*r;mouse[2]++;
        assert(!catherine_rapunzel_pause_input(&c,rap,C_RAP_PAUSE,0));
        assert(LD32(rap+0xc)==(unsigned)r);
        mouse[3]++;assert(catherine_rapunzel_pause_input(&c,rap,C_RAP_PAUSE,0)==0x2000);
    }
    mouse[0]=725;mouse[3]++;
    assert(!catherine_rapunzel_pause_input(&c,rap,C_RAP_PAUSE,0x2000));
    mouse[6]++;assert(catherine_rapunzel_pause_input(&c,rap,C_RAP_PAUSE,0)==0x4000);
    ST32(cont+0x30,3);mouse[3]++;mouse[7]=1;
    catherine_rapunzel_pause_watch(cont,C_RAP_CONTINUE);
    ST32(rap+0x30,4);catherine_rapunzel_pause_watch(rap,C_RAP_PAUSE);
    assert(owners&32);
    assert(!catherine_rapunzel_pause_input(&c,cont,C_RAP_CONTINUE,0x2000));
    mouse[7]=0;catherine_rapunzel_pause_input(&c,cont,C_RAP_CONTINUE,0);
    for (int r=0;r<2;++r) for (int side=0;side<2;++side) {
        ST32(cont+0xc,1-r);mouse[0]=side?1089:855;mouse[1]=559+48*r;mouse[2]++;mouse[3]++;
        assert(catherine_rapunzel_pause_input(&c,cont,C_RAP_CONTINUE,0)==0x2000);
        assert(LD32(cont+0xc)==(unsigned)r);
    }
    ST32(cont+0x30,4);catherine_rapunzel_pause_watch(cont,C_RAP_CONTINUE);
    assert(!(owners&32));

    /* Native label transforms, including a parent offset, drive pause hit rows. */
    catherine_puzzle_pause_view=1;ST64(menu+8,1);ST64(0x7000ccb5d0ull,0x30000);
    node(0x40000,100,100,0);
    for(unsigned row=0;row<5;++row){
        /* The description nodes overlap below the menu. Hover must follow the
         * selectable-label table used by the native pause input handler. */
        ST8(0x70007cd1e4ull+row,row+5);
        ST64(0x30000+(row+5)*8,0x45000+row*0x200);
        node(0x45000+row*0x200,860,600,0x40000);
        ST8(0x70007cd22full+row,row);ST64(0x30000+row*8,0x41000+row*0x200);
        unsigned visual_row=row==3?4:row==4?3:row;
        node(0x41000+row*0x200,860,200+visual_row*50,0x40000);
    }
    assert(catherine_pause_mouse_row(&c,menu,0,960,400)==2);
    assert(catherine_pause_mouse_row(&c,menu,0,960,435)==3);
    assert(catherine_pause_mouse_row(&c,menu,0,960,500)==4);
    assert(catherine_pause_mouse_row(&c,menu,0,100,400)==-1);
    /* The native projection covers the full target, while the input coordinates
     * cover the centred authored canvas. Both rows and confirmation quads must
     * keep their complete horizontal hit area on live wide/short targets. */
    const unsigned sizes[][2]={{1280,720},{1680,720},{2560,720},{5671,1440}};
    ST64(0x7000cc9498ull,0x60000);
    for(unsigned size=0;size<4;++size) {
        ST32(0x60000+0x6480,sizes[size][0]);ST32(0x60000+0x6484,sizes[size][1]);
        assert(catherine_pause_mouse_row(&c,menu,0,810,400)==2);
        assert(catherine_pause_mouse_row(&c,menu,0,1110,400)==2);
        confirmation_model=0x48000;node(confirmation_model,1000,560,0);
        ST8(menu+0x340,1);
        for(int x=900;x<=1100;x+=10) {
            assert(catherine_pause_confirmation_row(&c,menu,x,550)==0);
            assert(catherine_pause_confirmation_row(&c,menu,x,578)==1);
        }
        assert(catherine_pause_confirmation_row(&c,menu,860,550)==-1);
        assert(catherine_pause_confirmation_row(&c,menu,1140,578)==-1);
    }
    /* At the left edge, the tilted No paint can cross the midpoint between
     * both label hitboxes. The selected colored button owns the overlap. */
    confirmation_brush=0x4d000;node(confirmation_brush,1000,568,0);
    ST32(menu+0x344,1);
    assert(catherine_pause_confirmation_row(&c,menu,931,561)==1);
    confirmation_brush=0;
    /* Actual brush edges share one tilted mesh across all optional-mode rows.
     * The middle row's native selection has already shifted the cursor parent. */
    cursor_model=0x4b000;node(cursor_model,950,400,0);
    ST8(menu+0x18,2);
    for(unsigned variant=0;variant<=2;++variant) {
        const unsigned count=variant==2?4:5;
        for(unsigned row=0;row<count;++row) {
            const int y=400+27*((int)row-2);
            assert(catherine_pause_mouse_row(&c,menu,variant,822,y)==(int)row);
            assert(catherine_pause_mouse_row(&c,menu,variant,1073,y)==(int)row);
            assert(catherine_pause_mouse_row(&c,menu,variant,1100,y)==-1);
        }
        assert(catherine_pause_mouse_row(&c,menu,variant,950,350-27)==-1);
    }
    cursor_model=0;
    confirmation_model=0;ST64(0x7000cc9498ull,0);ST8(menu+0x340,0);
    catherine_menu_pointer_show(&catherine_puzzle_pause_pointer,1,1);
    mouse[0]=960;mouse[1]=450;mouse[2]++;mouse[3]++;
    ST8(menu+0x18,0);
    assert(!(catherine_puzzle_pause_mouse(&c,menu,0,0)&0x2000));assert(LD8(menu+0x18)==0);
    mouse[1]=500;mouse[2]++;
    assert(!(catherine_puzzle_pause_mouse(&c,menu,0,0)&0x2000));assert(LD8(menu+0x18)==4);
    mouse[1]=400;mouse[2]++;mouse[3]++;
    assert(catherine_puzzle_pause_mouse(&c,menu,0,0)&0x2000);assert(LD8(menu+0x18)==2);
    /* An idle P2 pause object must not consume P1's movement/click serials. */
    const uint64_t inactive=0x50000;
    ST8(menu+0x34c,3);ST8(menu+0x34d,1);
    catherine_puzzle_pause_update(menu);
    mouse[0]=960;mouse[1]=350;mouse[2]++;mouse[3]++;
    catherine_puzzle_pause_update(inactive);
    assert(catherine_puzzle_pause_owner==menu && catherine_puzzle_pause_pointer.active);
    assert(navigation_owners==1);
    assert(catherine_puzzle_pause_mouse(&c,menu,0,0)&0x2000);
    assert(LD8(menu+0x18)==1);
    catherine_puzzle_pause_hide(inactive);
    assert(catherine_puzzle_pause_pointer.active);
    catherine_puzzle_pause_hide(menu);
    assert(!catherine_puzzle_pause_pointer.active && !navigation_owners);
    /* Co-op rows remain interactive without any projectable model nodes. */
    catherine_puzzle_pause_view=0;
    assert(catherine_pause_mouse_row(&c,menu,1,1000,360)==0);
    assert(catherine_pause_mouse_row(&c,menu,1,1000,456)==2);
    assert(catherine_pause_mouse_row(&c,menu,1,1000,504)==3);
    assert(catherine_pause_mouse_row(&c,menu,1,1000,552)==4);
    assert(catherine_pause_mouse_row(&c,menu,1,500,456)==-1);
    catherine_puzzle_pause_update(menu);
    mouse[0]=1000;mouse[1]=456;mouse[2]++;
    assert(!(catherine_puzzle_pause_mouse(&c,menu,1,0)&0x2000));
    assert(LD8(menu+0x18)==2);
    mouse[3]++;
    assert(catherine_puzzle_pause_mouse(&c,menu,1,0)&0x2000);
    mouse[1]=408;mouse[2]++;mouse[3]++;
    assert(!(catherine_puzzle_pause_mouse(&c,menu,1,0)&0x2000));
    assert(LD8(menu+0x18)==2); /* Grey Retry cannot be selected. */
    /* The emulated pad edge must not immediately confirm the default No. */
    catherine_pause_mouse_consumed=mouse[3];
    raw=1;mouse[7]=1;
    assert(!(catherine_pause_filter_click(0x2000)&0x2000));
    raw=0;mouse[7]=0;
    assert(!(catherine_pause_filter_click(0x2000)&0x2000));
    raw=32;
    assert(catherine_pause_filter_click(0x2000)&0x2000);
    raw=0;
    /* Confirmations retain visibility and consume fresh pointer events. */
    ST8(menu+0x340,1);ST32(menu+0x344,1);
    catherine_puzzle_pause_update(menu);
    mouse[2]++;
    catherine_puzzle_pause_update(menu); /* Must not swallow hover each frame. */
    assert(catherine_puzzle_pause_pointer.move != (unsigned)mouse[2]);
    assert(owners & 1);
    assert(catherine_pause_confirmation_input(menu,0,0)==0x10000);
    ST32(menu+0x344,0); /* Native up handler selects Yes. */
    mouse[3]++;raw=1;mouse[7]=1;
    assert(catherine_pause_confirmation_input(menu,0,0)&0x2000);
    assert(!(catherine_pause_confirmation_input(menu,0,0x2000)&0x2000));
    mouse[7]=0;raw=0;catherine_pause_confirmation_input(menu,0,0);
    mouse[3]++;mouse[7]=1;raw=1;
    assert(catherine_pause_confirmation_input(menu,1,0)==0x20000);
    ST32(menu+0x344,1);
    assert(catherine_pause_confirmation_input(menu,1,0)&0x2000);
    mouse[6]++;
    assert(catherine_pause_confirmation_input(menu,0,0x2000)==0x4000);
    for(unsigned sub=2;sub<=3;++sub){
        ST8(menu+0x340,sub);ST32(menu+0x348,1);
        catherine_puzzle_pause_update(menu);
        mouse[7]=0;raw=0;catherine_pause_confirmation_input(menu,0,0);
        mouse[2]++;
        assert(catherine_pause_confirmation_input(menu,0,0)==0x10000);
        ST32(menu+0x348,0);
        mouse[3]++;
        assert(catherine_pause_confirmation_input(menu,0,0)&0x2000);
        mouse[6]++;
        assert(catherine_pause_confirmation_input(menu,0,0)==0x4000);
        assert(owners & 1);
    }
    catherine_puzzle_pause_hide(menu);assert(!(owners & 1));
    assert(catherine_pc_question_mouse_eligible(0x59));
    assert(catherine_pc_question_mouse_count(0x59)==1);
    /* Ideal Voice shares the native Yes/No handler, including cursor ownership. */
    const uint64_t voice_question=0x22000;
    LD16(0x70007a1210ull+0x18*0x14+4)=2;
    LD16(0x70007a1210ull+0x18*0x14+0xa)=1;
    ST32(voice_question+0xc,0x18);ST32(voice_question+0xe8,30);
    float base=46.f;memcpy(AT(voice_question+0x5c),&base,4);
    assert(catherine_pc_question_mouse_eligible(0x18));
    catherine_pc_question_cursor(0x18,4);assert(owners&4);assert(!hidden);
    catherine_pc_question_mouse_begin();
    mouse[0]=965;mouse[1]=419;mouse[4]=1;mouse[2]++;
    assert(!(catherine_pc_question_mouse_input(&c,voice_question,0)&0x2000));
    assert(LD32(voice_question+0xec)==1);
    mouse[3]++;assert(catherine_pc_question_mouse_input(&c,voice_question,0)&0x2000);
    mouse[0]=50;mouse[1]=50;mouse[2]++;mouse[3]++;raw=1;
    assert(!(catherine_pc_question_mouse_input(&c,voice_question,0x2000)&0x2000));
    mouse[0]=965;mouse[1]=384;mouse[2]++;mouse[3]++;
    assert(catherine_pc_question_mouse_input(&c,voice_question,0)&0x2000);
    assert(LD32(voice_question+0xec)==0);raw=0;
    catherine_pc_question_cursor(0x18,0);assert(!(owners&4));
    assert(c.sp==0x10000);
    puts("Menu mouse tests passed: visibility ownership, hover, fresh clicks, outside clicks, back, disabled Skip and projected rows.");
}
