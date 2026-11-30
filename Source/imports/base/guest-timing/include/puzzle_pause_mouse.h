#pragma once
#include "menu_mouse_pc.h"
extern void f_7000088650(Cpu *c);
extern void f_700007ff60(Cpu *c);
extern void f_700021a0e0(Cpu *c);
extern void f_70001af290(Cpu *c);
extern void f_700021a310(Cpu *c);
#include "pc_localization.h"
extern int catherine_config_pc_is_open(void);
extern void f_700009ce70(Cpu*);
extern void f_7000084c70(Cpu*);
extern void f_70002e5360(Cpu*);
extern void f_7000085520(Cpu*);
extern void f_7000086110(Cpu*);
extern void f_7000299fd0(Cpu*);
extern void f_700009ced0(Cpu*);
extern void f_700021a6a0(Cpu*);
/* Localized pause models also own UV bounds and baked text geometry. Replace
 * the complete ready model after Config closes, retaining the running level. */
static struct { uint64_t menu,pending;int language,wanted; } catherine_pause_language;
static void catherine_pause_language_tick(Cpu* c,uint64_t menu) {
    const int language=catherine_text_language_index();
    if(catherine_pause_language.menu!=menu) {
        if(catherine_pause_language.pending) {
            Cpu drop=*c;drop.x[0]=catherine_pause_language.pending;drop.pc=LD64(LD64(drop.x[0])+0x10);rt_dispatch(&drop);
        }
        catherine_pause_language.menu=menu;catherine_pause_language.language=language;
        catherine_pause_language.wanted=language;catherine_pause_language.pending=0;return;
    }
    if(!LD64(menu+8) || LD8(menu+0x34c)!=3)return;
    if(catherine_pause_language.pending && catherine_pause_language.wanted!=language) {
        Cpu drop=*c;drop.x[0]=catherine_pause_language.pending;drop.pc=LD64(LD64(drop.x[0])+0x10);rt_dispatch(&drop);
        catherine_pause_language.pending=0;
    }
    if(!catherine_pause_language.pending && catherine_pause_language.language!=language) {
        if((unsigned)language>=8 || language==5)return;
        Cpu load=*c;load.sp=(c->sp-0x80)&~15ull;load.x[8]=load.sp+0x10;load.x[0]=2;
        f_7000299fd0(&load);const uint64_t path=LD64(load.sp+0x10);
        // A running puzzle has registered only its initial locale's APK.
        // Use the same native in-memory GMD constructor for another locale.
        static uint64_t native_data[8];unsigned size=0;
        const uint8_t* bytes=catherine_pause_model_data((unsigned)language,&size);
        if(!bytes || !size)return;
        if(!native_data[language]) {
            Cpu allocate=*c;allocate.sp=(c->sp-0x80)&~15ull;allocate.x[0]=size;f_700009ce70(&allocate);
            if(!allocate.x[0])return;native_data[language]=allocate.x[0];memcpy((void*)(uintptr_t)allocate.x[0],bytes,size);
        }
        load=*c;load.sp=(c->sp-0x80)&~15ull;load.x[0]=0x9a0;f_700009ce70(&load);
        const uint64_t model=load.x[0];if(!model)return;
        load=*c;load.sp=(c->sp-0x80)&~15ull;load.x[0]=model;f_7000084c70(&load);
        load=*c;load.sp=(c->sp-0x80)&~15ull;load.x[0]=native_data[language];load.x[1]=size;f_70002e5360(&load);
        ST64(model+0x468,load.x[0]);ST32(model+0x5ac,0);ST32(model+0x5b8,LD32(model+0x5b8)|0xc8);
        load=*c;load.sp=(c->sp-0x80)&~15ull;load.x[0]=model;load.x[1]=path;f_7000085520(&load);
        catherine_pause_language.pending=model;catherine_pause_language.wanted=language;
        if(path){Cpu release=*c;release.sp=(c->sp-0x80)&~15ull;release.x[0]=path;f_700009ced0(&release);}

    }
    const uint64_t pending=catherine_pause_language.pending;
    if(!pending || !(LD8(pending+0x5b9)&4) || catherine_config_pc_is_open())return;
    const uint64_t previous=LD64(menu+8);
    Cpu hide=*c;hide.x[0]=previous;f_7000086110(&hide);
    ST64(menu+8,pending);ST64(menu+0x360,0);ST8(menu+0x35d,1);ST8(menu+0x34c,1);
    Cpu setup=*c;setup.x[0]=menu;f_700021a6a0(&setup);
    ST8(menu+0x34c,3);ST8(menu+0x34d,0);ST8(menu+0x34e,0xff);ST8(menu+0x34f,0xff);ST32(menu+0x358,0);
    Cpu drop=*c;drop.x[0]=previous;drop.pc=LD64(LD64(previous)+0x10);rt_dispatch(&drop);
    catherine_pause_language.pending=0;catherine_pause_language.language=language;
}
static CatherineMenuPointer catherine_puzzle_pause_pointer;
static uint64_t catherine_puzzle_pause_view;
static uint64_t catherine_puzzle_pause_owner;
static unsigned catherine_pause_mouse_consumed;
static unsigned catherine_pause_submenu;
static uint64_t catherine_pause_pending_owner;
static unsigned catherine_pause_pending_submenu, catherine_pause_pending_row;
/* A host click arrives before its emulated pad edge. Keep that edge out of
 * subsequent native handlers, especially confirmations whose default is No. */
