void f_700018a880(Cpu *c) {
    FN_ENTER(0x700018a880ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x150ull);
    { uint64_t ea = sp_ + 0xd0ull; ST64(ea, VS64(10)); }
    { uint64_t ea = sp_ + 224; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 240; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 256; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 272; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 288; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 304; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 320; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x140ull);
    c->x[22] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[22] + 0x80ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x2ull));
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    { uint64_t ea = sp_ + 0xa0ull; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_700018a990; }
    if ((uint32_t)c->x[1] != 0) { goto L_700018a964; }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0x610ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018a8f4ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a918ull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a934ull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x628ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x620ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(x8 + 0x8ull);
    c->x[10] = (uint64_t)(c->x[10] + (x9 << 2));
    { uint64_t ea = c->x[10] + 0x4ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x618ull; ST32(ea, (uint32_t)c->x[10]); }
    c->x[10] = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x19 + 0x620ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[10], (uint32_t)((uint32_t)x8)));
    x8 = (uint32_t)((fc_sub32(&F, CC_GE)) ? 0u : (uint32_t)((uint32_t)x9 + 1));
    { uint64_t ea = x19 + 0x620ull; ST32(ea, (uint32_t)x8); }
L_700018a964:;
    { uint64_t ea = sp_ + 224; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0xd0ull; c->v[10] = LD64(ea); }
    { uint64_t ea = sp_ + 320; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 304; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 288; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 272; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 256; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 240; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x150ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
L_700018a990:;
    { uint64_t ea = x19 + 0x610ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700018a964; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x340ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x700018a9b0ull: goto L_700018a9b0; case 0x700018a9ccull: goto L_700018a9cc; case 0x700018aa78ull: goto L_700018aa78; case 0x700018aeb4ull: goto L_700018aeb4; case 0x700018af78ull: goto L_700018af78; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700018a9b0:;
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4d0ull);
    c->pc = x8; x30 = 0x700018a9c0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x1ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x3f80000000000000ull);
    { uint64_t ea = x19 + 0x610ull; ST64(ea, x8); }
L_700018a9cc:;
    c->x[20] = (uint64_t)(x19 + 0x614ull);
    x30 = 0x700018a9d4ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = c->x[20] + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = c->x[20] + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_GT)) { goto L_700018a964; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffffdull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x610ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[1] = (uint32_t)(0u | 0x7ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700018aa30ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[21] = (uint32_t)(0xbull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018aa5cull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018aa78ull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018aa78:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018aa84ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41f00000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018ab78; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018aaa8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018ab78; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018aac0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x6e0ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018affc; }
L_700018aad0:;
    { uint64_t ea = x19 + 0x160ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x7000cca000ull);
    c->v[2] = 0x0ull;
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[3] = LD32(ea); }
    { uint64_t ea = x19 + 0x164ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 3, 0);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[2])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x19 + 0x168ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 3, 0);
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[1])[0];
    c->x[10] = (uint64_t)(0x7003185000ull);
    c->x[10] = (uint64_t)(c->x[10] + 0x7c0ull);
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x19 + 0x180ull; c->v[0] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    { uint64_t ea = sp_ + 0xb0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 0xb8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    { uint64_t ea = sp_ + 0xb0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x310ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x28ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1f8ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x20ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1f0ull; ST64(ea, x9); }
    x9 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700018ab78:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018ab84ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x7c4ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018abd0; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018abacull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018abd0; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018abc4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018abd0ull; c->x[0] = x0; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018abd0:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018abdcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x97cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018a964; }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0xc88ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x610ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = sp_ + 0x88ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x618ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[10] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[8] = LD32(ea); }
    c->v[9] = 0u;
    c->x[10] = (uint32_t)(0u | 0u);
    c->x[24] = (uint32_t)(0xce5cull);
    c->x[25] = (uint32_t)(0xce60ull);
    c->x[26] = (uint32_t)(0x9b58ull);
    c->x[21] = (uint32_t)(0x11ull);
L_700018ac34:;
    c->x[27] = (uint32_t)(0u | 0u);
    x8 = (uint32_t)((uint32_t)c->x[10] - 0xaull);
    { uint64_t ea = c->x[29] - 104; ST32(ea, (uint32_t)c->x[10]); ST32(ea + 4, (uint32_t)x8); }
L_700018ac40:;
    { uint64_t ea = x19 + 0x164ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 100; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[23] = (uint32_t)(0u | 0u);
    x0 = (uint32_t)(0u | (uint32_t)c->x[27]);
    c->x[1] = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = sp_ + 144; ST32(ea, (uint32_t)c->x[27]); ST32(ea + 4, (uint32_t)c->x[1]); }
    goto L_700018ac64;
L_700018ac5c:;
    { uint64_t ea = sp_ + 144; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); c->x[1] = (uint64_t)(b); }
    c->x[23] = (uint32_t)((uint32_t)c->x[23] + 0x1ull);
