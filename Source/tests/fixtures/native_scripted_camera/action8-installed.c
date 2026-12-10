void f_7000192dd0(Cpu *c) {
    FN_ENTER(0x7000192dd0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x21 = c->x[21], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0x90ull);
    { uint64_t ea = c->sp + 64; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 0x50ull; ST64(ea, c->x[23]); }
    { uint64_t ea = c->sp + 96; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = c->sp + 112; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 128; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x80ull);
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000192e88; }
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000192e98; }
    if ((uint32_t)c->x[1] != 0) { goto L_7000193560; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffffdull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, 0u); }
    catherine_scripted_boss_camera_reset(x19);
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000192e30ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001b5610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x6b8ull; ST64(ea, x0); }
    if (x0 == 0) { goto L_700019354c; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000192e4cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x6e8ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x6e0ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x164ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)x9);
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    { uint64_t ea = x19 + 0x6f0ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[20] + 0x110ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)x9);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    { uint64_t ea = x19 + 0x6f4ull; ST32(ea, VS32(0)); }
    goto L_7000193560;
L_7000192e88:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x2ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    goto L_7000193560;
L_7000192e98:;
    { uint64_t ea = x19 + 0x6b0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x6ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000193560; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x670ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x7000192eb8ull: goto L_7000192eb8; case 0x7000192f80ull: goto L_7000192f80; case 0x7000192f94ull: goto L_7000192f94; case 0x700019302cull: goto L_700019302c; case 0x7000193414ull: goto L_7000193414; case 0x700019347cull: goto L_700019347c; case 0x7000193494ull: goto L_7000193494; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_7000192eb8:;
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0xc88ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_7000193580; }
L_7000192ec8:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000192ed4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x0 + 12; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 + 0x4ull);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    c->v[0] = 0x41000000ull;
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    c->v[2] = 0x0ull;
    x9 = (uint32_t)((uint32_t)x9 + 0x6ull);
    c->x[20] = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    ((sa32 *)&c->v[2])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 1, 3);
    FP_SETS(3, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 1, 3);
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[0];
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0xce0ull);
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[20] + 16; uint64_t v = LD32(ea); c->x[20] = ea; c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)c->x[10] | 0x20ull);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[20] + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x310ull; ST128(ea, c->v[2]); }
    { uint64_t ea = x9 + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    { uint64_t ea = x19 + 496; ST64(ea, x9); ST64(ea + 8, c->x[10]); }
    x9 = (uint32_t)(0u | 0x3f000000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[20] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x21 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000192f70ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, (uint32_t)x21); }
    { uint64_t ea = c->x[20] + 0x1ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_7000192f8c; }
    goto L_7000193560;
L_7000192f80:;
    c->x[20] = (uint64_t)(x19 + 0x10ull);
    { uint64_t ea = c->x[20] + 0x1ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) == 0) { goto L_7000193560; }
L_7000192f8c:;
    if(catherine_scripted_boss_camera_hold_completion(c,x19))goto L_7000193560;
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, (uint32_t)x8); }
L_7000192f94:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[1] = (uint32_t)(0x12ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000192fb0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0u;
    c->v[0] = 0x41200000ull;
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0xdull);
    x30 = 0x7000192fd0ull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x6f0ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x900ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 0, 0, 2);
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    { uint64_t ea = x19 + 0x6f4ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 2, 0);
    { uint64_t ea = x8 + 0xc0cull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 2, 3, 2);
    c->v[3] = 0x40000000ull;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 4, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000193020ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000197280(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000193560;
L_700019302c:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000193038ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x990ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_MI)) { goto L_7000193560; }
    { uint64_t ea = x19 + 0x6b8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000193058; }
    x30 = 0x7000193054ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000158030(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000193074; }
