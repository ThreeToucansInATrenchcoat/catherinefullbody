void f_70001f17d0(Cpu *c) {
    FN_ENTER(0x70001f17d0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 16; ST64(ea, x29); ST64(ea + 8, x30); sp_ = ea; }
    x29 = (uint64_t)(sp_ + 0x0ull);
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_70001f17ec; }
    c->v[0] = 0u;
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001f17ec:;
    F.nz = cmp_s(c, VSF32(0), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_70001f182c; }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_SUB, 1, 2, 1);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    (void)(fsub32(&F, (uint32_t)x0, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001f1838; }
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001f1860; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001f1858; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70005c8010(c);
L_70001f182c:;
    c->v[0] = 0x3f800000ull;
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001f1838:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x678ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x30 = 0x70001f1848ull; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70005c8020(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
L_70001f1858:;
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001f1860:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x30 = 0x70001f1870ull; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70005c8020(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}


void f_70001f0410(Cpu *c) {
    FN_ENTER(0x70001f0410ull);
    // Stage-name ornament tweens need elapsed time; the banner's hold uses a separate timestamp.
    const uint64_t caller = c->x[30];
    const int stage_name_glyph =
        caller == 0x7000216ac4ull || caller == 0x7000216af0ull ||
        caller == 0x7000216b1cull || caller == 0x7000216b48ull ||
        caller == 0x7000216b74ull || caller == 0x7000216ba0ull ||
        caller == 0x7000216bccull || caller == 0x7000216bf8ull;
    // Other UI ornaments retain their native 30 Hz update; drawing stays per render.
    // Stage-name channels already consume elapsed time at every render.
    if (!stage_name_glyph && catherine_high_refresh_active() &&
        !(LD8(0x7000d06360ull) & 1u) && !catherine_timing_tick()) {
        c->x[0] = 1;
        return;
    }
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 8; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x18ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x20ull);
    { uint64_t ea = x0 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x0 + 0x4cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    x19 = (uint64_t)(0ull | x0);
    if (fc_nz(&F, CC_LT)) { goto L_70001f04a4; }
    { uint64_t ea = x19 + 96; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = x19 + 0x44ull; ST32(ea, 0u); }
    fp_op_s(c, FOP_SUB, 8, 1, 0);
    x30 = 0x70001f0448ull; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_MUL, 0, 8, 0);
    { uint64_t ea = x19 + 0x60ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    { uint64_t ea = x19 + 0x48ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 104; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_SUB, 8, 1, 0);
    x30 = 0x70001f0484ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_MUL, 3, 8, 0);
    { uint64_t ea = x19 + 0x68ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 1, 3);
    { uint64_t ea = x19 + 0x4cull; ST32(ea, VS32(0)); }
L_70001f04a4:;
    x30 = 0x70001f04a8ull; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x64ull; c->v[0] = LD32(ea); }
    if (stage_name_glyph && catherine_high_refresh_active())
        c->v[0] = catherine_app_elapsed_step(VS32(0), VS32(0), LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 68; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    { uint64_t ea = x19 + 0x4cull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    x0 = (uint32_t)(0u | 0x1ull);
    fp_op_s(c, FOP_SUB, 3, 2, 1);
    { uint64_t ea = x8 + 0x7d8ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    fp_op_s(c, FOP_MUL, 3, 3, 4);
    fp_op_s(c, FOP_ADD, 2, 1, 2);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_ADD, 8, 1, 3);
    x30 = 0x70001f04e8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 9, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x19 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x4cull; c->v[2] = LD32(ea); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x70001f0500ull; c->x[0] = x0; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_SUB, 0, 9, 0);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x18ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 8; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[10] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}


void f_70001ef0e0(Cpu *c) {
    FN_ENTER(0x70001ef0e0ull);
    uint64_t x0 = c->x[0], x1 = c->x[1], x2 = c->x[2], x3 = c->x[3], x8 = c->x[8], x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x1 + (uint32_t)x9 * (uint32_t)x2);
    { uint64_t ea = x8 + (uint64_t)(int64_t)(int32_t)x9; ST8(ea, (uint32_t)x3); }
    c->x[8] = x8; c->x[9] = x9; return;
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x70001ef0f4ull);
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x70001ef0f8ull);
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x70001ef0fcull);
}


