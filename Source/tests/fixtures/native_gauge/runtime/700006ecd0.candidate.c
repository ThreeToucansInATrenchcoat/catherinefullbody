void f_700006ecd0(Cpu *c) {
    FN_ENTER(0x700006ecd0ull);
    catherine_native_gauge_begin(c,c->x[0]);
    // Keep the authored gauge animation, bounce and completion events on the same clock.
    const unsigned gauge_tick = !catherine_high_refresh_active() ||
        (LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0xb0ull);
    { uint64_t ea = c->sp + 0x60ull; ST64(ea, VS64(10)); }
    { uint64_t ea = c->sp + 104; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 0x78ull; ST64(ea, c->x[23]); }
    { uint64_t ea = c->sp + 128; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 144; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 160; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0xa0ull);
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x700006ecfcull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700008bdb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[20] = (uint64_t)(0ull | x0);
    if (x0 == 0) { goto L_700006ed34; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700006ed14ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_700006ed30; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x658ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_700006ed20:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700006ed34; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_700006ed20; }
L_700006ed30:;
    c->x[20] = (uint64_t)(0ull | 0ull);
L_700006ed34:;
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700006fde4; }
    x9 = (uint64_t)(0x70007a1000ull);
    x9 = (uint64_t)(x9 + 0x148ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x700006ed58ull: goto L_700006ed58; case 0x700006ed8cull: goto L_700006ed8c; case 0x700006edb8ull: goto L_700006edb8; case 0x700006edfcull: goto L_700006edfc; case 0x700006f0c4ull: goto L_700006f0c4; case 0x700006f19cull: goto L_700006f19c; case 0x700006f264ull: goto L_700006f264; case 0x700006f304ull: goto L_700006f304; case 0x700006fb10ull: goto L_700006fb10; case 0x700006fe28ull: goto L_700006fe28; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700006ed58:;
    { uint64_t ea = x19 + 0x178ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006ed84; }
    x30 = 0x700006ed64ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x30 = 0x700006ed6cull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006f4c8; }
    x0 = (uint64_t)(0x70009f5000ull);
    x0 = (uint64_t)(x0 + 0x2d8ull);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006ed80ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000063ea0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x158ull; ST64(ea, x0); }
L_700006ed84:;
    x8 = (uint32_t)(0u | 0x1ull);
    goto L_700006fde0;
L_700006ed8c:;
    { uint64_t ea = x19 + 0x178ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006f330; }
    { uint64_t ea = x19 + 0x158ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006eda4; }
    x30 = 0x700006eda0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000063eb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700006fde4; }
L_700006eda4:;
    { uint64_t ea = x19 + 0x160ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006f330; }
    x30 = 0x700006edb0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000063eb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 != 0) { goto L_700006f330; }
    goto L_700006fde4;
L_700006edb8:;
    x30 = 0x700006edbcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x30 = 0x700006edc4ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006f338; }
    x0 = (uint64_t)(0x70009f5000ull);
    x0 = (uint64_t)(x0 + 0x2d8ull);
    x1 = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700006ede0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089880(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x58ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x178ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x60ull; ST64(ea, x0); }
    if ((uint32_t)x8 != 0) { goto L_700006f398; }
    goto L_700006f378;
L_700006edfc:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x5b9ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) == 0) { goto L_700006fde4; }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700006ee18; }
    { uint64_t ea = x8 + 0x5b9ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) == 0) { goto L_700006fde4; }
