void f_700018c190(Cpu *c) {
    FN_ENTER(0x700018c190ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0x140ull);
    { uint64_t ea = c->sp + 0xf0ull; ST64(ea, VS64(10)); }
    { uint64_t ea = c->sp + 248; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 0x108ull; ST64(ea, c->x[28]); }
    { uint64_t ea = c->sp + 272; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 288; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 304; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x130ull);
    c->x[21] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[21] + 0x80ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0xc88ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x3ull));
    { uint64_t ea = c->x[29] - 96; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = c->x[29] - 120; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_700018c2a8; }
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018c2d8; }
    if ((uint32_t)c->x[1] != 0) { goto L_700018c2b4; }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffffdull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018c214ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c238ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c254ull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x538ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x530ull; ST64(ea, 0ull); }
    x30 = 0x700018c268ull; c->x[0] = x0; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x30 = 0x700018c27cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x20); }
    x0 = (uint64_t)(x19 + 0x4c0ull);
    x8 = (uint32_t)((uint32_t)x8 + 0x4ull);
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xaull);
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700018c2a4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018c2b4;
L_700018c2a8:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x2ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c2b4:;
    { uint64_t ea = c->sp + 248; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0xf0ull; c->v[10] = LD64(ea); }
    { uint64_t ea = c->sp + 304; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 288; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 0x108ull; uint64_t v = LD64(ea); c->x[28] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 272; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x140ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; return;
L_700018c2d8:;
    { uint64_t ea = x19 + 0x510ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x6ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700018c2b4; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x3dcull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x700018c2f8ull: goto L_700018c2f8; case 0x700018c320ull: goto L_700018c320; case 0x700018c49cull: goto L_700018c49c; case 0x700018c4b8ull: goto L_700018c4b8; case 0x700018c610ull: goto L_700018c610; case 0x700018c750ull: goto L_700018c750; case 0x700018cd30ull: goto L_700018cd30; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700018c2f8:;
    x8 = (uint64_t)(0x1ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x3f80000000000000ull);
    { uint64_t ea = x19 + 0x510ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x540ull; ST64(ea, 0ull); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4c0ull);
    x20 = (uint64_t)(x19 + 0x514ull);
    c->pc = x8; x30 = 0x700018c31cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018c324;
L_700018c320:;
    x20 = (uint64_t)(x19 + 0x514ull);
L_700018c324:;
    x30 = 0x700018c328ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x20 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x20 + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_GT)) { goto L_700018c2b4; }
    c->v[0] = 0x40800000ull;
    c->v[1] = 0u;
    x8 = (uint32_t)(0u | 0x2ull);
    c->x[1] = (uint64_t)(x19 + 0x518ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    c->x[22] = (uint32_t)(0u | 0x1ull);
    x30 = 0x700018c37cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700018c398ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x920ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018d0f0; }
