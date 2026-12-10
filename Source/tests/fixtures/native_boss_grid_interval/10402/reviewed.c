void f_70001a2430(Cpu *c) {
    FN_ENTER(0x70001a2430ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21];
    c->sp = (uint64_t)(c->sp - 0x70ull);
    { uint64_t ea = c->sp + 64; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = c->sp + 80; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 96; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(c->sp + 0x60ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0xc88ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    x21 = (uint32_t)(0u | (uint32_t)c->x[1]);
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = c->sp + 0x8ull; ST64(ea, x8); }
    c->x[30] = 0x70001a247cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, 0x2ull));
    { uint64_t ea = c->sp + 0x18ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = c->sp + 0x10ull; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a24a8; }
    (void)(fsub32(&F, (uint32_t)x21, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a24b0; }
    if ((uint32_t)x21 != 0) { goto L_70001a24e4; }
    { uint64_t ea = x19 + 0x58ull; ST32(ea, 0u); }
    goto L_70001a24e4;
L_70001a24a8:;
    { uint64_t ea = x19 + 0x68ull; ST64(ea, 0ull); }
    goto L_70001a24e4;
L_70001a24b0:;
    { uint64_t ea = x19 + 0x50ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_70001a24fc; }
    c->x[30] = 0x70001a24c0ull; c->x[8] = x8; c->x[9] = x9; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u))
        c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x50ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x50ull; ST32(ea, VS32(0)); }
L_70001a24e4:;
    x0 = (uint32_t)(0u | 0u);
L_70001a24e8:;
    { uint64_t ea = c->sp + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = c->sp + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x70ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; return;
L_70001a24fc:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70001a24e4; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x874ull);
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x70001a24e8ull: goto L_70001a24e8; case 0x70001a2520ull: goto L_70001a2520; case 0x70001a2598ull: goto L_70001a2598; case 0x70001a25acull: goto L_70001a25ac; case 0x70001a2608ull: goto L_70001a2608; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_70001a2520:;
    { uint64_t ea = x19 + 64; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000cca000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = x19 + 0x48ull; c->v[2] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[3] = LD32(ea); }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x68ull; ST64(ea, 0ull); }
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 3, 0);
    c->v[4] = 0x0ull;
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[0])[0];
    c->v[0] = 0xbf000000ull;
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    { uint64_t ea = x19 + 0x58ull; ST64(ea, x8); }
    fp_op_s(c, FOP_ADD, 0, 2, 0);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[1])[0];
    fp_op_s(c, FOP_MUL, 0, 3, 0);
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = c->sp + 0x30ull; ST128(ea, c->v[4]); }
    { uint64_t ea = x19 + 0x64ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001a2598; }
    c->v[0] = 0u;
    c->x[1] = (uint32_t)(0x16ull);
    c->x[2] = (uint64_t)(c->sp + 0x20ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[30] = 0x70001a2594ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x68ull; ST64(ea, x0); }
L_70001a2598:;
    x21 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x21 + 96; ST32(ea, 0u); x21 = ea; }
    { uint64_t ea = x21 - 8; ST32(ea, (uint32_t)x8); }
    goto L_70001a25b0;
L_70001a25ac:;
    x21 = (uint64_t)(x19 + 0x60ull);
L_70001a25b0:;
    c->x[30] = 0x70001a25b4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u)) {
        uint32_t interval_framework_bits=LD32(0x70031cc1e8ull);
        uint32_t interval_abs_bits=interval_framework_bits&0x7fffffffu;
        if(interval_abs_bits<=0x3dcccccdu && (!(interval_framework_bits&0x80000000u)||!interval_abs_bits)) {
            if(!catherine_timing_tick()) goto L_catherine_1a2430_periodic_tail;
        } else c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,interval_framework_bits);
    }
    { uint64_t ea = x21 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LS)) { goto L_70001a25f0; }
L_catherine_1a2430_periodic_tail:;
    x21 = (uint64_t)(x19 + 0x64ull);
    { uint64_t ea = x21 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001a26e8; }
    goto L_70001a24e4;
