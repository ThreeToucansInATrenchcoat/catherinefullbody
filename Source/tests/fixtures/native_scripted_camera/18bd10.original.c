void f_700018bd10(Cpu *c) {
    FN_ENTER(0x700018bd10ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30];
    { uint64_t ea = c->sp - 48; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); c->sp = ea; }
    { uint64_t ea = c->sp + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x20ull);
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)x1, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018bdb8; }
    (void)(fsub32(&F, (uint32_t)x1, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018bde8; }
    if ((uint32_t)x1 != 0) { goto L_700018bdd4; }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffffdull);
    { uint64_t ea = x19 + 0x508ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018bd64ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018bd88ull; c->x[0] = x0; c->x[1] = x1; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018bda4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4b0ull);
    c->pc = x8; x30 = 0x700018bdb4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700018bdd4;
L_700018bdb8:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x2ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x5fcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    x8 = (uint32_t)((fc_sub32(&F, CC_GT)) ? 0u : (uint32_t)((uint32_t)x8 + 1));
    { uint64_t ea = x19 + 0x5fcull; ST32(ea, (uint32_t)x8); }
L_700018bdd4:;
    { uint64_t ea = c->sp + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; c->sp = ea + 48; }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; return;
L_700018bde8:;
    { uint64_t ea = x19 + 0x508ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700018bdd4; }
    c->x[9] = (uint64_t)(0x70007cb000ull);
    c->x[9] = (uint64_t)(c->x[9] + 0x3c8ull);
    { uint64_t ea = c->x[9] + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + c->x[9]);
    switch (x8) { case 0x700018be08ull: goto L_700018be08; case 0x700018be2cull: goto L_700018be2c; case 0x700018bec8ull: goto L_700018bec8; case 0x700018c078ull: goto L_700018c078; case 0x700018c110ull: goto L_700018c110; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700018be08:;
    x8 = (uint64_t)(0x1ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x3f80000000000000ull);
    { uint64_t ea = x19 + 0x508ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4b0ull);
    x20 = (uint64_t)(x19 + 0x50cull);
    c->pc = x8; x30 = 0x700018be28ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700018be30;
L_700018be2c:;
    x20 = (uint64_t)(x19 + 0x50cull);
L_700018be30:;
    x30 = 0x700018be34ull; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x20 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x20 + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_GT)) { goto L_700018bdd4; }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700018be84ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018beacull; c->x[0] = x0; c->x[1] = x1; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018bec8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_700018bec8:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018bed4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x950ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018bfb4; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4b0ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018befcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018bfb4; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018bf14ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x918ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018c140; }
L_700018bf24:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x160ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x0ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x164ull; c->v[1] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    c->v[3] = 0x0ull;
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x19 + 0x168ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 2, 1);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x19 + 0x180ull; c->v[1] = LD128(ea); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    c->x[9] = (uint64_t)(0x7003185000ull);
    c->x[9] = (uint64_t)(c->x[9] + 0x990ull);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    { uint64_t ea = x19 + 0x310ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[9] + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[9] + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[9] + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[9] = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    { uint64_t ea = x19 + 496; ST64(ea, c->x[9]); ST64(ea + 8, c->x[10]); }
    c->x[9] = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)c->x[9]); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700018bfb4:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018bfc0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xcacull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018bdd4; }
    x8 = (uint32_t)(0u | 0x3ull);
    c->v[8] = 0u;
    c->v[9] = 0x41200000ull;
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x800ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[2] = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x5f8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018c00cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000196690(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c02cull; c->x[0] = x0; c->x[1] = x1; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018c048ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018c060ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700018c074ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700018bdd4;
L_700018c078:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018c084ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa0cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018c0d8; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4b0ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018c0acull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018c0d8; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018c0c4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)c->x[9]);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700018c0d8:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018c0e4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018bdd4; }
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018c10cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700018bdd4;
L_700018c110:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018c11cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0x41200000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018bdd4; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x8); }
    goto L_700018bdd4;
L_700018c140:;
    x20 = (uint64_t)(0x7003185000ull);
    x20 = (uint64_t)(x20 + 0x918ull);
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x700018c150ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700018bf24; }
    c->x[9] = (uint64_t)(0x700078a000ull);
    { uint64_t ea = c->x[9] + 0x4c0ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(0x7000cc9000ull);
    c->x[10] = (uint64_t)(0x7000789000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x20 + 120; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[10] + 0x4f0ull; c->v[0] = LD128(ea); }
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = x20 + 0x68ull; ST64(ea, x8); }
    { uint64_t ea = x20 + 0x88ull; ST64(ea, x8); }
    { uint64_t ea = x20 + 152; ST128(ea, c->v[0]); }
    x30 = 0x700018c188ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700018bf24;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x700018c18cull);
}