L_700018c3a8:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c3b4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0xc98ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 112; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x0ull; c->v[3] = LD32(ea); }
    { uint64_t ea = c->x[29] - 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    c->v[0] = 0x0ull;
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    { uint64_t ea = c->x[29] - 104; ST32(ea, (uint32_t)x8); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 104; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[2])[0];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    x20 = (uint64_t)(x19 + 0x158ull);
    c->x[21] = (uint32_t)(0x5ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    { uint64_t ea = c->x[29] - 80; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[29] - 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0x9d0ull);
    { uint64_t ea = x19 + 0x310ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, c->x[10]); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x9 + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, (uint32_t)c->x[22]); }
    { uint64_t ea = x19 + 496; ST64(ea, x9); ST64(ea + 8, c->x[10]); }
    c->x[10] = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018c480ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c49cull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018c49c:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c4a8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018c2b4; }
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    goto L_700018c2b4;
L_700018c4b8:;
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700018c4dcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    c->x[1] = (uint64_t)(x19 + 0x518ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c4fcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x928ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018d134; }
L_700018c50c:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c518ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0xc98ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 112; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x0ull; c->v[3] = LD32(ea); }
    { uint64_t ea = c->x[29] - 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    c->v[0] = 0x0ull;
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    { uint64_t ea = c->x[29] - 104; ST32(ea, (uint32_t)x8); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 104; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[2])[0];
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 80; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[29] - 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0xa50ull);
    { uint64_t ea = x19 + 0x310ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x218ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x210ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x28ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x238ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x20ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x230ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x48ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x258ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x40ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x250ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x278ull; ST64(ea, c->x[11]); }
    { uint64_t ea = x19 + 0x270ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x298ull; ST64(ea, c->x[11]); }
    { uint64_t ea = x19 + 0x290ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x2b8ull; ST64(ea, c->x[11]); }
    { uint64_t ea = x19 + 0x2b0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x2d8ull; ST64(ea, c->x[11]); }
    { uint64_t ea = x19 + 0x2d0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 224; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); x9 = (uint64_t)(b); }
    c->x[11] = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)c->x[11]); }
    { uint64_t ea = x19 + 0x2f0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x19 + 0x2f8ull; ST64(ea, x9); }
    x9 = (uint32_t)(0xdull);
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700018c610:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c61cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xa38ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_HI)) { goto L_700018ce84; }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c638ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18dull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_700018ce38; }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c64cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x8 + 0x4ull);
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_GE)) ? (uint32_t)x9 : (uint32_t)(~0u));
    { uint64_t ea = c->x[29] - 104; ST32(ea, (uint32_t)x9); }
    if ((uint32_t)x9 == 0) { goto L_700018c6bc; }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_700018c6bc; }
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3faa0000ull);
    { uint64_t ea = x19 + 0x538ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0xb20ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c6bcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018c6bc:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c6c8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0u | (uint32_t)~(uint32_t)x8);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)c->x[10]);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    { uint64_t ea = c->x[29] - 108; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LE)) { goto L_700018ce20; }
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->x[29] - 108; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_700018ce38; }
L_700018c6f8:;
    { uint64_t ea = x19 + 0x164ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)c->x[10])));
    if (fc_sub32(&F, CC_GT)) { goto L_700018ce38; }
    FP_SETS(1, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3faa0000ull);
    { uint64_t ea = x19 + 0x534ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0xb20ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c740ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700018ce44; }
    goto L_700018d084;
L_700018c750:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c75cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[10] = 0x41c80000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(10));
    if (fc_nz(&F, CC_LT)) { goto L_700018c7dc; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4c0ull);
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018c780ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018c7dc; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018c798ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0x7ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c7c0ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[1] = (uint32_t)(0u | 0x7ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c7dcull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018c7dc:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c7e8ull; c->x[0] = x0; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(0), VSF32(10));
    if (fc_nz(&F, CC_LT)) { goto L_700018cc2c; }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c7fcull; c->x[0] = x0; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbc0ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_HI)) { goto L_700018cc2c; }
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x30 = 0x700018c820ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c858; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x5ull);
    x30 = 0x700018c840ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c858; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c858:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x30 = 0x700018c86cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c8a4; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x4ull);
    x30 = 0x700018c88cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c8a4; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c8a4:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x30 = 0x700018c8b8ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c8f0; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x3ull);
    x30 = 0x700018c8d8ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c8f0; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c8f0:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x20 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c900ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c938; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x5ull);
    x30 = 0x700018c920ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c938; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c938:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x20 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c948ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c980; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x4ull);
    x30 = 0x700018c968ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c980; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c980:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x20 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018c990ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c9c8; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x3ull);
    x30 = 0x700018c9b0ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018c9c8; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018c9c8:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700018c9dcull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ca14; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x5ull);
    x30 = 0x700018c9fcull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ca14; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018ca14:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700018ca28ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ca60; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x4ull);
    x30 = 0x700018ca48ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ca60; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018ca60:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700018ca74ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018caac; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 - 0x3ull);
    x30 = 0x700018ca94ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018caac; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018caac:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700018cac0ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_700018cc2c; }
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x20 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cadcull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x20, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_GT)) { goto L_700018cc2c; }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018caf4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_700018cc2c; }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cb08ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700018cb14ull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x10ull; c->v[0] = LD128(ea); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[0]); }
    x30 = 0x700018cb30ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint32_t)(0u | 0x3ull);
    c->x[2] = (uint64_t)(c->sp + 0x30ull);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018cb40ull; c->x[30] = x30; f_7000139070(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cb4cull; c->x[0] = x0; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint32_t)(0u | 0x1full);
    x30 = 0x700018cb54ull; c->x[30] = x30; f_70001338b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cb60ull; c->x[0] = x0; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x190ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x0 + 0x190ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0x23cull; ST32(ea, 0u); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cb7cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x20 = (uint64_t)(0ull | x0);
    x30 = 0x700018cb84ull; c->x[20] = x20; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018cc0c; }
    { uint64_t ea = x20 + 0xe0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700018cc0c; }
    x30 = 0x700018cb98ull; c->x[8] = x8; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018cbc4; }
    { uint64_t ea = x20 + 0xe0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700018cbc4; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x510ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018cc0c; }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_700018cc0c; }
