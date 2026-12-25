#pragma once

#include <uchar.h>
#include "config_pc_host.h"
#include "menu_mouse_pc.h"
#include "config_bindings_ui.h"
#include "pc_dialogs.h"
#include "pc_dropdown.h"
#include "pc_localization.h"

extern void f_700009c1a0(Cpu *c);
extern void f_70002abad0(Cpu *c);
extern void f_7000277ff0(Cpu *c);
extern void f_700008fd00(Cpu *c);
extern void f_700008e4e0(Cpu *c);
extern void f_700008e540(Cpu *c);
extern void f_700008db30(Cpu *c);
extern void f_7000034720(Cpu *c);
extern void f_7000034100(Cpu *c);
extern void f_7000031d70(Cpu *c);
extern void f_7000072920(Cpu *c);
extern void f_70000729d0(Cpu *c);
extern void f_7000072a70(Cpu *c);
extern void f_7000072b10(Cpu *c);
extern void f_700027b9a0(Cpu *c);

static uint64_t pc_voice_reload_menu;
static unsigned pc_voice_reload_slots;

static inline void pc_config_live_voice_begin(Cpu *c,uint64_t menu,unsigned japanese) {
    pc_voice_reload_menu=menu;
    pc_voice_reload_slots=0;
    // Reload the existing dialogue banks in place. Their logical IDs and
    // completion callbacks belong to the current scene; music keeps playing.
    for(unsigned slot=0;slot<16;++slot) {
        const uint64_t bank=0x7003198dc0ull+slot*0x228ull;
        if(LD32(bank)!=3)continue;
        unsigned char request[0x220];
        memcpy(request,(const void*)(uintptr_t)(bank+8),sizeof request);
        char *acb=(char*)request+8,*awb=(char*)request+0x108;
        const char *relative=!strncmp(acb,"sound_JP/",9)?acb+9:
                             !strncmp(acb,"sound/",6)?acb+6:0;
        // Puzzle exertions and boss speech do not use "voice" in their names.
        // Leave music, ambience and effect-only banks running throughout.
        if(!relative||(!strstr(relative,"voice")&&strncmp(relative,"evv_",4)&&
            strncmp(relative,"evv_acb/",8)&&strncmp(relative,"pzl_char_",9)&&
            strncmp(relative,"pzl_boss_",9)&&strcmp(relative,"odoriba.acb")&&
            strcmp(relative,"trial.acb")))continue;
        char path[256];
        snprintf(path,sizeof path,"%s%s",japanese?"sound_JP/":"sound/",relative);
        if(!strcmp(path,acb))continue;
        memcpy(acb,path,strlen(path)+1);
        if(*awb) {
            relative=!strncmp(awb,"sound_JP/",9)?awb+9:!strncmp(awb,"sound/",6)?awb+6:0;
            if(relative){snprintf(path,sizeof path,"%s%s",japanese?"sound_JP/":"sound/",relative);memcpy(awb,path,strlen(path)+1);}
        }
        Cpu reload=*c;reload.x[0]=(uint64_t)(uintptr_t)request;
        f_700027b9a0(&reload);
        pc_voice_reload_slots|=1u<<slot;
    }
    // All Config contexts retain their existing music and scene bank IDs.
    // The original title path tears down every sound group, restarting music.
    ST8(menu+0x17c,japanese);
}

static inline int pc_config_live_voice_wait(uint64_t menu) {
    if(pc_voice_reload_menu!=menu)return 0;
    for(unsigned slot=0;slot<16;++slot)
        if((pc_voice_reload_slots&(1u<<slot))&&LD32(0x7003198dc0ull+slot*0x228ull)!=3)return 1;
    pc_voice_reload_menu=0;pc_voice_reload_slots=0;
    return 0;
}

unsigned catherine_pc_display_dialog;
unsigned catherine_pc_question;

// Use the host preview's monotonic Windows clock, independent of rendered frames.
#include "../../../../../platform/host_clock.h"
static uint64_t catherine_pc_display_deadline_ms;

static inline void pc_display_countdown_begin(void) {
    catherine_pc_display_deadline_ms = catherine_host_milliseconds() + 15000;
}

unsigned catherine_config_display_countdown_seconds(void) {
    const uint64_t now = catherine_host_milliseconds();
    if (now >= catherine_pc_display_deadline_ms) return 0;
    const uint64_t seconds = (catherine_pc_display_deadline_ms - now + 999) / 1000;
    return seconds > 15 ? 15 : (unsigned)seconds;
}

const uint16_t *catherine_config_display_countdown_text(void) {
    static uint16_t text[64];
    const uint16_t* localized_prefix=catherine_pc_localize_utf16("Display settings revert in ");
    uint16_t prefix[64];memcpy(prefix,localized_prefix,64*sizeof(uint16_t));
    const uint16_t* suffix=catherine_pc_localize_utf16(" seconds.");
    const unsigned seconds = catherine_config_display_countdown_seconds();
    unsigned n = 0;
    for (unsigned i = 0; prefix[i]; ++i) text[n++] = prefix[i];
    if (seconds >= 10) text[n++] = '0' + seconds / 10;
    text[n++] = '0' + seconds % 10;
    for (unsigned i = 0; suffix[i]; ++i) text[n++] = suffix[i];
    text[n] = 0;
    return text;
}

enum {
    CATHERINE_CONFIG_GAME = 0,
    CATHERINE_CONFIG_AUDIO = 4,
    CATHERINE_CONFIG_DISPLAY = 1,
    CATHERINE_CONFIG_CONTROL = 2,
    CATHERINE_CONFIG_ADVANCED_DISPLAY = 3,
    CATHERINE_CONFIG_ACTIVE = 4,
    CATHERINE_CONFIG_PROMPT = 5,
    CATHERINE_CONFIG_UP = 1 << 4,
    CATHERINE_CONFIG_RIGHT = 1 << 5,
    CATHERINE_CONFIG_DOWN = 1 << 6,
    CATHERINE_CONFIG_LEFT = 1 << 7,
    CATHERINE_CONFIG_TAB = (1 << 10) | (1 << 11),
    CATHERINE_CONFIG_CONFIRM = 1 << 13,
    CATHERINE_CONFIG_OTHER_ACTION = (1 << 14) | (1 << 15)
};

enum CatherineConfigPcInput {
    CATHERINE_CONFIG_INPUT_NATIVE,
    CATHERINE_CONFIG_INPUT_HANDLED,
    CATHERINE_CONFIG_INPUT_MENU_ONLY,
    CATHERINE_CONFIG_INPUT_SAVE
};

enum { PC_VISIBLE_DISPLAY = PC_DISPLAY_ROWS, PC_VISIBLE_BINDINGS = 1, PC_TEXT_SLOTS = 80, PC_GRAPHICS_ROWS = 12, PC_VISIBLE_GRAPHICS = 6 };
#include "pc_advanced_layout.h"

static struct {
    uint64_t handle;
    char16_t text[192];
} pc_text[PC_TEXT_SLOTS];

static struct {
    uint64_t menu;
    unsigned previous_tab, selected_tab, row, scroll;
    unsigned capturing, armed, apply_held, save_after_apply, mouse_move, mouse_click;
    unsigned control_player, device_open, device_row, device_scroll, device_wheel;
    const char *notice;
    unsigned graphics_wheel;
    int graphics_wheel_pending, graphics_wheel_x, graphics_wheel_y;
    unsigned graphics_wheel_hover_lock;
} catherine_config_pc;

int catherine_config_pc_is_open(void) {
    return catherine_config_pc.menu != 0;
}

void catherine_config_pc_question_pointer_consumed(void) {
    if (!catherine_config_pc.menu) return;
    // Native modal state bypasses Config input. Consume its pointer serials here
    // so dismissing No cannot edit the row under the closing question.
    catherine_config_pc.mouse_move = catherine_pc_mouse(2);
    catherine_config_pc.mouse_click = catherine_pc_mouse(3);
    catherine_config_pc.capturing = 2;
}

static struct {
    unsigned open, capturing, armed, dialog, wait_release, save_applying, apply_held;
    unsigned mouse_move, mouse_click, wheel_held, dragging, ignore_footer_mouse, back_mouse_held, shortcut_held;
    float wheel_wait;
    CatherineBindingFocus focus;
    const char *notice;
} catherine_bindings_ui;

static inline unsigned catherine_config_pc_tab(uint64_t menu) {
    return LD32(menu + 8);
}

// The original Subtitles descriptor is visible in modes 0..5, hidden in 6.
static inline int catherine_config_pc_subtitles_visible(uint64_t menu) {
    return LD32(menu + 4) < 6;
}

static inline unsigned catherine_config_pc_added_rows(uint64_t menu, unsigned tab) {
    // Native mode6 is first-boot/restricted Brightness, not a full Config page.
    if (LD32(menu + 4) >= 6) return 0;
    if (tab == CATHERINE_CONFIG_GAME) return 0;
    if (tab == CATHERINE_CONFIG_DISPLAY) return PC_DISPLAY_ROWS;
    if (tab == CATHERINE_CONFIG_ADVANCED_DISPLAY) return PC_GRAPHICS_ROWS;
    if (tab == CATHERINE_CONFIG_AUDIO) return catherine_config_pc_subtitles_visible(menu) ? 6 : 0;
    return tab == CATHERINE_CONFIG_CONTROL && LD32(menu + 4) < 6 ? 3 : 0;
}

static inline int pc_config_graphics_page(unsigned tab) {
    return tab==CATHERINE_CONFIG_DISPLAY||tab==CATHERINE_CONFIG_ADVANCED_DISPLAY;
}
static inline unsigned pc_config_graphics_field(unsigned tab,unsigned row) {
    static const unsigned fields[]={PC_ANISOTROPIC_FILTERING,PC_AA,PC_INTERNAL_RESOLUTION,PC_SUPERSAMPLING,
        PC_DOF_QUALITY,PC_SHADOW_RESOLUTION,PC_SHADOW_FILTERING,PC_DISTORTION_FILTER,PC_MOVIES,PC_CLASSIC_FONT,PC_SKIP_INTRO,PC_DISABLE_CUTSCENE_WATERMARK};
    return tab==CATHERINE_CONFIG_ADVANCED_DISPLAY?fields[row]:row==3?PC_VSYNC:row==4?PC_FPS_COUNTER:row;
}

static inline int catherine_config_bindings_visible(uint64_t menu) {
    return catherine_bindings_ui.open && catherine_config_pc.menu == menu &&
           catherine_config_pc_tab(menu) == CATHERINE_CONFIG_CONTROL;
}

// Native Config header positions on the 1920x1080 canvas.
static inline unsigned pc_config_arrow_at(int x, int y) {
    if (y < 58 || y >= 148) return 0;
    if (x >= 385 && x < 475) return 1u << 10;
    if (x >= 840 && x < 930) return 1u << 11;
    return 0;
}

static unsigned pc_config_pending_tabs, pc_config_previous_tab_key, pc_config_tab_key_held;
static unsigned pc_config_tab_latched;

static inline uint32_t catherine_config_bindings_chrome_color(uint64_t menu, unsigned sprite, uint32_t rgba) {
    const unsigned direction = (sprite == 0xc || sprite == 0x10) ? 1u << 10 :
                               (sprite == 0xd || sprite == 0x11) ? 1u << 11 : 0;
    if (!direction) return rgba;
    if (catherine_config_bindings_visible(menu)) return 0x68686800u | (rgba & 0xffu);
    if (LD32(menu + 0xc) == CATHERINE_CONFIG_ACTIVE && !catherine_bindings_ui.dialog &&
        !catherine_bindings_ui.save_applying && !catherine_pc_display_dialog && catherine_pc_mouse(4) &&
        pc_config_arrow_at(catherine_pc_mouse(0), catherine_pc_mouse(1)) == direction)
        return ((sprite == 0xc || sprite == 0xd) ? 0xff82c400u : 0xffc9e500u) | (rgba & 0xffu);
    return rgba;
}

static inline uint32_t catherine_config_pc_tab_intent(uint64_t pad) {
    uint32_t buttons = LD32(pad + 4);
    const unsigned key = catherine_config_setting(PC_RAW_KEY, 0);
    const unsigned preset = catherine_config_setting(PC_MOVEMENT_PRESET, 0);
    const unsigned previous = preset == 1 ? 'W' : 'Q', next = preset == 1 ? 'R' : 'E';
    const int keyboard = catherine_config_setting(PC_INPUT_LAYOUT, 0) == 0;
    const int left = keyboard && key && (key == previous || key == (unsigned)catherine_config_setting(PC_KEY_BINDING + 8, 0));
    const int right = keyboard && key && (key == next || key == (unsigned)catherine_config_setting(PC_KEY_BINDING + 7, 0));
    pc_config_tab_key_held = left || right;
    if (key && key != pc_config_previous_tab_key && pc_config_tab_key_held)
        pc_config_pending_tabs |= left ? 1u << 10 : 1u << 11;
    pc_config_previous_tab_key = key;
    return buttons | pc_config_pending_tabs;
}

static inline uint32_t catherine_config_pc_tab_buttons(uint64_t pad) {
    uint32_t buttons = LD32(pad + 4);
    if (catherine_bindings_ui.open || catherine_bindings_ui.dialog ||
        catherine_bindings_ui.save_applying || catherine_pc_display_dialog) {
        pc_config_pending_tabs = 0;
        pc_config_tab_latched = 0;
        return buttons & ~CATHERINE_CONFIG_TAB;
    }
    // A keyboard tab edge can arrive one frame before its native shoulder
    // alias. Treat both as the same press, rather than skipping two pages.
    const unsigned events=(buttons|pc_config_pending_tabs)&CATHERINE_CONFIG_TAB;
    const unsigned fresh=events&~pc_config_tab_latched;
    pc_config_tab_latched=(LD32(pad)&CATHERINE_CONFIG_TAB)|events;
    buttons=(buttons&~CATHERINE_CONFIG_TAB)|fresh;
    pc_config_pending_tabs = 0;
    return buttons;
}

static inline int catherine_config_display_entering(uint64_t menu) {
    const unsigned state = LD32(menu + 0xc);
    return LD32(menu + 4) < 6 && catherine_config_pc_tab(menu) == CATHERINE_CONFIG_DISPLAY &&
           (state < CATHERINE_CONFIG_ACTIVE || (state >= 14 && state <= 17));
}

static inline int catherine_config_pc_page_visible(uint64_t menu) {
    const unsigned state = LD32(menu + 0xc);
    return state == CATHERINE_CONFIG_ACTIVE || catherine_config_display_entering(menu) ||
           state == CATHERINE_CONFIG_PROMPT;
}

static inline uint32_t catherine_config_page_alpha(uint64_t menu) {
    // Use the Brightness row's opacity to reveal the entire Display page together.
    return LD8(menu + (catherine_config_display_entering(menu) ? 0x59 : 0x3c));
}

static unsigned pc_config_arrow_key, pc_config_arrow_repeat;
static float pc_config_arrow_wait;

static inline unsigned pc_config_arrow_direction(unsigned key) {
    return key == 0x25 ? CATHERINE_CONFIG_LEFT : key == 0x26 ? CATHERINE_CONFIG_UP :
           key == 0x27 ? CATHERINE_CONFIG_RIGHT : CATHERINE_CONFIG_DOWN;
}

static inline void pc_config_update_arrow_keys(unsigned tab) {
    const unsigned raw = catherine_config_setting(PC_INPUT_LAYOUT, 0) == 0 ?
        catherine_config_setting(PC_RAW_KEY, 0) : 0;
    const unsigned key = raw == 0x25 || raw == 0x27 ||
        ((tab == CATHERINE_CONFIG_CONTROL || tab == CATHERINE_CONFIG_ADVANCED_DISPLAY) && (raw == 0x26 || raw == 0x28)) ? raw : 0;
    pc_config_arrow_repeat = 0;
    if (!key) { pc_config_arrow_key = 0; pc_config_arrow_wait = 0; return; }
    if (key != pc_config_arrow_key) {
        pc_config_arrow_key = key;
        pc_config_arrow_wait = .30f;
        pc_config_arrow_repeat = pc_config_arrow_direction(key);
    } else {
        const uint32_t bits = LD32(0x70031cc1e8ull);
        float delta; memcpy(&delta, &bits, 4);
        if (!(delta > 0 && delta < .1f)) delta = 1.0f / 30.0f;
        pc_config_arrow_wait -= delta;
        if (pc_config_arrow_wait <= 0) {
            pc_config_arrow_wait += .12f;
            pc_config_arrow_repeat = pc_config_arrow_direction(key);
        }
    }
}

