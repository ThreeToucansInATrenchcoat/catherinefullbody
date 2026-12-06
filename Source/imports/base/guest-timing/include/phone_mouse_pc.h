#pragma once
#include "menu_mouse_pc.h"

extern void f_700000ffb0(Cpu *c);
extern void f_7000010170(Cpu *c);
extern void f_7000010cc0(Cpu *c);
extern void f_70002782c0(Cpu *c);

// Coordinates use the existing 1920x1080 UI canvas on both platforms.
// Native pages: 5 home, 6 lists, 7 detail, 8 photo, 9 reply, 11 sent, 13 diary.
enum { CATHERINE_PHONE_POINTER = 64 };
static struct {
    uint64_t owner;
    unsigned page, list_page;
    int wheel, wheel_pending, wheel_hover_lock, wheel_x, wheel_y;
    CatherineMenuPointer pointer;
    uint64_t reply_widget;
    unsigned reply_stage, reply_count, footer_hover;
    float reply_left, reply_top;
    struct { float left, top; unsigned page, enabled; } footer[3];
    uint64_t send_widget;
    float send_left,send_top;
} catherine_phone_mouse;

typedef struct {
    uint64_t owner, pad;
    uint32_t held, pressed, navigation;
    unsigned changed;
} CatherinePhoneMouseFrame;

static void catherine_phone_mouse_close(uint64_t owner) {
    if(catherine_phone_mouse.owner!=owner)return;
    catherine_menu_pointer_show(&catherine_phone_mouse.pointer,CATHERINE_PHONE_POINTER,0);
    catherine_menu_navigation_set(CATHERINE_PHONE_POINTER,0);
    memset(&catherine_phone_mouse,0,sizeof catherine_phone_mouse);
}

static void catherine_phone_mouse_sound(Cpu *c) {
    Cpu call=*c;call.x[0]=0x3ea;call.x[1]=(uint32_t)-1;f_70002782c0(&call);
}

static int catherine_phone_mouse_row(int x,int y,int first,int pitch,int height,unsigned count) {
    if(x<315||x>972)return -1;
    for(unsigned i=0;i<count;++i)
        if(y>=first+(int)i*pitch&&y<first+(int)i*pitch+height)return (int)i;
    return -1;
}

// Capture the positions used by native drawing, including the vertical shift
// after each composed reply fragment. Mouse input then shares its layout.
static float catherine_phone_mouse_v(Cpu *c,unsigned reg) {
    uint32_t bits=(uint32_t)c->v[reg];float value;memcpy(&value,&bits,4);return value;
}
static void catherine_phone_mouse_reply_layout(Cpu *c) {
    const uint64_t owner=catherine_phone_mouse.owner;
    if(!owner||c->x[0]!=owner+0x3305b0||LD8(owner+0x10)!=9)return;
    catherine_phone_mouse.reply_widget=c->x[0];
    catherine_phone_mouse.reply_stage=LD8(owner+0x33050c);
    catherine_phone_mouse.reply_count=LD8(c->x[0]+0x16);
    catherine_phone_mouse.reply_left=(catherine_phone_mouse_v(c,0)+catherine_menu_float(0x700071a8a8ull))*1.5f;
    catherine_phone_mouse.reply_top=(catherine_phone_mouse_v(c,1)+catherine_menu_float(0x70007195b4ull))*1.5f;
}
static void catherine_phone_mouse_send_layout(Cpu *c) {
    const uint64_t owner=catherine_phone_mouse.owner;
    if(!owner||LD8(owner+0x10)!=9||c->x[0]!=owner+0x330570)return;
    // Match the native confirmation brush: two 23px strips, 28px apart.
    catherine_phone_mouse.send_widget=c->x[0];
    catherine_phone_mouse.send_left=(catherine_phone_mouse_v(c,0)+13.f)*1.5f;
    catherine_phone_mouse.send_top=(catherine_phone_mouse_v(c,1)+40.f)*1.5f;
}
static int catherine_phone_mouse_footer_index(uint64_t widget) {
    const uint64_t owner=catherine_phone_mouse.owner;
    for(unsigned i=0;owner&&i<3;++i)if(widget==owner+0x344cc8+i*0x38)return (int)i;
    return -1;
}
static void catherine_phone_mouse_footer_layout(Cpu *c,int index) {
    const uint64_t widget=c->x[0];
    catherine_phone_mouse.footer[index].left=(catherine_phone_mouse_v(c,0)+catherine_menu_float(widget+0x1c))*1.5f;
    catherine_phone_mouse.footer[index].top=(catherine_phone_mouse_v(c,1)+catherine_menu_float(widget+0x20))*1.5f;
    catherine_phone_mouse.footer[index].page=LD8(catherine_phone_mouse.owner+0x10);
    catherine_phone_mouse.footer[index].enabled=LD8(widget+0x10)==1&&LD8(widget+0x15)!=0;
}
static unsigned catherine_phone_mouse_footer_hit(unsigned page,int x,int y) {
    for(unsigned i=0;i<3;++i){
        const float left=catherine_phone_mouse.footer[i].left,top=catherine_phone_mouse.footer[i].top;
        if(catherine_phone_mouse.footer[i].page==page&&catherine_phone_mouse.footer[i].enabled&&
           x>=left&&x<left+180&&y>=top&&y<top+45)return i+1;
    }
    return 0;
}