L_700006ee18:;
    x30 = 0x700006ee1cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x30 = 0x700006ee24ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006ee40; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xa5cull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700006ee38ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000089020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700006ee40ull; c->x[0] = x0; c->x[30] = x30; f_70000860a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006ee40:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700006ee54ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000088220(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, 0ull); }
    c->x[21] = (uint64_t)(x8 + 0x10ull);
    x1 = (uint64_t)(c->sp + 0x20ull);
    { uint64_t ea = c->sp + 32; ST64(ea, c->x[21]); ST64(ea + 8, 0ull); }
    x30 = 0x700006ee74ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000089110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006eea0; }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700006ee8cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000088220(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(c->sp + 0x20ull);
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, 0ull); }
    { uint64_t ea = c->sp + 32; ST64(ea, c->x[21]); ST64(ea + 8, 0ull); }
    x30 = 0x700006eea0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006eea0:;
    x8 = (uint64_t)(0ull | 0xfffdfffdfffdfffdull);
    x8 = (uint64_t)((x8 & 0xffffffff0000ffffull) | 0xff7f0000ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0xff7f000000000000ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(0ull | 0xfffdfffdfffdfffdull);
    x8 = (uint64_t)((x8 & 0xffffffff0000ffffull) | 0xff7f0000ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x7f7f000000000000ull);
    { uint64_t ea = c->sp + 0x28ull; ST64(ea, x8); }
    x8 = (uint64_t)(0ull | 0xfffdfffdfffdfffdull);
    x8 = (uint64_t)((x8 & 0xffffffff0000ffffull) | 0x7f7f0000ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x7f7f000000000000ull);
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(c->sp + 0x20ull);
    x30 = 0x700006eee0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002e6510(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700006ef08; }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(c->sp + 0x20ull);
    x30 = 0x700006eef4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002e6510(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006ef08; }
    c->v[0] = 0u;
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006ef08ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70000881d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006ef08:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006efd4; }
    { uint64_t ea = x19 + 0xfull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    x8 = (uint32_t)(0u | 0x3ull);
    c->x[22] = (uint32_t)((fc_sub32(&F, CC_NE)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x8 + 1));
    x30 = 0x700006ef28ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x3f800000ull;
    c->v[9] = 0x3f000000ull;
    c->v[1] = 0u;
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(9) : VS32(8);
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 3, VREG(vu64, 1) | VREG(vu64, 1));
    c->x[23] = (uint64_t)(c->x[21] + 0x660ull);
    x0 = (uint64_t)(0ull | c->x[23]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006ef58ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint64_t)(0ull | c->x[23]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006ef68ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000087f90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[21] + 0x7a0ull);
    x30 = 0x700006ef70ull; c->x[0] = x0; c->x[30] = x30; f_7000086800(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    if (c->x[21] == 0) { goto L_700006efbc; }
    x30 = 0x700006ef7cull; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0u;
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(9) : VS32(8);
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[22] = (uint64_t)(c->x[21] + 0x660ull);
    x0 = (uint64_t)(0ull | c->x[22]);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    VW(vu64, 1, 3, VREG(vu64, 1) | VREG(vu64, 1));
    x30 = 0x700006efa4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint64_t)(0ull | c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006efb4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000087f90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[21] + 0x7a0ull);
    x30 = 0x700006efbcull; c->x[0] = x0; c->x[30] = x30; f_7000086800(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006efbc:;
    { uint64_t ea = x19 + 0xfull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006efd4; }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006efd4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70000891d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006efd4:;
    x9 = (uint64_t)(0x700078b000ull);
    { uint64_t ea = x9 + 0x320ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(0x7000cc9000ull);
    x9 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x30ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x9 + 0x1a0ull; c->v[0] = LD128(ea); }
    x9 = (uint64_t)(0x7000782000ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x9 + 0x2f0ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(c->sp + 0x20ull);
    x1 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x50ull; ST128(ea, c->v[0]); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x650ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(c->sp + 0x0ull);
    x0 = (uint64_t)(x8 + 0x10ull);
    x30 = 0x700006f02cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xa8ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xa0ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x4cull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0xe8ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xe0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa20ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    c->v[1] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8 + 0xf98ull; c->v[1] = LD32(ea); }
    x8 = (uint32_t)(0x44960000ull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0xf0ull; ST32(ea, VS32(0)); }
    x30 = 0x700006f08cull; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x30 = 0x700006f094ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006f4f8; }
    x30 = 0x700006f09cull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0xdull);
    x30 = 0x700006f0a4ull; c->x[1] = x1; c->x[30] = x30; f_700009ac00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x28ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006f544; }
    x8 = (uint32_t)(0x7d1ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f0c4:;
    x30 = 0x700006f0c8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700006fde4; }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x8 = (uint64_t)(0x700079f000ull);
    x8 = (uint64_t)(x8 + 0x930ull);
    c->x[11] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)c->x[11] << 2); c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0x8000ull);
    c->x[10] = (uint32_t)((c->x[10] & 0xffffffff0000ffffull) | 0xc4090000ull);
    { uint64_t ea = x19 + 0x80ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x19 + 0xc0ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x19 + 0x88ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0xc4ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x84ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0xc8ull; ST32(ea, (uint32_t)x9); }
    x30 = 0x700006f128ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x30 = 0x700006f130ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006f4ac; }
    x1 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x1 + 0x408ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x30 = 0x700006f144ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x9 = (uint64_t)(0ull | 0x3f8000003f800000ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    x1 = (uint64_t)(c->sp + 0x20ull);
    { uint64_t ea = c->sp + 32; ST64(ea, x8); ST64(ea + 8, x9); }
    x8 = (uint64_t)(0x3f800000ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x4120000000000000ull);
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, x8); }
    x30 = 0x700006f170ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000089110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700006f174ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x3ull);
    x30 = 0x700006f17cull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700006f188; }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006f588; }
