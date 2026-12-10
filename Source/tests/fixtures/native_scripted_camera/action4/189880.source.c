void f_7000189880(Cpu *c) {
    FN_ENTER(0x7000189880ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0x170ull);
    { uint64_t ea = c->sp + 0x100ull; ST64(ea, VS64(10)); }
    { uint64_t ea = c->sp + 264; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 0x118ull; ST64(ea, c->x[28]); }
    { uint64_t ea = c->sp + 288; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = c->sp + 304; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = c->sp + 320; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 336; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 352; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x160ull);
    c->x[21] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[21] + 0x80ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x650ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)x1, 0x2ull));
    { uint64_t ea = c->x[29] - 128; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = c->x[29] - 160; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_7000189998; }
    if ((uint32_t)x1 != 0) { goto L_700018996c; }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffffdull);
    { uint64_t ea = x19 + 0x540ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x600ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000189908ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    c->x[21] = (uint32_t)(0u | 0x2ull);
    x30 = 0x7000189930ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018994cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x560ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000189964ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002504b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint32_t)(((uint32_t)c->x[21] & 0xfffffffeull) | ((((uint32_t)c->x[21] & 0xfffffffeull) | ((uint32_t)x0 & 0x1ull)) & 0x1ull));
    { uint64_t ea = x19 + 0x56cull; ST32(ea, (uint32_t)c->x[21]); }
L_700018996c:;
    { uint64_t ea = c->sp + 264; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0x100ull; c->v[10] = LD64(ea); }
    { uint64_t ea = c->sp + 352; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 336; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 0x118ull; uint64_t v = LD64(ea); c->x[28] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 320; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = c->sp + 304; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = c->sp + 288; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x170ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; return;
L_7000189998:;
    { uint64_t ea = x19 + 0x540ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700018996c; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x328ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x70001899b8ull: goto L_70001899b8; case 0x7000189b44ull: goto L_7000189b44; case 0x7000189b60ull: goto L_7000189b60; case 0x7000189d6cull: goto L_7000189d6c; case 0x7000189f04ull: goto L_7000189f04; case 0x700018a490ull: goto L_700018a490; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_70001899b8:;
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4c0ull);
    c->pc = x8; x30 = 0x70001899c8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x540ull; ST32(ea, (uint32_t)c->x[22]); }
    x30 = 0x70001899dcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 - 0x2ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint64_t)(x19 + 0x548ull);
    { uint64_t ea = x19 + 0x550ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70001899f8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x554ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000189a10ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x3f800000ull;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[1] = 0u;
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + 0x558ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000189a38ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000189a54ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x6d0ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018a7a4; }
L_7000189a64:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189a70ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[3] = LD32(ea); }
    { uint64_t ea = x0 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    c->v[0] = 0x0ull;
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x0 + 0x10ull; c->v[1] = LD32(ea); }
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[2])[0];
    c->v[8] = 0x41200000ull;
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    c->v[9] = 0u;
    { uint64_t ea = c->x[29] - 112; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[29] - 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0x780ull);
    { uint64_t ea = x19 + 0x310ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, c->x[10]); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x9 + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0x6ull);
    { uint64_t ea = x19 + 496; ST64(ea, x9); ST64(ea + 8, c->x[10]); }
    c->x[10] = (uint32_t)(0u | 0x3f800000ull);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, (uint32_t)c->x[22]); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)c->x[10]); }
    x30 = 0x7000189b28ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189b44ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000189b44:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189b50ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018996c; }
L_7000189b54:;
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x540ull; ST32(ea, (uint32_t)x8); }
    goto L_700018996c;
L_7000189b60:;
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x19 + 0x540ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x560ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x568ull; ST32(ea, 0u); }
    x30 = 0x7000189b8cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    c->v[8] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    x1 = (uint64_t)(x19 + 0x548ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189bb0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x7ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189bd4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x7ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189bf0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4c0ull);
    c->pc = x8; x30 = 0x7000189c00ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint64_t)(0x7000720000ull);
    x1 = (uint64_t)(x1 + 0x49eull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000189c18ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x7000189c24ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x580ull);
    x1 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x7000189c30ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008abf0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x588ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000189c60; }
    x0 = (uint64_t)(c->sp + 0x40ull);
    x1 = (uint64_t)(c->x[29] - 0x80ull);
    x30 = 0x7000189c44ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0u;
    x1 = (uint32_t)(0u | 0xfull);
    c->x[2] = (uint64_t)(c->x[29] - 0x80ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000189c5cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x570ull; ST64(ea, x0); }