extern void f_700007bf50(Cpu *c);
static void catherine_phone_mouse_footer_mark(Cpu *c,unsigned index) {
    if(catherine_phone_mouse.footer_hover!=index+1)return;
    const float left=catherine_phone_mouse.footer[index].left,top=catherine_phone_mouse.footer[index].top;
    // The footer has no native hover artwork. Add a rounded solid pink
    // highlight through the game's quad renderer, on the same UI canvas.
    for(unsigned strip=0;strip<16;++strip){
        const float y=(strip+.5f)*45/16-22.5f;
        const float inset=22.5f-sqrtf(22.5f*22.5f-y*y);
        float values[]={left+inset,top+strip*45.0f/16,180-2*inset,45.0f/16,0};
        Cpu call=*c;call.x[0]=0xff1493ffu;call.x[1]=1;call.x[2]=call.x[3]=0;
        for(unsigned i=0;i<5;++i){uint32_t bits;memcpy(&bits,&values[i],4);call.v[i]=bits;}
        f_700007bf50(&call);
    }
}

static int catherine_phone_mouse_tutorial_navigation_locked(void) {
    // Same gate as native f_7000027470, called by the list's keyboard handler.
    // The list can remain locally enabled while a tutorial owns navigation.
    const uint64_t state=LD64(0x7000cc9060ull);
    return state&&(LD8(state+0x52)||LD8(state+0x53));
}

static int catherine_phone_mouse_list_selectable(uint64_t list,unsigned row) {
    const unsigned count=LD8(list+0x6fc);
    if(!count||count>7||row>=count)return 0;
    // Native f_700000f8c0 checks +0x700 before changing rows. Tutorial
    // emphasis disables navigation and dims every card except the current one.
    // A mouse row setter must not bypass that restriction.
    if(LD8(list+0x5fa)>=2)return 0;
    if(row!=LD8(list+0x5a4)&&(!LD8(list+0x700)||catherine_phone_mouse_tutorial_navigation_locked()))return 0;
    return LD8(list+0x18+row*0xc8+0x18)!=2;
}

static int catherine_phone_mouse_list_select(Cpu *c,uint64_t list,unsigned row) {
    const unsigned count=LD8(list+0x6fc),old=LD8(list+0x5a4);
    if(!catherine_phone_mouse_list_selectable(list,row)||old>=count)return 0;
    if(old==row)return 1;
    // The brush is separate from the cards. The native setter moves it and
    // clears its previous movement tween, keeping visuals and input together.
    ST8(list+0x18+old*0xc8+0x19,0);
    ST8(list+0x18+row*0xc8+0x19,1);
    Cpu call=*c;call.x[0]=list;call.x[1]=row;f_7000010cc0(&call);
    ST8(list+0x5f1,1);
    catherine_phone_mouse_sound(c);
    return 1;
}

