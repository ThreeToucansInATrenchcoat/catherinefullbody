void f_7000188fa0(Cpu *c) {
    FN_ENTER(0x7000188fa0ull);
    extern int catherine_native_presentation_enabled(void);
    const uint64_t native_grid_caller=c->x[30];
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0x90ull);
    { uint64_t ea = c->sp + 64; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 0x50ull; ST64(ea, c->x[23]); }
    { uint64_t ea = c->sp + 96; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 112; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 128; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x80ull);
    c->x[23] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[23] + 0x80ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)x1, 0x2ull));
    x8 = (uint64_t)(c->x[23] + 0x10ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_7000189068; }
    if ((uint32_t)x1 != 0) { goto L_7000189048; }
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
    x30 = 0x7000189008ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018902cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
L_7000189040:;
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189048ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000189048:;
    { uint64_t ea = c->sp + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 0x50ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x90ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; return;
L_7000189068:;
    { uint64_t ea = x19 + 0x508ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000189048; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x310ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x7000189048ull: goto L_7000189048; case 0x7000189088ull: goto L_7000189088; case 0x70001891f0ull: goto L_70001891f0; case 0x7000189310ull: goto L_7000189310; case 0x7000189428ull: goto L_7000189428; case 0x7000189460ull: goto L_7000189460; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_7000189088:;
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4b0ull);
    c->pc = x8; x30 = 0x7000189098ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x160ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)c->x[22]); }
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    { uint64_t ea = x19 + 0x518ull; ST64(ea, x8); }
    x30 = 0x70001890c0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x530ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0u | 0x6ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x538ull; ST32(ea, (uint32_t)x9); }
    x30 = 0x70001890ecull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x8 + 0x968ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189110ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197d80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x6c8ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_7000189830; }
L_7000189120:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018912cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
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
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[1])[0];
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0x740ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    c->v[8] = 0x41200000ull;
    { uint64_t ea = x19 + 0x310ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x9 + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, c->x[10]); }
    c->v[9] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x9 + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); x9 = (uint64_t)(b); }
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    { uint64_t ea = x19 + 496; ST64(ea, c->x[10]); ST64(ea + 8, x9); }
    x9 = (uint32_t)(0u | 0x40000000ull);
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, (uint32_t)c->x[22]); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70001891d4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    x1 = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001891f0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001891f0:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001891fcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x950ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_HI)) { goto L_70001894e8; }
    if(catherine_high_refresh_active() && catherine_native_presentation_enabled() && !(c->fpcr&0xc00000u) && native_grid_caller==0x7000188f6cull && LD64(x19)==0x7000ac2e20ull && LD32(x19+0x148ull)==8u && !(LD8(0x7000d06360ull)&1u)) {
      uint32_t raw=LD32(0x70031cc1e8ull);float dt;memcpy(&dt,&raw,4);
      if(__builtin_isfinite(dt)&&dt>=0.f&&dt<=.1f&&!catherine_timing_tick())goto L_70001894e8;
    }
    { uint64_t ea = x19 + 0x530ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x8 - 0x2ull);
    { uint64_t ea = x19 + 0x518ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018925c; }
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)(0u | 0x1ull);
    x9 = (uint32_t)((fc_sub32(&F, CC_GT)) ? (uint32_t)x9 : (uint32_t)(-(uint32_t)x9));
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x518ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[1] = 0u;
    VW(vu64, 1, 2, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 4, VREG(vu64, 1) | VREG(vu64, 1));
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x8 + 0x968ull; c->v[3] = LD32(ea); }
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018925cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018925c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189268ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18dull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) != 0) { goto L_70001894e8; }
    { uint64_t ea = x19 + 0x538ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x8 - 0x3ull);
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, 0x1ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_GE)) ? (uint32_t)x9 : (uint32_t)(~0u));
    if ((uint32_t)x9 == 0) { goto L_70001892c4; }
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0xbe0ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001892c4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001892c4:;
    { uint64_t ea = x19 + 0x534ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x51cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    if (fc_sub32(&F, CC_LE)) { goto L_70001894e4; }
    x9 = (uint32_t)(0u | 0x1ull);
L_70001892dc:;
    FP_SETS(1, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x51cull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0xbe0ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018930cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_70001894e8;
L_7000189310:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018931cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xf8ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_70001893ac; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4b0ull);
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000189344ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_70001893ac; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018935cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x8 + 0x968ull; c->v[3] = LD32(ea); }
    c->v[2] = 0xc0000000ull;
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    x30 = 0x7000189398ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) != 0) { goto L_70001893ac; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001893acull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001893ac:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001893b8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa0cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_7000189048; }
    { uint64_t ea = x19 + 0x51cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[8] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x164ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint64_t)(x19 + 0x158ull);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x168ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70001893f8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197550(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[3] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 4, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | 0ull);
    x30 = 0x700018941cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000197d80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)x8); }
    goto L_7000189048;