static uint32_t catherine_pause_filter_click(uint32_t pressed) {
    const unsigned click = (unsigned)catherine_pc_mouse(3);
    const int raw = catherine_config_setting(PC_RAW_KEY, 0);
    if (raw == 1 || catherine_pc_mouse(7) ||
        (click && click == catherine_pause_mouse_consumed && !raw &&
         !catherine_config_setting(PC_RAW_PAD, 0))) pressed &= ~0x2000u;
    return pressed;
}

static void catherine_puzzle_pause_hide(uint64_t menu) {
    if (catherine_puzzle_pause_owner != menu) return;
    catherine_menu_pointer_show(&catherine_puzzle_pause_pointer, 1, 0);
    catherine_puzzle_pause_owner = 0;
    catherine_menu_navigation_set(1, 0);
    catherine_pause_pending_owner = 0;
}
static void catherine_puzzle_pause_update(uint64_t menu) {
    int visible = LD8(menu + 0x34c) == 3 && LD8(menu + 0x34d) < 5;
    if (!visible) { catherine_puzzle_pause_hide(menu); return; }
    if (catherine_puzzle_pause_owner != menu) {
        catherine_menu_pointer_sync(&catherine_puzzle_pause_pointer);
        catherine_puzzle_pause_owner = menu;
        catherine_pause_submenu = LD8(menu + 0x340);
    }
    catherine_menu_pointer_show(&catherine_puzzle_pause_pointer, 1, 1);
    catherine_menu_navigation_set(1, 1);
    unsigned submenu = LD8(menu + 0x340);
    if (LD8(menu + 0x34d) != 1 || submenu != catherine_pause_submenu) {
        catherine_menu_pointer_sync(&catherine_puzzle_pause_pointer);
        catherine_pause_pending_owner = 0;
    }
    catherine_pause_submenu = submenu;
}

/* Project native label transforms, so hit rows follow the angled 3-D panel
 * at any resolution. Node TRS values are the same ones used by the renderer. */
static int catherine_pause_project_point(Cpu *c, uint64_t node, float local_x, float local_z, float *x, float *y) {
    float p[3] = {local_x, 0, local_z};
    for (unsigned depth = 0; node && depth < 64; ++depth) {
        float q[4], v[3], t[3];
        for (unsigned i = 0; i < 4; ++i) q[i] = catherine_menu_float(node + 0xb0 + i * 4);
        for (unsigned i = 0; i < 3; ++i) v[i] = p[i] * catherine_menu_float(node + 0xc0 + i * 4);
        t[0] = 2 * (q[1] * v[2] - q[2] * v[1]);
        t[1] = 2 * (q[2] * v[0] - q[0] * v[2]);
        t[2] = 2 * (q[0] * v[1] - q[1] * v[0]);
        p[0] = v[0] + q[3] * t[0] + q[1] * t[2] - q[2] * t[1];
        p[1] = v[1] + q[3] * t[1] + q[2] * t[0] - q[0] * t[2];
        p[2] = v[2] + q[3] * t[2] + q[0] * t[1] - q[1] * t[0];
        for (unsigned i = 0; i < 3; ++i) p[i] += catherine_menu_float(node + 0xa0 + i * 4);
        uint64_t parent = LD64(node + 8);
        if (parent == node) break;
        node = parent;
        if (depth == 63) return 0;
    }
    for (unsigned i = 0; i < 3; ++i) if (!isfinite(p[i])) return 0;
    /* Reserve scratch below the caller's published SP; guest callees use the
     * space below it, never the current input handler's saved registers. */
    Cpu call = *c; call.sp = (c->sp - 0x60) & ~15ull;
    for (unsigned i = 0; i < 3; ++i) {
        uint32_t bits; memcpy(&bits, &p[i], 4); ST32(call.sp + 0x10 + i * 4, bits);
    }
    call.x[0] = catherine_puzzle_pause_view;
    call.x[1] = call.sp; call.x[2] = call.sp + 0x30; call.x[3] = 1;
    f_700007ff60(&call);
    *x = catherine_menu_float(((c->sp - 0x60) & ~15ull) + 0x38);
    *y = catherine_menu_float(((c->sp - 0x60) & ~15ull) + 0x3c);
    // Native projection normalizes the entire expanded viewport to 1920x1080.
    // Mouse menus use the centred authored 16:9 canvas. Undo that horizontal
    // normalization so the hit quads retain their visible width at every aspect.
    const uint64_t render=LD64(0x7000cc9498ull);
    if(render) {
        const unsigned width=LD32(render+0x6480),height=LD32(render+0x6484);
        if(height && width*9ull>height*16ull)
            *x=960.f+(*x-960.f)*((float)width*9.f/((float)height*16.f));
    }
    return (call.x[0] & 1) && isfinite(*x) && isfinite(*y);
}
static int catherine_pause_project(Cpu *c, uint64_t node, float local_x, float *x, float *y) {
    return catherine_pause_project_point(c, node, local_x, 0, x, y);
}

