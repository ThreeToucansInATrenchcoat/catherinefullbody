#pragma once

// Options keep their own indices; section headings never enter navigation.
static inline unsigned pc_graphics_group(unsigned row) {
    return row < 7 ? 0 : 1;
}
static inline int pc_graphics_group_start(unsigned row) {
    return row == 0 || pc_graphics_group(row) != pc_graphics_group(row - 1);
}
static inline unsigned pc_graphics_row_offset(unsigned scroll, unsigned row) {
    return 93 * (row - scroll) + 52 * (pc_graphics_group(row) - pc_graphics_group(scroll));
}
static inline unsigned pc_graphics_visible_rows(unsigned scroll) {
    unsigned count = 0;
    while (scroll + count < PC_GRAPHICS_ROWS && pc_graphics_row_offset(scroll, scroll + count) <= 535)
        ++count;
    return count;
}
static inline unsigned pc_graphics_max_scroll(void) {
    unsigned scroll = 0;
    while (pc_graphics_row_offset(scroll, PC_GRAPHICS_ROWS - 1) > 535) ++scroll;
    return scroll;
}
static inline unsigned pc_graphics_reveal(unsigned scroll, unsigned row) {
    if (row < scroll) scroll = row;
    while (pc_graphics_row_offset(scroll, row) > 535) ++scroll;
    const unsigned maximum = pc_graphics_max_scroll();
    return scroll > maximum ? maximum : scroll;
}