L_7000189428:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189434ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000189048; }
    x8 = (uint32_t)(0x5ull);
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018945cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000189048;
L_7000189460:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018946cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41200000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_7000189048; }
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000189484ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000195d40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    x1 = (uint64_t)(c->sp + 0x0ull);
    { uint64_t ea = x8 + 0x650ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x960ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x10ull; c->v[0] = LD128(ea); }
    x9 = (uint64_t)(0x700071a000ull);
    x9 = (uint64_t)(x9 + 0x1e8ull);
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = x9; sl_lds(c, 2, 1, 1, 1, ea); }
    x8 = (uint64_t)(x8 + 0x10ull);
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = c->sp + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x78ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x70001894ccull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000189048;
L_70001894e4:;
    if (((x9 >> 31) & 1) != 0) { goto L_7000189828; }
L_70001894e8:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001894f4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xcacull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_LT)) { goto L_700018967c; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4b0ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018951cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018967c; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x7000189534ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x498ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    if (c->x[20] == 0) { goto L_7000189560; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xee0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 16; uint64_t v = LD64(ea); c->x[20] = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700018955cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x64ull; ST32(ea, (uint32_t)c->x[21]); }
L_7000189560:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018956cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000189570ull; c->x[30] = x30; f_7000138860(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_70001895f8; }
    { uint64_t ea = x19 + 0x518ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189584ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x2ull);
    (void)(fsub32(&F, (uint32_t)c->x[20], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001895f8; }
    { uint64_t ea = x19 + 0x51cull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001895a4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[20], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001895f8; }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001895c0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x3ull);
    (void)(fsub32(&F, (uint32_t)c->x[20], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001895f8; }
    { uint64_t ea = x19 + 0x14full; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) != 0) { goto L_70001895f8; }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001895e4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_70001895f8; }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x40ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_70001895f8:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 6) & 1) != 0) { goto L_7000189608; }
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_7000189628;
L_7000189608:;
    { uint64_t ea = x19 + 0x530ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x2ull);
    { uint64_t ea = x19 + 0x518ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x538ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x534ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x51cull; ST32(ea, (uint32_t)x9); }
    x8 = (uint32_t)((uint32_t)x8 - 0x2ull);
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x8); }
L_7000189628:;
    x8 = (uint32_t)((uint32_t)x8 + 0x3ull);
    { uint64_t ea = x19 + 0x520ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    x1 = (uint64_t)(x19 + 0x510ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000189650ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000197350(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x518ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)((uint32_t)x8 + 0x2ull);
    { uint64_t ea = x19 + 0x520ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[3] = (uint32_t)((uint32_t)x8 + 0x4ull);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x51cull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    c->x[4] = (uint32_t)(0u | 0x800ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[5] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018967cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001997a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018967c:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000189688ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_LT)) { goto L_7000189048; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x19 + 0x4b0ull);
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001896a8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000189048; }
    { uint64_t ea = x19 + 0x4b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001896c0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x518ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x2ull);
    c->v[4] = 0x0ull;
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x51cull; c->v[1] = LD32(ea); }
    { uint64_t ea = x8 + 0x0ull; c->v[2] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 2, 1);
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    { uint64_t ea = x19 + 0x520ull; c->v[3] = LD32(ea); }
    x8 = (uint32_t)(0u | 0x3ull);
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[0])[0];
    c->v[0] = 0x3f000000ull;
    FP_SETS(3, fromint_s(c, VS32(3), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 8, 2, 0);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[1])[0];
    fp_op_s(c, FOP_MUL, 1, 2, 3);
    fp_op_s(c, FOP_SUB, 0, 1, 8);
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x19 + 0x508ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    c->x[2] = (uint64_t)(c->sp + 0x20ull);
    { uint64_t ea = c->sp + 0x30ull; ST128(ea, c->v[4]); }
    { uint64_t ea = c->sp + 0x38ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700018973cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x34ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 8, 0);
    c->v[8] = 0u;
    { uint64_t ea = c->sp + 0x34ull; ST32(ea, VS32(0)); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0xcull);
    c->x[2] = (uint64_t)(c->sp + 0x20ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000189764ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000189770ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700018978cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((c->x[20] >> 6) & 1) != 0) { goto L_70001897d8; }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70001897a4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001897ccull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | x19);
    goto L_7000189818;
L_70001897d8:;
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x80ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[20] = (uint64_t)(x19 + 0x158ull);
    c->x[21] = (uint32_t)(0x5ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000189810ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | (uint32_t)c->x[21]);
L_7000189818:;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[2] = (uint64_t)(0ull | c->x[20]);
    goto L_7000189040;
L_7000189828:;
    x9 = (uint32_t)(0xffffffffull);
    goto L_70001892dc;
L_7000189830:;
    c->x[21] = (uint64_t)(0x7003185000ull);
    c->x[21] = (uint64_t)(c->x[21] + 0x6c8ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x7000189840ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000189120; }
    x8 = (uint64_t)(0x7000790000ull);
    { uint64_t ea = x8 + 0xfc0ull; c->v[0] = LD128(ea); }
    x9 = (uint64_t)(0x7000787000ull);
    { uint64_t ea = c->x[21] + 120; ST128(ea, c->v[0]); }
    { uint64_t ea = x9 + 0xfa0ull; c->v[0] = LD128(ea); }
    c->x[10] = (uint64_t)(c->x[23] + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    { uint64_t ea = c->x[21] + 0x68ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[21] + 0x88ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[21] + 152; ST128(ea, c->v[0]); }
    x30 = 0x7000189870ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000189120;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x7000189874ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x7000189878ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x700018987cull);
}