L_7000189c60:;
    x0 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x7000189c68ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x6d8ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018a7e8; }
L_7000189c78:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189c84ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[3] = LD32(ea); }
    { uint64_t ea = x0 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    c->v[0] = 0x0ull;
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x0 + 0x10ull; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[2])[0];
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 112; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[29] - 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x318ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0x800ull);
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
    { uint64_t ea = x19 + 0x270ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x19 + 0x278ull; ST64(ea, c->x[11]); }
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
L_7000189d6c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189d78ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa0cull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_HI)) { goto L_700018a56c; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189d94ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x8 - 0x2ull);
    { uint64_t ea = x19 + 0x550ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000189dfc; }
    { uint64_t ea = x19 + 0x560ull; c->v[0] = LD32(ea); }
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)(0u | 0x1ull);
    x9 = (uint32_t)((fc_sub32(&F, CC_GT)) ? (uint32_t)x9 : (uint32_t)(-(uint32_t)x9));
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_7000189dfc; }
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x550ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    { uint64_t ea = x19 + 0x560ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[1] = 0u;
    { uint64_t ea = x8 + 0x714ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 4, VREG(vu64, 1) | VREG(vu64, 1));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189dfcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000189dfc:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189e08ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18dull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_700018a520; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189e1cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x558ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_GE)) ? (uint32_t)x9 : (uint32_t)(~0u));
    if ((uint32_t)x9 == 0) { goto L_7000189e84; }
    { uint64_t ea = x19 + 0x568ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_7000189e84; }
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x558ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    { uint64_t ea = x19 + 0x568ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0x714ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189e84ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000189e84:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189e90ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x554ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0u | (uint32_t)~(uint32_t)x8);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)c->x[10]);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    if (fc_sub32(&F, CC_LE)) { goto L_700018a50c; }
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x564ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_700018a520; }
L_7000189eb8:;
    FP_SETS(1, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x554ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    { uint64_t ea = x19 + 0x564ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0x714ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189ef4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x560ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700018a52c; }
    goto L_700018a738;
L_7000189f04:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189f10ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41200000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018a0c4; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4c0ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000189f34ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018a0c4; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000189f4cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x600ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018a0c4; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x600ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint64_t)(0x7000720000ull);
    x1 = (uint64_t)(x1 + 0x49eull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000189f78ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x7000189f84ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018a078; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x588ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018a078; }
    { uint64_t ea = x19 + 0x570ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018a078; }
    c->x[20] = (uint64_t)(x19 + 0x580ull);
    x1 = (uint64_t)(c->x[29] - 0x80ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000189fbcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(c->sp + 0x0ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[21] = (uint64_t)(c->sp + 0x0ull);
    x30 = 0x7000189fccull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b1b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 16; u128 a = LD128(ea), b = LD128(ea + 16); c->v[5] = a; c->v[0] = b; }
    x8 = (uint32_t)(0xbd30ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33bb0000ull);
    c->v[3] = 0x0ull;
    VW(vu32, 1, 1, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xbd30ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb3bb0000ull);
    VW(vu32, 1, 2, (vu32){} + (uint32_t)x8);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    x8 = (uint64_t)(c->x[29] - 0xa0ull);
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 5), VREG(vf32, 4), (vf32){});
    x1 = (uint64_t)(c->x[21] + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 5), VREG(vf32, 3), (vf32){});
    x0 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 5), VREG(vf32, 0), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 5), VREG(vf32, 1), (vf32){});
    { uint64_t ea = c->sp + 0x30ull; c->v[5] = LD128(ea); }
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 5), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 5), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 5), (vf32){});
    { uint64_t ea = c->sp + 16; ST128(ea, c->v[3]); ST128(ea + 16, c->v[0]); }
    { uint64_t ea = c->sp + 0x30ull; ST128(ea, c->v[1]); }
    x30 = 0x700018a034ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0u;
    x1 = (uint32_t)(0u | 0xeull);
    c->x[2] = (uint64_t)(c->x[29] - 0x80ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018a04cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(c->x[29] - 0x80ull);
    c->x[20] = (uint64_t)(0ull | x0);
    x30 = 0x700018a058ull; c->x[1] = x1; c->x[30] = x30; f_700019e010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(c->x[29] - 0xa0ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700018a064ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019e070(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x570ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x888900000000ull);
    x9 = (uint64_t)((x9 & 0xffffffffffffull) | 0x3d08000000000000ull);
    { uint64_t ea = x8 + 92; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x570ull; ST64(ea, 0ull); }
L_700018a078:;
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a0a0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a0bcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x700018a0c4ull; c->x[0] = x0; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018a0c4:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a0d0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41c80000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018a398; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4c0ull);
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a0f4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018a398; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a10cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x600ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018a398; }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0xc88ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x600ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = c->sp + 0x40ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[9] = LD32(ea); }
    c->x[25] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[25] + 0xc90ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    c->v[10] = 0x41f00000ull;
    c->x[23] = (uint32_t)(0u | 0u);
    c->x[24] = (uint32_t)(0u | 0u);
    c->x[20] = (uint32_t)(0x25ull);
    c->x[26] = (uint32_t)(0x8260ull);
    c->x[26] = (uint32_t)((c->x[26] & 0xffffffff0000ffffull) | 0x70000ull);