L_700006f188:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006f194ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000088060(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700006f25c; }
    goto L_700006fde4;
L_700006f19c:;
    // Exit tween. Reuse the current pose between authored steps.
    if (!gauge_tick) goto L_700006fde4;
    x30 = 0x700006f1a0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700006fde4; }
    catherine_native_gauge_curve(c,x19);
    { uint64_t ea = x19 + 60; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000719000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = x8 + 0xf70ull; c->v[8] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x30 = 0x700006f1e0ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c8020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    fp_op_s(c, FOP_MUL, 8, 0, 8);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700006f1ecull; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x3f800000ull;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x3f4ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x8 + 0x8bcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    fp_op_s(c, FOP_MUL, 3, 0, 9);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    fp_op_s(c, FOP_SUB, 10, 1, 3);
    c->x[21] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700006f220ull; c->x[8] = x8; c->x[30] = x30; f_70005c8020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700079f000ull);
    x8 = (uint64_t)(x8 + 0x930ull);
    fp_op_s(c, FOP_MUL, 3, 0, 9);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)c->x[21] << 2); c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x88ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xc8ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 3, 1);
    { uint64_t ea = x19 + 128; ST32(ea, VS32(10)); ST32(ea + 4, VS32(0)); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    { uint64_t ea = x19 + 192; ST32(ea, VS32(10)); ST32(ea + 4, VS32(0)); }
    { uint64_t ea = x19 + 0x3cull; ST32(ea, (uint32_t)x8); }
    if (fc_sub32(&F, CC_LT)) { goto L_700006fde4; }
L_700006f25c:;
    x8 = (uint32_t)(0u | 0x7ull);
    goto L_700006fde0;
L_700006f264:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006f27c; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700006f278ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; ST64(ea, 0ull); }
L_700006f27c:;
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006f294; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700006f290ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; ST64(ea, 0ull); }
L_700006f294:;
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x10ull; ST8(ea, 0u); }
    x30 = 0x700006f2a4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x100ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x104ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x108ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 0x10cull; c->v[3] = LD32(ea); }
    x30 = 0x700006f2b8ull; c->x[30] = x30; f_7000082940(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700006f2c4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x118ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x11cull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x120ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 0x124ull; c->v[3] = LD32(ea); }
    x30 = 0x700006f2d8ull; c->x[30] = x30; f_7000082970(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700006f2e4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(x19 + 0x130ull);
    x30 = 0x700006f2ecull; c->x[1] = x1; c->x[30] = x30; f_7000082ad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700006f2f8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700006f2fcull; c->x[30] = x30; f_7000082a60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x8ull);
    goto L_700006fde0;
L_700006f304:;
    { uint64_t ea = x19 + 0xeull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006f324; }
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006f324; }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006f324; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006fde4; }
L_700006f324:;
    { uint64_t ea = x19 + 0x178ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xeull; ST8(ea, 0u); }
    if ((uint32_t)x8 == 0) { goto L_700006f494; }
L_700006f330:;
    x8 = (uint32_t)(0u | 0x2ull);
    goto L_700006fde0;
L_700006f338:;
    c->x[21] = (uint64_t)(0x70009f5000ull);
    c->x[21] = (uint64_t)(c->x[21] + 0x2c7ull);
    x0 = (uint64_t)(c->x[21] + 0x24ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700006f354ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089880(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; ST64(ea, x0); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700006f36cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089880(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x178ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x60ull; ST64(ea, x0); }
    if ((uint32_t)x8 != 0) { goto L_700006f398; }
L_700006f378:;
    { uint64_t ea = x19 + 0x158ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006f388; }
    x30 = 0x700006f384ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000063ed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x158ull; ST64(ea, 0ull); }
L_700006f388:;
    { uint64_t ea = x19 + 0x160ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006f398; }
    x30 = 0x700006f394ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000063ed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x160ull; ST64(ea, 0ull); }