L_7000193058:;
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[1] = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000193070ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_70001933b0;
L_7000193074:;
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x6b8ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000193094ull; c->x[0] = x0; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x960ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    x8 = (uint64_t)(x8 + 0x1e8ull);
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = x8; sl_lds(c, 2, 1, 1, 1, ea); }
    x8 = (uint64_t)(0x7000cc9000ull);
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x650ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7000cca000ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x9 + 0xc98ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0x0ull; c->v[3] = LD32(ea); }
    c->x[1] = (uint32_t)(0x28ull);
    c->x[2] = (uint64_t)(c->sp + 0x20ull);
    { uint64_t ea = c->sp + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[23] + 0x108ull; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = c->x[23] + 0x10cull; c->v[2] = LD32(ea); }
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    c->v[0] = 0x0ull;
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[23] + 0x110ull; c->v[1] = LD32(ea); }
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[2])[0];
    { uint64_t ea = x8 + 0xd18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    c->x[3] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x30ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x8 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 2, 0);
    { uint64_t ea = c->sp + 0x34ull; ST32(ea, VS32(0)); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000193148ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint64_t)(c->sp + 0x0ull);
    { uint64_t ea = x19 + 0x6c0ull; ST64(ea, x0); }
    x30 = 0x7000193154ull; c->x[30] = x30; f_700019e070(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[23] + 0x110ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_7000193160:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0u);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193174ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193160; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_7000193184:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193198ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193184; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_70001931a8:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x2ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70001931bcull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001931a8; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_70001931cc:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x3ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70001931e0ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001931cc; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_70001931f0:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x4ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193204ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001931f0; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
    c->x[22] = (uint32_t)(0x5ull);
L_7000193218:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x700019322cull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193218; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_700019323c:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x6ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193250ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_700019323c; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_7000193260:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x7ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193274ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193260; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_7000193284:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0x8ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193298ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193284; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
    c->x[22] = (uint32_t)(0x9ull);
L_70001932ac:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70001932c0ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001932ac; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
    c->x[22] = (uint32_t)(0xaull);
L_70001932d4:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70001932e8ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001932d4; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
    c->x[22] = (uint32_t)(0xbull);
L_70001932fc:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193310ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001932fc; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_7000193320:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0xcull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193334ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193320; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
    c->x[22] = (uint32_t)(0xdull);
L_7000193348:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x700019335cull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193348; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_700019336c:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0xeull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x7000193380ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_700019336c; }
    x21 = (uint32_t)((uint32_t)x8 - 0x3ull);
L_7000193390:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    x0 = (uint32_t)(0u | 0xfull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70001933a4ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_7000198ee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x10cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x21, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000193390; }
L_70001933b0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 & 0xfffffffdull);
    { uint64_t ea = x8 + 0x30ull; ST32(ea, (uint32_t)x9); }
    x30 = 0x70001933dcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000276b60(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70001933f0ull; c->x[0] = x0; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    c->v[1] = 0u;
    c->x[2] = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0xeull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700019340cull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, (uint32_t)x8); }
L_7000193414:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000193420ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x29cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_MI)) { goto L_7000193560; }
    x0 = (uint32_t)(0xdeull);
    x30 = 0x7000193438ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000276b00(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000193458ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    c->v[1] = 0u;
    c->x[2] = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0xfull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000193474ull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x5ull);
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, (uint32_t)x8); }
L_700019347c:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000193488ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000193560; }
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x6b0ull; ST32(ea, (uint32_t)x8); }
L_7000193494:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x38ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] & 0xfffbffffull);
    { uint64_t ea = x9 + 0x38ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[8] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->v[0] = 0x41200000ull;
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    x9 = (uint32_t)((uint32_t)x9 & 0xfff7ffffull);
    c->x[1] = (uint32_t)(0u | 0x10ull);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x8 + 0x38ull; ST32(ea, (uint32_t)x9); }
    x30 = 0x70001934e4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001934f0ull; c->x[0] = x0; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x21 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000193500ull; c->x[0] = x0; c->x[21] = x21; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x3f800000ull;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x9 = (uint32_t)(0u | 0x7ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x160ull; ST32(ea, (uint32_t)x9); }
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    { uint64_t ea = x19 + 0x164ull; ST32(ea, (uint32_t)x21); }
    { uint64_t ea = x19 + 0x168ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000193534ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x704ull; uint64_t v = LD32(ea); c->x[1] = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700019354cull; c->x[0] = x0; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700019354c:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x8); }
L_7000193560:;
    { uint64_t ea = c->sp + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0x50ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x90ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; return;
L_7000193580:;
    c->x[20] = (uint64_t)(0x7003185000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0xc88ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000193590ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000192ec8; }
    x8 = (uint64_t)(0x7000cc9000ull);
    x9 = (uint64_t)(0x7000789000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x500ull; c->v[0] = LD128(ea); }
    { uint64_t ea = c->x[20] + 0x80ull; ST64(ea, 0ull); }
    x8 = (uint64_t)(x8 + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0x78ull; ST64(ea, 0ull); }
    { uint64_t ea = c->x[20] + 0x48ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 0x68ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 88; ST128(ea, c->v[0]); }
    x30 = 0x70001935c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000192ec8;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; rt_udf(c, 0x70001935c8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; rt_udf(c, 0x70001935ccull);
}