/* Invert the projection of a square on the brush plane. The native pause
 * camera is perspective and the panel rotates while the pointer is moving. */
static int catherine_pause_cursor_local(Cpu *c, uint64_t node, int x, int y, float *lx, float *lz) {
    static const float corners[4][2] = {{-32,-32},{32,-32},{32,32},{-32,32}};
    float px[4], py[4];
    for (unsigned i = 0; i < 4; ++i)
        if (!catherine_pause_project_point(c, node, corners[i][0], corners[i][1], &px[i], &py[i])) return 0;
    const float dx1=px[1]-px[2], dx2=px[3]-px[2], dy1=py[1]-py[2], dy2=py[3]-py[2];
    const float dx3=px[0]-px[1]+px[2]-px[3], dy3=py[0]-py[1]+py[2]-py[3];
    const float det=dx1*dy2-dx2*dy1;
    if (fabsf(det) < .001f) return 0;
    const float g=(dx3*dy2-dx2*dy3)/det, h=(dx1*dy3-dx3*dy1)/det;
    const float a=px[1]-px[0]+g*(px[1]-x), b=px[3]-px[0]+h*(px[3]-x);
    const float d=py[1]-py[0]+g*(py[1]-y), e=py[3]-py[0]+h*(py[3]-y);
    const float inv=a*e-b*d;
    if (fabsf(inv) < .001f) return 0;
    *lx = 64.f*((x-px[0])*e-b*(y-py[0]))/inv-32.f;
    *lz = 64.f*(a*(y-py[0])-(x-px[0])*d)/inv-32.f;
    return isfinite(*lx) && isfinite(*lz);
}

/* All brush outlines use clockwise vertex order in the model's X/Z plane. */
static int catherine_pause_inside_brush(const float (*outline)[2], unsigned count, float x, float z) {
    for (unsigned i=0; i<count; ++i) {
        const unsigned j=(i+1)%count;
        const float dx=outline[j][0]-outline[i][0], dz=outline[j][1]-outline[i][1];
        /* Include the antialiased boundary and the interval between input and display. */
        if (dx*(z-outline[i][1])-dz*(x-outline[i][0]) > 1.5f*hypotf(dx,dz)) return 0;
    }
    return 1;
}

static uint64_t catherine_pause_named_node(Cpu *c, uint64_t menu, const char *name) {
    Cpu call=*c;
    call.sp=(c->sp-0x80)&~15ull;
    for (unsigned i=0; i<=strlen(name); ++i) ST8(call.sp+0x50+i,name[i]);
    call.x[0]=LD64(menu+8);
    call.x[1]=call.sp+0x50;
    f_7000088650(&call);
    return call.x[0];
}

/* These meshes use the same paint in coment_02.dds at different scales.
 * The cursor also rotates differently on Yes and No. Its actual painted
 * region belongs to the selected option even where expanded labels overlap. */