L_700018a15c:;
    { uint64_t ea = x19 + 0x550ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint32_t)((uint32_t)x8 + 0x2ull);
    { uint64_t ea = x19 + 0x554ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x558ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[24] + (uint32_t)x8);
    c->x[2] = (uint32_t)((uint32_t)x8 - 0x5ull);
    x30 = 0x700018a17cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019cdb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_700018a254; }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xf0ull; uint64_t v = LD8(ea); c->x[21] = (uint64_t)(v); }
    if ((uint32_t)c->x[21] == 0) { goto L_700018a264; }
    { uint64_t ea = x8 + 0x108ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    { uint64_t ea = x8 + 0x10cull; uint64_t v = LD32(ea); c->x[11] = (uint64_t)(v); }
    FP_SETS(2, fromint_s(c, (uint32_t)c->x[11], 32, 0, 0));
    c->v[1] = 0x0ull;
    { uint64_t ea = x8 + 0x110ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint64_t)(c->x[29] - 0x80ull);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[23] = (uint32_t)(0u | 0x1ull);
    fp_op_s(c, FOP_MUL, 0, 9, 0);
    ((sa32 *)&c->v[1])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 9, 2);
    ((sa32 *)&c->v[1])[1] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 9, 3);
    ((sa32 *)&c->v[1])[2] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = c->x[25] + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[24], 32, 0, 0));
    fp_op_s(c, FOP_DIV, 8, 0, 10);
    { uint64_t ea = c->x[10] + c->x[26]; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x10ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 72; ST32(ea, (uint32_t)x9); ST32(ea + 4, (uint32_t)c->x[11]); }
    { uint64_t ea = c->sp + 0x50ull; ST32(ea, (uint32_t)x8); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = c->x[29] - 112; ST128(ea, c->v[1]); }
    x30 = 0x700018a1fcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[22]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x700018a208ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700015a4c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018a254; }
    x0 = (uint64_t)(0ull | c->x[22]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x700018a218ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000159380(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_700018a244; }
    c->x[23] = (uint64_t)(0ull | x0);
L_700018a220:;
    { uint64_t ea = c->x[23] + 0x18ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    { uint64_t ea = c->x[23] + 0x30ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    if (x1 == 0) { goto L_700018a240; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a240ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001999a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018a240:;
    if (c->x[23] != 0) { goto L_700018a220; }
L_700018a244:;
    x0 = (uint64_t)(0ull | c->x[22]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x700018a250ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000158ef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[23] = (uint32_t)(0u | 0x1ull);
L_700018a254:;
    c->x[24] = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[24], 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700018a15c; }
    goto L_700018a2ec;
L_700018a264:;
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[24], 32, 0, 0));
    fp_op_s(c, FOP_DIV, 8, 0, 10);
    { uint64_t ea = x8 + 0x108ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x110ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x1 = (uint64_t)(c->sp + 0x40ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = c->sp + 0x48ull; ST64(ea, x9); }
    { uint64_t ea = c->sp + 0x50ull; ST32(ea, (uint32_t)x8); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700018a290ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001995b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 72; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = c->sp + 0x50ull; c->v[2] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    c->v[3] = 0x0ull;
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 9, 0);
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    c->x[2] = (uint64_t)(c->x[29] - 0x80ull);
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 9, 1);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 9, 2);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = c->x[29] - 112; ST128(ea, c->v[3]); }
    c->x[23] = (uint32_t)(0u | 0x1ull);
    x30 = 0x700018a2e0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[24] = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[24], 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700018a15c; }