L_700006f398:;
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x20ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x30ull; ST32(ea, 0u); }
    x30 = 0x700006f3acull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700006f3b0ull; c->x[30] = x30; f_7000082d60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 8; uint64_t a = LD64(ea), b = LD64(ea + 8); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 256; ST64(ea, x8); ST64(ea + 8, x9); }
    x30 = 0x700006f3c4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700006f3c8ull; c->x[30] = x30; f_7000082d70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 8; uint64_t a = LD64(ea), b = LD64(ea + 8); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 280; ST64(ea, x8); ST64(ea + 8, x9); }
    x30 = 0x700006f3dcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700006f3e0ull; c->x[30] = x30; f_7000082d50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x1 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 320; ST64(ea, x8); ST64(ea + 8, x9); }
    { uint64_t ea = c->x[20] + 0x378ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x150ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700006f3fcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x3f000000ull;
    c->v[8] = 0x3f800000ull;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 3, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700006f414ull; c->x[30] = x30; f_7000082940(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700006f420ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[0] = LD32(ea); }
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 3, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700006f438ull; c->x[8] = x8; c->x[30] = x30; f_7000082970(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0xfa13ull);
    x9 = (uint64_t)((x9 & 0xffffffff0000ffffull) | 0x3e0f0000ull);
    x9 = (uint64_t)((x9 & 0xffff0000ffffffffull) | 0x1dcc00000000ull);
    x9 = (uint64_t)((x9 & 0xffffffffffffull) | 0xbdf6000000000000ull);
    x1 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, x9); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    x8 = (uint32_t)(0x9539ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f7b0000ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 0x38ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700006f474ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(c->sp + 0x20ull);
    x30 = 0x700006f47cull; c->x[1] = x1; c->x[30] = x30; f_7000082ad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700006f488ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008bdd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700006f48cull; c->x[30] = x30; f_7000082a60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x3ull);
    goto L_700006fde0;
L_700006f494:;
    { uint64_t ea = x19 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x4ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_LS)) { goto L_700006fdf4; }
    goto L_700006fe1c;
L_700006f4ac:;
    // Needle motion, bounce and display hold. Reuse the current pose between authored steps.
    if (!gauge_tick) goto L_700006fde4;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006f520; }
    { uint64_t ea = x19 + 0x4cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_700006f9e8; }
    goto L_700006fa30;
L_700006f4c8:;
    c->x[21] = (uint64_t)(0x70009f5000ull);
    c->x[21] = (uint64_t)(c->x[21] + 0x2c7ull);
    x0 = (uint64_t)(c->x[21] + 0x24ull);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006f4dcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000063ea0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x158ull; ST64(ea, x0); }
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006f4ecull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000063ea0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x160ull; ST64(ea, x0); }
    x8 = (uint32_t)(0u | 0x1ull);
    goto L_700006fde0;
L_700006f4f8:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006f564; }
    { uint64_t ea = x19 + 0xfull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006f998; }
    x8 = (uint32_t)(0x7d7ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f520:;
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LE)) { goto L_700006f5d0; }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x19 + 0x28ull; c->v[1] = LD32(ea); }
    goto L_700006f5d8;