void f_70001faa80(Cpu *c) {
    FN_ENTER(0x70001faa80ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 96; ST64(ea, VS64(12)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 64; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x50ull);
    { uint64_t ea = x0 + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001fac98; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001fadf4; }
    { uint64_t ea = x19 + 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    c->v[8] = 0x3f000000ull;
    fp_op_s(c, FOP_ADD, 1, 1, 8);
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_70001fab04; }
    x30 = 0x70001faaccull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0xb10ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MIN, 0, 0, 1);
    c->v[1] = 0x40400000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x74ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x70ull; ST32(ea, 0u); }
L_70001fab04:;
    x30 = 0x70001fab08ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x64ull; c->v[0] = LD32(ea); }
    // Live UI updater runs each render; advance its native timer by elapsed time.
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    fp_op_s(c, FOP_ADD, 2, 1, 8);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x70ull; ST32(ea, VS32(0)); }
    x30 = 0x70001fab24ull; c->x[0] = x0; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->v[9] = 0x3f800000ull;
    fp_op_s(c, FOP_SUB, 1, 9, 0);
    c->v[2] = 0x41700000ull;
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_MUL, 11, 1, 2);
    { uint64_t ea = x8 + 0x2dcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x30 = 0x70001fab44ull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_MUL, 0, 0, 11);
    c->v[11] = 0x40800000ull;
    { uint64_t ea = x8 + 0x190ull; c->v[10] = LD32(ea); }
    c->v[8] = 0x40a00000ull;
    c->v[12] = 0x40400000ull;
    x20 = (uint64_t)(0ull | 0ull);
    c->x[21] = (uint64_t)(x19 + 0x80ull);
    c->x[22] = (uint64_t)(x19 + 0x98ull);
    { uint64_t ea = x19 + 0x54ull; ST32(ea, VS32(0)); }
L_70001fab6c:;
    x0 = (uint64_t)(0ull | c->x[22]);
    x30 = 0x70001fab74ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x38ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    fp_op_s(c, FOP_DIV, 0, 1, 8);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70001faba0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x38ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    fp_op_s(c, FOP_MUL, 0, 3, 11);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_MUL, 1, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70001fabccull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x38ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 0, 12);
    fp_op_s(c, FOP_DIV, 0, 1, 8);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70001fabf8ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x38ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    fp_op_s(c, FOP_ADD, 0, 3, 3);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70001fac24ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x38ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    fp_op_s(c, FOP_DIV, 0, 3, 8);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[2] = (uint32_t)(0u | 0x4ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70001fac4cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x20 = (uint64_t)(x20 + 0x1ull);
    c->x[22] = (uint64_t)(c->x[22] + 0x70ull);
    (void)(fsub64(&F, x20, 0x8ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70001fab6c; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x19 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x730ull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_GT)) { goto L_70001fadf4; }
    x30 = 0x70001fac74ull; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x64ull; c->v[0] = LD32(ea); }
    // Live UI updater runs each render; advance its native timer by elapsed time.
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x44ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_PL)) { goto L_70001fad10; }
    x8 = (uint64_t)(0ull | 0ull);
    c->x[9] = (uint32_t)(0xffffffffull);
    goto L_70001fad6c;
L_70001fac98:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[8] = LD32(ea); }
    { uint64_t ea = x19 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x68ull; c->v[9] = LD32(ea); }
    c->v[1] = 0u;
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70001facb8ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->v[10] = 0x3f800000ull;
    fp_op_s(c, FOP_SUB, 0, 10, 0);
    fp_op_s(c, FOP_MUL, 0, 9, 0);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xe00ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x144ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x44ull; c->v[0] = LD32(ea); }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70001face4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_SUB, 0, 10, 0);
    { uint64_t ea = x19 + 0x6cull; ST32(ea, VS32(0)); }
    x30 = 0x70001facf0ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x64ull; c->v[0] = LD32(ea); }
    // Live UI updater runs each render; advance its native timer by elapsed time.
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x44ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    { uint64_t ea = x19 + 0x44ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LE)) { goto L_70001fadf4; }
    { uint64_t ea = x19 + 0x60ull; ST32(ea, 0u); }
    goto L_70001fadf4;
L_70001fad10:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xe00ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_70001fad2c; }
    c->x[9] = (uint64_t)(0ull | 0ull);
    x8 = (uint32_t)(0u | 0x1ull);
    goto L_70001fad6c;
L_70001fad2c:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x144ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_70001fad48; }
    x8 = (uint32_t)(0u | 0x2ull);
    c->x[9] = (uint32_t)(0u | 0x1ull);
    goto L_70001fad6c;