L_700018cbc4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x510ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018cc0c; }
    { uint64_t ea = x20 + 0xf0ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_700018cc0c; }
    { uint64_t ea = x20 + 0xf4ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_700018cc0c; }
    { uint64_t ea = x20 + 0xf8ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_700018cc0c; }
    { uint64_t ea = x8 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = x20 + 0xf0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf8ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x18ull; ST64(ea, x9); }
L_700018cc0c:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cc18ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xd8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x700018cc2cull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018cc2c:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cc38ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x584ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018cc64; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4c0ull);
    c->x[1] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018cc60ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018cd80; }
L_700018cc64:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cc70ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbc0ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018c2b4; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4c0ull);
    c->x[1] = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[21] = (uint32_t)(0u | 0x8ull);
    c->pc = x8; x30 = 0x700018cc9cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018c2b4; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018ccb4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    x20 = (uint64_t)(x19 + 0x158ull);
    x30 = 0x700018ccccull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 - 0x2ull);
    x30 = 0x700018cce0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x160ull; ST32(ea, (uint32_t)c->x[21]); }
    { uint64_t ea = x19 + 0x164ull; ST32(ea, (uint32_t)c->x[22]); }
    x8 = (uint32_t)((uint32_t)x8 - 0x3ull);
    { uint64_t ea = x19 + 0x168ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x6ccull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018cd14ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x540ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    goto L_700018c2b4;
L_700018cd30:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cd3cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018c2b4; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)(0u | 0x2ull);
    x30 = 0x700018cd60ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018cd6cull; c->x[0] = x0; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x20); }
    goto L_700018c2b4;
L_700018cd80:;
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018cd94ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x20 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x20 + 0xc90ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018cdc4; }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[29] - 0x78ull);
    c->x[1] = (uint64_t)(x8 + 0x8ull);
    c->x[2] = (uint64_t)(x8 + 0xcull);
    c->x[3] = (uint64_t)(x8 + 0x10ull);
    x30 = 0x700018cdc4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_70001b50a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018cdc4:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 108; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_MI)) { goto L_700018c2b4; }
    c->x[21] = (uint32_t)(0xffffffffull);
    c->x[22] = (uint32_t)(0x8260ull);
    c->x[22] = (uint32_t)((c->x[22] & 0xffffffff0000ffffull) | 0x70000ull);
L_700018cde4:;
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[22]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700018ce00ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_70001b07c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 108; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)x9);
    c->x[21] = (uint32_t)((uint32_t)c->x[21] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[21], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_700018cde4; }
    goto L_700018c2b4;
L_700018ce20:;
    if (((x9 >> 31) & 1) == 0) { goto L_700018ce38; }
    x9 = (uint32_t)(0xffffffffull);
    { uint64_t ea = c->x[29] - 108; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_700018c6f8; }
L_700018ce38:;
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700018d084; }
L_700018ce44:;
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700018d0b8; }
L_700018ce50:;
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700018ce84; }
L_700018ce5c:;
    x30 = 0x700018ce60ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x538ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x538ull; ST32(ea, VS32(0)); }