L_700006f544:;
    (void)(fsub32(&F, (uint32_t)x0, 0x32ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006f978; }
    x8 = (uint32_t)(0x7d2ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f564:;
    { uint64_t ea = x19 + 76; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_GE)) { goto L_700006f9b0; }
    x8 = (uint32_t)(0xbc3ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f588:;
    { uint64_t ea = x19 + 0x34ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_700006f188; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006f5a0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000089540(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41700000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700006f188; }
    { uint64_t ea = x19 + 0x34ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x700006f5b4ull; c->x[0] = x0; c->x[30] = x30; f_7000277ff0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006f5c8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000088060(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700006f25c; }
    goto L_700006fde4;
L_700006f5d0:;
    { uint64_t ea = x19 + 0x20ull; c->v[0] = LD32(ea); }
    c->v[1] = 0x3f400000ull;
L_700006f5d8:;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    { uint64_t ea = x19 + 0x20ull; ST32(ea, VS32(0)); }
    if (fc_sub32(&F, CC_LE)) { goto L_700006f600; }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = x19 + 0x2cull; c->v[2] = LD32(ea); }
    goto L_700006f608;
L_700006f600:;
    { uint64_t ea = x19 + 0x24ull; c->v[1] = LD32(ea); }
    c->v[2] = 0x3f400000ull;
L_700006f608:;
    catherine_native_gauge_needle_begin(c,x19,(uint32_t)x8);
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x64ull; c->v[8] = LD32(ea); }
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    fp_op_s(c, FOP_SUB, 2, 8, 0);
    { uint64_t ea = x19 + 0x24ull; ST32(ea, VS32(1)); }
    VW(vu32, 1, 1, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    x9 = (uint32_t)(0xaaa1ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    c->v[7] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), vsplat_s(VREG(vf32, 2), 0, 1), (vf32){});
    c->v[1] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    VW(vu64, 1, 1, VREG(vu64, 0) & VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 1) | 0x3f0000003f000000ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 2, SHUF(VREG(vu32, 2), VREG(vu32, 2), 0, 0, 0, 0));
    VW(vu32, 1, 0, vtoint_s(c, VREG(vf32, 0), 3, 0, 0));
    VW(vu64, 1, 7, VREG(vu64, 0) & VREG(vu64, 7));
    VW(vf32, 1, 1, vfromint_s(c, VREG(vu32, 0), 0, 0));
    c->x[10] = (uint64_t)(0x7000cc9000ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x650ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(c->sp + 0x20ull);
    x1 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 1), (vf32){});
    x8 = (uint64_t)(c->sp + 0x0ull);
    x0 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x9);
    x9 = (uint32_t)(0xffdfull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x9);
    x9 = (uint32_t)(0xc1a0ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3f7f0000ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    c->v[5] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    VW(vu32, 1, 7, VREG(vu32, 7) + VREG(vu32, 6));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 16), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu64, 1, 3, VREG(vu64, 0) & VREG(vu64, 6));
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    c->v[16] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 4), (vf32){});
    VW(vu32, 1, 3, (vu32)(VREG(vs32, 3) == 0));
    VW(vu64, 1, 5, VREG(vu64, 7) & VREG(vu64, 6));
    VW(vu64, 1, 0, VREG(vu64, 0) & VREG(vu64, 16));
    VW(vu32, 1, 4, (vu32)(VREG(vs32, 5) == 0));
    VW(vu64, 1, 3, (VREG(vu64, 3) & VREG(vu64, 1)) | (~VREG(vu64, 3) & VREG(vu64, 2)));
    VW(vu32, 1, 0, (vu32)(VREG(vs32, 0) == 0));
    VW(vu64, 1, 7, VREG(vu64, 7) & VREG(vu64, 16));
    VW(vu32, 1, 7, (vu32)(VREG(vs32, 7) == 0));
    VW(vu32, 1, 6, VREG(vu32, 3) ^ 0x80000000u);
    VW(vu64, 1, 4, (VREG(vu64, 4) & VREG(vu64, 1)) | (~VREG(vu64, 4) & VREG(vu64, 2)));
    VW(vu32, 1, 1, VREG(vu32, 4) ^ 0x80000000u);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x9);
    x9 = (uint32_t)(0xaa3eull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3d320000ull);
    VW(vu64, 1, 0, (VREG(vu64, 0) & VREG(vu64, 3)) | (~VREG(vu64, 0) & VREG(vu64, 6)));
    c->v[6] = 0u;
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x9);
    x9 = (uint64_t)(0x7000783000ull);
    VW(vu64, 1, 7, (VREG(vu64, 7) & VREG(vu64, 4)) | (~VREG(vu64, 7) & VREG(vu64, 1)));
    VW(vu32, 1, 2, VREG(vu32, 0) ^ 0x80000000u);
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[6])[0];
    VW(vu8, 1, 1, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[7])[1] = ((sa32 *)&c->v[6])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[1])[1] = ((sa32 *)&c->v[6])[0];
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[6])[0];
    { uint64_t ea = x9 + 0x940ull; c->v[6] = LD128(ea); }
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    c->v[1] = 0x0ull;
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[2])[0];
    x9 = (uint64_t)(0x700078a000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 7), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 7), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 7), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 5), VREG(vf32, 1), (vf32){});
    { uint64_t ea = x9 + 0xbd0ull; c->v[5] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    x9 = (uint64_t)(0x700078b000ull);
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    { uint64_t ea = x9 + 0x320ull; c->v[3] = LD128(ea); }
    x9 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x9 + 0x1a0ull; c->v[5] = LD128(ea); }
    x9 = (uint64_t)(0x700078a000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 4), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 3), vsplat_s(VREG(vf32, 2), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 5), vsplat_s(VREG(vf32, 4), 1, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 5), vsplat_s(VREG(vf32, 2), 1, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 5), vsplat_s(VREG(vf32, 0), 1, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 6), VREG(vf32, 1), (vf32){});
    { uint64_t ea = x9 + 0xbe0ull; c->v[6] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 7, VREG(vf32, 16), VREG(vf32, 7), (vf32){});
    x9 = (uint64_t)(c->x[10] + 0x10ull);
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 5), VREG(vf32, 3), (vf32){});
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x9); }
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 6), vsplat_s(VREG(vf32, 2), 2, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 6), vsplat_s(VREG(vf32, 0), 2, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 6), vsplat_s(VREG(vf32, 4), 2, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 4), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    { uint64_t ea = c->sp + 48; ST128(ea, c->v[1]); ST128(ea + 16, c->v[2]); }
    { uint64_t ea = c->sp + 0x50ull; ST128(ea, c->v[0]); }
    x30 = 0x700006f84cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xa8ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xa0ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xe8ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xe0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x4cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x9 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0xa20ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    { uint64_t ea = x19 + 0x14ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_EQ)) { goto L_700006f8f0; }
    { uint64_t ea = x19 + 0x1cull; c->v[2] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(2), VSF32(1));
    if (fc_nz(&F, CC_EQ)) { goto L_700006f8dc; }
    c->x[10] = (uint32_t)((fc_nz(&F, CC_PL)) ? 0u : (uint32_t)(0u + 1));
    x9 = (uint64_t)(0x700079f000ull);
    x9 = (uint64_t)(x9 + 0xab8ull);
    c->x[11] = (uint64_t)(0x700079f000ull);
    c->x[11] = (uint64_t)(c->x[11] + 0x9f8ull);
    { uint64_t ea = x19 + 24; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    c->x[10] = (uint64_t)(ROR64(c->x[10], 62) & 0xfffffffffffffffcull);
    { uint64_t ea = x9 + c->x[10]; c->v[2] = LD32(ea); }
    { uint64_t ea = c->x[11] + c->x[10]; c->v[3] = LD32(ea); }
    { uint64_t ea = x19 + 40; ST32(ea, VS32(2)); ST32(ea + 4, VS32(3)); }
    VW(vu64, 1, 2, VREG(vu64, 1) | VREG(vu64, 1));
    c->x[12] = (uint64_t)(0ull | 0x400000004ull);
    x9 = (uint32_t)(0xaull);
    { uint64_t ea = x19 + 68; ST64(ea, c->x[12]); }
    { uint64_t ea = x19 + 0x30ull; ST32(ea, (uint32_t)x9); }
L_700006f8dc:;
    fp_op_s(c, FOP_SUB, 1, 2, 0);
    c->v[2] = 0x3e800000ull;
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x14ull; ST32(ea, VS32(0)); }
L_700006f8f0:;
    catherine_native_gauge_capture_normal(c,x19,VS32(0));
    { uint64_t ea = x19 + 0x30ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    if ((uint32_t)x9 == 0) { goto L_700006f934; }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); c->x[11] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[10], (uint32_t)((uint32_t)c->x[11])));
    if (fc_sub32(&F, CC_GT)) { goto L_700006f934; }
    c->x[10] = (uint32_t)(0xaull);
    c->x[10] = (uint64_t)(c->x[10] - x9);
    c->x[11] = (uint64_t)(0x70007a1000ull);
    c->x[11] = (uint64_t)(c->x[11] + 0x170ull);
    { uint64_t ea = c->x[11] + (c->x[10] << 2); c->v[1] = LD32(ea); }
    catherine_native_gauge_capture_impulse(c,x19,VS32(1));
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x9, 0x1ull));
    { uint64_t ea = x19 + 0x30ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_NE)) { goto L_700006f934; }
    { uint64_t ea = x19 + 0x1cull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x14ull; ST32(ea, (uint32_t)x9); }