L_700018a2ec:;
    if ((uint32_t)c->x[23] == 0) { goto L_700018a338; }
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[21] = (uint32_t)(0x9ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a31cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a338ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018a338:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a344ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x700018a348ull; c->x[30] = x30; f_7000138860(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018a398; }
    { uint64_t ea = x19 + 0x550ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint32_t)((uint32_t)x8 + 0x2ull);
    x30 = 0x700018a360ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[20], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018a398; }
    { uint64_t ea = x19 + 0x554ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x700018a380ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[20], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_700018a398; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0xc0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018a398:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a3a4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x400ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018a3d0; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4c0ull);
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a3ccull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018a4e0; }
L_700018a3d0:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a3dcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x7c4ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018996c; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4c0ull);
    x1 = (uint32_t)(0u | 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a404ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018996c; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a41cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)c->x[10]);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x558ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x168ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[8] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x554ull; uint64_t v = LD32(ea); c->x[11] = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x9 = (uint32_t)(0x5ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x540ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x164ull; ST32(ea, (uint32_t)c->x[11]); }
    x30 = 0x700018a470ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0xaull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018a48cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018996c;
L_700018a490:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a49cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018996c; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint32_t)(0u | 0x2ull);
    x30 = 0x700018a4c0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018a4ccull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)c->x[20]); }
    goto L_700018996c;
L_700018a4e0:;
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a4f4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x56cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x8 - 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    { uint64_t ea = x19 + 0x56cull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LT)) { goto L_700018996c; }
    goto L_7000189b54;
L_700018a50c:;
    if (((x9 >> 31) & 1) == 0) { goto L_700018a520; }
    x9 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x564ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_7000189eb8; }
L_700018a520:;
    { uint64_t ea = x19 + 0x560ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700018a738; }
L_700018a52c:;
    { uint64_t ea = x19 + 0x564ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700018a76c; }
L_700018a538:;
    { uint64_t ea = x19 + 0x568ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700018a56c; }
L_700018a544:;
    x30 = 0x700018a548ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x568ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x568ull; ST32(ea, VS32(0)); }
