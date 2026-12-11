#pragma once
#include "menu_mouse_pc.h"

/* This screen shares its bottom-right prompt strip between movies and events.
 * Return pad edges to the native paused handler; never invoke skip directly or
 * turn an unpaused click into a pause/skip shortcut. */
static CatherineMenuPointer catherine_cutscene_pause_pointer;
static struct { float left, right, top, bottom; int ready; } catherine_cutscene_pause_targets[2];
/* Text positions use 1280x720, while measured font widths and prompt icons
 * already use 1920x1080. Match the native renderer's 2/3 text conversion. */
static void catherine_cutscene_pause_target(unsigned target, float left, float width,
                                            float icon, float y) {
    if (target > 1 || !isfinite(left) || !isfinite(width) || width <= 0 ||
        !isfinite(icon) || !isfinite(y)) return;
    catherine_cutscene_pause_targets[target].left = fminf(left*1.5f, icon-18.f)-9.f;
    catherine_cutscene_pause_targets[target].right = fmaxf(left*1.5f+width, icon+18.f)+9.f;
    catherine_cutscene_pause_targets[target].top = y-33.f;
    catherine_cutscene_pause_targets[target].bottom = y+33.f;
    catherine_cutscene_pause_targets[target].ready = 1;
}
static uint32_t catherine_cutscene_pause_mouse(int paused) {
    catherine_menu_pointer_show(&catherine_cutscene_pause_pointer, 128u, paused);
    if (!paused) {
        catherine_cutscene_pause_targets[0].ready = catherine_cutscene_pause_targets[1].ready = 0;
        return 0;
    }
    uint32_t ignored = 0;
    const unsigned events = catherine_menu_pointer_poll(&catherine_cutscene_pause_pointer, &ignored);
    if (!(events & 2u) || !catherine_pc_mouse(4)) return 0;
    const int x = catherine_pc_mouse(0), y = catherine_pc_mouse(1);
    for (unsigned i=0; i<2; ++i) {
        if (catherine_cutscene_pause_targets[i].ready &&
            x >= catherine_cutscene_pause_targets[i].left && x <= catherine_cutscene_pause_targets[i].right &&
            y >= catherine_cutscene_pause_targets[i].top && y <= catherine_cutscene_pause_targets[i].bottom)
            return i ? 0x8000u : 0x4000u; /* Skip (Item/Ctrl) or Resume (Cancel). */
    }
    return 0;
}