static inline uint32_t catherine_config_pc_repeat(uint64_t menu, uint64_t pad) {
    const uint32_t repeat = LD32(pad + 0x18);
    if (pc_config_arrow_key) {
        const unsigned axis = pc_config_arrow_key == 0x26 || pc_config_arrow_key == 0x28
            ? CATHERINE_CONFIG_UP | CATHERINE_CONFIG_DOWN : CATHERINE_CONFIG_LEFT | CATHERINE_CONFIG_RIGHT;
        return (repeat & ~axis) | pc_config_arrow_repeat;
    }
    if (catherine_config_pc_tab(menu) != CATHERINE_CONFIG_DISPLAY && !catherine_bindings_ui.open) return repeat;

    const unsigned vertical = CATHERINE_CONFIG_UP | CATHERINE_CONFIG_DOWN;
    const unsigned horizontal = CATHERINE_CONFIG_LEFT | CATHERINE_CONFIG_RIGHT;
    const unsigned directions = vertical | horizontal;
    const uint32_t dpad_held = LD32(pad) & directions;
    if (dpad_held) {
        const unsigned axis = (dpad_held & vertical) ? vertical : horizontal;
        if (catherine_bindings_ui.open) return repeat & (~directions | axis);
        return (repeat & ~directions) | (LD32(pad + 8) & axis);
    }

    // The guest stick ranges from -128 to 127. Require a decisive horizontal tilt
    // for changing values so a slightly angled up/down gesture stays vertical.
    const int x = (int32_t)LD32(pad + 0x20);
    const int y = (int32_t)LD32(pad + 0x24);
    const int abs_x = x < 0 ? -x : x;
    const int abs_y = y < 0 ? -y : y;
    unsigned direction = 0;
    if (abs_x >= 56 && abs_x >= abs_y + 20)
        direction = x < 0 ? CATHERINE_CONFIG_LEFT : CATHERINE_CONFIG_RIGHT;
    else if (abs_y >= 33 && abs_y >= abs_x + 12)
        direction = y < 0 ? CATHERINE_CONFIG_UP : CATHERINE_CONFIG_DOWN;
    return repeat & (~directions | direction);
}

static inline unsigned catherine_config_pc_row_count(uint64_t menu, unsigned tab) {
    const unsigned mode = LD32(menu + 4);
    if (mode > 6) return 0;
    unsigned first, end;
    switch (tab) {
    case CATHERINE_CONFIG_GAME: first = 0xc; end = 2; break;
    case CATHERINE_CONFIG_DISPLAY: first = 0x34; end = 2; break;
    case CATHERINE_CONFIG_CONTROL: first = 0x5c; end = 3; break;
    case CATHERINE_CONFIG_ADVANCED_DISPLAY: return 0;
    case CATHERINE_CONFIG_AUDIO: first = 0xfc; end = 1; break;
    default: return 0;
    }
    const uint64_t descriptor = 0x70007a0448ull + mode + first;
    unsigned rows = 0;
    for (unsigned index = 0; index < end; ++index) {
        rows += LD8(descriptor + index * 20) != 2;
    }
    return rows;
}

// The old keyboard-only native page is unused after combining both binding
// columns. Reuse its safe native tab slot for an empty Advanced Display page.
static inline unsigned pc_config_next_tab(uint64_t menu,unsigned current,int step) {
    static const unsigned order[]={CATHERINE_CONFIG_GAME,CATHERINE_CONFIG_DISPLAY,
        CATHERINE_CONFIG_ADVANCED_DISPLAY,CATHERINE_CONFIG_CONTROL,CATHERINE_CONFIG_AUDIO};
    unsigned at=0;while(at<5&&order[at]!=current)++at;if(at==5)at=0;
    for(unsigned i=0;i<5;++i){
        at=(at+5+(step<0?-1:1))%5;const unsigned next=order[at];
        if(next==CATHERINE_CONFIG_ADVANCED_DISPLAY||catherine_config_pc_row_count(menu,next)||catherine_config_pc_added_rows(menu,next))return next;
    }
    return current;
}

static inline int catherine_config_pc_selected(uint64_t menu) {
    return LD32(menu + 4) < 6 && catherine_config_pc.menu == menu && catherine_config_pc.selected_tab == catherine_config_pc_tab(menu) + 1 &&
           catherine_config_pc_page_visible(menu);
}

static inline uint32_t catherine_config_row_highlight_alpha(uint64_t menu) {
    // Player selectors and their binding links use text colour and box outlines.
    // Only suppress the native selection brush; retain the page's own opacity.
    if (catherine_config_pc_tab(menu) == CATHERINE_CONFIG_CONTROL && catherine_config_pc_selected(menu)) return 0;
    return catherine_config_page_alpha(menu);
}

static inline float pc_list_top(uint64_t menu) {
    if (catherine_config_pc_tab(menu) == CATHERINE_CONFIG_DISPLAY) return 211.5f;
    return 211.5f + 140.0f * catherine_config_pc_row_count(menu, catherine_config_pc_tab(menu));
}

static inline float pc_audio_text_choice_y(void) {
    return catherine_regional_audio_only() ? 421.5f : 561.5f;
}

// The six stock choices fit on a single line. Longer lists cycle through
// one centered value. Use the same positions for painting and pointer input.
enum { PC_LANGUAGE_INLINE_MAX = 6, PC_LANGUAGE_X = 332,
       PC_LANGUAGE_WIDTH = 420, PC_LANGUAGE_ARROW = 76 };
static inline int pc_language_arrow_at(int x, float y, float top) {
    if (y < top - 8.f || y >= top + 55.f) return 0;
    if (x >= PC_LANGUAGE_X - 8 && x < PC_LANGUAGE_X + PC_LANGUAGE_ARROW) return -1;
    if (x >= PC_LANGUAGE_X + PC_LANGUAGE_WIDTH - PC_LANGUAGE_ARROW &&
        x < PC_LANGUAGE_X + PC_LANGUAGE_WIDTH + 8) return 1;
    return 0;
}

// The native Subtitles descriptor uses zero for On. Read the live draft,
// including unsaved changes, without overwriting the child preference.
static inline int pc_audio_subtitles_enabled(Cpu *c,uint64_t menu) {
    Cpu read=*c;read.x[0]=menu;read.x[1]=2;f_7000034100(&read);
    return (unsigned)read.x[0]==0;
}

static inline float catherine_config_pc_y(uint64_t menu) {
    if (catherine_config_pc_tab(menu) == CATHERINE_CONFIG_AUDIO)
        return catherine_config_pc.row ? (pc_audio_text_choice_y()+140.f*(catherine_config_pc.row>=4?catherine_config_pc.row-3:catherine_config_pc.row-1)-70.0f-15.0f)/1.5f : 115.0f;
    if (catherine_config_pc_tab(menu) == CATHERINE_CONFIG_CONTROL)
        return ((catherine_config_pc.row == 2 ? 623.5f : catherine_config_pc.row == 1 ? 802.5f : 745.5f) - 24.0f) / 1.5f;
    return (pc_list_top(menu) - 24.0f) / 1.5f +
           (catherine_config_pc_tab(menu)==CATHERINE_CONFIG_ADVANCED_DISPLAY
               ? pc_graphics_row_offset(catherine_config_pc.scroll,catherine_config_pc.row)/1.5f
               : 62.f*(catherine_config_pc.row-catherine_config_pc.scroll));
}

static inline float catherine_config_pc_x(uint64_t menu) {
    if(catherine_config_pc_tab(menu)==CATHERINE_CONFIG_AUDIO && catherine_config_pc.row>=4)return 660.f;
    return catherine_config_pc_tab(menu) == CATHERINE_CONFIG_CONTROL && catherine_config_pc.row < 2 && catherine_config_pc.control_player ?
        160.0f + (1030.0f - 322.0f) / 1.5f : 160.0f;
}

static inline uint32_t catherine_config_pc_bits(float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof bits);
    return bits;
}

static inline float catherine_config_pc_float(uint64_t address) {
    const uint32_t bits = LD32(address);
    float value;
    memcpy(&value, &bits, sizeof value);
    return value;
}

extern void f_700008e260(Cpu *c);
// Asian editions use English page-heading artwork, as on Display.
static inline int pc_config_translated_advanced_heading(void) {
    const int language=catherine_text_language_index();
    return language!=0 && (language<5 || language>7);
}
static inline void pc_config_regional_heading(Cpu *c,uint64_t menu){
    if(!catherine_regional_text_language())return;
    const uint64_t handle=LD64(menu+0x180),manager=LD64(0x7000d02388ull);
    if(!handle||!manager)return;
    Cpu lookup=*c;lookup.x[0]=LD64(manager);lookup.x[1]=LD32(handle+8);f_700008e260(&lookup);
    const uint64_t resource=lookup.x[0];if(!resource||LD32(resource+0x78)!=7)return;
    const unsigned count=LD16(resource+0x4e);const uint64_t table=LD64(resource+0x60);
    if(!table||count>256)return;
    for(unsigned i=0;i<count;++i){
        const uint64_t row=table+i*0xa0;
        if(LD32(row)!=24)continue;
        ST32(row+0x20,742);ST32(row+0x24,624);ST32(row+0x28,280);ST32(row+0x2c,78);
        ST32(row+0x38,280);ST32(row+0x3c,78);
        for(unsigned color=0x50;color<=0x5c;color+=4)ST32(row+color,0xffff00ffu);
        break;
    }
}

// Keep the native artwork, with a wider common heading area for Advanced.
static inline void catherine_config_header_geometry(Cpu *c,unsigned sprite) {
    if(sprite==0xb) {
        float scale;uint32_t bits=(uint32_t)c->v[2];memcpy(&scale,&bits,sizeof scale);
        c->v[2]=catherine_config_pc_bits(scale*(11.f/9.f));
    }
    const float shift=(sprite==0xd||sprite==0x11)?100.f:
        (sprite>=0x14&&sprite<=0x18)?50.f:0.f;
    if(shift) {
        float x;uint32_t bits=(uint32_t)c->v[0];memcpy(&x,&bits,sizeof x);
        c->v[0]=catherine_config_pc_bits(x+shift);
    }
}

// Footer action IDs retain the child navigation order: Return, Confirm, Defaults.
static inline unsigned pc_config_footer_at(int x, int y) {
    if (y < 960 || y >= 1050) return 0;
    if (x >= 1170 && x < 1465) return 3;
    if (x >= 1480 && x < 1645) return 1;
    if (x >= 1660 && x < 1870) return 2;
    return 0;
}

// The translated child captions can be wider than the native parent footer.
// Store the rendered caption and glyph bounds, so every visible action is clickable.
static float pc_bindings_footer_left[3], pc_bindings_footer_right[3];
static inline unsigned pc_bindings_footer_at(int x,int y) {
    if(y<960 || y>=1050)return 0;
    for(unsigned i=0;i<2;++i)
        if(x>=pc_bindings_footer_left[i] && x<pc_bindings_footer_right[i])return i+1;
    return 0;
}

static inline int pc_config_footer_enabled(uint64_t menu) {
    return catherine_config_pc.menu == menu && LD32(menu + 0xc) == CATHERINE_CONFIG_ACTIVE &&
        !catherine_bindings_ui.capturing && !catherine_bindings_ui.dialog &&
        !catherine_bindings_ui.save_applying && !catherine_pc_display_dialog &&
        !catherine_config_setting(PC_PREVIEW, 0);
}

static inline uint32_t catherine_config_pc_footer_text_color(uint64_t menu, unsigned action, uint32_t rgba) {
    if (pc_config_footer_enabled(menu) && catherine_pc_mouse(4) &&
        (catherine_bindings_ui.open ? pc_bindings_footer_at(catherine_pc_mouse(0), catherine_pc_mouse(1)) :
         pc_config_footer_at(catherine_pc_mouse(0), catherine_pc_mouse(1))) == action)
        return 0xff369800u | (rgba & 0xffu);
    return rgba;
}

static struct { uint64_t menu; float first_x, y; } pc_brightness;

static inline void catherine_config_pc_brightness_geometry(uint64_t menu, const Cpu *draw, unsigned index) {
    uint32_t xb = (uint32_t)draw->v[0], yb = (uint32_t)draw->v[1];
    float x, y;
    memcpy(&x, &xb, 4); memcpy(&y, &yb, 4);
    pc_brightness.menu = menu;
    // The native selection sprite is 44 source pixels square; its centre is
    // 33 canvas pixels from the draw origin used at LR33750.
    pc_brightness.first_x = x + 33.0f - 24.0f * index;
    pc_brightness.y = y + 33.0f;
}

static inline int pc_config_brightness_click(Cpu *c, uint64_t menu, int x, int y) {
    if (pc_brightness.menu != menu || catherine_config_pc_tab(menu) != CATHERINE_CONFIG_DISPLAY ||
        y < pc_brightness.y - 25 || y >= pc_brightness.y + 25 ||
        x < pc_brightness.first_x - 12 || x >= pc_brightness.first_x + 492) return 0;
    const unsigned target = (unsigned)((x - pc_brightness.first_x + 12) / 24);
    Cpu adjust = *c;
    adjust.x[1] = 3;
    f_7000034100(&adjust);
    const int delta = (int)target - (int)adjust.x[0];
    if (delta) {
        adjust = *c; adjust.x[0] = menu; adjust.x[1] = 3; adjust.x[2] = (unsigned char)delta;
        f_7000034720(&adjust);
        adjust = *c; adjust.x[0] = 0xbba; f_7000277ff0(&adjust);
    }
    return 1;
}

static inline void pc_destroy_text(Cpu *c, unsigned slot) {
    if (!pc_text[slot].handle) return;
    Cpu draw = *c;
    f_700009c1a0(&draw);
    const uint64_t manager = LD64(draw.x[0] + 0x40);
    draw.x[0] = manager;
    draw.x[1] = (uint64_t)(uintptr_t)&pc_text[slot].handle;
    draw.pc = LD64(LD64(manager) + 0x30);
    rt_dispatch(&draw);
    pc_text[slot].handle = 0;
}

static inline void catherine_config_pc_release(Cpu *c, uint64_t menu) {
    if (!menu || catherine_config_pc.menu != menu) return;
    if (catherine_bindings_ui.open || catherine_bindings_ui.dialog || catherine_bindings_ui.save_applying) {
        if (catherine_bindings_ui.open) catherine_config_setting(PC_BINDINGS_DISCARD, 1);
        if (catherine_bindings_ui.dialog) {
            Cpu dialog = *c;
            f_70000729d0(&dialog);
            catherine_pc_question = CATHERINE_PC_QUESTION_NONE;
            catherine_pc_display_dialog = 0;
        }
        memset(&catherine_bindings_ui, 0, sizeof catherine_bindings_ui);
    }
    catherine_config_setting(PC_DISCARD_DRAFT, 1);
    if (catherine_config_setting(PC_PREVIEW, 0)) catherine_config_setting(PC_REVERT, 1);
    if (catherine_pc_display_dialog) {
        Cpu dialog = *c;
        f_70000729d0(&dialog);
        catherine_pc_display_dialog = 0;
    }
    catherine_pc_display_deadline_ms = 0;
    pc_brightness.menu = 0;
    pc_config_arrow_key = pc_config_arrow_repeat = 0;
    pc_config_tab_latched = 0;
    pc_config_arrow_wait = 0;
    catherine_menu_cursor_set(8, 0);
    catherine_config_setting(PC_CONFIG_END, 1);
    for (unsigned slot = 0; slot < PC_TEXT_SLOTS; ++slot) pc_destroy_text(c, slot);
    memset(&catherine_config_pc, 0, sizeof catherine_config_pc);
}

// Original Config caption-table order in the game module: JP, KR, TC, EN,
// FR, IT, DE, ES. Select the original table; never retranslate these captions.
static inline unsigned catherine_config_native_caption_language(void) {
    static const unsigned native[]={3,4,6,5,7,0,2,1};
    const unsigned language=(unsigned)catherine_text_language_index();
    return language<8?native[language]:3;
}

static int pc_config_text_language=-1;
static inline void catherine_config_pc_prepare(Cpu *c, uint64_t menu) {
    if (catherine_config_pc.menu == menu) return;
    catherine_config_pc_release(c, catherine_config_pc.menu);
    catherine_config_setting(PC_CONFIG_BEGIN, 1);
    catherine_config_setting(PC_BINDING_PLAYER, 1);
    catherine_menu_cursor_set(8, 1);
    catherine_config_setting(PC_CURSOR_HIDDEN, 0);
    catherine_config_pc.menu = menu;
    pc_config_text_language=catherine_display_language_index();
    // Voice choice is live in every full Config context, including gameplay.
    // Regional packages contain Japanese voices only; omit their fixed row.
    for(unsigned mode=0;mode<6;++mode)
        ST8(0x70007a0448ull+0xfc+mode,catherine_regional_audio_only()?2:0);
    catherine_config_pc.previous_tab = (unsigned)-1;
    catherine_config_pc.mouse_move = catherine_pc_mouse(2);
    catherine_config_pc.mouse_click = catherine_pc_mouse(3);
}

static inline void catherine_config_pc_language_tick(Cpu* c,uint64_t menu) {
    if(catherine_config_pc.menu!=menu || LD32(menu)!=3)return;
    const int language=catherine_display_language_index();
    if(pc_config_text_language==language)return;
    pc_config_text_language=language;
    const uint64_t asset=LD64(menu+0x180);
    if(asset){Cpu release=*c;release.x[0]=asset;f_700008e4e0(&release);ST64(menu+0x180,0);}
    ST32(menu,1);
}

static inline void catherine_config_pc_sync_tab(uint64_t menu) {
    const unsigned tab = catherine_config_pc_tab(menu);
    if (catherine_config_pc.menu == menu && catherine_config_pc.previous_tab != tab) {
        catherine_config_pc.previous_tab = tab;
        catherine_config_pc.selected_tab =
            ((pc_config_graphics_page(tab) || tab == CATHERINE_CONFIG_AUDIO) &&
             catherine_config_pc_added_rows(menu, tab)) ? tab + 1 : 0;
        catherine_config_pc.row = catherine_config_pc.scroll = 0;
        catherine_config_pc.graphics_wheel = (unsigned)catherine_pc_mouse(5);
        catherine_config_pc.graphics_wheel_pending = 0;
        catherine_config_pc.graphics_wheel_hover_lock = 0;
    }
}

static inline unsigned pc_control_rows(void) { return 3; }