static int catherine_pause_on_confirmation_brush(Cpu *c, uint64_t menu, unsigned retry, int x, int y) {
    static const float outline[2][11][2]={
        {{65.14f,14.41f},{64.70f,4.22f},{61.80f,-7.89f},{-31.59f,-16.03f},
         {-69.77f,-15.30f},{-74.24f,-13.67f},{-74.86f,7.66f},{-72.16f,11.94f},
         {-59.53f,14.15f},{45.03f,19.50f},{64.63f,16.07f}},
        {{113.44f,17.37f},{113.29f,7.26f},{109.68f,-4.86f},{-24.06f,-17.58f},
         {-78.92f,-18.77f},{-85.41f,-17.38f},{-87.31f,3.70f},{-83.63f,8.07f},
         {-65.60f,10.89f},{84.31f,21.65f},{112.63f,18.99f}}
    };
    const uint64_t cursor=catherine_pause_named_node(c,menu,retry?"Cursor_03":"Cursor_02_obj");
    float u,v;
    return cursor && catherine_pause_cursor_local(c,cursor,x,y,&u,&v) &&
           catherine_pause_inside_brush(outline[retry],11,u,v);
}

/* Hit the actual two label quads from E_pause.GMD. Yes and No share a node;
 * checkpoint/area choices have separate nodes. Keep the panel's 3-D angle. */
static int catherine_pause_confirmation_row(Cpu *c, uint64_t menu, int x, int y) {
    static const float quads[4][4][2] = {
        {{-41.4664f,20.4197f},{-40.2002f,-2.2457f},{40.2002f,2.2457f},{38.9341f,24.9111f}},
        {{-39.7669f,-5.8732f},{-39.4866f,-28.5722f},{41.0331f,-27.5780f},{40.7528f,-4.8790f}},
        {{-101.7080f,6.5109f},{-100.6459f,-16.0409f},{101.7080f,-6.5109f},{100.6459f,16.0409f}},
        {{-101.5134f,9.0524f},{-101.0156f,-13.5189f},{101.5134f,-9.0524f},{101.0156f,13.5189f}}
    };
    if (!catherine_puzzle_pause_view || !LD64(menu + 8)) return -1;
    unsigned retry = LD8(menu + 0x340) == 2;
    if (catherine_pause_on_confirmation_brush(c,menu,retry,x,y))
        return (int)(LD32(menu+(LD8(menu+0x340)==1 ? 0x344 : 0x348)) & 1);
    int hit=-1;float nearest=INFINITY;
    for (unsigned row = 0; row < 2; ++row) {
        const char *name = retry ? (row ? "Checkpoint" : "Area") : "yes_no";
        const uint64_t node=catherine_pause_named_node(c,menu,name);
        if (!node) continue;
        float px[4], py[4]; int valid = 1;
        const float (*quad)[2] = quads[row + retry * 2];
        // The yes_no mesh contains the lettering, not the full pink button.
        // Extend along its authored row axes to include the cursor's complete
        // visible width and height. Decorated edges may overlap; resolve those
        // against the nearer row rather than always preferring the first one.
        const float wide=retry ? 1.05f : 3.f, tall=1.65f;
        const float cx=(quad[0][0]+quad[1][0]+quad[2][0]+quad[3][0])*.25f;
        const float cz=(quad[0][1]+quad[1][1]+quad[2][1]+quad[3][1])*.25f;
        const float ux=(quad[2][0]+quad[3][0]-quad[0][0]-quad[1][0])*.25f;
        const float uz=(quad[2][1]+quad[3][1]-quad[0][1]-quad[1][1])*.25f;
        const float vx=(quad[0][0]+quad[3][0]-quad[1][0]-quad[2][0])*.25f;
        const float vz=(quad[0][1]+quad[3][1]-quad[1][1]-quad[2][1])*.25f;
        for (unsigned i = 0; i < 4; ++i) {
            const float u=i>=2 ? wide : -wide, v=i==0 || i==3 ? tall : -tall;
            if (!catherine_pause_project_point(c, node, cx+u*ux+v*vx, cz+u*uz+v*vz, &px[i], &py[i])) valid = 0;
        }
        if (!valid) continue;
        int positive = 0, negative = 0; float area = 0;
        for (unsigned i = 0; i < 4; ++i) {
            unsigned j = (i + 1) % 4;
            float cross = (px[j]-px[i])*(y-py[i]) - (py[j]-py[i])*(x-px[i]);
            positive |= cross > 0; negative |= cross < 0;
            area += px[i]*py[j] - px[j]*py[i];
        }
        if (fabsf(area) > 8 && !(positive && negative)) {
            const float cx=(px[0]+px[1]+px[2]+px[3])*.25f;
            const float cy=(py[0]+py[1]+py[2]+py[3])*.25f;
            const float ax=px[2]+px[3]-px[0]-px[1], ay=py[2]+py[3]-py[0]-py[1];
            const float length=hypotf(ax,ay);
            const float distance=length>0 ? fabsf((x-cx)*-ay+(y-cy)*ax)/length : INFINITY;
            if(distance<nearest){nearest=distance;hit=(int)row;}
        }
    }
    return hit;
}

