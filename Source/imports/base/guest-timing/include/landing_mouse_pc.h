#pragma once
#include "menu_mouse_pc.h"
static CatherineMenuPointer catherine_landing_pointer;
static volatile uint64_t catherine_landing_mouse_owner;

/* f_70000adb20 draws these two native brush sprites with an animated
 * horizontal scale. The texture extends above and below the label's band.
 * Resolve an overlap in favor of the paint that is actually on screen. */
static int catherine_landing_on_brush(uint64_t menu, int question, unsigned row, int mouse_x, int mouse_y) {
    static const float main_shape[][2] = {
        {422,11},{422,29},{419,36},{405,40},{84,40},{1,36},{5,7},{11,3},{347,4},{419,6}
    };
    static const float question_shape[][2] = {
        {161,-1},{155,28},{35,37},{7,30},{6,6},{11,2}
    };
    const unsigned count=question ? 2 : 4;
    if (row>=count) return 0;
    const uint64_t index=4*row;
    if (!LD32(menu+(question ? 0x334 : 0x2a4)+index)) return 0;
    const unsigned age=LD32(menu+(question ? 0x33c : 0x2b4)+index);
    const float scale=catherine_menu_float(0x70007b3e20ull+4*(age>10 ? 10 : age));
    if (!(scale>0.f)) return 0;
    const float width=question ? 156.f : 430.f;
    const unsigned seed=LD32(menu+(question ? 0x344 : 0x2c4)+index);
    const float left=(question ? 559.f : 428.f)+(seed<=49 ? width*(1.f-scale) : 0.f);
    const float x=(mouse_x/1.5f-left)/scale;
    const float y=mouse_y/1.5f-(question ? 240.f : 186.f)-23.f*row;
    const float (*shape)[2]=question ? question_shape : main_shape;
    const unsigned points=question ? sizeof(question_shape)/sizeof(question_shape[0]) :
                                     sizeof(main_shape)/sizeof(main_shape[0]);
    for (unsigned i=0; i<points; ++i) {
        const unsigned j=(i+1)%points;
        const float dx=shape[j][0]-shape[i][0],dy=shape[j][1]-shape[i][1];
        if (dx*(y-shape[i][1])-dy*(x-shape[i][0]) < -hypotf(dx,dy)) return 0;
    }
    return 1;
}

static uint32_t catherine_landing_mouse(Cpu *c, uint64_t menu, uint32_t pressed, int question) {
    catherine_landing_mouse_owner=menu;
    unsigned events = catherine_menu_pointer_poll(&catherine_landing_pointer, &pressed);
    if (events & 4) return (pressed & ~0x2000u) | 0x4000u;
    if (!(events & 3)) return pressed;
    int row = catherine_pc_mouse(4) ? catherine_menu_rows(catherine_pc_mouse(0), catherine_pc_mouse(1),
        (question ? 565.f : 428.f) * 1.5f, (question ? 721.f : 858.f) * 1.5f,
        ((question ? 240.f : 186.f) + 19.f) * 1.5f, 23.f * 1.5f, question ? 2 : 4) : -1;
    if (events & 2) pressed &= ~0x2000u;
    unsigned selected = question ? 0x328 : 0x298;
    unsigned fade_in = question ? 0x334 : 0x2a4;
    unsigned in_age = question ? 0x33c : 0x2b4;
    unsigned seed = question ? 0x344 : 0x2c4;
    unsigned fade_out = question ? 0x34c : 0x2d4;
    unsigned out_age = question ? 0x354 : 0x2e4;
    unsigned old = LD32(menu + selected);
    if (catherine_pc_mouse(4) && catherine_landing_on_brush(menu,question,old,
            catherine_pc_mouse(0),catherine_pc_mouse(1))) row=(int)old;
    if (row<0) return pressed;
    if (old != (unsigned)row && old < (question ? 2u : 4u)) {
        ST32(menu + fade_out + old * 4, 1); ST32(menu + out_age + old * 4, 0);
        ST32(menu + selected, row);
        ST32(menu + fade_in + row * 4, 1); ST32(menu + in_age + row * 4, 0);
        ST32(menu + seed + row * 4, 75);
        ST32(menu + fade_out + row * 4, 0); ST32(menu + out_age + row * 4, 0);
        catherine_menu_pointer_sound(c);
    }
    if (events & 2) pressed |= 0x2000u;
    return pressed;
}