L_700018a56c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a578ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_LT)) { goto L_700018a624; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4c0ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a598ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018a624; }
    { uint64_t ea = x19 + 0x4c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018a5b0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x550ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)((uint32_t)x8 + 0x2ull);
    { uint64_t ea = x19 + 0x554ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x558ull; uint64_t v = LD32(ea); c->x[3] = (uint64_t)(v); }
    c->x[2] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018a5ccull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019c010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_700018a624; }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 0x550ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x5c0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x554ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0x40000000ull;
    c->v[2] = 0u;
    c->x[11] = (uint32_t)(0u | 0x3f800000ull);
    x1 = (uint32_t)((uint32_t)x8 + 0x2ull);
    x8 = (uint64_t)(x9 + 0x10ull);
    c->x[3] = (uint32_t)(0u | (uint32_t)x0);
    c->x[2] = (uint32_t)((uint32_t)c->x[10] + 0x1ull);
    { uint64_t ea = c->sp + 64; ST64(ea, x8); ST64(ea + 8, c->x[11]); }
    x8 = (uint64_t)(0ull | 0x3f80000000000000ull);
    c->x[4] = (uint64_t)(c->sp + 0x40ull);
    c->x[5] = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[6] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = c->sp + 0x50ull; ST64(ea, x8); }
    x30 = 0x700018a624ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000199ce0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018a624:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018a630ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018a674; }
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x540ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0x5ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018a658ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    x1 = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018a674ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018a674:;
    { uint64_t ea = x19 + 0x588ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018996c; }
    { uint64_t ea = x19 + 0x570ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700018996c; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x580ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x8 = (uint64_t)(x8 + 0x10ull);
    x1 = (uint64_t)(c->x[29] - 0x80ull);
    { uint64_t ea = c->sp + 0x40ull; ST64(ea, x8); }
    x30 = 0x700018a6a4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(c->sp + 0x40ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[21] = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x700018a6b4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b1b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 80; u128 a = LD128(ea), b = LD128(ea + 16); c->v[5] = a; c->v[0] = b; }
    x8 = (uint32_t)(0xbd30ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33bb0000ull);
    c->v[3] = 0x0ull;
    VW(vu32, 1, 1, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xbd30ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb3bb0000ull);
    VW(vu32, 1, 2, (vu32){} + (uint32_t)x8);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    x8 = (uint64_t)(c->x[29] - 0xa0ull);
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 5), VREG(vf32, 4), (vf32){});
    x1 = (uint64_t)(c->x[21] + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 5), VREG(vf32, 3), (vf32){});
    x0 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 5), VREG(vf32, 0), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 5), VREG(vf32, 1), (vf32){});
    { uint64_t ea = c->sp + 0x70ull; c->v[5] = LD128(ea); }
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 5), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 5), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 5), (vf32){});
    { uint64_t ea = c->sp + 80; ST128(ea, c->v[3]); ST128(ea + 16, c->v[0]); }
    { uint64_t ea = c->sp + 0x70ull; ST128(ea, c->v[1]); }
    x30 = 0x700018a71cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x570ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(c->x[29] - 0x80ull);
    x30 = 0x700018a728ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019e010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x570ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(c->x[29] - 0xa0ull);
    x30 = 0x700018a734ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019e070(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018996c;
L_700018a738:;
    x30 = 0x700018a73cull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x560ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x560ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x564ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700018a538; }
L_700018a76c:;
    x30 = 0x700018a770ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x564ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x564ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x568ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_GT)) { goto L_700018a544; }
    goto L_700018a56c;
L_700018a7a4:;
    c->x[20] = (uint64_t)(0x7003185000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0x6d0ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700018a7b4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000189a64; }
    x8 = (uint64_t)(0x700078b000ull);
    x9 = (uint64_t)(0x700078e000ull);
    { uint64_t ea = x9 + 0x1a0ull; c->v[1] = LD128(ea); }
    { uint64_t ea = x8 + 0xa30ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(c->x[21] + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0xa0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0xc0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[20] + 0xb0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[20] + 0xd0ull; ST128(ea, c->v[1]); }
    x30 = 0x700018a7e4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000189a64;
L_700018a7e8:;
    c->x[20] = (uint64_t)(0x7003185000ull);
    c->x[20] = (uint64_t)(c->x[20] + 0x6d8ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700018a7f8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000189c78; }
    c->x[10] = (uint64_t)(0x700078f000ull);
    { uint64_t ea = c->x[10] + 0x900ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(0x700078e000ull);
    { uint64_t ea = c->x[10] + 0x1a0ull; c->v[1] = LD128(ea); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    x9 = (uint64_t)(c->x[20] + 0x128ull);
    { uint64_t ea = c->x[20] + 0x118ull; ST64(ea, x8); }
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    x9 = (uint64_t)(c->x[20] + 0x148ull);
    { uint64_t ea = c->x[20] + 0x138ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[1]); }
    x9 = (uint64_t)(c->x[20] + 0x168ull);
    { uint64_t ea = c->x[20] + 0x158ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    x9 = (uint64_t)(c->x[20] + 0x188ull);
    { uint64_t ea = c->x[20] + 0x178ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[1]); }
    x9 = (uint64_t)(c->x[20] + 0x1a8ull);
    { uint64_t ea = c->x[20] + 0x198ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    x9 = (uint64_t)(c->x[20] + 0x1c8ull);
    { uint64_t ea = c->x[20] + 0x1b8ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[1]); }
    x9 = (uint64_t)(c->x[20] + 0x1e8ull);
    { uint64_t ea = c->x[20] + 0x1d8ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[20] + 0x1f8ull; ST64(ea, x8); }
    x8 = (uint64_t)(c->x[20] + 0x208ull);
    { uint64_t ea = x8 + 0x0ull; ST128(ea, c->v[1]); }
    x30 = 0x700018a878ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000189c78;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x700018a87cull);
}