/* Direction bits 16/17 route through the original highlight animations.
 * If a click also changes rows, confirm on the next update after selection. */
static uint32_t catherine_pause_confirmation_input(uint64_t menu, int row, uint32_t pressed) {
    pressed = catherine_pause_filter_click(pressed);
    unsigned events = catherine_menu_pointer_poll(&catherine_puzzle_pause_pointer, &pressed);
    unsigned submenu = LD8(menu + 0x340);
    unsigned selected = LD32(menu + (submenu == 1 ? 0x344 : 0x348));
    if (events & 4) {
        catherine_pause_pending_owner = 0;
        return (pressed & ~0x2000u) | 0x4000u;
    }
    if (catherine_pause_pending_owner) {
        int accept = catherine_pause_pending_owner == menu &&
            catherine_pause_pending_submenu == submenu && catherine_pause_pending_row == selected;
        catherine_pause_pending_owner = 0;
        if (accept) return (pressed & ~0x4000u) | 0x2000u;
    }
    if (!(events & 3)) return pressed;
    if (events & 2) {
        catherine_pause_mouse_consumed = (unsigned)catherine_pc_mouse(3);
        pressed &= ~0x2000u;
    }
    if (row < 0) return pressed;
    if (selected != (unsigned)row) {
        if (events & 2) {
            catherine_pause_pending_owner = menu;
            catherine_pause_pending_submenu = submenu;
            catherine_pause_pending_row = row;
        }
        return (pressed & ~0x2000u) | (row ? 0x20000u : 0x10000u);
    }
    if (events & 2) pressed |= 0x2000u;
    return pressed;
}
static uint32_t catherine_pause_confirmation_mouse(Cpu *c, uint64_t menu, uint32_t pressed) {
    int row = catherine_pc_mouse(4) ? catherine_pause_confirmation_row(c, menu,
        catherine_pc_mouse(0), catherine_pc_mouse(1)) : -1;
    return catherine_pause_confirmation_input(menu, row, pressed);
}
/* Convex outline of the painted alpha region on E_pause.GMD's Cursor quad
 * (Pause_Menu.dds). The native animation shifts its parent by 27 model units
 * per row, independently of the widths and origins of the lettering. */
static int catherine_pause_brush_row(Cpu *c, uint64_t menu, unsigned count, int x, int y, int *hit) {
    static const float shape[][2] = {
        {127.2f,-12.5f},{124.9f,-20.9f},{-50.8f,-21.5f},{-83.3f,-20.f},
        {-123.6f,-15.6f},{-131.4f,-13.1f},{-130.8f,19.f},{-125.5f,24.f},
        {-102.2f,25.7f},{59.3f,18.5f},{125.3f,13.4f},{127.5f,7.2f}
    };
    const unsigned selected = LD8(menu+0x18);
    if (!catherine_puzzle_pause_view || !LD64(menu+8) || selected >= count) return 0;
    const uint64_t cursor=catherine_pause_named_node(c,menu,"Cursor");
    float lx,lz;
    if (!cursor || !catherine_pause_cursor_local(c,cursor,x,y,&lx,&lz)) return 0;
    const float qy=catherine_menu_float(cursor+0xb4),qw=catherine_menu_float(cursor+0xbc);
    const float sx=catherine_menu_float(cursor+0xc0),sz=catherine_menu_float(cursor+0xc8);
    if (fabsf(sx)<.001f || fabsf(sz)<.001f) return 0;
    const float step_x=27.f*2.f*qy*qw/sx,step_z=-27.f*(1.f-2.f*qy*qy)/sz;
    float nearest=INFINITY;
    *hit=-1;
    for (unsigned row=0;row<count;++row) {
        const int delta=(int)row-(int)selected;
        const float u=lx-delta*step_x,v=lz-delta*step_z;
        if (!catherine_pause_inside_brush(shape,sizeof(shape)/sizeof(shape[0]),u,v)) continue;
        if (row==selected) { *hit=(int)row; return 1; }
        if (fabsf(v)<nearest) { nearest=fabsf(v);*hit=(int)row; }
    }
    return 1;
}

