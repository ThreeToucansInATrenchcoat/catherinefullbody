void f_700017ec70(Cpu *c) {
    FN_ENTER(0x700017ec70ull);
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
    if (fc_sub32(&F, CC_EQ)) { goto L_700017ed54; }
    (void)(fsub32(&F, (uint32_t)x1, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700017edb0; }
    if ((uint32_t)x1 != 0) { goto L_700017fbc0; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xd90ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700017ece4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x150ull; ST32(ea, 0u); }
    x30 = 0x700017ed04ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017ed28ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017ed44ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x510ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x538ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x530ull; ST64(ea, 0ull); }
    goto L_700017fbc0;
L_700017ed54:;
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
    x30 = 0x700017ed90ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022a650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700017fbc0; }
    { uint64_t ea = x19 + 0x140ull; c->v[0] = LD32(ea); }
    c->v[1] = 0x40a00000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_700017fbc0; }
    x8 = (uint32_t)(0x40a00000ull);
    { uint64_t ea = x19 + 0x140ull; ST32(ea, (uint32_t)x8); }
    goto L_700017fbc0;
L_700017edb0:;
    { uint64_t ea = x19 + 0x510ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700017fbc0; }
    x9 = (uint64_t)(0x70007ca000ull);
    x9 = (uint64_t)(x9 + 0xf48ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x700017edd0ull: goto L_700017edd0; case 0x700017eec0ull: goto L_700017eec0; case 0x700017efa0ull: goto L_700017efa0; case 0x700017f0e8ull: goto L_700017f0e8; case 0x700017fbc0ull: goto L_700017fbc0; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700017edd0:;
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4d0ull);
    c->pc = x8; x30 = 0x700017ede0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x160ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[23] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)c->x[23]); }
    { uint64_t ea = x19 + 0x520ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7003184000ull);
    x8 = (uint64_t)(x8 + 0xd08ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700017fbe4; }
L_700017ee08:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017ee14ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0xc98ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x0ull; c->v[3] = LD32(ea); }
    { uint64_t ea = c->sp + 32; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    c->v[0] = 0x0ull;
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x8); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->sp + 0x28ull; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[2])[0];
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    c->x[10] = (uint64_t)(0x7003184000ull);
    c->x[10] = (uint64_t)(c->x[10] + 0xd80ull);
    { uint64_t ea = c->sp + 0x40ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->sp + 0x48ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    { uint64_t ea = c->sp + 0x40ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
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
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, (uint32_t)c->x[23]); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700017eec0:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017eeccull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xa38ull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_HI)) { goto L_700017f338; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017eee8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    { uint64_t ea = c->sp + 0x20ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_EQ)) { goto L_700017ef54; }
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)(0u | 0x1ull);
    x9 = (uint32_t)((fc_sub32(&F, CC_GT)) ? (uint32_t)x9 : (uint32_t)(-(uint32_t)x9));
    { uint64_t ea = c->sp + 0x20ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_700017ef54; }
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    { uint64_t ea = x19 + 0x530ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[1] = 0u;
    { uint64_t ea = x8 + 0x714ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 4, VREG(vu64, 1) | VREG(vu64, 1));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017ef54ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017ef54:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017ef60ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18dull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_700017f2ec; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017ef74ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x164ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    (void)(fsub32(&F, (uint32_t)x9, 0x2ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700017f1b8; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017ef98ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); c->x[23] = (uint64_t)(v); }
    goto L_700017f1bc;
L_700017efa0:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017efacull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x344ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017f000; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017efd4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700017f000; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017efecull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700017f000:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f00cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xae4ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017f070; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f034ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700017f070; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f04cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f06cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x150ull; ST32(ea, 0u); }
L_700017f070:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f07cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa04ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017fbc0; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xd90ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700017f0a8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001978d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x3f800000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f0c0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    c->v[1] = 0u;
    x8 = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x510ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700017f0e4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019a410(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700017fbc0;
L_700017f0e8:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f0f4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x40e00000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017fbc0; }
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
    x30 = 0x700017f17cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f194ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700017f1a0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x8); }
    goto L_700017fbc0;