L_70001fad48:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_70001fad64; }
    x8 = (uint32_t)(0u | 0x3ull);
    c->x[9] = (uint32_t)(0u | 0x2ull);
    goto L_70001fad6c;
L_70001fad64:;
    x8 = (uint32_t)(0u | 0x4ull);
    c->x[9] = (uint32_t)(0u | 0x3ull);
L_70001fad6c:;
    c->x[10] = (uint64_t)(0x70007cc000ull);
    c->x[10] = (uint64_t)(c->x[10] + 0xbfcull);
    c->x[11] = (uint32_t)(0x14ull);
    x20 = (uint64_t)(c->x[10] + c->x[9] * c->x[11]);
    c->x[21] = (uint64_t)(c->x[10] + x8 * c->x[11]);
    { uint64_t ea = x20 + 0x0ull; c->v[1] = LD32(ea); }
    { uint64_t ea = c->x[21] + 0x0ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x20 + 0x10ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x70001fad90ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 4; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    { uint64_t ea = x20 + 0xcull; c->v[5] = LD32(ea); }
    { uint64_t ea = c->x[21] + 4; u128 a = LD32(ea), b = LD32(ea + 4); c->v[3] = a; c->v[4] = b; }
    fp_op_s(c, FOP_SUB, 4, 4, 2);
    { uint64_t ea = c->x[21] + 0xcull; c->v[6] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 3, 3, 1);
    fp_op_s(c, FOP_SUB, 6, 6, 5);
    fp_op_s(c, FOP_MUL, 4, 0, 4);
    fp_op_s(c, FOP_MUL, 3, 0, 3);
    fp_op_s(c, FOP_MUL, 0, 0, 6);
    fp_op_s(c, FOP_ADD, 2, 2, 4);
    fp_op_s(c, FOP_ADD, 0, 5, 0);
    fp_op_s(c, FOP_ADD, 1, 1, 3);
    { uint64_t ea = x19 + 60; ST32(ea, VS32(0)); ST32(ea + 4, VS32(0)); }
    { uint64_t ea = x19 + 0x68ull; c->v[10] = LD32(ea); }
    { uint64_t ea = x19 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 16; ST32(ea, VS32(1)); ST32(ea + 4, VS32(2)); }
    c->v[1] = 0u;
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint32_t)(0u | 0u);
    fp_op_s(c, FOP_SUB, 9, 9, 10);
    x30 = 0x70001fade8ull; c->x[0] = x0; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_MUL, 1, 9, 0);
    fp_op_s(c, FOP_ADD, 0, 10, 1);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, VS32(0)); }
L_70001fadf4:;
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[12] = LD64(ea); sp_ = sp_ + 96; }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001fae14ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001fae18ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001fae1cull);
}


