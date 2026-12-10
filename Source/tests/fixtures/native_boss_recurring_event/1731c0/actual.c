void f_70001731c0(Cpu *c) {
    FN_ENTER(0x70001731c0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0xa0ull);
    { uint64_t ea = c->sp + 0x50ull; ST64(ea, VS64(10)); }
    { uint64_t ea = c->sp + 88; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 0x68ull; ST64(ea, c->x[23]); }
    { uint64_t ea = c->sp + 112; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 128; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 144; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x90ull);
    c->x[22] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[22] + 0x80ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    c->x[21] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[21] + 0xc88ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)x1, 0x3ull));
    { uint64_t ea = c->sp + 0x30ull; ST64(ea, x8); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = c->sp + 0x18ull; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_70001732a8; }
    (void)(fsub32(&F, (uint32_t)x1, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000173304; }
    if ((uint32_t)x1 != 0) { goto L_7000174044; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xd90ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000173234ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x150ull; ST32(ea, 0u); }
    x30 = 0x7000173254ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[21] = (uint32_t)(0x5ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017327cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173298ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x510ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x538ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x530ull; ST64(ea, 0ull); }
    goto L_7000174044;
L_70001732a8:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x4ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffffffdfull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x40000000ull);
    { uint64_t ea = x19 + 0x130ull; ST32(ea, (uint32_t)x8); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0x5d8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0x40400000ull);
    { uint64_t ea = x19 + 0x13cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70001732e4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022a650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000174044; }
    { uint64_t ea = x19 + 0x140ull; c->v[0] = LD32(ea); }
    c->v[1] = 0x40a00000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_7000174044; }
    x8 = (uint32_t)(0x40a00000ull);
    { uint64_t ea = x19 + 0x140ull; ST32(ea, (uint32_t)x8); }
    goto L_7000174044;
L_7000173304:;
    { uint64_t ea = x19 + 0x510ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000174044; }
    x9 = (uint64_t)(0x70007ca000ull);
    x9 = (uint64_t)(x9 + 0xd0cull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x7000173324ull: goto L_7000173324; case 0x700017334cull: goto L_700017334c; case 0x700017342cull: goto L_700017342c; case 0x7000173558ull: goto L_7000173558; case 0x7000174044ull: goto L_7000174044; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_7000173324:;
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4d0ull);
    c->pc = x8; x30 = 0x7000173334ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x160ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x520ull; ST64(ea, x8); }
L_700017334c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173358ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x7d0ull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_HI)) { goto L_70001737c4; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173374ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    { uint64_t ea = c->sp + 0x20ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_EQ)) { goto L_70001733e0; }
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)(0u | 0x1ull);
    x9 = (uint32_t)((fc_sub32(&F, CC_GT)) ? (uint32_t)x9 : (uint32_t)(-(uint32_t)x9));
    { uint64_t ea = c->sp + 0x20ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_70001733e0; }
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3eaa0000ull);
    { uint64_t ea = x19 + 0x530ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[1] = 0u;
    { uint64_t ea = x8 + 0x968ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 4, VREG(vu64, 1) | VREG(vu64, 1));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001733e0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001733e0:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001733ecull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18dull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_7000173778; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173400ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x164ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    if (fc_sub32(&F, CC_GT)) { goto L_7000173644; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173424ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); c->x[23] = (uint64_t)(v); }
    goto L_7000173648;
L_700017342c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173438ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x344ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017348c; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000173460ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700017348c; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000173478ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700017348c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173498ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xae4ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_70001734fc; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001734c0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_70001734fc; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001734d8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001734f8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x150ull; ST32(ea, 0u); }
L_70001734fc:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173508ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x2c4ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_7000174044; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xd90ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000173534ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001978d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x3f800000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017354cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    goto L_7000174044;
L_7000173558:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173564ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x40e00000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_7000174044; }
    { uint64_t ea = x19 + 0x160ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    c->v[1] = 0xbf800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x168ull; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x150ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[2] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x8 + 0x0ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 2);
    c->v[3] = 0x0ull;
    c->v[8] = 0u;
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x19 + 0x164ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 2, 1);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint64_t)(c->sp + 0x30ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[3]); }
    x30 = 0x70001735ecull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173604ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173620ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a330(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700017362cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000174044;
L_7000173644:;
    c->x[23] = (uint32_t)((uint32_t)x8 + 0x1ull);
L_7000173648:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173654ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_GT)) { goto L_7000173674; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173670ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[20] = (uint64_t)(0ull | x0);
L_7000173674:;
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LE)) { goto L_70001736d8; }
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_70001736f0; }
L_70001736a0:;
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    c->v[0] = 0u;
    c->v[3] = 0x3f000000ull;
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x3f000000ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x538ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70001736d4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_70001736f0;
L_70001736d8:;
    if (((x9 >> 31) & 1) == 0) { goto L_70001736f0; }
    x9 = (uint32_t)(0xffffffffull);
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_70001736a0; }
L_70001736f0:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | (uint32_t)~(uint32_t)x8);
    x9 = (uint32_t)((uint32_t)c->x[23] + (uint32_t)x9);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LE)) { goto L_7000173760; }
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_7000173778; }
L_700017371c:;
    FP_SETS(1, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    c->v[0] = 0u;
    c->v[3] = 0x3f000000ull;
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x3f000000ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x534ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000173750ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_7000173784; }
    goto L_70001738bc;