L_700018ce84:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018ce90ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x70cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018cfd4; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4c0ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018ceb8ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018cfd4; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018ced0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint64_t)(x19 + 0x518ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018cedcull; c->x[0] = x0; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(0x7000753000ull);
    c->x[1] = (uint64_t)(c->x[1] + 0x3c7ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x700018cef4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(c->sp + 0x30ull);
    x30 = 0x700018cf00ull; c->x[0] = x0; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018cfcc; }
    x8 = (uint64_t)(0x7000cc9000ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    c->x[10] = (uint32_t)(0x4f4ull);
    c->x[10] = (uint32_t)((c->x[10] & 0xffffffff0000ffffull) | 0x3f350000ull);
    { uint64_t ea = x8 + 0x650ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x960ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    VW(vu32, 1, 0, (vu32){} + (uint32_t)c->x[10]);
    { uint64_t ea = x9 + 0x10ull; c->v[1] = LD128(ea); }
    x9 = (uint64_t)(0x7000719000ull);
    x9 = (uint64_t)(x9 + 0xed0ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = x9; sl_lds(c, 2, 1, 1, 1, ea); }
    x0 = (uint64_t)(c->sp + 0x30ull);
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    c->x[1] = (uint64_t)(c->x[29] - 0x60ull);
    { uint64_t ea = c->sp + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x20ull; ST128(ea, c->v[0]); }
    x30 = 0x700018cf58ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0x12ull);
    c->x[2] = (uint64_t)(c->x[29] - 0x60ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018cf74ull; c->x[0] = x0; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint64_t)(c->x[29] - 0x60ull);
    { uint64_t ea = x19 + 0x540ull; ST64(ea, x0); }
    x30 = 0x700018cf80ull; c->x[30] = x30; f_700019e010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x540ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(c->sp + 0x10ull);
    x30 = 0x700018cf8cull; c->x[0] = x0; c->x[30] = x30; f_700019e070(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018cfb0ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018cfccull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018cfcc:;
    x0 = (uint64_t)(c->sp + 0x30ull);
    x30 = 0x700018cfd4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018cfd4:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018cfe0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018d024; }
    x8 = (uint32_t)(0x5ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700018d008ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    c->x[1] = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018d024ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018d024:;
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x5c0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->v[0] = 0u;
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[11] = (uint32_t)(0u | 0x3f800000ull);
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[2] = (uint32_t)((uint32_t)x8 - 0x13ull);
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = c->sp + 48; ST64(ea, x8); ST64(ea + 8, c->x[11]); }
    x8 = (uint64_t)(0ull | 0x3f80000000000000ull);
    c->x[3] = (uint32_t)((uint32_t)c->x[10] - 0x5ull);
    { uint64_t ea = c->sp + 0x40ull; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x8ull);
    c->x[5] = (uint32_t)(0x15ull);
    c->x[4] = (uint32_t)(0u | 0x10ull);
    c->x[6] = (uint32_t)(0u | 0x3ull);
    c->x[7] = (uint64_t)(c->sp + 0x30ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 0x8ull; ST64(ea, 0ull); }
    { uint64_t ea = c->sp + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018d080ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000199bf0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018c2b4;
L_700018d084:;
    x30 = 0x700018d088ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x530ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x530ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700018ce50; }
L_700018d0b8:;
    x30 = 0x700018d0bcull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x534ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x534ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700018ce5c; }
    goto L_700018ce84;
L_700018d0f0:;
    x20 = (uint64_t)(0x7003185000ull);
    x20 = (uint64_t)(x20 + 0x920ull);
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x700018d100ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700018c3a8; }
    x8 = (uint64_t)(0x700078c000ull);
    x9 = (uint64_t)(0x7000790000ull);
    { uint64_t ea = x9 + 0xf70ull; c->v[1] = LD128(ea); }
    { uint64_t ea = x8 + 0x300ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(c->x[21] + 0x10ull);
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = x20 + 0xa0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x20 + 0xc0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x20 + 0xb0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x20 + 0xd0ull; ST128(ea, c->v[1]); }
    x30 = 0x700018d130ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018c3a8;
L_700018d134:;
    x20 = (uint64_t)(0x7003185000ull);
    x20 = (uint64_t)(x20 + 0x928ull);
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x700018d144ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700018c50c; }
    c->x[10] = (uint64_t)(0x7000785000ull);
    { uint64_t ea = c->x[10] + 0x8a0ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(0x7000784000ull);
    { uint64_t ea = c->x[10] + 0x9c0ull; c->v[1] = LD128(ea); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    x9 = (uint64_t)(x20 + 0x128ull);
    { uint64_t ea = x20 + 0x118ull; ST64(ea, x8); }
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    x9 = (uint64_t)(x20 + 0x148ull);
    { uint64_t ea = x20 + 0x138ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[1]); }
    x9 = (uint64_t)(x20 + 0x168ull);
    { uint64_t ea = x20 + 0x158ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    x9 = (uint64_t)(x20 + 0x188ull);
    { uint64_t ea = x20 + 0x178ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[1]); }
    x9 = (uint64_t)(x20 + 0x1a8ull);
    { uint64_t ea = x20 + 0x198ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    x9 = (uint64_t)(x20 + 0x1c8ull);
    { uint64_t ea = x20 + 0x1b8ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[1]); }
    x9 = (uint64_t)(x20 + 0x1e8ull);
    { uint64_t ea = x20 + 0x1d8ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x20 + 0x1f8ull; ST64(ea, x8); }
    x8 = (uint64_t)(x20 + 0x208ull);
    { uint64_t ea = x8 + 0x0ull; ST128(ea, c->v[1]); }
    x30 = 0x700018d1c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018c50c;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x700018d1c8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x700018d1ccull);
}