void f_70001efd10(Cpu *c) {
    FN_ENTER(0x70001efd10ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x21 = c->x[21], x25 = c->x[25], x28 = c->x[28], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x120ull);
    { uint64_t ea = sp_ + 128; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 144; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 160; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 176; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 192; ST64(ea, x28); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 208; ST64(ea, c->x[26]); ST64(ea + 8, x25); }
    { uint64_t ea = sp_ + 224; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 240; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 256; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 272; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x110ull);
    c->x[20] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | c->x[1]);
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[6]);
    VW(vu64, 1, 8, VREG(vu64, 5) | VREG(vu64, 5));
    x28 = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[4]);
    VW(vu64, 1, 12, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 13, VREG(vu64, 3) | VREG(vu64, 3));
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[3]);
    VW(vu64, 1, 15, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 14, VREG(vu64, 0) | VREG(vu64, 0));
    x21 = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->x[30] = 0x70001efd74ull; c->x[0] = x0; c->x[21] = x21; c->x[28] = x28; c->sp = sp_; f_7000090600(c); x0 = c->x[0]; x8 = c->x[8];
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[26] = (uint32_t)(0u | (uint32_t)x0);
    c->x[30] = 0x70001efd84ull; c->x[21] = x21; f_700008dca0(c); x0 = c->x[0]; x8 = c->x[8];
    x25 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | (uint32_t)c->x[26]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[30] = 0x70001efd94ull; c->x[0] = x0; c->x[25] = x25; f_700008ddb0(c); x0 = c->x[0]; x8 = c->x[8];
    x21 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x70001efda0ull; c->x[0] = x0; c->x[21] = x21; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8];
    c->x[26] = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x21 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x70001efdacull; c->x[0] = x0; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xd48ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 9, 8, 0);
    { uint64_t ea = x25 + 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[10] = a; c->v[11] = b; }
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[27] = (uint32_t)(0u | (uint32_t)x0);
    c->x[30] = 0x70001efdc8ull; c->x[8] = x8; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[30] = 0x70001efdd4ull; f_70005c8020(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = sp_ + 0x60ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)x8 == 0) { goto L_70001f006c; }
    x8 = (uint32_t)((uint32_t)c->x[23] & 0xffull);
    c->x[23] = (uint32_t)((uint32_t)c->x[23] & 0xffffff00ull);
    VW(vu64, 1, 16, VREG(vu64, 14) | VREG(vu64, 14));
    FP_SETS(6, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[4] = LD32(ea); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_DIV, 14, 6, 4);
    FP_SETS(3, fromint_s(c, VS32(10), 32, 1, 0));
    c->x[9] = (uint32_t)(0u | (uint32_t)c->x[22]);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)c->x[9] >> 15) & 1)) & 0xffff0000ull) | ((uint32_t)c->x[9] & 0xffffull));
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[26], 32, 0, 0));
    { uint64_t ea = c->x[20] + 0x14ull; uint64_t v = LD32(ea); c->x[26] = (uint64_t)(v); }
    FP_SETS(2, fromint_s(c, (uint32_t)c->x[27], 32, 0, 0));
    c->x[27] = (uint32_t)((uint32_t)c->x[26] - 0x1ull);
    FP_SETS(5, fromint_s(c, VS32(11), 32, 1, 0));
    c->x[22] = (uint32_t)(0u | 0u);
    c->x[24] = (uint32_t)(0u | 0u);
    fp_op_s(c, FOP_DIV, 7, 3, 4);
    { uint64_t ea = x25 + 32; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[6] = b; }
    { uint64_t ea = sp_ + 0x74ull; ST32(ea, VS32(8)); }
    FP_SETS(3, fromint_s(c, (uint32_t)c->x[27], 32, 1, 0));
    fp_op_s(c, FOP_DIV, 3, 5, 3);
    FP_SETS(4, fromint_s(c, VS32(4), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 9, 3, 12);
    FP_SETS(5, fromint_s(c, VS32(6), 32, 1, 0));
    fp_op_s(c, FOP_DIV, 4, 4, 1);
    fp_op_s(c, FOP_DIV, 1, 7, 1);
    { uint64_t ea = sp_ + 88; ST32(ea, VS32(1)); ST32(ea + 4, VS32(4)); }
    fp_op_s(c, FOP_MUL, 1, 7, 13);
    { uint64_t ea = sp_ + 0x54ull; ST32(ea, VS32(1)); }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x28 >> 15) & 1)) & 0xffff0000ull) | ((uint32_t)x28 & 0xffffull));
    FP_SETS(20, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    { uint64_t ea = sp_ + 0x50ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_ADD, 1, 1, 16);
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_ADD, 1, 20, 15);
    { uint64_t ea = sp_ + 0x48ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_DIV, 17, 5, 2);
    fp_op_s(c, FOP_DIV, 10, 3, 2);
L_70001efe8c:;
    if ((uint32_t)c->x[27] == 0) { goto L_70001f0058; }
    FP_SETS(5, fromint_s(c, (uint32_t)c->x[24], 32, 1, 0));
    x25 = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    FP_SETS(2, fromint_s(c, (uint32_t)x25, 32, 1, 0));
    x28 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 80; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 1, 3, 5);
    fp_op_s(c, FOP_MUL, 6, 3, 2);
    fp_op_s(c, FOP_SUB, 1, 1, 4);
    fp_op_s(c, FOP_SUB, 3, 6, 4);
    fp_op_s(c, FOP_MUL, 4, 0, 1);
    { uint64_t ea = sp_ + 0x4cull; c->v[6] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 4, 6, 4);
    { uint64_t ea = sp_ + 0x70ull; ST32(ea, VS32(4)); }
    fp_op_s(c, FOP_MUL, 1, 8, 1);
    { uint64_t ea = sp_ + 0x48ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 4, 1);
    { uint64_t ea = sp_ + 0x6cull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_MUL, 1, 0, 3);
    fp_op_s(c, FOP_ADD, 1, 6, 1);
    fp_op_s(c, FOP_MUL, 6, 8, 3);
    { uint64_t ea = sp_ + 0x68ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_SUB, 1, 4, 6);
    { uint64_t ea = sp_ + 88; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[3] = b; }
    { uint64_t ea = sp_ + 0x64ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_MUL, 1, 4, 5);
    fp_op_s(c, FOP_MUL, 6, 4, 2);
    fp_op_s(c, FOP_ADD, 12, 3, 1);
    fp_op_s(c, FOP_ADD, 11, 3, 6);