static inline int catherine_config_pc_save(uint64_t menu) {
    const uint64_t game = LD64(LD64(0x7000cc9f60ull));
    const unsigned mode = LD32(menu + 4);
    const int campaign_editable = mode < 7 && LD8(0x70007a0448ull + 12 + mode) == 0;
    if (catherine_save_native_config((const unsigned char*)(uintptr_t)game, campaign_editable)) return 1;
    catherine_config_pc.notice = "Could not save PC settings. Please try again.";
    if (catherine_bindings_ui.open) catherine_bindings_ui.notice = catherine_config_pc.notice;
    return 0;
}

static inline int pc_binding_buttons_held(uint64_t pad) {
    return LD32(pad) || LD32(pad + 4) || catherine_config_setting(PC_RAW_KEY, 0) ||
           catherine_config_setting(PC_RAW_PAD, 0);
}

static inline void pc_bindings_open(Cpu *c) {
    catherine_config_setting(PC_BINDING_PLAYER, (int)catherine_config_pc.control_player + 1);
    memset(&catherine_bindings_ui, 0, sizeof catherine_bindings_ui);
    if (!catherine_config_setting(PC_BINDINGS_BEGIN, 1)) return;
    catherine_bindings_ui.open = 1;
    catherine_bindings_ui.wait_release = 1;
    catherine_config_pc.capturing = 2;
    catherine_bindings_ui.focus.column = catherine_config_setting(PC_INPUT_LAYOUT, 0) != 0;
    catherine_bindings_ui.mouse_move = catherine_pc_mouse(2);
    catherine_bindings_ui.mouse_click = catherine_pc_mouse(3);
    catherine_bindings_ui.apply_held = catherine_config_setting(PC_APPLY_BUTTON, 0);
    // Both native Config page directions use this cue (f320a0).
    Cpu sound = *c;
    sound.x[0] = 0xbd3;
    f_7000277ff0(&sound);
}

static inline void pc_bindings_close(void) {
    catherine_config_setting(PC_BINDINGS_DISCARD, 1);
    // Menu controls always use P1; the column focus retains which editor to reopen.
    catherine_config_setting(PC_BINDING_PLAYER, 1);
    memset(&catherine_bindings_ui, 0, sizeof catherine_bindings_ui);
    // The button that dismissed the child page must not activate the parent.
    catherine_config_pc.capturing = 2;
    catherine_config_pc.notice = 0;
}

static inline void pc_bindings_discard(Cpu *c) {
    Cpu sound = *c;
    sound.x[0] = 0xbbb;
    f_7000277ff0(&sound);
    pc_bindings_close();
}

// The child confirms its input draft independently; parent Display/Config drafts
// remain pending for the parent page's Apply/Confirm transaction.
static inline void pc_bindings_confirm(void) {
    if (!catherine_config_setting(PC_BINDINGS_SAVE, 1)) {
        catherine_bindings_ui.notice = "Could not save bindings. Please try again.";
        catherine_bindings_ui.wait_release = 1;
        return;
    }
    pc_bindings_close();
}

static inline void pc_bindings_question(Cpu *c, unsigned question) {
    Cpu dialog = *c;
    catherine_bindings_ui.dialog = question;
    catherine_pc_question = question;
    dialog.x[0] = 0x25;
    f_7000072920(&dialog);
}

static inline void pc_bindings_cancel_display_save(void) {
    catherine_pc_display_deadline_ms = 0;
    if (catherine_config_setting(PC_PREVIEW, 0)) catherine_config_setting(PC_REVERT, 1);
    catherine_config_setting(PC_DISCARD_DRAFT, 1);
    catherine_bindings_ui.save_applying = 0;
    catherine_bindings_ui.wait_release = 1;
    catherine_config_pc.capturing = 2;
    catherine_bindings_ui.notice = "Display changes reverted. Other changes are still unsaved.";
    catherine_config_pc.notice = catherine_bindings_ui.notice;
    catherine_config_pc.save_after_apply = 0;
}

static inline void pc_bindings_begin_save(Cpu *c) {
    catherine_bindings_ui.notice = 0;
    catherine_config_pc.notice = 0;
    if (catherine_config_setting(PC_APPLY, 0)) {
        if (!catherine_config_setting(PC_APPLY, 1)) {
            catherine_bindings_ui.notice = "These display settings could not be applied.";
            catherine_bindings_ui.wait_release = 1;
            catherine_config_pc.capturing = 2;
            catherine_config_pc.notice = catherine_bindings_ui.notice;
            return;
        }
        pc_display_countdown_begin();
        // Keep the current page visible while the renderer applies the mode.
        // A preview that expires/fails before readiness must cancel this save,
        // rather than silently falling through to a non-Display save question.
        catherine_bindings_ui.save_applying = 1;
        catherine_bindings_ui.notice = "Applying display changes...";
        catherine_config_pc.notice = catherine_bindings_ui.notice;
        return;
    }
    pc_bindings_question(c, CATHERINE_PC_QUESTION_SAVE_CONFIG);
}

