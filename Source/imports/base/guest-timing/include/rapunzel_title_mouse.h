#pragma once
#include "menu_mouse_pc.h"

enum CatherineRapTitleHit {
    RAP_NO_HIT, RAP_PRIMARY, RAP_QUIT, RAP_START_TEXT, RAP_STAGE_UP, RAP_STAGE_DOWN
};

static CatherineMenuPointer catherine_rap_title_pointer;
static uint64_t catherine_rap_title_owner, catherine_rap_stage_list;
static unsigned catherine_rap_title_phase, catherine_rap_title_hover, catherine_rap_stage_mask;
static unsigned catherine_rap_title_consumed;

/* The cabinet and its instruction card share the centred 1920x1080 canvas.
 * The title has a Play card, the attract screen has Title, and the stage
 * selector has two arrows around the stage number when another stage exists. */
static unsigned catherine_rap_title_hit(uint64_t menu, unsigned phase, int x, int y) {
    if (x >= 1520 && x <= 1860) {
        if (y >= 65 && y <= 164) return RAP_PRIMARY;
        if (y >= 177 && y <= 302) return RAP_QUIT;
    }
    if (phase == 10 && x >= 655 && x <= 1310 && y >= 624 && y <= 684)
        return RAP_START_TEXT;
    if (phase != 18) return RAP_NO_HIT;
    if (x >= 1146 && x <= 1201) {
        const unsigned stage = LD32(menu + 0x35c);
        if (y >= 594 && y < 634 && stage < LD32(menu + 0x348)) return RAP_STAGE_UP;
        if (y > 673 && y <= 711 && stage > 1) return RAP_STAGE_DOWN;
    }
    return x >= 796 && x <= 1210 && y >= 634 && y <= 673 ? RAP_START_TEXT : RAP_NO_HIT;
}

/* Title/Quit is a separate native input state from Play/Quit. Its hover
 * must not depend on an edge that another active UI update already consumed. */
static void catherine_rap_title_update(uint64_t menu, unsigned phase) {
    const unsigned visible = phase == 10 || phase == 14 || phase == 18;
    if (menu != catherine_rap_title_owner || phase != catherine_rap_title_phase) {
        catherine_menu_pointer_sync(&catherine_rap_title_pointer);
        catherine_rap_title_hover = phase == 14 && catherine_pc_mouse(4) ?
            catherine_rap_title_hit(menu, phase, catherine_pc_mouse(0), catherine_pc_mouse(1)) : RAP_NO_HIT;
        catherine_rap_stage_list = 0;
    }
    catherine_rap_title_owner = menu;
    catherine_rap_title_phase = phase;
    catherine_menu_pointer_show(&catherine_rap_title_pointer, 16, visible);
}

static uint32_t catherine_rap_title_input(uint64_t menu, uint32_t pressed) {
    const unsigned phase = LD32(menu + 0x1c);
    /* The native update can enter its next state within the same guest tick. */
    catherine_rap_title_update(menu, phase);
    const unsigned events = catherine_menu_pointer_poll(&catherine_rap_title_pointer, &pressed);
    const unsigned click = catherine_rap_title_pointer.click;
    if (click && click == catherine_rap_title_consumed) {
        if (!catherine_config_setting(PC_RAW_KEY, 0) && !catherine_config_setting(PC_RAW_PAD, 0))
            pressed &= ~0x2000u;
        if (!catherine_pc_mouse(7)) catherine_rap_title_consumed = 0;
    }
    if (events & 4) return (pressed & ~0x2000u) | 0x4000u;
    if (!(events & 3) && phase != 14) {
        if (pressed) catherine_rap_title_hover = RAP_NO_HIT;
        return pressed;
    }
    /* The Title/Quit card has its own continuous hover path. Clicks still
     * use fresh edges and its native Title (0x1000)/Quit (0x4000) actions. */
    const unsigned hit = catherine_pc_mouse(4) ?
        catherine_rap_title_hit(menu, phase, catherine_pc_mouse(0), catherine_pc_mouse(1)) : RAP_NO_HIT;
    catherine_rap_title_hover = hit;
    if (!(events & 2)) return pressed;
    catherine_rap_title_consumed = click;
    pressed &= ~0x2000u;
    if (hit == RAP_QUIT) return pressed | 0x4000u;
    if (hit == RAP_START_TEXT || hit == RAP_PRIMARY)
        return pressed | (phase == 14 ? 0x1000u : 0x2000u);
    if (hit == RAP_STAGE_UP || hit == RAP_STAGE_DOWN) {
        catherine_rap_stage_list = menu + 0x330;
        catherine_rap_stage_mask = LD32(catherine_rap_stage_list + (hit == RAP_STAGE_UP ? 0x1c : 0x20));
    }
    return pressed;
}