L_70001eff00:;
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)((uint32_t)x28 - 0x1ull);
    c->x[10] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[24] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[24] & 0xffffffffull));
    c->x[11] = (uint64_t)(((uint64_t)(-(int64_t)((x25 >> 31) & 1)) & 0xffffffff00000000ull) | (x25 & 0xffffffffull));
    FP_SETS(7, fromint_s(c, (uint32_t)x28, 32, 1, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[9], 32, 1, 0));
    fp_op_s(c, FOP_MUL, 6, 9, 7);
    c->x[12] = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)x28);
    x8 = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)c->x[9]);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    c->x[12] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[12] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[12] & 0xffffffffull));
    c->x[13] = (uint64_t)(x8 + c->x[10]);
    c->x[10] = (uint64_t)(c->x[12] + c->x[10]);
    c->x[12] = (uint64_t)(c->x[12] + c->x[11]);
    x8 = (uint64_t)(x8 + c->x[11]);
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 104; u128 a = LD32(ea), b = LD32(ea + 4); c->v[23] = a; c->v[22] = b; }
    { uint64_t ea = c->x[11] + c->x[13]; c->v[2] = LD8(ea); }
    { uint64_t ea = c->x[11] + c->x[10]; c->v[3] = LD8(ea); }
    FP_SETS(2, fromint_s(c, VS32(2), 32, 1, 0));
    FP_SETS(3, fromint_s(c, VS32(3), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 16, 10, 7);
    fp_op_s(c, FOP_MUL, 7, 9, 1);
    { uint64_t ea = c->x[11] + c->x[12]; c->v[4] = LD8(ea); }
    { uint64_t ea = c->x[11] + x8; c->v[5] = LD8(ea); }
    fp_op_s(c, FOP_MUL, 1, 10, 1);
    fp_op_s(c, FOP_SUB, 6, 6, 20);
    fp_op_s(c, FOP_SUB, 18, 7, 20);
    { uint64_t ea = sp_ + 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[21] = a; c->v[7] = b; }
    fp_op_s(c, FOP_ADD, 16, 17, 16);
    FP_SETS(4, fromint_s(c, VS32(4), 32, 1, 0));
    VW(vu64, 1, 13, VREG(vu64, 17) | VREG(vu64, 17));
    FP_SETS(5, fromint_s(c, VS32(5), 32, 1, 0));
    fp_op_s(c, FOP_ADD, 17, 17, 1);
    fp_op_s(c, FOP_MUL, 1, 7, 6);
    fp_op_s(c, FOP_MUL, 6, 0, 6);
    fp_op_s(c, FOP_MUL, 7, 7, 18);
    VW(vu64, 1, 15, VREG(vu64, 0) | VREG(vu64, 0));
    fp_op_s(c, FOP_MUL, 18, 0, 18);
    fp_op_s(c, FOP_MUL, 0, 14, 3);
    fp_op_s(c, FOP_MUL, 3, 14, 2);
    fp_op_s(c, FOP_ADD, 2, 21, 1);
    fp_op_s(c, FOP_MUL, 19, 14, 4);
    x8 = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 0));
    VW(vu64, 1, 8, VREG(vu64, 20) | VREG(vu64, 20));
    fp_op_s(c, FOP_MUL, 20, 14, 5);
    c->x[9] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[10] = (uint32_t)(toint_s(c, VSF32(19), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 3, 22, 6);
    fp_op_s(c, FOP_ADD, 4, 23, 1);
    fp_op_s(c, FOP_ADD, 0, 21, 7);
    fp_op_s(c, FOP_ADD, 1, 22, 18);
    c->x[1] = (uint32_t)((uint32_t)c->x[23] | (uint32_t)c->x[9]);
    x0 = (uint32_t)((uint32_t)c->x[23] | (uint32_t)x8);
    { uint64_t ea = sp_ + 0x64ull; c->v[24] = LD32(ea); }
    x8 = (uint32_t)(toint_s(c, VSF32(20), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 5, 24, 6);
    fp_op_s(c, FOP_ADD, 6, 23, 7);
    fp_op_s(c, FOP_ADD, 7, 24, 18);
    c->x[2] = (uint32_t)((uint32_t)c->x[23] | (uint32_t)c->x[10]);
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(12)); }
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(12)); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, 0u); }
    c->x[3] = (uint32_t)((uint32_t)c->x[23] | (uint32_t)x8);
    c->x[4] = (uint64_t)(0ull | x21);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[19]);
    { uint64_t ea = sp_ + 0x40ull; ST32(ea, VS32(17)); }
    { uint64_t ea = sp_ + 0x38ull; ST32(ea, VS32(11)); }
    { uint64_t ea = sp_ + 0x30ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x28ull; ST32(ea, VS32(11)); }
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(17)); }
    c->x[30] = 0x70001f0024ull; c->x[0] = x0; c->x[8] = x8; c->x[25] = x25; c->x[28] = x28; f_700007cab0(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 20, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 17, VREG(vu64, 13) | VREG(vu64, 13));
    VW(vu64, 1, 0, VREG(vu64, 15) | VREG(vu64, 15));
    x28 = (uint32_t)((uint32_t)x28 + 0x1ull);
    c->x[22] = (uint32_t)((uint32_t)c->x[22] ^ 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[26], (uint32_t)((uint32_t)x28)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001eff00; }
    { uint64_t ea = sp_ + 0x74ull; c->v[8] = LD32(ea); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x25, (uint32_t)((uint32_t)x8)));
    c->x[24] = (uint32_t)(0u | (uint32_t)x25);
    if (fc_sub32(&F, CC_NE)) { goto L_70001efe8c; }
    goto L_70001f006c;