static inline enum CatherineConfigPcInput pc_bindings_commit_save(void) {
    catherine_pc_display_deadline_ms = 0;
    // Display Keep must finish first: its proposal still contains the old map.
    // Publish the binding draft only after Yes, then reuse native Config save I/O.
    catherine_bindings_ui.wait_release = 1;
    catherine_config_pc.capturing = 2;
    if (catherine_config_setting(PC_BINDINGS_ACTIVE, 0) && !catherine_config_setting(PC_BINDINGS_SAVE, 1)) {
        catherine_bindings_ui.notice = "Could not save bindings. Please try again.";
        catherine_config_pc.notice = catherine_bindings_ui.notice;
        catherine_bindings_ui.wait_release = 1;
        catherine_config_pc.capturing = 2;
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    catherine_bindings_ui.save_applying = 0;
    catherine_config_pc.save_after_apply = 0;
    return CATHERINE_CONFIG_INPUT_SAVE;
}

enum CatherineConfigPointerInput {
    PC_CONFIG_POINTER_NONE, PC_CONFIG_POINTER_HANDLED,
    PC_CONFIG_POINTER_CONFIRM, PC_CONFIG_POINTER_RETURN, PC_CONFIG_POINTER_DEFAULTS
};

static inline void pc_config_save_question(Cpu *c, uint64_t menu) {
    if(catherine_config_setting(PC_APPLY,0)){pc_bindings_begin_save(c);return;}
    // f30a20's normal Confirm branch: retain the native question/result/save I/O.
    Cpu dialog = *c;
    dialog.x[0] = 0xbb9;
    f_7000277ff0(&dialog);
    dialog = *c;
    dialog.x[0] = LD32(menu + 4) == 6 ? 0x28 : 0x24;
    f_7000072920(&dialog);
    ST32(menu + 0x14, 0);
    ST32(menu + 0xc, CATHERINE_CONFIG_PROMPT);
}

static inline void pc_config_footer_question(Cpu *c, uint64_t menu, unsigned action) {
    if (LD32(menu + 4) == 6) return; // The native restricted Config has only Confirm.
    Cpu dialog = *c;
    dialog.x[0] = action == 3 ? 0xbce : 0xbbb;
    f_7000277ff0(&dialog);
    dialog = *c; dialog.x[0] = action == 3 ? 0x27 : 0x25;
    f_7000072920(&dialog);
    ST32(menu + 0x14, action == 3 ? 2 : 1);
    ST32(menu + 0xc, CATHERINE_CONFIG_PROMPT);
}

static inline unsigned pc_control_device_count(unsigned player) {
    unsigned controllers = catherine_config_setting(PC_INPUT_DEVICE_COUNT, 0);
    if (controllers > 30) controllers = 30;
    // Keyboard/mouse is the sole device without a connected controller. P1
    // retains it; P2 must not offer that same device as a usable second input.
    if (player && !controllers) return 1;
    return controllers + 2;
}

static inline CatherineDevicePopup pc_control_device_popup(uint64_t menu, unsigned player) {
    CatherineDevicePopup popup;
    popup.left = player ? 1010.0f : 302.0f;
    popup.width = 650.0f;
    popup.count = pc_control_device_count(player);
    popup.top = 796.0f + catherine_config_pc_float(menu + 0xe0) * 1.5f;
    // Keep the downward list above the footer; longer device lists scroll.
    popup.visible = popup.count < 3 ? popup.count : 3;
    return popup;
}

static inline void pc_control_device_open(unsigned player) {
    catherine_config_pc.control_player = player;
    catherine_config_pc.device_open = player + 1;
    catherine_config_pc.device_row = catherine_config_setting(player ? PC_PLAYER2_DEVICE : PC_PLAYER1_DEVICE, 0);
    const unsigned count = pc_control_device_count(player);
    if (catherine_config_pc.device_row >= count) catherine_config_pc.device_row = 0;
    const unsigned visible = pc_control_device_popup(catherine_config_pc.menu, player).visible;
    catherine_config_pc.device_scroll = catherine_config_pc.device_row >= visible ? catherine_config_pc.device_row + 1 - visible : 0;
    catherine_config_pc.device_wheel = 0;
}

static inline void pc_control_device_choose(Cpu *c, unsigned player, unsigned option) {
    catherine_config_setting(player ? PC_PLAYER2_DEVICE : PC_PLAYER1_DEVICE, (int)option + 1);
    catherine_config_pc.device_open = 0;
    catherine_config_pc.capturing = 2;
    Cpu cue = *c; cue.x[0] = 0xbba; f_7000277ff0(&cue);
}

static inline int pc_control_device_input(Cpu *c, uint64_t pad) {
    const unsigned player = catherine_config_pc.device_open - 1;
    const unsigned buttons = LD32(pad + 4), repeat = catherine_config_pc_repeat(catherine_config_pc.menu, pad);
    const unsigned raw = catherine_config_setting(PC_RAW_KEY, 0);
    const unsigned move = catherine_pc_mouse(2), click = catherine_pc_mouse(3);
    const int moved = move != catherine_config_pc.mouse_move, clicked = click != catherine_config_pc.mouse_click;
    const int x = catherine_pc_mouse(0), y = catherine_pc_mouse(1);
    if (catherine_config_setting(PC_APPLY_BUTTON, 0) ||
        (clicked && catherine_pc_mouse(4) && (pc_config_footer_at(x, y) || pc_config_arrow_at(x, y)))) {
        catherine_config_pc.device_open = 0;
        catherine_config_pc.capturing = 0;
        return 0; // The existing parent transaction or header owns this event.
    }
    catherine_config_pc.mouse_move = move; catherine_config_pc.mouse_click = click;
    if (catherine_config_pc.capturing == 2) {
        if (!pc_binding_buttons_held(pad)) catherine_config_pc.capturing = 0;
        return 1;
    }
    if ((buttons & (1u << 14)) || raw == 2) {
        catherine_config_pc.device_open = 0; catherine_config_pc.capturing = 2; return 1;
    }
    const CatherineDevicePopup popup = pc_control_device_popup(catherine_config_pc.menu, player);
    const unsigned count = popup.count, visible = popup.visible;
    if (catherine_config_pc.device_scroll > count - visible) catherine_config_pc.device_scroll = count - visible;
    if (catherine_config_pc.device_row >= count) catherine_config_pc.device_row = count - 1;
    if (repeat & CATHERINE_CONFIG_UP) catherine_config_pc.device_row = (catherine_config_pc.device_row + count - 1) % count;
    else if (repeat & CATHERINE_CONFIG_DOWN) catherine_config_pc.device_row = (catherine_config_pc.device_row + 1) % count;
    if ((raw == 256 || raw == 257) && raw != catherine_config_pc.device_wheel) {
        const int scroll = (int)catherine_config_pc.device_scroll + (raw == 256 ? -1 : 1);
        catherine_config_pc.device_scroll = scroll < 0 ? 0 : (unsigned)scroll > count - visible ? count - visible : (unsigned)scroll;
    }
    catherine_config_pc.device_wheel = raw;
    if (repeat & (CATHERINE_CONFIG_UP | CATHERINE_CONFIG_DOWN)) {
        if (catherine_config_pc.device_row < catherine_config_pc.device_scroll) catherine_config_pc.device_scroll = catherine_config_pc.device_row;
        if (catherine_config_pc.device_row >= catherine_config_pc.device_scroll + visible)
            catherine_config_pc.device_scroll = catherine_config_pc.device_row + 1 - visible;
    }
    if ((moved || clicked) && catherine_pc_mouse(4)) {
        const int hit = catherine_dropdown_hit(&popup, (float)x, (float)y);
        if (hit >= 0) {
            catherine_config_pc.device_row = catherine_config_pc.device_scroll + (unsigned)hit;
            if (clicked) pc_control_device_choose(c, player, catherine_config_pc.device_row);
        } else if (clicked) {
            catherine_config_pc.device_open = 0; catherine_config_pc.capturing = 2;
        }
    } else if (buttons & CATHERINE_CONFIG_CONFIRM) pc_control_device_choose(c, player, catherine_config_pc.device_row);
    return 1;
}

static inline void pc_config_pointer_adjust(Cpu *c, uint64_t menu, uint64_t pad) {
    // Reuse the actual native row/descriptor dispatch, including disabled rows
    // and its value-change cue. Restore the transient direction before returning.
    const uint32_t held = LD32(pad), edge = LD32(pad + 8), repeat = LD32(pad + 0x18);
    ST32(pad, CATHERINE_CONFIG_RIGHT);
    ST32(pad + 8, CATHERINE_CONFIG_RIGHT);
    ST32(pad + 0x18, CATHERINE_CONFIG_RIGHT);
    Cpu adjust = *c;
    adjust.x[0] = menu;
    f_7000031d70(&adjust);
    ST32(pad, held);
    ST32(pad + 8, edge);
    ST32(pad + 0x18, repeat);
}

// Bounds come from the native caption draws, so translated words and animated
// layouts use exactly the same mouse targets as the visible interface.
typedef struct { uint64_t menu, label; unsigned tab, descriptor, value; float x,y,width; } CatherineNativeChoice;
static CatherineNativeChoice pc_native_choices[10];
static unsigned pc_native_choice_count;
static inline float pc_bindings_footer_width(Cpu *c,uint64_t label);
static inline void pc_native_choice_capture(Cpu *c) {
    const uint64_t menu=catherine_config_pc.menu;
    if(!menu)return;
    const unsigned tab=catherine_config_pc_tab(menu);
    if(tab!=CATHERINE_CONFIG_CONTROL&&tab!=CATHERINE_CONFIG_AUDIO)return;
    unsigned slot;
    for(slot=9;slot<15;++slot)if(c->x[0]==LD64(menu+0x2c0+8*slot))break;
    if(slot==15)return;
    const float offset=catherine_config_pc_float(menu+0xe0)*1.5f;
    const float y=(float)(int32_t)c->x[3]-offset;
    const unsigned descriptor=tab==CATHERINE_CONFIG_AUDIO?(slot<11?2:12):
        slot<11?4:(y<500.f?5:6);
    const unsigned value=slot==9?0:slot==10?1:slot==11?0:slot==12?1:slot==13?0:1;
    // Native ON is value zero (the stored flags represent OFF/reverse).
    float scale;uint32_t bits=(uint32_t)c->v[4];memcpy(&scale,&bits,4);
    const float width=pc_bindings_footer_width(c,c->x[0])*scale*scale;
    if(width<=0||width>1000)return;
    for(unsigned i=0;i<pc_native_choice_count;++i)
        if(pc_native_choices[i].menu==menu&&pc_native_choices[i].tab==tab&&
           pc_native_choices[i].descriptor==descriptor&&pc_native_choices[i].value==value){
            pc_native_choices[i]=(CatherineNativeChoice){menu,c->x[0],tab,descriptor,value,(float)(int32_t)c->x[2],y,width};return;
        }
    if(pc_native_choice_count==10)pc_native_choice_count=0;
    pc_native_choices[pc_native_choice_count++]=(CatherineNativeChoice){menu,c->x[0],tab,descriptor,value,(float)(int32_t)c->x[2],y,width};
}
static inline int pc_native_choice_active(uint64_t menu,unsigned descriptor) {
    const unsigned mode=LD32(menu+4);
    // Subtitles moved off Display; its original modes 0..5 are all active.
    return mode<6&&(descriptor==2||LD8(0x70007a0448ull+descriptor*20+12+mode)==0);
}
static inline const CatherineNativeChoice *pc_native_choice_at(uint64_t menu,int x,float y) {
    for(unsigned i=0;i<pc_native_choice_count;++i){
        const CatherineNativeChoice *v=&pc_native_choices[i];
        if(v->menu==menu&&v->tab==catherine_config_pc_tab(menu)&&
           v->label==LD64(menu+0x2c0+8*(v->descriptor==2||v->descriptor==4?9+v->value:v->descriptor==12?13+v->value:11+v->value))&&
           pc_native_choice_active(menu,v->descriptor)&&x>=v->x-12&&x<v->x+v->width+12&&y>=v->y-8&&y<v->y+48)return v;
    }
    return 0;
}
static inline void pc_native_choice_select(Cpu *c,uint64_t menu,const CatherineNativeChoice *v,int clicked) {
    const int subtitles=v->descriptor==2;
    const unsigned row=v->descriptor>=4&&v->descriptor<=6?v->descriptor-4:0;
    const int changed=catherine_config_pc.selected_tab!=(subtitles?CATHERINE_CONFIG_AUDIO+1:0)||
        (!subtitles&&LD32(menu+0x10)!=row);
    catherine_config_pc.selected_tab=subtitles?CATHERINE_CONFIG_AUDIO+1:0;
    catherine_config_pc.row=catherine_config_pc.scroll=0;
    ST32(menu+0x10,row);if(changed)ST32(menu+0x1c,0);
    if(!clicked)return;
    const unsigned field=LD16(0x70007a0448ull+v->descriptor*20+10);
    Cpu read=*c;read.x[0]=menu;read.x[1]=field;f_7000034100(&read);
    if((unsigned)read.x[0]==v->value)return;
    if(subtitles){Cpu adjust=*c;adjust.x[0]=menu;adjust.x[1]=field;adjust.x[2]=1;f_7000034720(&adjust);
        Cpu cue=*c;cue.x[0]=0xbba;f_7000277ff0(&cue);
    }else pc_config_pointer_adjust(c,menu,LD64(0x7000cc9070ull));
}

typedef struct { float x, width; const char *label; unsigned value; } CatherineGameChoice;
static const CatherineGameChoice pc_game_difficulty[] = {
    {388,130,"Safety",0},{640,100,"Easy",1},{860,150,"Normal",2},{1118,100,"Hard",3}
};
static const CatherineGameChoice pc_game_type[] = {{415,145,"Classic",0},{662,130,"Remix",1}};
static const CatherineGameChoice pc_control_prompts[] = {
    {740,90,"Auto",0},{880,100,"Xbox",1},{1020,110,"Switch",2},{1160,75,"PS4",3},{1300,75,"PS5",4}
};
static inline const CatherineGameChoice *pc_game_choices(unsigned row,unsigned *count) {
    *count=row==0?4:2;
    return row==0?pc_game_difficulty:pc_game_type;
}
static inline unsigned pc_game_choice_state(uint64_t menu,unsigned row) {
    return row<2?LD8(0x70007a0448ull+row*20+12+LD32(menu+4)):0;
}
static inline float pc_game_choice_y(uint64_t menu,unsigned row) {
    return row<2?281.5f+140.f*row:pc_list_top(menu);
}
static inline int pc_game_choice_at(uint64_t menu,unsigned row,int x,float y) {
    if(pc_game_choice_state(menu,row)!=0)return -1;
    const float top=pc_game_choice_y(menu,row);
    if(y<top-6||y>=top+48)return -1;
    unsigned count;const CatherineGameChoice *choices=pc_game_choices(row,&count);
    for(unsigned i=0;i<count;++i)if(x>=choices[i].x&&x<choices[i].x+choices[i].width)return i;
    return -1;
}
static inline int pc_game_choice_hover(uint64_t menu,unsigned row) {
    if(catherine_config_pc.menu!=menu||!catherine_config_pc_page_visible(menu)||
       LD32(menu+0xc)!=CATHERINE_CONFIG_ACTIVE||catherine_pc_display_dialog||catherine_pc_question||
       !catherine_pc_mouse(4))return -1;
    return pc_game_choice_at(menu,row,catherine_pc_mouse(0),
        catherine_pc_mouse(1)-catherine_config_pc_float(menu+0xe0)*1.5f);
}
static inline void pc_game_choice_select(Cpu *c,uint64_t menu,unsigned row,unsigned option) {
    unsigned count;const CatherineGameChoice *choices=pc_game_choices(row,&count);
    if(option>=count||pc_game_choice_state(menu,row)!=0)return;
    // Retain native state changes and option-brush animation, only on a click.
    const unsigned field=LD16(0x70007a0448ull+row*20+10);
    catherine_config_pc.selected_tab=0;ST32(menu+0x10,row);
    for(unsigned i=0;i<4;++i){
        Cpu read=*c;read.x[0]=menu;read.x[1]=field;f_7000034100(&read);
        if((unsigned)read.x[0]==choices[option].value)break;
        pc_config_pointer_adjust(c,menu,LD64(0x7000cc9070ull));
    }
}

// Prompt options have word-sized targets; separators never change a value.
static inline int pc_control_prompt_at(int x, float y) {
    if(y < 615.5f || y >= 680.5f)return -1;
    for(unsigned i=0;i<5;++i)
        if(x>=pc_control_prompts[i].x && x<pc_control_prompts[i].x+pc_control_prompts[i].width)return (int)i;
    return -1;
}

// Match Load/Save: consume every detent once, preserve partial steps, and keep
// wheel-hand jitter from immediately selecting a different row under the mouse.
// 1 consumes this update; 2 suppresses hover only, leaving keyboard input free.
static inline int pc_graphics_scroll_input(int moved, int clicked) {
    const unsigned wheel = (unsigned)catherine_pc_mouse(5);
    const int delta = (int32_t)(wheel - catherine_config_pc.graphics_wheel);
    catherine_config_pc.graphics_wheel = wheel;
    if (delta) {
        catherine_config_pc.graphics_wheel_hover_lock = 1;
        catherine_config_pc.graphics_wheel_x = catherine_pc_mouse(0);
        catherine_config_pc.graphics_wheel_y = catherine_pc_mouse(1);
    }
    if (catherine_pc_mouse(4)) {
        const int bounded = delta > 2400 ? 2400 : delta < -2400 ? -2400 : delta;
        int pending = catherine_config_pc.graphics_wheel_pending + bounded;
        pending = pending > 2400 ? 2400 : pending < -2400 ? -2400 : pending;
        catherine_config_pc.graphics_wheel_pending = pending;
        if (pending >= 120 || pending <= -120) {
            const int up = pending > 0;
            catherine_config_pc.graphics_wheel_pending += up ? -120 : 120;
            const int next = (int)catherine_config_pc.scroll + (up ? -1 : 1);
            const int maximum = (int)pc_graphics_max_scroll();
            catherine_config_pc.scroll = next < 0 ? 0 : next > maximum ? maximum : next;
            catherine_config_pc.selected_tab = CATHERINE_CONFIG_ADVANCED_DISPLAY + 1;
            if (catherine_config_pc.row < catherine_config_pc.scroll)
                catherine_config_pc.row = catherine_config_pc.scroll;
            const unsigned visible = pc_graphics_visible_rows(catherine_config_pc.scroll);
            if (catherine_config_pc.row >= catherine_config_pc.scroll + visible)
                catherine_config_pc.row = catherine_config_pc.scroll + visible - 1;
            return 1;
        }
    } else catherine_config_pc.graphics_wheel_pending = 0;
    if (catherine_config_pc.graphics_wheel_hover_lock && !clicked) {
        const int dx = catherine_pc_mouse(0) - catherine_config_pc.graphics_wheel_x;
        const int dy = catherine_pc_mouse(1) - catherine_config_pc.graphics_wheel_y;
        if (!moved || (dx > -8 && dx < 8 && dy > -8 && dy < 8)) return 2;
        catherine_config_pc.graphics_wheel_hover_lock = 0;
    } else if (clicked) catherine_config_pc.graphics_wheel_hover_lock = 0;
    return 0;
}

static inline enum CatherineConfigPointerInput pc_config_pointer_input(Cpu *c, uint64_t menu, uint64_t pad,
                                                                       unsigned native_rows) {
    const unsigned move = catherine_pc_mouse(2), click = catherine_pc_mouse(3);
    const int moved = move != catherine_config_pc.mouse_move;
    const int clicked = click != catherine_config_pc.mouse_click;
    catherine_config_pc.mouse_move = move;
    catherine_config_pc.mouse_click = click;
    if (catherine_config_pc_tab(menu) == CATHERINE_CONFIG_ADVANCED_DISPLAY) {
        const int scrolling = pc_graphics_scroll_input(moved, clicked);
        if (scrolling) return scrolling == 1 ? PC_CONFIG_POINTER_HANDLED : PC_CONFIG_POINTER_NONE;
    }
    if ((!moved && !clicked) || !catherine_pc_mouse(4)) return PC_CONFIG_POINTER_NONE;

    const unsigned tab = catherine_config_pc_tab(menu), x = catherine_pc_mouse(0);
    const float y = (float)catherine_pc_mouse(1) - catherine_config_pc_float(menu + 0xe0) * 1.5f;
    // Suppress the guest Confirm edge that may follow the physical click by a frame.
    if (clicked) catherine_config_pc.capturing = 2;
    const unsigned arrow = pc_config_arrow_at((int)x, (int)y);
    if (arrow) {
        if (clicked && !catherine_config_bindings_visible(menu)) pc_config_pending_tabs |= arrow;
        return PC_CONFIG_POINTER_HANDLED;
    }
    if (y >= 960.0f && y < 1050.0f) {
        const unsigned footer = pc_config_footer_at((int)x, (int)y);
        if (clicked && footer == 2) return PC_CONFIG_POINTER_CONFIRM;
        if (clicked && footer && LD32(menu + 4) != 6)
            return footer == 3 ? PC_CONFIG_POINTER_DEFAULTS : PC_CONFIG_POINTER_RETURN;
        return clicked ? PC_CONFIG_POINTER_HANDLED : PC_CONFIG_POINTER_NONE;
    }

    if (tab == CATHERINE_CONFIG_CONTROL && y >= 724 && y < 858 &&
        ((x >= 280 && x < 940) || (x >= 1010 && x < 1800))) {
        const unsigned player = x >= 1010, row = y >= 794 ? 1 : 0;
        const int changed = !catherine_config_pc_selected(menu) || catherine_config_pc.row != row ||
            catherine_config_pc.control_player != player;
        catherine_config_pc.selected_tab = tab + 1;
        catherine_config_pc.row = row; catherine_config_pc.scroll = 0; catherine_config_pc.control_player = player;
        if (changed) ST32(menu + 0x1c, 0);
        if (clicked) { if (row) pc_bindings_open(c); else pc_control_device_open(player); }
        return PC_CONFIG_POINTER_HANDLED;
    }
    if(tab==CATHERINE_CONFIG_CONTROL && y>=615.5f && y<680.5f) {
        const int option=pc_control_prompt_at((int)x,y);
        if(clicked && option>=0) {
            catherine_config_pc.selected_tab=tab+1;
            catherine_config_pc.row=2;catherine_config_pc.scroll=0;
            ST32(menu+0x1c,0);
            catherine_config_setting(PC_BUTTON_PROMPTS,100+option);
        }
        return PC_CONFIG_POINTER_HANDLED;
    }
    if(tab==CATHERINE_CONFIG_GAME){
        for(unsigned row=0;row<2;++row){
            const float top=pc_game_choice_y(menu,row);
            if(y<top-8||y>=top+65)continue;
            const int option=pc_game_choice_at(menu,row,(int)x,y);
            if(clicked&&option>=0)pc_game_choice_select(c,menu,row,(unsigned)option);
            // Hover is text-only. Never move either native selection brush.
            return PC_CONFIG_POINTER_HANDLED;
        }
    }
    if(tab==CATHERINE_CONFIG_AUDIO && x>=1040 && x<=1610) {
        for(unsigned i=0;i<2;i++) {
            const float line=pc_audio_text_choice_y()+140.f*(i+1);
            if(y<line-8 || y>line+52)continue;
            catherine_config_pc.selected_tab=tab+1;
            catherine_config_pc.row=4+i;
            if(clicked || catherine_config_setting(PC_RAW_KEY,0)==1) {
                int step=x<=1072?0:x>=1552?20:(x-1060)/24;
                catherine_config_setting(i?PC_VOICE_VOLUME:PC_MUSIC_VOLUME,100+step*5);
            }
            return PC_CONFIG_POINTER_HANDLED;
        }
    }
    if(tab==CATHERINE_CONFIG_CONTROL||tab==CATHERINE_CONFIG_AUDIO){
        const CatherineNativeChoice *choice=pc_native_choice_at(menu,(int)x,y);
        if(choice){pc_native_choice_select(c,menu,choice,clicked);return PC_CONFIG_POINTER_HANDLED;}
        // Native pairs require an intentional click on a value, never a label,
        // slash, disabled choice or the empty area surrounding the row.
        if((tab==CATHERINE_CONFIG_CONTROL&&y<615.5f)||
           (tab==CATHERINE_CONFIG_AUDIO&&y<pc_audio_text_choice_y()-80.f))
            return PC_CONFIG_POINTER_HANDLED;
    }
    if (x >= 250 && x < (tab == CATHERINE_CONFIG_AUDIO ? 1740 : tab == CATHERINE_CONFIG_ADVANCED_DISPLAY ? 1040 : 1400)) {
        const unsigned pc_rows = tab == CATHERINE_CONFIG_CONTROL ? 0 : tab==CATHERINE_CONFIG_AUDIO ? 4 : catherine_config_pc_added_rows(menu, tab);
        const float top = tab == CATHERINE_CONFIG_AUDIO ? 211.5f : pc_list_top(menu);
        const float spacing = pc_config_graphics_page(tab) ? 93.0f : 140.0f;
        for (unsigned i = 0; i < (tab==CATHERINE_CONFIG_ADVANCED_DISPLAY?pc_graphics_visible_rows(catherine_config_pc.scroll):pc_rows); ++i) {
            const unsigned row=i+(tab==CATHERINE_CONFIG_ADVANCED_DISPLAY?catherine_config_pc.scroll:0);
            const float row_y = tab == CATHERINE_CONFIG_AUDIO && row ? pc_audio_text_choice_y()+140.f*(row-1)-70.f : top +
                (tab==CATHERINE_CONFIG_ADVANCED_DISPLAY?pc_graphics_row_offset(catherine_config_pc.scroll,row):spacing*i);
            if (y < row_y - 10.0f || y >= row_y + (tab==CATHERINE_CONFIG_AUDIO?125.f:70.f)) continue;
            if(tab==CATHERINE_CONFIG_AUDIO && row>=2) {
                if(!pc_audio_subtitles_enabled(c,menu) || y<row_y+62.f || x<332 || x>=752)
                    return PC_CONFIG_POINTER_HANDLED;
            }
            const int changed = catherine_config_pc.selected_tab != tab + 1 || catherine_config_pc.row != row;
            catherine_config_pc.selected_tab = tab + 1;
            catherine_config_pc.row = row;
            if(tab!=CATHERINE_CONFIG_ADVANCED_DISPLAY)catherine_config_pc.scroll = 0;
            if (changed) ST32(menu + 0x1c, 0);
            if (clicked) {
                if (tab == CATHERINE_CONFIG_CONTROL) pc_bindings_open(c);
                else if (tab == CATHERINE_CONFIG_AUDIO && row >= 2)
                    catherine_config_setting(row==2?PC_CUTSCENE_SUBTITLES:PC_FMV_SUBTITLES,x<542?101:100);
                else if (tab == CATHERINE_CONFIG_AUDIO && row == 1) {
                    const int count=catherine_text_language_count();
                    if (count > PC_LANGUAGE_INLINE_MAX) {
                        const int direction=pc_language_arrow_at(x,y,pc_audio_text_choice_y());
                        if (direction) catherine_config_setting(PC_TEXT_LANGUAGE,direction);
                    } else if (count>1 && y>=pc_audio_text_choice_y()-8.f) {
                        const int step=count>=6?220:count>=5?260:420;
                        if (x>=332 && x<332+step*count)
                            catherine_config_setting(PC_TEXT_LANGUAGE,100+(x-332)/step);
                    }
                }
                else if (pc_config_graphics_page(tab))
                    catherine_config_pc.notice = catherine_config_setting(pc_config_graphics_field(tab,row), 1) ? 0 : "This display setting could not be applied.";
                else {
                    Cpu adjust = *c;
                    adjust.x[0] = menu; adjust.x[1] = 2; adjust.x[2] = 1;
                    f_7000034720(&adjust);
                }
            }
            return PC_CONFIG_POINTER_HANDLED;
        }
        const float native_top = tab == CATHERINE_CONFIG_DISPLAY && LD32(menu + 4) < 6 ? 691.5f :
                                 tab == CATHERINE_CONFIG_AUDIO ? 351.5f : 211.5f;
        for (unsigned row = 0; row < native_rows; ++row) {
            const float row_y = native_top + 140.0f * row;
            if (y < row_y - 10.0f || y >= row_y + 125.0f) continue;
            const int changed = catherine_config_pc.selected_tab != 0 || LD32(menu + 0x10) != row;
            catherine_config_pc.selected_tab = 0;
            catherine_config_pc.row = catherine_config_pc.scroll = 0;
            if (changed) { ST32(menu + 0x10, row); ST32(menu + 0x1c, 0); }
            if (clicked && !(tab == CATHERINE_CONFIG_DISPLAY && row == 0 &&
                pc_config_brightness_click(c, menu, (int)x, catherine_pc_mouse(1))))
                pc_config_pointer_adjust(c, menu, pad);
            return PC_CONFIG_POINTER_HANDLED;
        }
    }
    // Clicking empty space must not activate the previously selected row.
    return clicked ? PC_CONFIG_POINTER_HANDLED : PC_CONFIG_POINTER_NONE;
}

// All subpage input is consumed here. In particular, shoulder buttons never
// reach the native tab handler, while raw shoulder capture remains available.
static inline enum CatherineConfigPcInput pc_bindings_input(Cpu *c, uint64_t menu, uint64_t pad) {
    const unsigned move_serial = catherine_pc_mouse(2);
    const unsigned click_serial = catherine_pc_mouse(3);
    const int mouse_moved = move_serial != catherine_bindings_ui.mouse_move;
    const int mouse_clicked = click_serial != catherine_bindings_ui.mouse_click;
    catherine_bindings_ui.mouse_move = move_serial;
    catherine_bindings_ui.mouse_click = click_serial;

    if (catherine_bindings_ui.save_applying) {
        const unsigned preview = catherine_config_setting(PC_PREVIEW, 0);
        if (!preview || ((LD32(pad + 4) & (1u << 14)) && catherine_config_setting(PC_RAW_KEY, 0) != 1)) {
            pc_bindings_cancel_display_save();
        } else if (preview == 2) {
            catherine_bindings_ui.save_applying = 0;
            catherine_bindings_ui.notice = 0;
            catherine_config_pc.notice = 0;
            catherine_pc_display_dialog = 1;
            pc_bindings_question(c, CATHERINE_PC_QUESTION_SAVE_CONFIG_DISPLAY);
        }
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    if (catherine_bindings_ui.dialog) {
        Cpu dialog = *c;
        const unsigned question = catherine_bindings_ui.dialog;
        const int display_save = question == CATHERINE_PC_QUESTION_SAVE_CONFIG_DISPLAY;
        const unsigned preview = display_save ? catherine_config_setting(PC_PREVIEW, 0) : 0;
        if (display_save && !preview) {
            f_70000729d0(&dialog);
            catherine_bindings_ui.dialog = 0;
            catherine_pc_question = CATHERINE_PC_QUESTION_NONE;
            catherine_pc_display_dialog = 0;
            pc_bindings_cancel_display_save();
            return CATHERINE_CONFIG_INPUT_HANDLED;
        }
        f_7000072a70(&dialog);
        if (dialog.x[0] & 1) {
            dialog = *c;
            f_7000072b10(&dialog);
            catherine_bindings_ui.dialog = 0;
            catherine_pc_question = CATHERINE_PC_QUESTION_NONE;
            catherine_pc_display_dialog = 0;
            if (display_save) {
                if (preview != 2 || (uint32_t)dialog.x[0] != 0) {
                    pc_bindings_cancel_display_save();
                    return CATHERINE_CONFIG_INPUT_HANDLED;
                }
                if (!catherine_config_setting(PC_KEEP, 1)) {
                    pc_bindings_cancel_display_save();
                    catherine_bindings_ui.notice = "Could not keep the display settings. Other changes are still unsaved.";
                    catherine_config_pc.notice = catherine_bindings_ui.notice;
                    catherine_bindings_ui.wait_release = 1;
                    return CATHERINE_CONFIG_INPUT_HANDLED;
                }
                return pc_bindings_commit_save();
            }
            if ((uint32_t)dialog.x[0] == 0) {
                if (question == CATHERINE_PC_QUESTION_DISCARD_BINDINGS) {
                    pc_bindings_discard(c);
                    return CATHERINE_CONFIG_INPUT_HANDLED;
                }
                if (question == CATHERINE_PC_QUESTION_SAVE_BINDINGS) {
                    pc_bindings_confirm();
                    return CATHERINE_CONFIG_INPUT_HANDLED;
                }
                if (question == CATHERINE_PC_QUESTION_SAVE_CONFIG)
                    return pc_bindings_commit_save();
            }
            catherine_bindings_ui.wait_release = 1;
            catherine_config_pc.capturing = 2;
        }
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    if (catherine_bindings_ui.wait_release) {
        if (!pc_binding_buttons_held(pad)) {
            catherine_bindings_ui.wait_release = 0;
            catherine_bindings_ui.back_mouse_held = 0;
        }
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    CatherineBindingFocus *focus = &catherine_bindings_ui.focus;
    const unsigned raw_key = catherine_config_setting(PC_RAW_KEY, 0);
    const unsigned raw_pad = catherine_config_setting(PC_RAW_PAD, 0) & 0xfffu;
    const unsigned raw = focus->column ? raw_pad : raw_key;
    // The guest's Confirm edge can arrive one input frame after a pointer click.
    // Keep the entire drag, including its release edge, out of binding capture.
    if (catherine_bindings_ui.dragging && raw_key != 1 && !mouse_clicked) {
        catherine_bindings_ui.dragging = 0;
        catherine_bindings_ui.wait_release = 1;
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    if (catherine_bindings_ui.capturing) {
        catherine_bindings_ui.dragging = 0;
        if (mouse_clicked && catherine_pc_mouse(4) &&
            ((catherine_pc_mouse(0) >= 1170 && catherine_pc_mouse(0) < 1870 &&
              catherine_pc_mouse(1) >= 960 && catherine_pc_mouse(1) < 1050) ||
             pc_config_arrow_at(catherine_pc_mouse(0), catherine_pc_mouse(1))))
            catherine_bindings_ui.ignore_footer_mouse = 1;
        if (catherine_bindings_ui.ignore_footer_mouse) {
            if (raw_key != 1) catherine_bindings_ui.ignore_footer_mouse = 0;
            return CATHERINE_CONFIG_INPUT_HANDLED;
        }
        if (catherine_bindings_ui.capturing == 2) {
            if (!raw) catherine_bindings_ui.capturing = 0;
        } else if (!raw) catherine_bindings_ui.armed = 1;
        else if (catherine_bindings_ui.armed) {
            const unsigned value = catherine_binding_capture_value(focus->column, raw_key, raw_pad);
            if (value) {
                const CatherineBindingRow *row = catherine_binding_row(focus->column, focus->row[focus->column]);
                const unsigned field = (focus->column ? PC_BINDING : PC_KEY_BINDING) + row->index;
                catherine_bindings_ui.notice = catherine_config_setting(field, value)
                    ? 0 : "Could not change this binding.";
                catherine_bindings_ui.capturing = 2;
            }
        }
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    // These page shortcuts stay separate from the editable Select action.
    // Capture above deliberately accepts Start/Select/Esc/Backspace as bindings.
    const unsigned shortcuts = (raw_pad & 0xc00u) | (raw_key == 27 ? 1u : 0u) | (raw_key == 8 ? 2u : 0u);
    const unsigned shortcut_edges = shortcuts & ~catherine_bindings_ui.shortcut_held;
    catherine_bindings_ui.shortcut_held = shortcuts;
    const uint32_t buttons = LD32(pad + 4);
    const uint32_t repeat = catherine_config_pc_repeat(menu, pad);
    const unsigned apply_held = catherine_config_setting(PC_APPLY_BUTTON, 0);
    catherine_bindings_ui.apply_held = apply_held;
    const int right_click = raw_key == 2 && !catherine_bindings_ui.back_mouse_held;
    catherine_bindings_ui.back_mouse_held = raw_key == 2;
    int confirm = !apply_held && (buttons & CATHERINE_CONFIG_CONFIRM) != 0;
    int scrollbar_gesture = catherine_bindings_ui.dragging != 0;
    const int wheel = raw_key == 256 || raw_key == 257;
    if (!wheel) catherine_bindings_ui.wheel_wait = 0;
    else {
        float delta = catherine_config_pc_float(0x70031cc1e8ull);
        if (!(delta > 0.0f && delta < .1f)) delta = 1.0f / 30.0f;
        catherine_bindings_ui.wheel_wait -= delta;
    }
    if (wheel && (raw_key != catherine_bindings_ui.wheel_held || catherine_bindings_ui.wheel_wait <= 0) &&
        catherine_pc_mouse(4)) {
        const unsigned x = catherine_pc_mouse(0), y = catherine_pc_mouse(1);
        if (y >= 255 && y < 831 && ((x >= 270 && x < 980) || (x >= 1020 && x < 1840))) {
            const unsigned column = x < 980 ? 0 : 1;
            catherine_binding_scroll_to(focus, column, (int)focus->scroll[column] + (raw_key == 256 ? -3 : 3));
            catherine_bindings_ui.notice = 0;
        }
        catherine_bindings_ui.wheel_wait = .12f;
    }
    catherine_bindings_ui.wheel_held = raw_key;
    if ((mouse_moved || mouse_clicked) && catherine_pc_mouse(4)) {
        const unsigned x = catherine_pc_mouse(0), y = catherine_pc_mouse(1);
        int hit = 0;
        const int track = y >= 255 && y < 831 &&
            ((x >= 932 && x < 980) || (x >= 1792 && x < 1840));
        if (mouse_clicked && !track) catherine_bindings_ui.dragging = 0;
        if ((track && mouse_clicked) || catherine_bindings_ui.dragging) {
            const unsigned column = mouse_clicked ? x < 980 ? 0 : 1 : catherine_bindings_ui.dragging - 1;
            const unsigned maximum = catherine_binding_rows(column) - CATHERINE_BINDING_VISIBLE;
            const unsigned clamped_y = y < 255 ? 255 : y > 830 ? 830 : y;
            const int scroll = (int)((clamped_y - 255) * maximum + 287) / 575;
            catherine_binding_scroll_to(focus, column, scroll);
            catherine_bindings_ui.dragging = column + 1;
            catherine_bindings_ui.notice = 0;
            scrollbar_gesture = 1;
            hit = 2;
        } else if (y >= 255 && y < 255 + 72 * CATHERINE_BINDING_VISIBLE &&
            ((x >= 270 && x < 940) || (x >= 1020 && x < 1800))) {
            const unsigned column = x < 940 ? 0 : 1;
            const unsigned row = catherine_bindings_ui.focus.scroll[column] + (y - 255) / 72;
            if (row < catherine_binding_rows(column)) {
                focus->column = column;
                focus->row[column] = row;
                focus->footer = 0;
                hit = 1;
            }
        } else if (y >= 960 && y < 1050) {
            const unsigned footer = pc_bindings_footer_at((int)x, (int)y);
            if (footer) {
                if (mouse_clicked) focus->footer = footer;
                hit = 1;
            }
        }
        if (mouse_clicked) {
            confirm = hit == 1;
            // Includes the grey L/R arrows: no delayed LMB Select may begin a
            // capture after an inert chrome/empty-space click.
            if (!hit) {
                catherine_bindings_ui.wait_release = 1;
                return CATHERINE_CONFIG_INPUT_HANDLED;
            }
        }
    }
    if (scrollbar_gesture) confirm = 0;

    if ((shortcut_edges & (0x800u | 2u)) || right_click) {
        if (catherine_config_setting(PC_BINDINGS_DIRTY, 0))
            pc_bindings_question(c, CATHERINE_PC_QUESTION_DISCARD_BINDINGS);
        else pc_bindings_discard(c);
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    if (shortcut_edges & (0x400u | 1u)) {
        pc_bindings_question(c, CATHERINE_PC_QUESTION_SAVE_BINDINGS);
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    // Apply belongs to the parent page. It neither saves this child nor edits
    // its focused row, including an overlapping native Select mapping. Absolute
    // pointer clicks retain their own row/footer meaning regardless of remapping.
    if (apply_held && !mouse_clicked && !scrollbar_gesture) return CATHERINE_CONFIG_INPUT_HANDLED;

    if (repeat & CATHERINE_CONFIG_UP) catherine_binding_move(focus, 0);
    else if (repeat & CATHERINE_CONFIG_DOWN) catherine_binding_move(focus, 1);
    else if (repeat & CATHERINE_CONFIG_LEFT) catherine_binding_move(focus, 2);
    else if (repeat & CATHERINE_CONFIG_RIGHT) catherine_binding_move(focus, 3);

    if (confirm && (!focus->footer || mouse_clicked)) {
        if (focus->footer) {
            const unsigned dirty = catherine_config_setting(PC_BINDINGS_DIRTY, 0);
            if (focus->footer == 1) {
                if (dirty) pc_bindings_question(c, CATHERINE_PC_QUESTION_DISCARD_BINDINGS);
                else pc_bindings_discard(c);
            } else pc_bindings_question(c, CATHERINE_PC_QUESTION_SAVE_BINDINGS);
        } else {
            catherine_bindings_ui.notice = 0;
            const CatherineBindingRow *row = catherine_binding_row(focus->column, focus->row[focus->column]);
            switch (row->kind) {
            case CATHERINE_BINDING_MOVEMENT: catherine_config_setting(PC_MOVEMENT_PRESET, 1); break;
            case CATHERINE_BINDING_CAMERA: catherine_config_setting(PC_CAMERA_PRESET, 1); break;
            case CATHERINE_BINDING_SWAP: catherine_config_setting(PC_SWAP_STICKS, 1); break;
            case CATHERINE_BINDING_RESET_KEYBOARD:
            case CATHERINE_BINDING_RESET_CONTROLLER:
                catherine_config_setting(row->kind == CATHERINE_BINDING_RESET_KEYBOARD ? PC_RESET_KEYBOARD : PC_RESET_BINDINGS, 1);
                catherine_menu_pointer_sound(c);
                catherine_bindings_ui.wait_release = 1;
                break;
            default:
                catherine_bindings_ui.capturing = 1;
                catherine_bindings_ui.armed = 0;
                break;
            }
        }
    }
    return CATHERINE_CONFIG_INPUT_HANDLED;
}

static inline enum CatherineConfigPcInput catherine_config_pc_input(Cpu *c, uint64_t menu) {
    const unsigned tab = catherine_config_pc_tab(menu);
    const unsigned native_rows = catherine_config_pc_row_count(menu, tab);
    if (catherine_config_pc.menu != menu || LD32(menu + 0xc) != CATHERINE_CONFIG_ACTIVE) {
        pc_config_previous_tab_key = catherine_config_setting(PC_RAW_KEY, 0);
        pc_config_pending_tabs = pc_config_tab_key_held = 0;
        return CATHERINE_CONFIG_INPUT_NATIVE;
    }

    catherine_config_pc_sync_tab(menu);
    pc_config_update_arrow_keys(tab);
    // Co-op can disable every Game row; pointer tabs/footer must still work.

    const uint64_t pad = LD64(0x7000cc9070ull);
    if (catherine_config_bindings_visible(menu) || catherine_bindings_ui.save_applying ||
        catherine_bindings_ui.dialog == CATHERINE_PC_QUESTION_SAVE_CONFIG ||
        catherine_bindings_ui.dialog == CATHERINE_PC_QUESTION_SAVE_CONFIG_DISPLAY)
        return pc_bindings_input(c, menu, pad);
    const unsigned preview = catherine_config_setting(PC_PREVIEW, 0);
    if (tab == CATHERINE_CONFIG_CONTROL && catherine_config_pc.device_open && !preview &&
        pc_control_device_input(c, pad)) return CATHERINE_CONFIG_INPUT_HANDLED;
    // Header navigation wins over a gameplay action bound to the same Q/E key,
    // but remains unavailable while a display confirmation owns the input.
    const uint32_t intent = !preview && !catherine_pc_display_dialog
        ? catherine_config_pc_tab_intent(pad) : LD32(pad + 4);
    if (!preview && !catherine_pc_display_dialog && ((intent & CATHERINE_CONFIG_TAB) || pc_config_tab_key_held)) {
        catherine_config_pc.mouse_move = catherine_pc_mouse(2);
        catherine_config_pc.mouse_click = catherine_pc_mouse(3);
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    const unsigned apply_held = catherine_config_setting(PC_APPLY_BUTTON, 0);
    const int apply_edge = apply_held && !catherine_config_pc.apply_held;
    catherine_config_pc.apply_held = apply_held;
    enum CatherineConfigPointerInput pointer = PC_CONFIG_POINTER_NONE;
    if (catherine_pc_display_dialog || preview) {
        // A dialog owns these events; do not replay its click when the page returns.
        catherine_config_pc.mouse_move = catherine_pc_mouse(2);
        catherine_config_pc.mouse_click = catherine_pc_mouse(3);
    } else if (catherine_config_pc.capturing == 2) {
        catherine_config_pc.mouse_move = catherine_pc_mouse(2);
        catherine_config_pc.mouse_click = catherine_pc_mouse(3);
        if (!pc_binding_buttons_held(pad)) catherine_config_pc.capturing = 0;
        return CATHERINE_CONFIG_INPUT_HANDLED;
    } else {
        // Dedicated Apply never edits a row. Display uses Confirm for its
        // combined preview/save transaction and has no separate Apply action.
        if (apply_held) {
            if (apply_edge && tab != CATHERINE_CONFIG_DISPLAY) pc_bindings_begin_save(c);
            return CATHERINE_CONFIG_INPUT_HANDLED;
        }
        pointer = pc_config_pointer_input(c, menu, pad, native_rows);
        if (pointer == PC_CONFIG_POINTER_HANDLED) return CATHERINE_CONFIG_INPUT_HANDLED;
        if (pointer == PC_CONFIG_POINTER_RETURN || pointer == PC_CONFIG_POINTER_DEFAULTS) {
            pc_config_footer_question(c, menu, pointer == PC_CONFIG_POINTER_DEFAULTS ? 3 : 1);
            return CATHERINE_CONFIG_INPUT_HANDLED;
        }
        if (pointer == PC_CONFIG_POINTER_CONFIRM && catherine_config_setting(PC_APPLY, 0)) {
            pc_bindings_begin_save(c);
            return CATHERINE_CONFIG_INPUT_HANDLED;
        }
        if (pointer == PC_CONFIG_POINTER_CONFIRM &&
            !(tab == CATHERINE_CONFIG_DISPLAY && catherine_config_setting(PC_APPLY, 0))) {
            pc_config_save_question(c, menu);
            return CATHERINE_CONFIG_INPUT_HANDLED;
        }
    }
    if(tab==CATHERINE_CONFIG_GAME && (intent&CATHERINE_CONFIG_CONFIRM) && catherine_config_setting(PC_APPLY,0)){
        pc_bindings_begin_save(c);return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    if (!catherine_config_pc_added_rows(menu, tab)) return CATHERINE_CONFIG_INPUT_NATIVE;
    // Do not consume the physical-key edge here: the native tab callback below
    // is its sole consumer, after the native row handlers have been suppressed.
    const uint32_t buttons = intent | (pointer == PC_CONFIG_POINTER_CONFIRM ? CATHERINE_CONFIG_CONFIRM : 0);
    const uint32_t repeat = catherine_config_pc_repeat(menu, pad);
    const int up = (repeat & CATHERINE_CONFIG_UP) != 0;
    const int down = !up && (repeat & CATHERINE_CONFIG_DOWN) != 0;
    const int left = (repeat & CATHERINE_CONFIG_LEFT) != 0;
    const int right = (repeat & CATHERINE_CONFIG_RIGHT) != 0;
    const int confirm = (buttons & CATHERINE_CONFIG_CONFIRM) != 0;
    const int back = (buttons & (1u << 14)) != 0;
    if (tab == CATHERINE_CONFIG_AUDIO) {
        if (buttons & (CATHERINE_CONFIG_TAB | CATHERINE_CONFIG_OTHER_ACTION)) {
            catherine_config_pc.selected_tab = 0;
            return CATHERINE_CONFIG_INPUT_NATIVE;
        }
        const unsigned native_row = LD32(menu + 0x10);
        const int subtitles_enabled=pc_audio_subtitles_enabled(c,menu);
        if (catherine_config_pc_selected(menu)) {
            if(!subtitles_enabled && (catherine_config_pc.row==2 || catherine_config_pc.row==3))catherine_config_pc.row=1;
            if (up || down) {
                // Subtitles, native voice row (where available), language, then enabled subtitle options.
                unsigned row=catherine_config_pc.row;
                if (up && !row) catherine_config_pc.row=5;
                else if (down && row==5) catherine_config_pc.row=0;
                else if (!subtitles_enabled && up && row==4)catherine_config_pc.row=1;
                else if (!subtitles_enabled && down && row==1)catherine_config_pc.row=4;
                else if (!native_rows || (up && row>1) || (down && row>0))
                    catherine_config_pc.row=up?row-1:row+1;
                else {
                    catherine_config_pc.selected_tab = 0;
                    ST32(menu + 0x10, up ? native_rows - 1 : 0);
                }
            } else if (confirm) {
                pc_config_save_question(c, menu);
                return CATHERINE_CONFIG_INPUT_HANDLED;
            } else if (left || right) {
                if (catherine_config_pc.row>=4) {
                    catherine_config_setting(catherine_config_pc.row==4?PC_MUSIC_VOLUME:PC_VOICE_VOLUME,left?-1:1);
                } else if (catherine_config_pc.row>=2) {
                    catherine_config_setting(catherine_config_pc.row==2?PC_CUTSCENE_SUBTITLES:PC_FMV_SUBTITLES,left?-1:1);
                } else if (catherine_config_pc.row) {
                    if(catherine_text_language_count()>1)catherine_config_setting(PC_TEXT_LANGUAGE, left ? -1 : 1);
                } else {
                    Cpu adjust = *c;adjust.x[0] = menu;adjust.x[1] = 2;
                    adjust.x[2] = left ? 0xff : 1;f_7000034720(&adjust);
                }
            } else return CATHERINE_CONFIG_INPUT_NATIVE;
        } else if ((up && native_row == 0) || (down && native_row + 1 == native_rows)) {
            catherine_config_pc.selected_tab = tab + 1;
            catherine_config_pc.row = up ? 0 : 1;
            ST32(menu + 0x10, 0);
        } else return CATHERINE_CONFIG_INPUT_NATIVE;
        Cpu nav = *c;
        nav.x[0] = 0xbba;
        f_7000277ff0(&nav);
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }
    const unsigned count = tab == CATHERINE_CONFIG_GAME ? 1 : pc_config_graphics_page(tab) ? catherine_config_pc_added_rows(menu,tab) : pc_control_rows();
    if (catherine_pc_display_dialog || preview) {
        Cpu dialog = *c;
        if (!catherine_pc_display_dialog) {
            if (preview == 2 && !confirm && !back) {
                catherine_pc_display_dialog = 1;
                dialog.x[0] = 0x25;
                f_7000072920(&dialog);
            } else if (back) {
                catherine_config_setting(PC_REVERT, 1);
                catherine_config_pc.save_after_apply = 0;
            }
        } else {
            if (!preview) {
                f_70000729d0(&dialog);
                dialog = *c;
            }
            f_7000072a70(&dialog);
            if (dialog.x[0] & 1) {
                dialog = *c;
                f_7000072b10(&dialog);
                const int keep = preview == 2 && (uint32_t)dialog.x[0] == 0;
                const int kept = preview && catherine_config_setting(keep ? PC_KEEP : PC_REVERT, 1) && keep;
                const int save = kept && catherine_config_pc.save_after_apply;
                if (keep && !kept)
                    catherine_config_pc.notice = "Could not save display settings.";
                catherine_config_pc.save_after_apply = 0;
                catherine_pc_display_dialog = 0;
                if (save) return CATHERINE_CONFIG_INPUT_SAVE;
            }
        }
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    // A failed/expired preview can finish before its dialog is shown.
    // It must never leave a deferred Config save armed for another Apply.
    catherine_config_pc.save_after_apply = 0;

    if (pc_config_graphics_page(tab) && confirm && catherine_config_setting(PC_APPLY, 0)) {
        pc_bindings_begin_save(c);
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    // Let the native menu handle its actions while retaining the Display row behind its dialogs.
    if ((pc_config_graphics_page(tab) || tab == CATHERINE_CONFIG_GAME) && catherine_config_pc_selected(menu) &&
        (buttons & (CATHERINE_CONFIG_TAB | CATHERINE_CONFIG_OTHER_ACTION | CATHERINE_CONFIG_CONFIRM)))
        return CATHERINE_CONFIG_INPUT_MENU_ONLY;

    if (buttons & (CATHERINE_CONFIG_TAB | CATHERINE_CONFIG_OTHER_ACTION)) {
        catherine_config_pc.selected_tab = 0;
        catherine_config_pc.row = catherine_config_pc.scroll = 0;
        catherine_config_pc.notice = 0;
        return CATHERINE_CONFIG_INPUT_NATIVE;
    }

    // The Control page owns its complete vertical route, including raw arrow
    // keys that deliberately are not gameplay movement aliases.
    if (tab == CATHERINE_CONFIG_CONTROL && (up || down)) {
        if (catherine_config_pc_selected(menu)) {
            // Visual order is prompts, devices, bindings; preserve row identities.
            unsigned order = catherine_config_pc.row == 2 ? 0 : catherine_config_pc.row + 1;
            if ((up && !order) || (down && order + 1 == count)) {
                if (native_rows) {
                    catherine_config_pc.selected_tab = 0;
                    ST32(menu + 0x10, up ? native_rows - 1 : 0);
                } else catherine_config_pc.row = up ? 1 : 2;
            } else {
                order += down ? 1 : -1;
                catherine_config_pc.row = !order ? 2 : order - 1;
            }
        } else {
            const unsigned row = LD32(menu + 0x10);
            if (!native_rows || (up && !row) || (down && row + 1 == native_rows)) {
                catherine_config_pc.selected_tab = tab + 1;
                catherine_config_pc.row = up ? 1 : 2;
            } else ST32(menu + 0x10, row + (down ? 1 : -1));
        }
        catherine_config_pc.scroll = 0;catherine_config_pc.notice = 0;
        ST32(menu + 0x1c, 0);catherine_menu_pointer_sound(c);
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    if (!catherine_config_pc_selected(menu)) {
        const unsigned native_row = LD32(menu + 0x10);
        if (!((up && native_row == 0) || (down && native_row + 1 == native_rows)))
            return CATHERINE_CONFIG_INPUT_NATIVE;
        catherine_config_pc.selected_tab = tab + 1;
        catherine_config_pc.row = up ? count - 1 : 0;
    } else if (up || down) {
        if ((up && catherine_config_pc.row == 0) || (down && catherine_config_pc.row + 1 == count)) {
            if(!native_rows)return CATHERINE_CONFIG_INPUT_HANDLED;
            catherine_config_pc.selected_tab = 0;
            catherine_config_pc.row = catherine_config_pc.scroll = 0;
            ST32(menu + 0x10, up ? native_rows - 1 : 0);
        } else {
            catherine_config_pc.row += down ? 1 : -1;
        }
    } else {
        if (pc_config_graphics_page(tab) && (left || right)) {
            const int step = left ? -1 : 1;
            catherine_config_pc.notice = catherine_config_setting(pc_config_graphics_field(tab,catherine_config_pc.row), step)
                ? 0 : "This display setting could not be applied.";
        } else if (tab == CATHERINE_CONFIG_CONTROL) {
            if (catherine_config_pc.row == 2) {
                if (confirm) pc_config_save_question(c, menu);
                else if(left||right)catherine_config_setting(PC_BUTTON_PROMPTS,left?-1:1);
            } else if (left || right) {
                const unsigned player = right ? 1 : 0;
                if (player != catherine_config_pc.control_player) catherine_menu_pointer_sound(c);
                catherine_config_pc.control_player = player;
            } else if (confirm) {
                if (catherine_config_pc.row) pc_bindings_open(c);
                else { pc_control_device_open(catherine_config_pc.control_player); catherine_config_pc.capturing = 2; }
            }
        }
        return CATHERINE_CONFIG_INPUT_HANDLED;
    }

    catherine_config_pc.notice = 0;
    if (catherine_config_pc.row < catherine_config_pc.scroll)
        catherine_config_pc.scroll = catherine_config_pc.row;
    if (tab==CATHERINE_CONFIG_ADVANCED_DISPLAY)
        catherine_config_pc.scroll=pc_graphics_reveal(catherine_config_pc.scroll,catherine_config_pc.row);
    else {
        const unsigned visible=pc_config_graphics_page(tab)?count:pc_control_rows();
        if(catherine_config_pc.row>=catherine_config_pc.scroll+visible)
            catherine_config_pc.scroll=catherine_config_pc.row+1-visible;
    }
    ST32(menu + 0x1c, 0);
    Cpu nav = *c;
    nav.x[0] = 0xbba;
    f_7000277ff0(&nav);
    return CATHERINE_CONFIG_INPUT_HANDLED;
}

// Literal language names are UTF-8 too, even when localization is bypassed.
static inline void pc_literal_utf16(char16_t* out,unsigned capacity,const char* label) {
    unsigned at=0;const unsigned char* p=(const unsigned char*)label;
    while(*p && at+1<capacity) {
        unsigned code=*p++;
        if(code>=0x80) {
            unsigned n=code>=0xf0?3:code>=0xe0?2:code>=0xc0?1:0;
            code=n?code&((1u<<(6-n))-1):0xfffd;
            for(unsigned i=0;i<n;++i) {
                if((*p&0xc0)!=0x80){code=0xfffd;break;}
                code=(code<<6)|(*p++&63);
            }
        }
        if(code>0xffff && code<=0x10ffff) {
            if(at+2>=capacity)break;
            code-=0x10000;out[at++]=(char16_t)(0xd800+(code>>10));code=0xdc00+(code&1023);
        }
        out[at++]=(char16_t)(code<=0xffff?code:0xfffd);
    }
    out[at]=0;
}
static inline void pc_draw_text_encoded(Cpu *c, unsigned slot, const char *label, float x, float y,
                                      float scale, uint32_t rgba,int uniform,int localized) {
    char16_t text[192] = {0};
    if(localized==2) {
        // Choice words shared with stock Config use the stock caption table.
        // Regional technical values follow the original English-choice style.
        const int native=!strcmp(label,"On")?9:!strcmp(label,"Off")?10:!strcmp(label,"Normal")?11:-1;
        if(native>=0) {
            const uint16_t* original=(const uint16_t*)(uintptr_t)(0x700091f308ull+
                0x780ull*catherine_config_native_caption_language()+0x80ull*(unsigned)native);
            if(catherine_russian_assets()){uint64_t translated=catherine_language_raw_text((uint64_t)(uintptr_t)original);if(translated)original=(const uint16_t*)(uintptr_t)translated;}
            for(unsigned i=0;i<63&&original[i];++i)text[i]=original[i];
        } else if(catherine_regional_text_language()) {
            pc_literal_utf16(text,192,label);
        } else catherine_pc_text_utf16((uint16_t*)text,192,label);
    } else if(localized)catherine_pc_text_utf16((uint16_t*)text,192,label);
    else pc_literal_utf16(text,192,label);
    Cpu draw = *c;
    if (!pc_text[slot].handle || memcmp(pc_text[slot].text, text, sizeof text)) {
        pc_destroy_text(c, slot);
        memcpy(pc_text[slot].text, text, sizeof text);
        draw.x[0] = (uint64_t)(uintptr_t)pc_text[slot].text;
        draw.x[1] = slot == 79 ? 0 : 1;
        draw.x[2] = 0;
        f_70002abad0(&draw);
        pc_text[slot].handle = draw.x[0];
        draw = *c;
    }
    const uint64_t handle = pc_text[slot].handle;
    if (!handle) return;
    draw.x[0] = handle;
    draw.x[1] = rgba;
    draw.x[2] = (uint32_t)x;
    draw.x[3] = (uint32_t)y;
    draw.x[4] = 1;
    draw.x[5] = 0;
    draw.v[0] = catherine_config_pc_bits(x);
    draw.v[1] = catherine_config_pc_bits(y);
    draw.v[2] = 0;
    // The native draw compounds these factors: X uses s4*s4, Y uses s4*s5.
    // Equal square roots give the heading the requested uniform effective scale.
    draw.v[3] = uniform ? 0 : catherine_config_pc_bits(scale);
    draw.v[4] = catherine_config_pc_bits(uniform ? __builtin_sqrtf(scale) : scale);
    draw.v[5] = uniform ? draw.v[4] : 0x3f800000u;
    draw.pc = LD64(LD64(handle) + 0x28);
    rt_dispatch(&draw);
}

static inline void pc_draw_text_impl(Cpu *c,unsigned slot,const char *label,float x,float y,
                                     float scale,uint32_t rgba,int uniform) {
    pc_draw_text_encoded(c,slot,label,x,y,scale,rgba,uniform,1);
}

static inline void pc_draw_text_scaled(Cpu *c,unsigned slot,const char *label,float x,float y,float scale,uint32_t rgba) {
    pc_draw_text_impl(c,slot,label,x,y,scale,rgba,slot==79);
}

static inline void pc_draw_text(Cpu *c, unsigned slot, const char *label, float x, float y, uint32_t rgba) {
    pc_draw_text_scaled(c, slot, label, x, y, 1.0f, rgba);
}

static inline void pc_bindings_brush(Cpu *c, uint64_t menu, float x, float y, float scale, uint32_t rgba) {
    Cpu draw = *c;
    draw.x[0] = LD64(menu + 0x180);
    draw.x[1] = 0x1d;
    draw.x[2] = rgba;
    draw.x[3] = 0x37;
    draw.v[0] = catherine_config_pc_bits(x);
    draw.v[1] = catherine_config_pc_bits(y);
    draw.v[2] = catherine_config_pc_bits(scale);
    draw.v[3] = 0x3f800000u;
    f_700008fd00(&draw);
}

static inline void pc_choice_brush(Cpu *c,uint64_t menu,float x,float y,float width,unsigned alpha) {
    Cpu draw=*c;
    draw.x[0]=LD64(menu+0x180);draw.x[1]=0x1e;
    draw.x[2]=0xea008700u|alpha;draw.x[3]=0x37;
    draw.v[0]=catherine_config_pc_bits(x-12.f);
    draw.v[1]=catherine_config_pc_bits(y-3.f);
    draw.v[2]=catherine_config_pc_bits((width+24.f)/207.f);
    draw.v[3]=0x3f800000u;
    f_700008fd00(&draw);
}

static inline float pc_bindings_footer_width(Cpu *c, uint64_t label) {
    if (!label) return 0.0f;
    Cpu measure = *c;
    measure.x[0] = label;
    measure.x[1] = 0;
    measure.pc = LD64(LD64(label) + 0x30);
    rt_dispatch(&measure);
    const uint32_t bits = (uint32_t)measure.v[0];
    float width;
    memcpy(&width, &bits, sizeof width);
    return width;
}

static inline void pc_draw_choice(Cpu *c,uint64_t menu,unsigned slot,const char *label,
                                  float x,float y,float width,float scale,int highlighted,unsigned alpha,int uniform) {
    // Regional language choices follow the same English-value style as PC options.
    const int regional_name=catherine_regional_text_language()&&
        (!strcmp(label,"Japanese")||!strcmp(label,"Traditional Chinese")||!strcmp(label,"Korean"));
    const int localized=regional_name?0:uniform?2:1;
    // Measure the displayed label before placing it at the brush centre.
    pc_draw_text_encoded(c,slot,label,x,y,scale,0,uniform,localized);
    const float raw_width=pc_bindings_footer_width(c,pc_text[slot].handle);
    if(raw_width*scale*(uniform?1.f:scale)>width-24.f)
        scale=uniform?(width-24.f)/raw_width:__builtin_sqrtf((width-24.f)/raw_width);
    const float label_width=raw_width*scale*(uniform?1.f:scale);
    if(highlighted)pc_choice_brush(c,menu,x+12.f,y,width-24.f,alpha);
    pc_draw_text_encoded(c,slot,label,x+(width-label_width)*.5f,y,scale,0xffffff00u|alpha,uniform,localized);
}

static inline void pc_language_picker(Cpu *c,uint64_t menu,const char *name,
                                      float y,unsigned alpha,int translate) {
    const int hover=catherine_pc_mouse(4)
        ? pc_language_arrow_at(catherine_pc_mouse(0),catherine_pc_mouse(1),y) : 0;
    pc_draw_choice(c,menu,61,name,PC_LANGUAGE_X+PC_LANGUAGE_ARROW,y,
                   PC_LANGUAGE_WIDTH-2*PC_LANGUAGE_ARROW,1.f,1,alpha,translate);
    // Draw only the native Config arrowheads, without the tab shoulder labels.
    for (int side=0;side<2;++side) {
        const int hot=hover==(side?1:-1);
        Cpu draw=*c;
        draw.x[0]=LD64(menu+0x180);
        draw.x[1]=side?0xd:0xc;
        draw.x[2]=(hot?0xff82c400u:0xffffff00u)|alpha;
        draw.x[3]=0x37;
        draw.v[0]=catherine_config_pc_bits(PC_LANGUAGE_X+side*(PC_LANGUAGE_WIDTH-PC_LANGUAGE_ARROW)+2.f);
        draw.v[1]=catherine_config_pc_bits(y-6.f);
        draw.v[2]=draw.v[3]=catherine_config_pc_bits(.75f);
        f_700008fd00(&draw);
    }
}

static inline uint64_t pc_bindings_footer_label(Cpu *c, unsigned slot, const char *label, const char *button) {
    char16_t text[192] = {0}, translated[64] = {0};
    // Reuse the original Confirm/Return captions, exactly as other Config pages.
    // The physical shortcut names below remain independent of binding edits.
    const unsigned caption = !strcmp(label,"Confirm") ? 0 : 1;
    const uint16_t* original=(const uint16_t*)(uintptr_t)(0x700091f308ull+
        0x780ull*catherine_config_native_caption_language()+0x80ull*caption);
    for(unsigned i=0;i<63&&original[i];++i)translated[i]=original[i];
    (void)button; // Shortcut names are drawn as keycaps, not bracketed text.
    unsigned n=0;
    for(unsigned i=0;translated[i] && n<63;++i)text[n++]=translated[i];
    if (!pc_text[slot].handle || memcmp(pc_text[slot].text, text, sizeof text)) {
        pc_destroy_text(c, slot);
        memcpy(pc_text[slot].text, text, sizeof text);
        Cpu create = *c;
        create.x[0] = (uint64_t)(uintptr_t)pc_text[slot].text;
        create.x[1] = 1;
        create.x[2] = 0;
        f_70002abad0(&create);
        pc_text[slot].handle = create.x[0];
    }
    return pc_text[slot].handle;
}

static inline void pc_bindings_footer_draw_colors(Cpu *c, uint64_t menu, uint64_t label,
                                                  float left, unsigned glyph, uint32_t rgba, uint32_t glyph_rgba) {
    if (!label) return;
    // f329d0's footer text method uses source coordinates; its glyphs use the
    // scaled canvas. Reuse its shadow, baseline and active mapped action badges.
    for (unsigned shadow = 0; shadow != 2; ++shadow) {
        Cpu draw = *c;
        draw.x[0] = label;
        draw.x[1] = shadow ? rgba : rgba & 0xff;
        draw.x[2] = 1;
        draw.x[3] = 0;
        draw.v[0] = catherine_config_pc_bits(left + (shadow ? 0.0f : 2.0f));
        draw.v[1] = catherine_config_pc_bits(shadow ? 665.0f : 667.0f);
        draw.v[2] = 0;
        draw.pc = LD64(LD64(label) + 0x18);
        rt_dispatch(&draw);
    }
    if (glyph == ~0u) return;
    Cpu draw = *c;
    draw.x[0] = LD64(menu + 0x180);
    draw.x[1] = glyph;
    draw.x[2] = glyph_rgba;
    draw.x[3] = 0x37;
    const float gap=glyph==0x31?52.f:glyph==0x32?76.f:32.f;
    draw.v[0] = catherine_config_pc_bits((left - gap) * 1.5f);
    draw.v[1] = catherine_config_pc_bits(994.5f);
    draw.v[2] = draw.v[3] = 0x3f800000u;
    f_700008fd00(&draw);
}

static inline void pc_bindings_footer_draw(Cpu *c, uint64_t menu, uint64_t label,
                                           float left, unsigned glyph, uint32_t rgba) {
    pc_bindings_footer_draw_colors(c, menu, label, left, glyph, rgba, rgba);
}

static inline void pc_bindings_confirm_draw(Cpu *c, uint64_t menu, uint32_t rgba) {
    const uint64_t label = LD64(menu + 0x2c0);
    const float left = 1216.0f - pc_bindings_footer_width(c, label) * (2.0f / 3.0f);
    pc_bindings_footer_draw(c, menu, label, left, 0x2d, rgba);
}

static inline void pc_bindings_shortcut_cells(Cpu *c,uint64_t menu) {
    const uint64_t sprite=LD64(menu+0x180);
    if(!sprite)return;
    for(unsigned i=0;i<2;++i) {
        Cpu select=*c;select.x[0]=LD32(sprite+8);select.x[1]=0x31+i;
        f_700008db30(&select); // Resolve the sprite ID to its native table index.
        if((uint32_t)select.x[0]==~0u)continue;
        select.x[1]=select.x[0];select.x[0]=sprite;
        f_700008e540(&select);
        const uint64_t record=LD64(sprite+0x28);
        if(!select.x[0]||!record||LD32(record)!=0x31+i)continue;
        // Existing empty SPD records: source rectangle, origin and destination size.
        const unsigned values[]={i?592u:512u,512u,i?96u:64u,48u,0u,0u,i?96u:64u,48u};
        if(LD32(record+0x28)==0||LD32(record+0x20)==values[0])
            for(unsigned n=0;n<8;++n)ST32(record+0x20+4*n,values[n]);
    }
}

static inline void pc_bindings_draw(Cpu *c, uint64_t menu) {
    const uint32_t alpha = (uint32_t)(LD8(menu + 0x3c) * catherine_config_pc_float(menu + 0x9c));
    if (!alpha) return;
    pc_bindings_shortcut_cells(c,menu);
    const CatherineBindingFocus *focus = &catherine_bindings_ui.focus;
    static const char *const presets[] = {"WASD", "ESDF", "Arrow Keys"};
    static const char *const xbox[] = {
        "B", "A", "Y", "X", "LS", "RS", "LB", "RB", "LT", "RT", "Menu", "View",
        "D-pad Left", "D-pad Up", "D-pad Right", "D-pad Down"
    };
    static const char *const nintendo[] = {
        "A", "B", "X", "Y", "LS", "RS", "L", "R", "ZL", "ZR", "+", "-",
        "D-pad Left", "D-pad Up", "D-pad Right", "D-pad Down"
    };
    static const char *const playstation[] = {
        "Circle", "Cross", "Triangle", "Square", "L3", "R3", "L1", "R1", "L2", "R2", "Options", "Create",
        "D-pad Left", "D-pad Up", "D-pad Right", "D-pad Down"
    };
    const unsigned device = catherine_config_setting(PC_INPUT_LAYOUT, 0);
    const char *const *buttons = device == 3 ? nintendo : device == 2 || device == 4 ? playstation : xbox;
    pc_draw_text(c, 18, catherine_config_setting(PC_BINDING_PLAYER, 0) ? "Player 2: Keyboard & Mouse" : "Player 1: Keyboard & Mouse", 360.0f, 190.0f, 0xffffff00u | alpha);
    const int english_input_names = catherine_text_language_index() >= 5;
    pc_draw_text(c,19,"Controller",1160.0f,190.0f,0xffffff00u|alpha);

    for (unsigned column = 0; column != 2; ++column) {
        const float left = column ? 1030.0f : 280.0f;
        const float value_x = column ? 1490.0f : 725.0f;
        const unsigned count = catherine_binding_rows(column);
        for (unsigned i = 0; i < CATHERINE_BINDING_VISIBLE; ++i) {
            const unsigned row_index = focus->scroll[column] + i;
            if (row_index >= count) break;
            const CatherineBindingRow *row = catherine_binding_row(column, row_index);
            const float y = 265.0f + 72.0f * i;
            const int selected = !focus->footer && focus->column == column && focus->row[column] == row_index;
            if (selected) pc_bindings_brush(c, menu, left - 20.0f, y - 8.0f, 1.15f, 0x76767600u | alpha);
            const uint32_t color = (selected ? 0xff369800u : 0xffffff00u) | alpha;
            const unsigned slot = 20 + column * CATHERINE_BINDING_VISIBLE * 2 + i * 2;
            pc_draw_text_scaled(c,slot,row->label,left,y,.82f,0xffffff00u|alpha);
            const char *value = 0;
            switch (row->kind) {
            case CATHERINE_BINDING_MOVEMENT: {
                const unsigned preset = catherine_config_setting(PC_MOVEMENT_PRESET, 0);
                value = presets[preset < 3 ? preset : 0];
                break;
            }
            case CATHERINE_BINDING_CAMERA: {
                static const char*const names[]={"Mouse","Arrow Keys","Numpad"};
                const unsigned camera=catherine_config_setting(PC_CAMERA_PRESET,0);
                value=names[camera<3?camera:0];break;
            }
            case CATHERINE_BINDING_SWAP: value = catherine_config_setting(PC_SWAP_STICKS, 0) ? "On" : "Off"; break;
            case CATHERINE_BINDING_KEY: value = catherine_keyboard_label(row->index); break;
            case CATHERINE_BINDING_PAD: {
                const unsigned button = catherine_config_setting(PC_BINDING + row->index, 0);
                value = device == 4 && button == 11 ? "Share" : button < 16 ? buttons[button] : "Button";
                break;
            }
            default: break;
            }
            // Regional control/key names stay English like WASD, Shift and keycap art.
            const int literal=english_input_names&&(row->kind==CATHERINE_BINDING_KEY||
                row->kind==CATHERINE_BINDING_PAD||row->kind==CATHERINE_BINDING_CAMERA||row->kind==CATHERINE_BINDING_MOVEMENT);
            if(value)pc_draw_text_encoded(c,slot+1,value,value_x,y,.82f,color,0,literal?0:2);
        }
        const float x = column ? 1810.0f : 950.0f;
        for (unsigned segment = 0; segment <= 12; ++segment) {
            const unsigned row = segment * (count - 1) / 12;
            const int thumb = row >= focus->scroll[column] && row < focus->scroll[column] + CATHERINE_BINDING_VISIBLE;
            pc_draw_text(c, 52 + column, "|", x, 260.0f + 42.0f * segment,
                         (thumb ? 0xff369800u : 0x60606000u) | alpha);
        }
    }

    const int save_enabled = !catherine_bindings_ui.capturing && !catherine_bindings_ui.wait_release &&
        !catherine_bindings_ui.save_applying && !catherine_bindings_ui.dialog;
    const uint32_t glyph_rgba = (save_enabled ? 0xffffff00u : 0x68686800u) | alpha;
    const uint32_t back_rgba = !save_enabled ? glyph_rgba :
        catherine_config_pc_footer_text_color(menu, 1, (focus->footer == 1 ? 0xff369800u : 0xffffff00u) | alpha);
    const uint32_t confirm_rgba = !save_enabled ? glyph_rgba :
        catherine_config_pc_footer_text_color(menu, 2, (focus->footer == 2 ? 0xff369800u : 0xffffff00u) | alpha);
    // Physical page shortcuts, independent of the gameplay binding draft.
    const char *start = device==0 ? "Esc" : device==2 || device==4 ? "Options" : device==3 ? "+" : "Menu";
    const char *select = device==0 ? "Backspace" : device==2 ? "Create" : device==4 ? "Share" : device==3 ? "-" : "View";
    const uint64_t confirm_label=pc_bindings_footer_label(c,57,"Confirm",start);
    const uint64_t discard_label=pc_bindings_footer_label(c,54,"Discard",select);
    const float confirm_width=pc_bindings_footer_width(c,confirm_label)*(2.0f/3.0f);
    const float discard_width=pc_bindings_footer_width(c,discard_label)*(2.0f/3.0f);
    const float confirm_left=1216.0f-confirm_width;
    const float discard_left=confirm_left-52.0f-28.0f-discard_width;
    const float lefts[]={discard_left-76.f,confirm_left-52.f};
    const float widths[]={discard_width+76.f,confirm_width+52.f};
    for(unsigned i=0;i<2;++i) {
        pc_bindings_footer_left[i]=(lefts[i]-4.0f)*1.5f;
        pc_bindings_footer_right[i]=(lefts[i]+widths[i]+4.0f)*1.5f;
    }
    pc_bindings_footer_left[2]=pc_bindings_footer_right[2]=0;
    pc_bindings_footer_draw_colors(c,menu,discard_label,discard_left,0x32,back_rgba,glyph_rgba);
    pc_bindings_footer_draw_colors(c,menu,confirm_label,confirm_left,0x31,confirm_rgba,glyph_rgba);
    const char *help = catherine_bindings_ui.notice;
    if (catherine_bindings_ui.capturing == 1)
        help = focus->column ? "Release the controller buttons, then press a new button."
                             : "Release the keys, then press a key or mouse button.";
    else if (!help) {
        const CatherineBindingRow *row = catherine_binding_row(focus->column, focus->row[focus->column]);
        help = !focus->footer && row->kind == CATHERINE_BINDING_MOVEMENT
            ? "Movement keys are reserved. Select to choose a layout."
            : !focus->footer&&row->kind==CATHERINE_BINDING_CAMERA
            ? "Mouse holds the camera. Keys use snap-back. Numpad: 4, 8, 6, 2."
            : "Select: edit. Confirm: save controls. Back: discard.";
    }
    if (!catherine_bindings_ui.dialog) pc_draw_text_scaled(c, 56, help, 280.0f, 890.0f, .85f, 0xffffff00u | alpha);
}

static inline void pc_control_box_line(Cpu *c, uint64_t menu, float x, float y,
                                       float width, float height, uint32_t rgba) {
    Cpu draw = *c;
    draw.x[0] = LD64(menu + 0x180); draw.x[1] = 0x1d;
    draw.x[2] = rgba; draw.x[3] = 0x37;
    draw.v[0] = catherine_config_pc_bits(x); draw.v[1] = catherine_config_pc_bits(y);
    draw.v[2] = catherine_config_pc_bits(width / 468.0f);
    draw.v[3] = catherine_config_pc_bits(height / 60.0f);
    f_700008fd00(&draw);
}

typedef struct { Cpu *cpu; uint64_t menu; } PcControlRectContext;

static inline void pc_control_rect(void *ctx,float x,float y,float width,float height,uint32_t rgba) {
    const PcControlRectContext *r=(const PcControlRectContext *)ctx;
    pc_control_box_line(r->cpu,r->menu,x,y,width,height,rgba);
}
static inline void pc_control_box_outline(Cpu *c,uint64_t menu,float x,float y,float width,float height,uint32_t rgba) {
    PcControlRectContext ctx={c,menu};
    catherine_dropdown_outline(&ctx,pc_control_rect,x,y,width,height,rgba);
}

static inline void pc_control_draw(Cpu *c, uint64_t menu) {
    if (catherine_config_pc.menu != menu || !catherine_config_pc_page_visible(menu) ||
        !catherine_config_pc_added_rows(menu, CATHERINE_CONFIG_CONTROL)) return;
    const uint32_t alpha = (uint32_t)(catherine_config_page_alpha(menu) * catherine_config_pc_float(menu + 0x9c));
    const float offset = catherine_config_pc_float(menu + 0xe0) * 1.5f;
    const float player_y = catherine_text_language_at(catherine_config_setting(PC_TEXT_LANGUAGE,0)) >= 9 ? 681.5f : 695.5f;
    for (unsigned player = 0; player < 2; ++player) {
        const float left = player ? 1030.0f : 322.0f;
        pc_control_box_outline(c, menu, left - 20.0f, 724.0f + offset, 650.0f, 68.0f, 0xffffff00u | alpha);
        const unsigned device = catherine_config_setting(player ? PC_PLAYER2_DEVICE : PC_PLAYER1_DEVICE, 0);
        const int selected = catherine_config_pc_selected(menu) && catherine_config_pc.control_player == player;
        pc_draw_text(c, 60 + player, player ? "Player 2" : "Player 1", left, player_y + offset, 0xffffff00u | alpha);
        pc_draw_text_encoded(c,62+player,catherine_input_device_label(player,device),left,745.5f+offset,.85f,
            (selected&&!catherine_config_pc.row?0xff369800u:0xffffff00u)|alpha,0,catherine_text_language_index()<5);
        pc_draw_text(c, 72 + player, "v", left + 570.0f, 745.5f + offset, 0xffffff00u | alpha);
        if (catherine_config_pc.device_open != player + 1)
            pc_draw_text(c, 74 + player, "Config Bindings", left, 802.5f + offset,
                (selected && catherine_config_pc.row == 1 ? 0xff369800u : 0xffffff00u) | alpha);
    }
    {
        const float y=623.5f+offset;
        const int hover=!catherine_config_pc.device_open && catherine_pc_mouse(4) ? pc_control_prompt_at(catherine_pc_mouse(0),catherine_pc_mouse(1)-offset) : -1;
        const unsigned chosen=catherine_config_setting(PC_BUTTON_PROMPTS,0);
        pc_draw_text(c,20,"Button Prompts",322.f,y,
            (catherine_config_pc_selected(menu) && catherine_config_pc.row==2 ? 0xff369800u : 0xffffff00u)|alpha);
        for(unsigned i=0;i<5;++i) {
            if(i==chosen || (int)i==hover)
                pc_choice_brush(c,menu,pc_control_prompts[i].x,y,pc_control_prompts[i].width,alpha);
            // Preserve platform names and the stock layouts. Packs localize Auto.
            const int translate_auto=i==0 && catherine_text_language_at(catherine_config_setting(PC_TEXT_LANGUAGE,0))>=9;
            pc_draw_text_encoded(c,21+i,pc_control_prompts[i].label,pc_control_prompts[i].x,y,
                1.f,0xffffff00u|alpha,0,translate_auto);
            if(i<4)pc_draw_text(c,26+i,"/",840.f+140.f*i,y,0xffffff00u|alpha);
        }
        if (catherine_config_pc_selected(menu) && !catherine_config_pc.device_open) {
            const char* help=catherine_config_pc.row==2 ? "Gamepad icons only. Auto follows the active controller." :
                catherine_config_pc.row==1 ? "Confirm to configure this player's controls." : "Select this player's input device.";
            pc_draw_text(c,16,help,247.0f,915.0f+offset,0xffffff00u|alpha);
        }
    }
    if (!catherine_config_pc.device_open) return;
    const unsigned player = catherine_config_pc.device_open - 1;
    const CatherineDevicePopup popup = pc_control_device_popup(menu, player);
    const unsigned visible = popup.visible;
    const float left = popup.left;
    PcControlRectContext ctx={c,menu};
    catherine_dropdown_frame(&ctx,pc_control_rect,&popup,catherine_config_pc.device_scroll,alpha);
    for (unsigned row = 0; row < visible; ++row) {
        const unsigned option = catherine_config_pc.device_scroll + row;
        pc_draw_text_encoded(c,64+row,catherine_input_device_label(player,option),left+20.f,
            popup.top+22.f+55.f*row,.85f,
            (option==catherine_config_pc.device_row?0xff369800u:0xffffff00u)|alpha,0,catherine_text_language_index()<5);
    }
}

static inline void pc_game_hover_draw(Cpu *c,uint64_t menu) {
    if(catherine_config_pc.menu==menu&&catherine_config_pc_page_visible(menu)&&
       LD32(menu+0xc)==CATHERINE_CONFIG_ACTIVE&&!catherine_pc_question&&!catherine_pc_display_dialog&&catherine_pc_mouse(4)){
        const float offset=catherine_config_pc_float(menu+0xe0)*1.5f;
        const CatherineNativeChoice *v=pc_native_choice_at(menu,catherine_pc_mouse(0),catherine_pc_mouse(1)-offset);
        if(v){
            const float width=v->width<205.5f?205.5f:v->width;
            pc_choice_brush(c,menu,v->x+(v->width-width)*.5f,v->y+offset,width,
                (unsigned)(catherine_config_page_alpha(menu)*catherine_config_pc_float(menu+0x9c)));
        }
    }
    if(catherine_config_pc.menu!=menu||catherine_config_pc_tab(menu)!=CATHERINE_CONFIG_GAME||
       !catherine_config_pc_page_visible(menu)||LD32(menu+4)>=6)return;
    const float offset=catherine_config_pc_float(menu+0xe0)*1.5f;
    const unsigned alpha=(unsigned)(catherine_config_page_alpha(menu)*catherine_config_pc_float(menu+0x9c));
    // Draw only hover artwork here; the game draws its own original words above it.
    for(unsigned row=0;row<2;++row) {
        unsigned count;const CatherineGameChoice *choices=pc_game_choices(row,&count);
        const int hovered=pc_game_choice_hover(menu,row);
        if(hovered>=0&&(unsigned)hovered<count)
            pc_choice_brush(c,menu,choices[hovered].x,pc_game_choice_y(menu,row)+offset,choices[hovered].width,alpha);
    }
}

static inline void catherine_config_pc_draw(Cpu *c, uint64_t menu) {
    if (catherine_config_bindings_visible(menu)) {
        pc_bindings_draw(c, menu);
        return;
    }
    static const char *const labels[]={"Frame-rate Limit","Display Mode","Resolution","Anti-aliasing","VSync","FMV Interpolation",
        "Internal Resolution","Shadow Resolution","Shadow Filtering","Anisotropic Filtering","Depth of Field Quality","Distortion Filter","Supersampling","FPS Counter","Classic Font","Skip Intro","Disable Cutscene Watermark"};
    static const unsigned display_choices[]={0,1,2,4,13},graphics_choices[]={9,3,6,12,10,7,8,11,5,14,15,16};
    static const char *const values[][7]={
        {"Auto","30 FPS","40 FPS","60 FPS","120 FPS","240 FPS","Unlimited"},
        {"Windowed","Borderless","Exclusive Fullscreen"},{"Auto","720p","1080p","1440p","2160p","Desktop"},
        {"Off","FXAA","SMAA","MSAA 2x","MSAA 4x","MSAA 8x","MSAA 8x + SMAA"},{"Off","On"},
        {"Off","60 FPS","120 FPS","240 FPS","Match"},{"Auto","720p","1080p","1440p","2160p"},
        {"Auto","2048","4096","8192","16384"},{"Original","Enhanced"},{"Auto","Off","2x","4x","8x","16x"},
        {"Auto","Quarter","Half","Full"},{"Off","On"},{"Off","On"},
        {"Off","Top Left","Top Right","Bottom Left","Bottom Right"},{"Off","On"},{"Off","On"},{"Off","On"}
    };
    const unsigned tab = catherine_config_pc_tab(menu);
    if(tab==CATHERINE_CONFIG_ADVANCED_DISPLAY && pc_config_translated_advanced_heading()){
        if(catherine_config_pc.menu!=menu||LD32(menu+4)>=6)return;
        const unsigned alpha=(unsigned)(catherine_config_page_alpha(menu)*catherine_config_pc_float(menu+0x9c));
        const float offset=catherine_config_pc_float(menu+0xe0)*1.5f;
        // Match the other page headings and centre the measured localized text.
        pc_draw_text_scaled(c,79,"Advanced",665.f,56.f+offset,1.5f,0);
        const float width=pc_bindings_footer_width(c,pc_text[79].handle)*1.5f;
        const float scale=width>370.f?1.5f*370.f/width:1.5f;
        pc_draw_text_scaled(c,79,"Advanced",665.f-width*scale/3.f,56.f+offset,scale,0xffff0000u|alpha);
    }
    if(tab==CATHERINE_CONFIG_GAME)return;
    if (tab == CATHERINE_CONFIG_CONTROL) { pc_control_draw(c, menu); return; }
    if (!catherine_config_pc_added_rows(menu, tab)) return;
    if (tab == CATHERINE_CONFIG_AUDIO) {
        if(catherine_config_pc.menu!=menu || !catherine_config_pc_page_visible(menu))return;
        const uint32_t alpha=(uint32_t)(LD8(menu+0x3c)*catherine_config_pc_float(menu+0x9c));
        const float offset=catherine_config_pc_float(menu+0xe0)*1.5f;
        const float y=pc_audio_text_choice_y()+offset;
        // The native cursor draws the grey brush for the focused heading.
        Cpu heading=*c;
        heading.x[0]=LD64(menu+0x180);heading.x[1]=0x1c;
        heading.x[2]=0xffffff00u|alpha;heading.x[3]=0x37;
        heading.v[0]=catherine_config_pc_bits(240.f);
        heading.v[1]=catherine_config_pc_bits(y-70.f);
        heading.v[2]=heading.v[3]=0x3f800000u;
        f_700008fd00(&heading);
        pc_draw_text_impl(c,60,"Text Language",322.0f,y-70.f,1.5f,0xffffff00u|alpha,1);
        static const char*const languages[]={"English","Fran\u00e7ais","Deutsch","Italiano","Espa\u00f1ol","Japanese","Traditional Chinese","Korean","Russian",
            "Portugu\u00eas (BR)","Portugu\u00eas (PT)","Hindi","Arabic","T\u00fcrk\u00e7e","Bengali","Punjabi","Espa\u00f1ol (MX)","Urdu","Russian"};
        const unsigned chosen=catherine_config_setting(PC_TEXT_LANGUAGE,0),count=catherine_text_language_count();
        const float step=count>=6?220.f:count>=5?260.f:420.f,width=count>=6?180.f:count>=5?220.f:300.f;
        if (count>PC_LANGUAGE_INLINE_MAX) {
            const int language=catherine_text_language_at(chosen);
            pc_language_picker(c,menu,languages[language],y,alpha,language>=8);
        } else for(unsigned i=0;i<count;++i) {
            const int language=catherine_text_language_at(i);
            const int hovered=catherine_pc_mouse(4) && catherine_pc_mouse(0)>=332+step*i &&
                catherine_pc_mouse(0)<332+step*(i+1) && catherine_pc_mouse(1)>=y-8 && catherine_pc_mouse(1)<y+65;
            pc_draw_choice(c,menu,61+i,languages[language],332.f+step*i,y,width,.9f,i==chosen||hovered,alpha,language>=8);
            if(i+1<count)pc_draw_text_scaled(c,61+count+i,"/",332.f+width+10.f+step*i,y,.9f,0xffffff00u|alpha);
        }
        const int enabled=pc_audio_subtitles_enabled(c,menu);
        const unsigned opacity=enabled?alpha:alpha/3;
        for(unsigned i=0;i<2;++i) {
            const unsigned slot=40+i*4;
            const float line=y+140.f*(i+1);
            const int selected=enabled && catherine_config_pc_selected(menu) && catherine_config_pc.row==2+i;
            const int on=catherine_config_setting(i?PC_FMV_SUBTITLES:PC_CUTSCENE_SUBTITLES,0);
            heading=*c;
            heading.x[0]=LD64(menu+0x180);heading.x[1]=0x1c;
            heading.x[2]=0xffffff00u|opacity;heading.x[3]=0x37;
            heading.v[0]=catherine_config_pc_bits(240.f);
            heading.v[1]=catherine_config_pc_bits(line-70.f);
            heading.v[2]=heading.v[3]=0x3f800000u;
            f_700008fd00(&heading);
            pc_draw_text_impl(c,slot,i?"FMV Subtitles":"Cutscene Subtitles",322.f,line-70.f,1.5f,(enabled?0xffffff00u:0x99999900u)|alpha,1);
            pc_draw_choice(c,menu,slot+1,"On",332.f,line,190.f,1.f,on,opacity,1);
            pc_draw_text_scaled(c,slot+2,"/",532.f,line,.9f,0xffffff00u|opacity);
            pc_draw_choice(c,menu,slot+3,"Off",552.f,line,190.f,1.f,!on,opacity,1);
            if(selected)pc_draw_text(c,16,i?"Shows subtitles in pre-rendered videos.":"Shows subtitles during real-time cutscenes.",247.f,915.f+offset,0xffffff00u|alpha);
        }
        for(unsigned i=0;i<2;i++) {
            const float line=y+140.f*(i+1);
            const int volume=catherine_config_setting(i?PC_VOICE_VOLUME:PC_MUSIC_VOLUME,0);
            heading=*c;
            heading.x[0]=LD64(menu+0x180);heading.x[1]=0x1c;
            heading.x[2]=0xffffff00u|alpha;heading.x[3]=0x37;
            heading.v[0]=catherine_config_pc_bits(990.f);
            heading.v[1]=catherine_config_pc_bits(line-70.f);
            heading.v[2]=heading.v[3]=0x3f800000u;
            f_700008fd00(&heading);
            pc_draw_text_impl(c,48+i,i?"Voice & Effects":"Music Volume",1072.f,line-70.f,1.5f,0xffffff00u|alpha,1);
            PcControlRectContext track={c,menu};
            for(int j=0;j<20;j++)
                pc_control_rect(&track,1072.f+j*24.f,line+13.f,20.f,16.f,(j*5<volume?0xff008000u:0x77777700u)|alpha);
            pc_control_rect(&track,1067.f+volume*4.8f,line+4.f,10.f,34.f,0xffffff00u|alpha);
            char number[8];snprintf(number,sizeof number,"%d",volume);
            pc_draw_text_scaled(c,50+i,number,1582.f,line,1.f,0xffffff00u|alpha);
        }
        if (catherine_config_pc_selected(menu)&&catherine_config_pc.row==1)
            pc_draw_text(c,16,catherine_russian_language_restart()?"Restart the game to apply an added text language.":"Applies the text language when you save settings.",247.0f,915.0f+offset,0xffffff00u|alpha);
        return;
    }
    const int display_page = tab == CATHERINE_CONFIG_DISPLAY;
    const int graphics_page = tab == CATHERINE_CONFIG_ADVANCED_DISPLAY;
    const int display_entrance = catherine_config_display_entering(menu);
    if (catherine_config_pc.menu != menu || !catherine_config_pc_page_visible(menu) ||
        (!catherine_config_pc_row_count(menu, tab) && !graphics_page)) return;
    const int selected = catherine_config_pc_selected(menu);
    const unsigned scroll = selected ? catherine_config_pc.scroll : 0;
    const unsigned rows = graphics_page ? pc_graphics_visible_rows(scroll) : display_page ? PC_VISIBLE_DISPLAY : PC_VISIBLE_BINDINGS;
    const float offset = catherine_config_pc_float(menu + 0xe0) * 1.5f;
    const float fade = catherine_config_pc_float(menu + 0x9c);
    const uint32_t alpha = (uint32_t)(catherine_config_page_alpha(menu) * fade);
    if (!alpha) return;

    const float row_offset = display_entrance ? catherine_config_pc_float(menu + 0xa4) * 1.5f : offset;
    const float top = pc_list_top(menu) + row_offset;
    for (unsigned i=0;i<rows;++i) {
        const unsigned row=scroll+i;
        const float y=top+(graphics_page?pc_graphics_row_offset(scroll,row):93.f*i);
        if(graphics_page && (row==scroll || pc_graphics_group_start(row))) {
            static const char*const groups[]={"Image Quality","General"};
            const unsigned group=pc_graphics_group(row);
            pc_draw_text_impl(c,60+group,groups[group],322.f,y-58.f,1.f,0xffffff00u|alpha,1);
            PcControlRectContext section={c,menu};
            pc_control_rect(&section,322.f,y-18.f,718.f,3.f,0xffffff00u|alpha);
        }
        const unsigned choice=graphics_page?graphics_choices[row]:display_choices[row];
        if(graphics_page && selected && catherine_config_pc.row==row)
            // Use the stock Display brush transform: (160+6)*1.5, row Y - 13.5.
            pc_bindings_brush(c,menu,249.f,y-13.5f,1.f,0x76767600u|alpha);
        const char *value=values[choice][catherine_config_setting(pc_config_graphics_field(tab,row),0)];
        if(graphics_page){
            float scale=1.f;
            if(choice==16) {
                pc_draw_text_impl(c,i*2,labels[choice],322.f,y,1.f,0,1);
                const float width=pc_bindings_footer_width(c,pc_text[i*2].handle);
                if(width>405.f)scale=405.f/width;
            }
            pc_draw_text_impl(c,i*2,labels[choice],322.f,y,scale,0xffffff00u|alpha,1);
        } else {
            pc_draw_text(c,i*2,labels[choice],322.f,y,0xffffff00u|alpha);
        }
        pc_draw_choice(c,menu,i*2+1,value,740.f,y,300.f,
            1.f,selected&&catherine_config_pc.row==row,alpha,1);
    }
    if(graphics_page){
        PcControlRectContext ctx={c,menu};
        const float track_top=top-58.f,track_height=663.f;
        const float content_height=93.f*PC_GRAPHICS_ROWS+52.f*pc_graphics_group(PC_GRAPHICS_ROWS-1)+58.f;
        const float thumb_height=track_height*track_height/content_height;
        const float thumb_y=track_top+(track_height-thumb_height)*scroll/pc_graphics_max_scroll();
        pc_control_rect(&ctx,1070.f,track_top,4.f,track_height,0x55555500u|alpha);
        pc_control_rect(&ctx,1070.f,thumb_y,4.f,thumb_height,0xffffff00u|alpha);
    }
    const unsigned preview = catherine_config_setting(PC_PREVIEW, 0);
    const char *help = catherine_config_pc.notice;
    if (preview == 1) help = "Applying display changes...";
    if (catherine_pc_display_dialog) return;
    if(!help && selected && pc_config_graphics_page(tab)) {
        static const char *const descriptions[]={
            "Sets the maximum gameplay frame rate.","Selects windowed, borderless or exclusive fullscreen.",
            "Sets the window resolution.","Smooths jagged edges on objects.","Synchronizes presentation to reduce screen tearing.",
            "Adds frames to smooth cutscene videos; may cause artifacts.","Sets the resolution used to render the game.",
            "Higher values make shadow edges more detailed.","Enhanced filtering softens shadow edges.",
            "Keeps textures clearer when viewed at an angle.","Sets the resolution of the depth-of-field blur effect.",
            "Toggles the nightmare edge distortion effect.","Renders twice the width and height, then downsamples.","Shows the frame-rate counter in the selected screen corner.",
            "Uses the Classic font in supported languages when saved.",
            "Skips startup logos and opening videos on the next launch.",
            "Hides the Golden Playhouse logo during cutscenes."
        };
        const unsigned choice=graphics_page?graphics_choices[catherine_config_pc.row]:display_choices[catherine_config_pc.row];
        // Keep help separate from the visible row text slots.
        pc_draw_text_impl(c,70,descriptions[choice],247.f,864.f+offset,.82f,0xffffff00u|alpha,1);
        pc_draw_text_impl(c,71,"Confirm to apply changes, then choose whether to keep them.",247.f,900.f+offset,.82f,0xffffff00u|alpha,1);
        pc_draw_text_impl(c,72,catherine_config_setting(PC_INPUT_LAYOUT,0)==0?"Use A, D or Left Click to change setting.":"Use Left or Right to change setting.",247.f,936.f+offset,.82f,0xffffff00u|alpha,1);
        return;
    }
    if (!help && selected && !display_page) help = "Confirm to configure keyboard, mouse and controller bindings.";
    if (help) pc_draw_text(c, 70, help, 247.0f, 915.0f + offset, 0xffffff00u | alpha);

}