/* Feed only this chooser's direction read. Its normal scroll, bounds, stage
 * assignment and arcade sound are shared with keyboard and controller. */
static uint32_t catherine_rap_stage_direction(uint64_t list, uint32_t native_direction) {
    if (list != catherine_rap_stage_list) return native_direction;
    catherine_rap_stage_list = 0;
    return native_direction | catherine_rap_stage_mask;
}

extern void f_700008fd00(Cpu *c);
static void catherine_rap_title_mark(Cpu *c, uint64_t menu) {
    if (!catherine_rap_title_hover || !catherine_rap_title_pointer.active ||
        !c->x[20] || LD32(menu + 0x1c) != catherine_rap_title_phase || !catherine_pc_mouse(4)) return;
    /* Native cabinet sprite 0x17 is the same triangular cursor that precedes
     * Hint, Give Up, and Cancel. Keep card markers inside the display bezel. */
    float x, y;
    switch (catherine_rap_title_hover) {
    case RAP_PRIMARY: x = 1480; y = 81; break;
    case RAP_QUIT: x = 1480; y = 200; break;
    case RAP_STAGE_UP: x = 1119; y = 596; break;
    case RAP_STAGE_DOWN: x = 1119; y = 672; break;
    default: x = catherine_rap_title_phase == 18 ? 762 : 622; y = 637; break;
    }
    Cpu call = *c;
    call.x[0] = c->x[20]; call.x[1] = 0x17; call.x[2] = 0xffff00ffu;
    /* The attract child draws the replacement card after the title task.
     * Its card covers layer 0x36; keep this card's hover marker above it. */
    call.x[3] = catherine_rap_title_phase == 14 ? 0x37 : 0x36;
    uint32_t bx, by; memcpy(&bx, &x, sizeof(bx)); memcpy(&by, &y, sizeof(by));
    call.v[0] = bx; call.v[1] = by; call.v[2] = call.v[3] = 0x3f800000u;
    f_700008fd00(&call);
}

/* Keep the authored flashing arcade text, but name the actual confirm binding.
 * These three sites are PRESS, the highlighted key, and the remaining phrase. */
#ifdef __cplusplus
extern "C"
#endif
const char* catherine_controller_prompt_label(unsigned button);
static void catherine_rap_start_prompt(Cpu* c) {
    const uint64_t site=c->x[30];
    if(site!=0x70001f915cull&&site!=0x70001f9190ull&&site!=0x70001f91bcull)return;
    static char key[40];const char* name=catherine_controller_prompt_label(0);unsigned n=0;
    for(;name[n]&&n+1<sizeof key;++n)key[n]=name[n]>='a'&&name[n]<='z'?name[n]-'a'+'A':name[n];
    key[n]=0;
    const float left=650.f-9.f*(15.f+n);
    float x=site==0x70001f915cull?left:site==0x70001f9190ull?left+108.f:left+108.f+18.f*(n+1);
    memcpy(&c->v[0],&x,sizeof x);
    c->x[3]=(uint64_t)(uintptr_t)(site==0x70001f915cull?"PRESS":site==0x70001f9190ull?key:"TO START");
}