L_700006f934:;
    c->v[1] = 0xbf000000ull;
    x9 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x9 + 0xf98ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0x24ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(1), 0);
    { uint64_t ea = x19 + 0xf0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LE)) { goto L_700006f9dc; }
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0x724ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LE)) { goto L_700006f9c8; }
    x9 = (uint32_t)(0xfdbull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3ec90000ull);
    goto L_700006f9d8;
L_700006f978:;
    (void)(fsub32(&F, (uint32_t)x0, 0x46ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fac0; }
    x8 = (uint32_t)(0x7d5ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f998:;
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f9b0:;
    x8 = (uint32_t)(0xbc4ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fad4; }
    goto L_700006fadc;
L_700006f9c8:;
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_PL)) { goto L_700006f9dc; }
    x9 = (uint32_t)(0xfdbull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0xbec90000ull);
L_700006f9d8:;
    { uint64_t ea = x19 + 0xf0ull; ST32(ea, (uint32_t)x9); }
L_700006f9dc:;
    catherine_native_gauge_needle_commit(c,x19);
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_NE)) { goto L_700006fa30; }
L_700006f9e8:;
    { uint64_t ea = x19 + 60; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    { uint64_t ea = x19 + 0x3cull; ST32(ea, (uint32_t)x8); }
    if (fc_sub32(&F, CC_LT)) { goto L_700006fa38; }
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006fa38; }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006fa40; }
    x8 = (uint64_t)(0ull | 0xc00000000ull);
    { uint64_t ea = x19 + 60; ST64(ea, x8); }
    x30 = 0x700006fa18ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006fa28; }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)(ROR32((uint32_t)x8, 31) & 0xfffffffeull);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
