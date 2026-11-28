#pragma once
#include "menu_mouse_pc.h"

enum CatherineRapunzelDialog { C_RAP_PAUSE, C_RAP_CONTINUE };

static CatherineMenuPointer catherine_rapunzel_pause_pointer;
static uint64_t catherine_rapunzel_pause_owner;

extern void f_7000278010(Cpu *c);

static void catherine_rapunzel_pause_watch(uint64_t menu, enum CatherineRapunzelDialog dialog) {
    int interactive = LD32(menu + 0x30) == (dialog == C_RAP_PAUSE ? 2u : 3u);
    if (interactive) {
        if (catherine_rapunzel_pause_owner != menu) {
            catherine_menu_pointer_sync(&catherine_rapunzel_pause_pointer);
            catherine_rapunzel_pause_owner = menu;
        }
        catherine_menu_pointer_show(&catherine_rapunzel_pause_pointer, 32, 1);
    } else if (catherine_rapunzel_pause_owner == menu) {
        catherine_menu_pointer_show(&catherine_rapunzel_pause_pointer, 32, 0);
        catherine_rapunzel_pause_owner = 0;
    }
}

static int catherine_rapunzel_pause_row(enum CatherineRapunzelDialog dialog, int x, int y) {
    if (dialog == C_RAP_CONTINUE)
        return catherine_menu_rows(x,y,854,1090,559,48,2);

    /* f_70001f5bc0 draws a single frame around all three pixel-font rows.
     * Use both margins of the frame, including the space beside the labels. */
    if (x < 726 || x > 1212 || y < 360 || y > 530) return -1;
    return y < 424 ? 0 : y < 466 ? 1 : 2;
}

static uint32_t catherine_rapunzel_pause_input(Cpu *c, uint64_t menu,
                                              enum CatherineRapunzelDialog dialog,
                                              uint32_t pressed) {
    /* The native opening animation can fall through into input on its last update. */
    catherine_rapunzel_pause_watch(menu, dialog);
    unsigned events = catherine_menu_pointer_poll(&catherine_rapunzel_pause_pointer, &pressed);
    if ((events & 4) && dialog == C_RAP_PAUSE) return (pressed & ~0x2000u) | 0x4000u;
    if (!(events & 3)) return pressed;
    if (events & 2) pressed &= ~0x2000u;
    if (!catherine_pc_mouse(4)) return pressed;
    int row = catherine_rapunzel_pause_row(dialog, catherine_pc_mouse(0), catherine_pc_mouse(1));
    if (row < 0) return pressed;
    if (LD32(menu + 0xc) != (unsigned)row) {
        ST32(menu + 0xc, row);
        Cpu call = *c;
        call.x[0] = call.x[1] = call.x[2] = 0;
        f_7000278010(&call);
    }
    return events & 2 ? pressed | 0x2000u : pressed;
}
