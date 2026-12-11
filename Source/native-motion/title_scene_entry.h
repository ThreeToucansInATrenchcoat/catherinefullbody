#pragma once

/* The logo-skipping branch bypasses the original L_70002903a8 scene-entry
 * reset. A new title scene must not reuse the piano continuation left by
 * New Game: that continuation assumes its camera is already over the keys.
 * Standalone DEV movies deliberately return to the live piano selection. */
static inline void catherine_title_skip_intro_selection(int skip_startup_logos,
                                                        int return_from_movie) {
    if (!skip_startup_logos || return_from_movie) return;
    ST16(LD64(0x7000ccb9f8ull), 0xffffu);
    ST16(LD64(0x7000ccba00ull), 0xffffu);
}