static CatherinePhoneMouseFrame catherine_phone_mouse_begin(Cpu *c,uint64_t owner) {
    CatherinePhoneMouseFrame frame={.owner=owner};
    const unsigned page=LD8(owner+0x10);
    const int visible=page>=3&&page<16;
    if(!visible){catherine_phone_mouse_close(owner);return frame;}
    const uint64_t list=owner+0x32fbe0;
    const unsigned list_page=LD8(list+0x10);
    if(catherine_phone_mouse.owner!=owner){
        if(catherine_phone_mouse.owner)catherine_phone_mouse_close(catherine_phone_mouse.owner);
        catherine_phone_mouse.owner=owner;
        catherine_phone_mouse.page=page;catherine_phone_mouse.list_page=list_page;
        catherine_phone_mouse.wheel=catherine_pc_mouse(5);
    }
    catherine_menu_pointer_show(&catherine_phone_mouse.pointer,CATHERINE_PHONE_POINTER,1);
    catherine_menu_navigation_set(CATHERINE_PHONE_POINTER,1);
    // Native notices own input above the phone (for example Safety awards).
    const uint64_t context_cell=LD64(0x7000cc9f98ull);
    const uint64_t context=context_cell?LD64(context_cell):0;
    if(context&&(LD8(context+0x11)&4u)){
        catherine_phone_mouse.footer_hover=0;
        catherine_menu_pointer_sync(&catherine_phone_mouse.pointer);
        catherine_phone_mouse.wheel=catherine_pc_mouse(5);
        catherine_phone_mouse.wheel_pending=0;
        return frame;
    }
    // A click that opened another phone page cannot activate that new page.
    if(catherine_phone_mouse.page!=page){
        catherine_menu_pointer_sync(&catherine_phone_mouse.pointer);
        catherine_phone_mouse.page=page;catherine_phone_mouse.list_page=list_page;
        catherine_phone_mouse.wheel=catherine_pc_mouse(5);
        catherine_phone_mouse.wheel_pending=0;
        catherine_phone_mouse.wheel_hover_lock=0;
    }
    // A list's movement phase is not a new phone page: queued detents must
    // survive its animation and must not rearm hover under a stationary mouse.
    catherine_phone_mouse.list_page=list_page;
    const uint64_t pad=LD64(0x7000cc9070ull);
    if(!pad)return frame;
    frame.pad=pad;frame.held=LD32(pad);frame.pressed=LD32(pad+4);frame.navigation=LD32(pad+0x18);
    uint32_t pressed=frame.pressed,nav=frame.navigation;
    const unsigned events=catherine_menu_pointer_poll(&catherine_phone_mouse.pointer,&pressed);
    const int inside=catherine_pc_mouse(4),x=catherine_pc_mouse(0),y=catherine_pc_mouse(1);
    const int clicked=(events&2)!=0;
    const int wheel=catherine_pc_mouse(5);
    const int delta=(int32_t)((uint32_t)wheel-(uint32_t)catherine_phone_mouse.wheel);
    catherine_phone_mouse.wheel=wheel;
    const int list_page_open=page==6||page==11;
    if(inside&&list_page_open&&delta){
        int bounded=delta>2400?2400:delta< -2400?-2400:delta;
        if((bounded>0&&catherine_phone_mouse.wheel_pending<0)||
           (bounded<0&&catherine_phone_mouse.wheel_pending>0))catherine_phone_mouse.wheel_pending=0;
        int pending=catherine_phone_mouse.wheel_pending+bounded;
        catherine_phone_mouse.wheel_pending=pending>2400?2400:pending< -2400?-2400:pending;
        catherine_phone_mouse.wheel_hover_lock=1;
        catherine_phone_mouse.wheel_x=x;catherine_phone_mouse.wheel_y=y;
    }
    if(clicked){catherine_phone_mouse.wheel_hover_lock=0;catherine_phone_mouse.wheel_pending=0;}
    else if(catherine_phone_mouse.wheel_hover_lock&&!delta&&!catherine_phone_mouse.wheel_pending&&(events&1)){
        const int dx=x-catherine_phone_mouse.wheel_x,dy=y-catherine_phone_mouse.wheel_y;
        if(dx<=-8||dx>=8||dy<=-8||dy>=8)catherine_phone_mouse.wheel_hover_lock=0;
    }
    int row=-1,accept_row=0;
    const uint64_t home=owner+0x344ad0;
    const unsigned home_phase=LD32(home+8);
    const int home_ready=page==5&&(home_phase==2||home_phase==5);
    const int list_ready=(page==6||page==11)&&list_page==2;
    const uint64_t awards=owner+0x330360;
    const uint64_t record=LD64(awards+0x18);
    const int detail_ready=page==7&&LD8(owner+0x11)==1&&LD8(awards+0x10)==2;
    const int award_ready=detail_ready&&record&&LD8(record+2)==2;
    const uint64_t choices=awards+0x250;
    const int reply_ready=page==9&&LD8(owner+0x11)==1&&LD8(awards+0x10)==2&&
        LD8(awards+0x11)==0&&LD8(awards+0x14)==2;
    const int reply_waiting=reply_ready&&LD32(awards+0x28c)==0xff;
    const unsigned choice_count=LD8(choices+0x16);
    const int choices_active=reply_ready&&LD8(awards+0x298);
    const int choices_ready=reply_waiting&&choices_active&&LD8(choices+0x14)==1&&
        choice_count>=1&&choice_count<=3;
    const int send_confirmation=page==9&&LD8(owner+0x11)==1&&LD8(awards+0x10)==2&&
        LD8(awards+0x14)==2&&LD8(awards+0x224)==4&&LD32(awards+8)>=4;
    const uint64_t movie_dialog=list+0x720;
    const int movie_choices=page==6&&list_page==9&&LD8(movie_dialog+0x10)==2&&
        LD32(movie_dialog+8)>=4&&(LD8(movie_dialog+0x51)==0x12||LD8(movie_dialog+0x51)==0x13);
    const unsigned footer_hit=inside?catherine_phone_mouse_footer_hit(page,x,y):0;
    if(footer_hit!=catherine_phone_mouse.footer_hover){
        if(footer_hit&&(events&1))catherine_phone_mouse_sound(c);
        catherine_phone_mouse.footer_hover=footer_hit;
    }
    // Keep native/tutorial confirmation bound to the selection it was issued
    // for. A simultaneous hover must not retarget it; a deliberate click may.
    if(inside&&(events&3)&&!catherine_phone_mouse.wheel_hover_lock&&
       (!list_ready||clicked||!(frame.pressed&0x2000u))){
        if(send_confirmation){
            const float left=catherine_phone_mouse.send_left,top=catherine_phone_mouse.send_top;
            if(catherine_phone_mouse.send_widget==awards+0x210&&isfinite(left)&&isfinite(top)&&
               x>=left&&x<left+649.5f){
                for(unsigned i=0;i<2;++i)
                    if(y>=top+42*i&&y<top+42*i+34.5f){row=(int)i;break;}
            }
            if(row>=0){
                if(LD8(awards+0x225)!=row){ST8(awards+0x225,row);catherine_phone_mouse_sound(c);}
                accept_row=1;
            }
        }else if(movie_choices){
            const float first=(catherine_menu_float(movie_dialog+0x3c)+41)*1.5f+16;
            row=catherine_menu_rows(x,y,(catherine_menu_float(movie_dialog+0x38)+6)*1.5f,
                (catherine_menu_float(movie_dialog+0x38)+441)*1.5f,first,37.5f,2);
            if(row>=0){
                if(LD8(movie_dialog+0x50)!=row){ST8(movie_dialog+0x50,row);catherine_phone_mouse_sound(c);}
                accept_row=1;
            }
        }else if(home_ready){
            row=catherine_phone_mouse_row(x,y,435,36,36,5);
            if(row>=0){
                const unsigned old=LD8(home+0x14);
                if(old<5&&old!=(unsigned)row){ST8(home+0x14,row);catherine_phone_mouse_sound(c);}
                accept_row=1;
            }
        }else if(list_ready){
            row=catherine_phone_mouse_row(x,y,187,104,99,LD8(list+0x6fc));
            if(row>=0)accept_row=catherine_phone_mouse_list_select(c,list,(unsigned)row);
        }else if(choices_ready){
            // Only the option strips are targets; empty space must not accept
            // a previously selected answer. Native rendering uses 32px rows.
            const float left=catherine_phone_mouse.reply_left,top=catherine_phone_mouse.reply_top;
            if(catherine_phone_mouse.reply_widget==choices&&catherine_phone_mouse.reply_count==choice_count&&
               catherine_phone_mouse.reply_stage==LD8(awards+0x1ac)&&isfinite(left)&&isfinite(top)&&
               x>=left&&x<left+639){
                for(unsigned i=0;i<choice_count;++i)
                    if(y>=top+48*i&&y<top+48*i+36){row=(int)i;break;}
            }
            if(row>=0){
                if(LD8(choices+0x15)!=row){ST8(choices+0x15,row);catherine_phone_mouse_sound(c);}
                accept_row=1;
            }
        }else if(award_ready){
            row=catherine_phone_mouse_row(x,y,420,60,54,3);
            if(row<0){row=catherine_phone_mouse_row(x,y,720,60,54,3);if(row>=0)row+=3;}
            if(row>=0){
                if(LD8(awards+0x299)!=row){ST8(awards+0x299,row);catherine_phone_mouse_sound(c);}
                accept_row=1;
            }
        }
    }
    if(events&4)pressed|=0x4000u;
    if(clicked&&inside){
        if(accept_row)pressed|=0x2000u;
        else if(footer_hit){
            if(footer_hit==3)pressed|=0x4000u;
            else if(footer_hit==2)pressed|=detail_ready&&!award_ready?0x1000u:0x2000u;
            else pressed|=0x8000u;
        }else if(send_confirmation||movie_choices){
            // Blank space behind the inline selector has no action.
        }else if(x>=315&&x<=972&&y>=335&&y<=916){
            if(detail_ready&&!award_ready)pressed|=0x8000u;
            // A flashing cursor waits for Enter. With choices displayed, a
            // body click is safe only when there is exactly one answer.
            else if(reply_waiting&&(!choices_active||(choices_ready&&choice_count==1)))pressed|=0x2000u;
        }else if(y>=958&&y<=1005){
            if(x>=780&&x<=960)pressed|=0x4000u;
            else if(x>=555&&x<=735)pressed|=detail_ready&&!award_ready?0x1000u:0x2000u;
            else if(x>=330&&x<=510&&detail_ready&&!award_ready)pressed|=0x8000u;
            else if(detail_ready&&x>=525&&x<555)nav|=1u<<7;
            else if(detail_ready&&x>735&&x<=765)nav|=1u<<5;
        }else if((list_ready||detail_ready)&&x>=620&&x<=675){
            if(y>=929&&y<958)nav|=1u<<4;
            else if(y>1005&&y<=1031)nav|=1u<<6;
        }
    }
    if(inside&&list_ready&&LD8(list+0x700)&&!catherine_phone_mouse_tutorial_navigation_locked()&&(catherine_phone_mouse.wheel_pending>=120||catherine_phone_mouse.wheel_pending<=-120)){
        const unsigned count=LD8(list+0x6fc),total=LD8(list+0x6fb);
        const unsigned first=LD8(list+0x6fd);
        const unsigned last=total>count?total-count:0;
        const int up=catherine_phone_mouse.wheel_pending>0;
        catherine_phone_mouse.wheel_pending+=up?-120:120;
        // Wheel scrolling clamps at either end; native keyboard navigation wraps.
        if(count&&count<=7&&first<=last&&((up&&first>0)||(!up&&first<last))){
            if(up){
                // Native Page Up (the Left branch in f_700000f8c0).
                ST8(list+0x6fe,first>count?first-count:0);
                ST8(list+0x5f1,1);ST8(list+0x12,4);
                catherine_phone_mouse_sound(c);
            }else{
                Cpu call=*c;call.x[0]=list;f_7000010170(&call);
            }
        }else catherine_phone_mouse.wheel_pending=0;
    }
    if(list_ready&&(!LD8(list+0x700)||catherine_phone_mouse_tutorial_navigation_locked()))catherine_phone_mouse.wheel_pending=0;
    // Footer Choose must obey the same disabled-card state as a row click.
    if(clicked&&list_ready&&!catherine_phone_mouse_list_selectable(list,LD8(list+0x5a4)))
        pressed&=~0x2000u;
    // Only the native phone update sees these pointer-generated button edges.
    // Restore the exact game input before returning to the surrounding scene.
    if(catherine_pc_mouse(7))ST32(pad,frame.held&~0x2000u);
    ST32(pad+4,pressed);ST32(pad+0x18,nav);frame.changed=1;
    return frame;
}

static void catherine_phone_mouse_end(const CatherinePhoneMouseFrame *frame) {
    if(frame->changed&&LD64(0x7000cc9070ull)==frame->pad){
        ST32(frame->pad,frame->held);ST32(frame->pad+4,frame->pressed);ST32(frame->pad+0x18,frame->navigation);
    }
    if(LD8(frame->owner+0x10)>=16)catherine_phone_mouse_close(frame->owner);
}