L_7000173760:;
    if (((x9 >> 31) & 1) == 0) { goto L_7000173778; }
    x9 = (uint32_t)(0xffffffffull);
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_700017371c; }
L_7000173778:;
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_70001738bc; }
L_7000173784:;
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_70001738f0; }
L_7000173790:;
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_70001737c4; }
L_700017379c:;
    x30 = 0x70001737a0ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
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
L_70001737c4:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001737d0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_LT)) { goto L_7000173940; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001737f0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000173940; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000173808ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x53cull; ST32(ea, 0u); }
    x30 = 0x7000173818ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000173828ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_GT)) { goto L_7000173928; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017383cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_7000173928; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x40ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[20] = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000173868ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000173880; }
    { uint64_t ea = x0 + 16; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x400ull);
    c->pc = x8; x30 = 0x7000173880ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000173880:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x53cull; ST32(ea, (uint32_t)c->x[20]); }
    x30 = 0x7000173890ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_70001738b0; }
    c->x[20] = (uint64_t)(0ull | x0);
    x30 = 0x70001738a0ull; c->x[8] = x8; c->x[30] = x30; f_7000139ff0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_70001738b0; }
    { uint64_t ea = c->x[20] + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0xc0ull));
    if (fc_logic32(&F, CC_EQ)) { goto L_7000173940; }
L_70001738b0:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x53cull; ST32(ea, (uint32_t)x8); }
    goto L_7000173940;
L_70001738bc:;
    x30 = 0x70001738c0ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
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
    if (fc_nz(&F, CC_LE)) { goto L_7000173790; }
L_70001738f0:;
    x30 = 0x70001738f4ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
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
    if (fc_nz(&F, CC_GT)) { goto L_700017379c; }
    goto L_70001737c4;
L_7000173928:;
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x1 = (uint32_t)(0u | 0x3ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000173940ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000173940:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017394cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbd0ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_7000173bb8; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000173974ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000173bb8; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017398cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    if (c->x[20] == 0) { goto L_70001739b8; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xee0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 16; uint64_t v = LD64(ea); c->x[20] = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001739b4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x64ull; ST32(ea, (uint32_t)c->x[23]); }
L_70001739b8:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001739c8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((c->x[20] >> 6) & 1) != 0) { goto L_7000173a0c; }
    x8 = (uint64_t)(c->sp + 0x18ull);
    c->x[20] = (uint64_t)(x8 + 0x8ull);
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x9); }
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint64_t)(c->sp + 0x18ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70001739fcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019d890(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_7000173a58; }
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x0); }
    goto L_7000173a88;
L_7000173a0c:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x520ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000173a34ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) == 0) { goto L_7000173aa8; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173a48ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x193ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) == 0) { goto L_7000173aa8; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_7000173aa0;
L_7000173a58:;
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    x1 = (uint64_t)(c->sp + 0x18ull);
    c->x[2] = (uint64_t)(c->sp + 0x0ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x8); }
    x30 = 0x7000173a70ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019cca0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_7000173a88; }
    { uint64_t ea = c->sp + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x8ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = c->x[20] + 0x0ull; ST64(ea, x8); }