L_700017f1b8:;
    c->x[23] = (uint32_t)((uint32_t)x8 + 0x2ull);
L_700017f1bc:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f1c8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_GT)) { goto L_700017f1e8; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f1e4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[20] = (uint64_t)(0ull | x0);
L_700017f1e8:;
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LE)) { goto L_700017f24c; }
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_700017f264; }
L_700017f214:;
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
    x30 = 0x700017f248ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700017f264;
L_700017f24c:;
    if (((x9 >> 31) & 1) == 0) { goto L_700017f264; }
    x9 = (uint32_t)(0xffffffffull);
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_700017f214; }
L_700017f264:;
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | (uint32_t)~(uint32_t)x8);
    x9 = (uint32_t)((uint32_t)c->x[23] + (uint32_t)x9);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LE)) { goto L_700017f2d4; }
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_700017f2ec; }
L_700017f290:;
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
    x30 = 0x700017f2c4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700017f2f8; }
    goto L_700017f430;
L_700017f2d4:;
    if (((x9 >> 31) & 1) == 0) { goto L_700017f2ec; }
    x9 = (uint32_t)(0xffffffffull);
    { uint64_t ea = c->sp + 0x24ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_700017f290; }
L_700017f2ec:;
    { uint64_t ea = x19 + 0x530ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700017f430; }
L_700017f2f8:;
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700017f464; }
L_700017f304:;
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700017f338; }
L_700017f310:;
    x30 = 0x700017f314ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u))
        c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x538ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x538ull; ST32(ea, VS32(0)); }
L_700017f338:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f344ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_LT)) { goto L_700017f4b4; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f364ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700017f4b4; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f37cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x53cull; ST32(ea, 0u); }
    x30 = 0x700017f38cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700017f39cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_GT)) { goto L_700017f49c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f3b0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_700017f49c; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x40ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[20] = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700017f3dcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700017f3f4; }
    { uint64_t ea = x0 + 16; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x400ull);
    c->pc = x8; x30 = 0x700017f3f4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017f3f4:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x53cull; ST32(ea, (uint32_t)c->x[20]); }
    x30 = 0x700017f404ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_700017f424; }
    c->x[20] = (uint64_t)(0ull | x0);
    x30 = 0x700017f414ull; c->x[8] = x8; c->x[30] = x30; f_7000139ff0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700017f424; }
    { uint64_t ea = c->x[20] + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0xc0ull));
    if (fc_logic32(&F, CC_EQ)) { goto L_700017f4b4; }
L_700017f424:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x53cull; ST32(ea, (uint32_t)x8); }
    goto L_700017f4b4;
L_700017f430:;
    x30 = 0x700017f434ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u))
        c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x530ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x530ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x534ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700017f304; }
L_700017f464:;
    x30 = 0x700017f468ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u))
        c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x534ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x534ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x538ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700017f310; }
    goto L_700017f338;
L_700017f49c:;
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x1 = (uint32_t)(0u | 0x3ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700017f4b4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017f4b4:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f4c0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbd0ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017f72c; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4d0ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f4e8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700017f72c; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f500ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    if (c->x[20] == 0) { goto L_700017f52c; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xee0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 16; uint64_t v = LD64(ea); c->x[20] = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700017f528ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x64ull; ST32(ea, (uint32_t)c->x[23]); }
L_700017f52c:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f53cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((c->x[20] >> 6) & 1) != 0) { goto L_700017f580; }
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
    x30 = 0x700017f570ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019d890(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_700017f5cc; }
    { uint64_t ea = c->sp + 0x28ull; ST32(ea, (uint32_t)x0); }
    goto L_700017f5fc;
L_700017f580:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x520ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700017f5a8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) == 0) { goto L_700017f61c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f5bcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x193ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) == 0) { goto L_700017f61c; }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_700017f614;
L_700017f5cc:;
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    x1 = (uint64_t)(c->sp + 0x18ull);
    c->x[2] = (uint64_t)(c->sp + 0x0ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x8); }
    x30 = 0x700017f5e4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019cca0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_700017f5fc; }
    { uint64_t ea = c->sp + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x8ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = c->x[20] + 0x0ull; ST64(ea, x8); }