L_70001f0058:;
    x25 = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x25, (uint32_t)((uint32_t)x8)));
    c->x[24] = (uint32_t)(0u | (uint32_t)x25);
    if (fc_sub32(&F, CC_NE)) { goto L_70001efe8c; }
L_70001f006c:;
    { uint64_t ea = sp_ + 176; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 160; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 144; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 272; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 256; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 240; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 224; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); x25 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); x28 = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x120ull);
    c->x[8] = x8; c->x[21] = x21; c->x[25] = x25; c->x[28] = x28; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[25] = x25; c->x[28] = x28; c->sp = sp_; rt_udf(c, 0x70001f009cull);
}

void f_70001f03f0(Cpu *c) {
    FN_ENTER(0x70001f03f0ull);
    uint64_t x0 = c->x[0];
    { uint64_t ea = x0 + 0x60ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x0 + 0x64ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x0 + 0x68ull; ST32(ea, VS32(2)); }
    { uint64_t ea = x0 + 0x6cull; ST32(ea, VS32(3)); }
    return;
    rt_udf(c, 0x70001f0404ull);
    rt_udf(c, 0x70001f0408ull);
    rt_udf(c, 0x70001f040cull);
}


void f_70001fd010(Cpu *c) {
    FN_ENTER(0x70001fd010ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = x0 + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001fd020; }
    c->x[8] = x8; return;
L_70001fd020:;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x0 + 96; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)c->x[2]); }
    { uint64_t ea = x0 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x44ull; ST32(ea, 0u); }
    { uint64_t ea = x0 + 0x78ull; ST64(ea, c->x[1]); }
    { uint64_t ea = x0 + 104; ST32(ea, (uint32_t)x8); ST32(ea + 4, 0u); }
    x30 = 0x70001fd054ull; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    x0 = (uint64_t)(x19 + 0x98ull);
    c->v[11] = 0u;
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0xb10ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[9] = LD32(ea); }
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    fp_op_s(c, FOP_MIN, 0, 0, 1);
    c->v[1] = 0x40400000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    c->v[10] = 0x3f000000ull;
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    { uint64_t ea = x19 + 0x74ull; ST32(ea, VS32(0)); }
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + 0x70ull; ST32(ea, 0u); }
    x30 = 0x70001fd0bcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x108ull);
    x30 = 0x70001fd0d4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x178ull);
    x30 = 0x70001fd0ecull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x1e8ull);
    x30 = 0x70001fd104ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x258ull);
    x30 = 0x70001fd11cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x2c8ull);
    x30 = 0x70001fd134ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x338ull);
    x30 = 0x70001fd14cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x3a8ull);
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70001f03f0(c);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001fd174ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001fd178ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001fd17cull);
}