L_7000173a88:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x520ull; ST64(ea, x9); }
    x9 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x9 = (uint32_t)((uint32_t)x9 - 0x1ull);
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x9); }
L_7000173aa0:;
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
L_7000173aa8:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    x1 = (uint64_t)(x19 + 0x518ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173ac8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173ad4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) == 0) { goto L_7000173b14; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173ae8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x193ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) == 0) { goto L_7000173b14; }
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); c->x[3] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[4] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173b14ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000199650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000173b14:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173b20ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173b30ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173b40ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[4] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173b68ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000199650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173b74ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173b84ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[21] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x7000173b98ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[4] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173bb8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000199650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000173bb8:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173bc4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa14ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_7000174044; }
    { uint64_t ea = x19 + 0x520ull; c->v[0] = LD32(ea); }
    x9 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x9); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x9 + 0xc98ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; c->v[10] = LD32(ea); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    c->v[3] = 0x0ull;
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    x8 = (uint32_t)((uint32_t)c->x[10] + 0x1ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 10, 1);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[1])[0];
    c->v[2] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 8, 10, 2);
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_SUB, 0, 0, 8);
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[3]); }
    { uint64_t ea = c->sp + 0x48ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    c->x[2] = (uint64_t)(c->sp + 0x30ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint64_t)(x19 + 0x518ull);
    c->x[21] = (uint64_t)(c->sp + 0x30ull);
    x30 = 0x7000173c5cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) != 0) { goto L_7000173e00; }
    { uint64_t ea = x19 + 0x520ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    c->v[2] = 0x0ull;
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    fp_op_s(c, FOP_MUL, 1, 10, 1);
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    ((sa32 *)&c->v[2])[0] = ((sa32 *)&c->v[0])[0];
    x1 = (uint32_t)(0u | 0x7ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[1])[0];
    c->x[2] = (uint64_t)(c->sp + 0x30ull);
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_SUB, 0, 0, 8);
    c->v[8] = 0u;
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[2]); }
    { uint64_t ea = c->sp + 0x48ull; ST32(ea, VS32(0)); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[21] = (uint64_t)(c->x[21] + 0x10ull);
    x30 = 0x7000173cccull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173cecull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173d08ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003184000ull);
    x8 = (uint64_t)(x8 + 0x5f8ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_7000174068; }
L_7000173d18:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173d24ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x9); }
    { uint64_t ea = c->sp + 32; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    c->v[2] = 0x0ull;
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x8); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    ((sa32 *)&c->v[2])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = c->sp + 0x28ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 10, 1);
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[1])[0];
    c->x[10] = (uint64_t)(0x7003184000ull);
    c->x[10] = (uint64_t)(c->x[10] + 0x660ull);
    x0 = (uint64_t)(0ull | x19);
    fp_op_s(c, FOP_MUL, 0, 10, 0);
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[0])[0];
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x1 = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[2]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[21] + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x310ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x28ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1f8ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x20ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1f0ull; ST64(ea, x9); }
    x9 = (uint32_t)(0u | 0x40000000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000173ddcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173de8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000173dfcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700017403c;
L_7000173e00:;
    { uint64_t ea = x19 + 0x53cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173e18ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) != 0) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173e2cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) != 0) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173e40ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173e50ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); c->x[22] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173e60ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x7000173e7cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173e90ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173ea0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x7000173eb4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x7000173ed0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173ee4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173ef4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x2ull);
    x30 = 0x7000173f08ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x7000173f24ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173f38ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173f48ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x3ull);
    x30 = 0x7000173f5cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x7000173f78ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173f8cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000173f90ull; c->x[30] = x30; f_700013a110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000173ff0; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173fa0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1full);
    x30 = 0x7000173fa8ull; c->x[1] = x1; c->x[30] = x30; f_70001338b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000173fb4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x190ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x7ull);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x0 + 0x190ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0x23cull; ST32(ea, 0u); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000173fe8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x7ull);
    goto L_7000174024;
L_7000173ff0:;
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x80ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000174020ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x8ull);
L_7000174024:;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017403cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017403c:;
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x150ull; ST32(ea, (uint32_t)x8); }
L_7000174044:;
    { uint64_t ea = c->sp + 88; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0x50ull; c->v[10] = LD64(ea); }
    { uint64_t ea = c->sp + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 0x68ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0xa0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; return;
L_7000174068:;
    c->x[20] = (uint64_t)(0x7003184000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0x5f8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000174078ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000173d18; }
    x9 = (uint64_t)(0x700078c000ull);
    { uint64_t ea = x9 + 0xa50ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0x58ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 0x78ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 136; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = c->x[20] + 104; ST128(ea, c->v[0]); }
    x30 = 0x70001740a0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000173d18;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x70001740a4ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x70001740a8ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x70001740acull);
}