L_700018ac64:;
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)((uint32_t)c->x[23] + (uint32_t)x8);
    { uint64_t ea = sp_ + 0x98ull; ST32(ea, (uint32_t)c->x[2]); }
    x30 = 0x700018ac74ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019cdb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_700018ad98; }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700018ac80ull; c->x[0] = x0; c->x[30] = x30; f_70001634a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018ad98; }
    x30 = 0x700018ac88ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + c->x[24]; uint64_t v = LD8(ea); c->x[22] = (uint64_t)(v); }
    x30 = 0x700018ac90ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)c->x[22], 0x0ull));
    x8 = (uint64_t)(x0 + c->x[25]);
    x9 = (uint64_t)(x0 + c->x[26]);
    x8 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x98ull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); c->x[1] = (uint64_t)(b); }
    c->x[28] = (uint32_t)((uint32_t)c->x[22] & 0xffffull);
    (void)(fsub32(&F, (uint32_t)c->x[28], 0x3ull));
    c->x[3] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700018acbcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019d010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018acfc; }
    { uint64_t ea = sp_ + 144; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); c->x[1] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x98ull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[28], 0x3ull));
    c->x[3] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700018acd4ull; c->x[0] = x0; c->x[30] = x30; f_700019ce20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018acfc; }
    { uint64_t ea = sp_ + 144; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); c->x[1] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x98ull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[22] & 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    c->x[3] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x30 = 0x700018acf4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019ce20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ad98; }
L_700018acfc:;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint64_t)(sp_ + 0x88ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018ad14ull; c->x[0] = x0; c->x[30] = x30; f_70001998f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = sp_ + 144; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = sp_ + 0x98ull; c->v[2] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    c->v[3] = 0x0ull;
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    c->x[2] = (uint64_t)(sp_ + 0xa0ull);
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 10, 1);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 10, 2);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    { uint64_t ea = sp_ + 0xb0ull; ST128(ea, c->v[3]); }
    x30 = 0x700018ad60ull; c->x[0] = x0; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_700018ad98; }
    c->x[22] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x88ull);
    x30 = 0x700018ad70ull; c->x[0] = x0; c->x[30] = x30; f_700019cd40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018ada4; }
    { uint64_t ea = x8 + 0x2d8ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x8 + 0x2d8ull; ST32(ea, (uint32_t)x9); }
    x9 = (uint32_t)((uint32_t)c->x[10] | 0x40000ull);
    { uint64_t ea = x8 + 0x10ull; ST32(ea, (uint32_t)x9); }
    c->x[22] = (uint64_t)(c->x[22] + 0x70ull);
L_700018ad94:;
    { uint64_t ea = c->x[22] + 0x0ull; ST64(ea, x8); }
L_700018ad98:;
    (void)(fsub32(&F, (uint32_t)c->x[23], 0xfull));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ac5c; }
    goto L_700018adcc;
L_700018ada4:;
    { uint64_t ea = c->x[22] + 112; uint64_t v = LD64(ea); c->x[22] = ea; x9 = (uint64_t)(v); }
    if (x9 == 0) { goto L_700018ad94; }
    { uint64_t ea = x9 + 0x2d8ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)(fsub32(&F, (uint32_t)c->x[10], 0x1ull));
    { uint64_t ea = x9 + 0x2d8ull; ST32(ea, (uint32_t)c->x[10]); }
    if (fc_sub32(&F, CC_GT)) { goto L_700018ad94; }
    { uint64_t ea = x9 + 0x10ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] & 0xfffbffffull);
    { uint64_t ea = x9 + 0x10ull; ST32(ea, (uint32_t)c->x[10]); }
    goto L_700018ad94;
L_700018adcc:;
    c->x[27] = (uint32_t)((uint32_t)c->x[27] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[27], 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ac40; }
    { uint64_t ea = c->x[29] - 104; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[10], 0x14ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700018ac34; }
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[1] = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018ae00ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700018ae14ull; c->x[0] = x0; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(0x7000726000ull);
    c->x[1] = (uint64_t)(c->x[1] + 0x54eull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x700018ae2cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x700018ae38ull; c->x[0] = x0; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018ae64; }
    x0 = (uint64_t)(sp_ + 0x0ull);
    c->x[1] = (uint64_t)(sp_ + 0xa0ull);
    x30 = 0x700018ae4cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0u;
    c->x[1] = (uint32_t)(0xdull);
    c->x[2] = (uint64_t)(sp_ + 0xa0ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018ae64ull; c->x[0] = x0; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018ae64:;
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x700018ae6cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0xcull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018ae94ull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[1] = (uint32_t)(0u | 0xcull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018aeb0ull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018a964;
L_700018aeb4:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018aec0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xa38ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018af20; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    c->x[1] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018aee8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018af20; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018af00ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018af20ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018af20:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018af2cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018a964; }
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x610ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018af54ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    c->x[1] = (uint64_t)(x19 + 0x158ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018af74ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018a964;
L_700018af78:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018af84ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41200000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018a964; }
    c->x[1] = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018af9cull; c->x[0] = x0; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = x8 + 0x650ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x960ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x10ull; c->v[0] = LD128(ea); }
    x9 = (uint64_t)(0x700071a000ull);
    x9 = (uint64_t)(x9 + 0x1e8ull);
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = x9; sl_lds(c, 2, 1, 1, 1, ea); }
    x8 = (uint64_t)(x8 + 0x10ull);
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x78ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x700018afe4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x8); }
    goto L_700018a964;
L_700018affc:;
    c->x[20] = (uint64_t)(0x7003185000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0x6e0ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700018b00cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700018aad0; }
    x8 = (uint64_t)(0x7000790000ull);
    x9 = (uint64_t)(0x7000789000ull);
    { uint64_t ea = x9 + 0x4f0ull; c->v[1] = LD128(ea); }
    { uint64_t ea = x8 + 0xfd0ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(c->x[22] + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0xd0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0xf0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0xe0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[20] + 0x100ull; ST128(ea, c->v[1]); }
    x30 = 0x700018b03cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018aad0;
}