L_700006fa28:;
    x8 = (uint32_t)(0u | 0x6ull);
    goto L_700006fa34;
L_700006fa30:;
    x8 = (uint32_t)(0u | 0x3ull);
L_700006fa34:;
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
L_700006fa38:;
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006fde4; }
L_700006fa40:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006fa4cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000088060(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006fde4; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0u;
    VW(vu64, 1, 3, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[22] = (uint64_t)(c->x[21] + 0x660ull);
    x0 = (uint64_t)(0ull | c->x[22]);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006fa78ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint64_t)(0ull | c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fa88ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000087f90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[21] + 0x7a0ull);
    x30 = 0x700006fa90ull; c->x[0] = x0; c->x[30] = x30; f_7000086800(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006faa0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006fab4; }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fab4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006fab4:;
    { uint64_t ea = x19 + 0xdull; ST8(ea, 0u); }
    x8 = (uint32_t)(0u | 0x7ull);
    goto L_700006fde0;
L_700006fac0:;
    x8 = (uint32_t)(0x7d6ull);
    { uint64_t ea = x19 + 0x34ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_LE)) { goto L_700006fadc; }
L_700006fad4:;
    x8 = (uint32_t)(0u | 0xffull);
    goto L_700006fae4;
L_700006fadc:;
    if (((x8 >> 31) & 1) == 0) { goto L_700006fae8; }
    x8 = (uint32_t)(0u | 0u);
L_700006fae4:;
    { uint64_t ea = x19 + 0x50ull; ST32(ea, (uint32_t)x8); }
L_700006fae8:;
    { uint64_t ea = x19 + 0x4cull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0ull | 0xc00000000ull);
    { uint64_t ea = x19 + 60; ST64(ea, x8); }
    x30 = 0x700006faf8ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006fb08; }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)(ROR32((uint32_t)x8, 31) & 0xfffffffeull);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
L_700006fb08:;
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
L_700006fb10:;
    // Entrance tween. Reuse the current pose between authored steps.
    if (!gauge_tick) goto L_700006fde4;
    x30 = 0x700006fb14ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700006fde4; }
    x30 = 0x700006fb38ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x30 = 0x700006fb40ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006fbd4; }
    x30 = 0x700006fb48ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0xdull);
    x30 = 0x700006fb50ull; c->x[1] = x1; c->x[30] = x30; f_700009ac00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0xaull));
    if (fc_sub32(&F, CC_LT)) { goto L_700006fddc; }
    x30 = 0x700006fb5cull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0xdull);
    x30 = 0x700006fb64ull; c->x[1] = x1; c->x[30] = x30; f_700009ac00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x50ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700006fddc; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x30 = 0x700006fb74ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0xdull);
    x30 = 0x700006fb7cull; c->x[1] = x1; c->x[30] = x30; f_700009ac00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x6667ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x66660000ull);
    x8 = (uint64_t)(0ull + (uint64_t)((int64_t)(int32_t)(uint32_t)x0 * (int64_t)(int32_t)(uint32_t)x8));
    x9 = (uint64_t)(ROR64(x8, 63) & 0x1ull);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 63) & 1)) & 0xffffffffc0000000ull) | (ROR64(x8, 34) & 0x3fffffffull));
    x8 = (uint32_t)((uint32_t)x8 + (uint32_t)x9);
    c->x[22] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x30 = 0x700006fb9cull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[2] = 0x3f800000ull;
    c->v[0] = 0x3f000000ull;
    c->v[1] = 0u;
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(0) : VS32(2);
    VW(vu64, 1, 3, VREG(vu64, 1) | VREG(vu64, 1));
    c->x[23] = (uint64_t)(c->x[21] + 0x660ull);
    x0 = (uint64_t)(0ull | c->x[23]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fbc8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint64_t)(0ull | c->x[23]);
    goto L_700006fdcc;