L_70001a25f0:;
    { uint64_t ea = x19 + 0x5cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1eull));
    if (fc_sub32(&F, CC_LT)) { goto L_70001a2618; }
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x58ull; ST32(ea, (uint32_t)x8); }
    goto L_70001a24e4;
L_70001a2608:;
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x58ull; ST32(ea, (uint32_t)x8); }
    x0 = (uint32_t)(0u | 0x1ull);
    goto L_70001a24e8;
L_70001a2618:;
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x21 = (uint64_t)(x19 + 0x38ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint64_t)(0ull | x21);
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, (uint32_t)x8); }
    c->x[30] = 0x70001a2634ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; f_700019d890(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    { uint64_t ea = c->sp + 0x18ull; ST32(ea, (uint32_t)x0); }
    if (fc_add32(&F, CC_EQ)) { goto L_70001a2658; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x19 + 0x54ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x7d8ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x48ull; ST32(ea, (uint32_t)x0); }
    x0 = (uint64_t)(0ull | x21);
    c->x[30] = 0x70001a2658ull; c->x[0] = x0; c->x[8] = x8; f_700019d9e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001a2658:;
    x21 = (uint64_t)(0ull | x19);
    { uint64_t ea = x21 + 100; uint64_t v = LD8(ea); x21 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x21 - 8; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x21 - 8; ST32(ea, (uint32_t)x9); }
    x9 = (uint32_t)(0xcccdull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3dcc0000ull);
    { uint64_t ea = x21 - 4; ST32(ea, (uint32_t)x9); }
    if ((uint32_t)x8 == 0) { goto L_70001a24e4; }
    { uint64_t ea = x19 + 0x48ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 64; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    x8 = (uint64_t)(0x7000cca000ull);
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    c->v[3] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 2, 2, 3);
    { uint64_t ea = x8 + 0x0ull; c->v[3] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 0, 3, 0);
    c->v[4] = 0x0ull;
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x8 + 0xc50ull; c->v[3] = LD32(ea); }
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[2])[0];
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = c->sp + 0x30ull; ST128(ea, c->v[4]); }
    { uint64_t ea = x19 + 0x68ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    c->v[4] = 0u;
    c->x[2] = (uint64_t)(0ull | 0ull);
    c->x[30] = 0x70001a26e0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; f_7000198880(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x21 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001a24e4; }
L_70001a26e8:;
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a26f4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) == 0) { goto L_70001a2714; }
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a2708ull; c->x[0] = x0; c->x[8] = x8; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    c->x[1] = (uint64_t)(c->sp + 0x8ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a2714ull; f_7000138630(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001a2714:;
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a2720ull; c->x[0] = x0; c->x[8] = x8; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 64; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x19 = (uint64_t)(v); }
    x20 = (uint64_t)(0ull | x0);
    c->x[30] = 0x70001a2730ull; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; f_7000138860(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001a24e4; }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a24e4; }
    { uint64_t ea = c->sp + 0x14ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x21 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a24e4; }
    { uint64_t ea = c->sp + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x19, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a24e4; }
    { uint64_t ea = x20 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) != 0) { goto L_70001a27b8; }
    { uint64_t ea = x20 + 240; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); x8 = (uint64_t)(b); }
    c->x[1] = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = x20 + 0xf8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)((uint32_t)x8 - 0x1ull);
    c->x[30] = 0x70001a2778ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700019cdb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 != 0) { goto L_70001a24e4; }
    { uint64_t ea = x20 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 1) & 1) == 0) { goto L_70001a2794; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x120ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; c->x[30] = 0x70001a2794ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001a2794:;
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; c->x[30] = 0x70001a27a4ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0x1dull);
    c->x[2] = (uint32_t)(0xffffffffull);
    goto L_70001a27e0;
L_70001a27b8:;
    { uint64_t ea = x20 + 0x193ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) == 0) { goto L_70001a24e4; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; c->x[30] = 0x70001a27d0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0xffffffffull);
    c->x[1] = (uint32_t)(0u | 0x18ull);
L_70001a27e0:;
    x0 = (uint64_t)(0ull | x20);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->pc = x8; c->x[30] = 0x70001a27ecull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    goto L_70001a24e4;
}