static int catherine_pause_mouse_row(Cpu *c, uint64_t menu, unsigned variant, int x, int y) {
    if (variant>2) return -1;
    int hit=-1;
    if (catherine_pause_brush_row(c,menu,variant==2?4:5,x,y,&hit)) return hit;
    /* Optional-mode transitions can publish input before the model/view. */
    const int fallback = variant==1 ? catherine_menu_rows(x,y+.12f*(x-1000),690,1190,360,48,5) : -1;
    if (!catherine_puzzle_pause_view || !LD64(menu + 8)) return fallback;
    unsigned count = variant == 2 ? 4 : 5;
    float px[5], py[5], ax[5], ay[5];
    uint64_t names = LD64(0x7000ccb5d0ull);
    if (!names) return fallback;
    unsigned valid = 0;
    for (unsigned row = 0; row < count; ++row) {
        /* f21ab70 uses this five-entry table for the selectable labels.
         * The 25-entry table at 7cd1e4 starts with the shared description text. */
        /* Story resources list Return to title before Skip; the native input
         * indices are Return, Retry, Config, Skip, Return to title. */
        unsigned label = variant == 0 && row >= 3 ? 7 - row : row;
        unsigned id = LD8(0x70007cd22full + variant * 5 + label);
        Cpu call = *c; call.x[0] = LD64(menu + 8); call.x[1] = LD64(names + id * 8);
        f_7000088650(&call);
        if (!call.x[0] || !catherine_pause_project(c, call.x[0], 0, &px[row], &py[row]) ||
            !catherine_pause_project(c, call.x[0], 1, &ax[row], &ay[row])) continue;
        float length = hypotf(ax[row] - px[row], ay[row] - py[row]);
        if (length < .0001f) continue;
        valid |= 1u << row;
        ax[row] = (ax[row] - px[row]) / length; ay[row] = (ay[row] - py[row]) / length;
    }
    if (!valid) return fallback;
    for (unsigned row = 0; row < count; ++row) {
        if (!(valid & (1u << row))) continue;
        /* Use the nearest visual neighbour to avoid overlapping hit regions. */
        float pitch = 201;
        for (unsigned other = 0; other < count; ++other) {
            if (other == row || !(valid & (1u << other))) continue;
            float distance = fabsf((px[other] - px[row]) * -ay[row] + (py[other] - py[row]) * ax[row]);
            if (distance >= 10 && distance < pitch) pitch = distance;
        }
        float across = (x - px[row]) * ax[row] + (y - py[row]) * ay[row];
        float down = (x - px[row]) * -ay[row] + (y - py[row]) * ax[row];
        if (pitch >= 10 && pitch <= 200 && fabsf(down) < pitch * .5f && fabsf(across) < pitch * 4.5f) return row;
    }
    return -1;
}
static uint32_t catherine_puzzle_pause_mouse(Cpu *c, uint64_t menu, unsigned variant, uint32_t pressed) {
    unsigned events = catherine_menu_pointer_poll(&catherine_puzzle_pause_pointer, &pressed);
    if (events & 4) return (pressed & ~0x2000u) | 0x4000u;
    if (!(events & 3)) return pressed;
    int row = catherine_pc_mouse(4) ? catherine_pause_mouse_row(c, menu, variant,
        catherine_pc_mouse(0), catherine_pc_mouse(1)) : -1;
    if (events & 2) pressed &= ~0x2000u;
    if (row < 0) return pressed;
    /* The native Skip predicate determines whether its grey label is enabled. */
    if (variant == 0 && row == 3) {
        Cpu call = *c; f_700021a0e0(&call);
        if (!(call.x[0] & 1)) return pressed;
    }
    if (variant == 1 && row == 1) {
        Cpu call = *c; f_70001af290(&call);
        if (call.x[0] & 1) return pressed;
    }
    if (LD8(menu + 0x18) != (unsigned)row) {
        ST8(menu + 0x18, row); ST8(menu + 0x35c, 2);
        Cpu call = *c; call.x[0] = menu; f_700021a310(&call);
        catherine_menu_pointer_sound(c);
    }
    if (events & 2) {
        catherine_pause_mouse_consumed = (unsigned)catherine_pc_mouse(3);
        pressed |= 0x2000u;
    }
    return pressed;
}