L_700006fbd4:;
    catherine_native_gauge_curve(c,x19);
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006fbe8; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x65cull; c->v[0] = LD32(ea); }
    goto L_700006fc04;
L_700006fbe8:;
    { uint64_t ea = x19 + 60; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000719000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
L_700006fc04:;
    x30 = 0x700006fc08ull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 9, 0, 1);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    x30 = 0x700006fc1cull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x3f800000ull;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x8bcull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_SUB, 0, 8, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x8 + 0x8bcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    fp_op_s(c, FOP_ADD, 10, 0, 1);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[21] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700006fc50ull; c->x[8] = x8; c->x[30] = x30; f_70005c8020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf88ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700079f000ull);
    x8 = (uint64_t)(x8 + 0x930ull);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)c->x[21] << 2); c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); x8 = (uint64_t)(b); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    { uint64_t ea = x19 + 0x88ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0xc8ull; ST32(ea, (uint32_t)x9); }
    fp_op_s(c, FOP_ADD, 0, 2, 0);
    { uint64_t ea = x19 + 0x80ull; ST32(ea, VS32(10)); }
    { uint64_t ea = x19 + 0xc0ull; ST32(ea, VS32(10)); }
    { uint64_t ea = x19 + 0x84ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0xc4ull; ST32(ea, VS32(0)); }
    if (fc_sub32(&F, CC_NE)) { goto L_700006fcb4; }
    c->x[21] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = c->x[21] + 0x408ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x1 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x700006fca4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000089110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x700006fcb0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_700006fcb4:;
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x3cull; ST32(ea, (uint32_t)x8); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_LT)) { goto L_700006fde4; }
    x30 = 0x700006fcccull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x3ull);
    x30 = 0x700006fcd4ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700006fce8; }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700006fce8; }
    { uint64_t ea = x19 + 0x34ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x700006fce8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000277ff0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006fce8:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0u | 0x20ull);
    { uint64_t ea = x19 + 0x3cull; ST32(ea, 0u); }
    if ((uint32_t)x9 == 0) { goto L_700006fd08; }
    { uint64_t ea = x19 + 0xfull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)(0u | 0x40ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
L_700006fd08:;
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 68; ST64(ea, 0ull); }
    x30 = 0x700006fd14ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700006fd24; }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)(ROR32((uint32_t)x8, 31) & 0xfffffffeull);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
L_700006fd24:;
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006fddc; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x30 = 0x700006fd34ull; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700006fd3cull; c->x[1] = x1; c->x[30] = x30; f_700009ac00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x60ull));
    x8 = (uint32_t)(0u | 0x1ull);
    c->x[22] = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x8 + 1));
    x30 = 0x700006fd4cull; c->x[8] = x8; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[10] = 0x3f000000ull;
    c->v[9] = 0u;
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(10) : VS32(8);
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[23] = (uint64_t)(c->x[21] + 0x660ull);
    x0 = (uint64_t)(0ull | c->x[23]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fd7cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint64_t)(0ull | c->x[23]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fd8cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000087f90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[21] + 0x7a0ull);
    x30 = 0x700006fd94ull; c->x[0] = x0; c->x[30] = x30; f_7000086800(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x30 = 0x700006fd9cull; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(10) : VS32(8);
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[22] = (uint64_t)(c->x[21] + 0x660ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fdc4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x1 = (uint64_t)(0ull | c->x[22]);
L_700006fdcc:;
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700006fdd4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000087f90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[21] + 0x7a0ull);
    x30 = 0x700006fddcull; c->x[0] = x0; c->x[30] = x30; f_7000086800(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006fddc:;
    x8 = (uint32_t)(0x5ull);
L_700006fde0:;
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
L_700006fde4:;
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x4ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700006fe1c; }
L_700006fdf4:;
    x30 = 0x700006fdf8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 1) & 1) == 0) { goto L_700006fe1c; }
    x30 = 0x700006fe04ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700006fe1cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700007d9a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006fe1c:;
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700006fe24ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700006fe50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x1ull);
L_700006fe28:;
    { uint64_t ea = c->sp + 104; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0x60ull; c->v[10] = LD64(ea); }
    { uint64_t ea = c->sp + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 0x78ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0xb0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; return;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x700006fe48ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x700006fe4cull);
}