L_700017f5fc:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x520ull; ST64(ea, x9); }
    x9 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x9 = (uint32_t)((uint32_t)x9 - 0x1ull);
    { uint64_t ea = x19 + 0x524ull; ST32(ea, (uint32_t)x9); }
L_700017f614:;
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = x19 + 0x528ull; ST32(ea, (uint32_t)x8); }
L_700017f61c:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    x1 = (uint64_t)(x19 + 0x518ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f63cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f648ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) == 0) { goto L_700017f688; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f65cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x193ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) == 0) { goto L_700017f688; }
    { uint64_t ea = x19 + 0x524ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x528ull; uint64_t v = LD32(ea); c->x[3] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[4] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f688ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000199650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017f688:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f694ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f6a4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f6b4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[4] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f6dcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000199650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f6e8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f6f8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[21] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700017f70cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[4] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f72cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000199650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017f72c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f738ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x360ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700017fbc0; }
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
    x30 = 0x700017f7d0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) != 0) { goto L_700017f974; }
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
    x30 = 0x700017f840ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f860ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017f87cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003184000ull);
    x8 = (uint64_t)(x8 + 0xd10ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700017fc28; }
L_700017f88c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f898ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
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
    c->x[10] = (uint64_t)(c->x[10] + 0xdc0ull);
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
    x30 = 0x700017f950ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f95cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700017f970ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700017fbb8;
L_700017f974:;
    { uint64_t ea = x19 + 0x53cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f98cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) != 0) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f9a0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) != 0) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f9b4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f9c4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); c->x[22] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017f9d4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700017f9f0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fa04ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fa14ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700017fa28ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700017fa44ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fa58ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fa68ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x2ull);
    x30 = 0x700017fa7cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700017fa98ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017faacull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fabcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x3ull);
    x30 = 0x700017fad0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700017faecull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fb00ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700017fb04ull; c->x[30] = x30; f_700013a110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700017fb6c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fb14ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1full);
    x30 = 0x700017fb1cull; c->x[1] = x1; c->x[30] = x30; f_70001338b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700017fb28ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x190ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    c->x[21] = (uint32_t)(0x5ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    { uint64_t ea = x0 + 0x190ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0x23cull; ST32(ea, 0u); }
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017fb60ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    goto L_700017fba4;
L_700017fb6c:;
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x80ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700017fb9cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
L_700017fba4:;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700017fbb8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700017fbb8:;
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x150ull; ST32(ea, (uint32_t)x8); }
L_700017fbc0:;
    { uint64_t ea = c->sp + 88; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0x50ull; c->v[10] = LD64(ea); }
    { uint64_t ea = c->sp + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 0x68ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0xa0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; return;
L_700017fbe4:;
    c->x[20] = (uint64_t)(0x7003184000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0xd08ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700017fbf4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700017ee08; }
    x8 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x8 + 0x220ull; c->v[0] = LD128(ea); }
    x9 = (uint64_t)(0x7000786000ull);
    { uint64_t ea = c->x[20] + 120; ST128(ea, c->v[0]); }
    { uint64_t ea = x9 + 0x890ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(c->x[22] + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0x68ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0x88ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 152; ST128(ea, c->v[0]); }
    x30 = 0x700017fc24ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700017ee08;
L_700017fc28:;
    c->x[20] = (uint64_t)(0x7003184000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0xd10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700017fc38ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700017f88c; }
    x8 = (uint64_t)(0x7000790000ull);
    x9 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x9 + 0x230ull; c->v[1] = LD128(ea); }
    { uint64_t ea = x8 + 0x70ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(c->x[22] + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0xa0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0xc0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0xb0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[20] + 0xd0ull; ST128(ea, c->v[1]); }
    x30 = 0x700017fc68ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700017f88c;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x700017fc6cull);
}
