void f_70001a4bc0(Cpu *c) {
    FN_ENTER(0x70001a4bc0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x70ull);
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x48ull; uint64_t v = LD32(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = x0 + 64; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[22] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)x1, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a4c38; }
    if ((uint32_t)x1 != 0) { goto L_70001a4d20; }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x60ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x78ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x7cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x6cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x80ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x58ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a4d2c; }
    goto L_70001a502c;
L_70001a4c38:;
    { uint64_t ea = x19 + 0x68ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_70001a4c7c; }
    c->x[30] = 0x70001a4c48ull; c->x[8] = x8; c->x[19] = x19; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x68ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a4d2c; }
    goto L_70001a502c;
L_70001a4c7c:;
    { uint64_t ea = x19 + 0x6cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70001a4d20; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x8b8ull);
    // Only periodic rearm/wait states; preserve startup, initialcue and retirement.
    if ((x8==1u || x8==2u || x8==3u) && catherine_high_refresh_active() &&
        !(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick()) {
        c->sp=sp_; // Earlier original App/grid calls normally publish this callee frame.
        goto L_70001a5018;
    }
    c->x[21] = (uint64_t)(x19 + 0x38ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x8 + x9);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[24]);
    x8 = (uint32_t)(0u | (uint32_t)c->x[23]);
    x1 = (uint32_t)(0u | (uint32_t)c->x[22]);
    switch (x9) { case 0x70001a4cacull: goto L_70001a4cac; case 0x70001a4cd8ull: goto L_70001a4cd8; case 0x70001a4d4cull: goto L_70001a4d4c; case 0x70001a4da0ull: goto L_70001a4da0; case 0x70001a4de4ull: goto L_70001a4de4; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; c->pc = x9; __attribute__((musttail)) return rt_dispatch(c);
L_70001a4cac:;
    c->v[0] = 0x41200000ull;
    c->v[1] = 0u;
    x8 = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0xeull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[2] = (uint64_t)(0ull | c->x[21]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x6cull; ST32(ea, (uint32_t)x8); }
    c->x[30] = 0x70001a4cd0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 64; uint64_t a = LD32(ea), b = LD32(ea + 4); x1 = (uint64_t)(a); x8 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); c->x[3] = (uint64_t)(v); }
L_70001a4cd8:;
    c->x[2] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[4] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a4ce8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_70001a4e04; }
    x8 = (uint32_t)(0u | 0x3f000000ull);
    { uint64_t ea = x19 + 0x70ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 64; uint64_t a = LD32(ea), b = LD32(ea + 4); x1 = (uint64_t)(a); c->x[2] = (uint64_t)(b); }
    c->x[3] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[4] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a4d10ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_700019c930(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_70001a4f34; }
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x6cull; ST32(ea, (uint32_t)x8); }
L_70001a4d20:;
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a502c; }
L_70001a4d2c:;
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[23], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a502c; }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[24], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a502c; }
    x0 = (uint32_t)(0u | 0u);
    goto L_70001a5038;
L_70001a4d4c:;
    c->x[30] = 0x70001a4d50ull; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u)) {
        uint32_t periodic_bits=LD32(0x70031cc1e8ull),periodic_abs=periodic_bits&0x7fffffffu;
        if (periodic_abs>0x3dcccccdu || ((periodic_bits&0x80000000u)&&periodic_abs))
            c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,periodic_bits);
    }
    { uint64_t ea = x19 + 0x70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x19 + 0x70ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_HI)) { goto L_70001a4d90; }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x6cull; ST32(ea, (uint32_t)x8); }
L_70001a4d90:;
    x0 = (uint64_t)(0ull | c->x[20]);
    x1 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a4d9cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    goto L_70001a5018;
L_70001a4da0:;
    c->x[30] = 0x70001a4da4ull; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u)) {
        uint32_t periodic_bits=LD32(0x70031cc1e8ull),periodic_abs=periodic_bits&0x7fffffffu;
        if (periodic_abs>0x3dcccccdu || ((periodic_bits&0x80000000u)&&periodic_abs))
            c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,periodic_bits);
    }
    { uint64_t ea = x19 + 0x70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x19 + 0x70ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_HI)) { goto L_70001a5018; }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = x19 + 0x48ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x1ull);
    goto L_70001a5014;
L_70001a4de4:;
    { uint64_t ea = x19 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001a4df8; }
    x9 = (uint64_t)(0x888900000000ull);
    x9 = (uint64_t)((x9 & 0xffffffffffffull) | 0x3d08000000000000ull);
    { uint64_t ea = x8 + 92; ST64(ea, x9); }
L_70001a4df8:;
    { uint64_t ea = x19 + 0x80ull; ST64(ea, 0ull); }
    x0 = (uint32_t)(0u | 0x1ull);
    goto L_70001a5038;
L_70001a4e04:;
    { uint64_t ea = x19 + 0x78ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001a4e44; }
    x0 = (uint64_t)(0ull | c->x[20]);
    x1 = (uint64_t)(0ull | c->x[21]);
    c->x[30] = 0x70001a4e18ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_700019d8b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_70001a4e44; }
    c->v[0] = 0x41200000ull;
    c->v[1] = 0u;
    x8 = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0xfull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[2] = (uint64_t)(0ull | c->x[21]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = x19 + 0x78ull; ST8(ea, (uint32_t)x8); }
    c->x[30] = 0x70001a4e44ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
L_70001a4e44:;
    { uint64_t ea = x19 + 0x74ull; c->v[0] = LD32(ea); }
    c->v[1] = 0x41200000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    c->v[1] = 0x41f00000ull;
    fp_op_s(c, FOP_DIV, 3, 0, 1);
    { uint64_t ea = x19 + 0x48ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 64; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    c->v[4] = 0x3f000000ull;
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    fp_op_s(c, FOP_ADD, 2, 2, 4);
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0x70ull; ST32(ea, VS32(3)); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[8] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    c->v[5] = 0x0ull;
    VW(vu64, 1, 4, VREG(vu64, 5) | VREG(vu64, 5));
    fp_op_s(c, FOP_MUL, 0, 8, 0);
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 8, 1);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 8, 2);
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[4]); }
    { uint64_t ea = x19 + 0x80ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    if (x1 != 0) { goto L_70001a4edc; }
    c->v[0] = 0u;
    x1 = (uint32_t)(0x19ull);
    c->x[2] = (uint64_t)(sp_ + 0x0ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[30] = 0x70001a4ec8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x80ull; ST64(ea, x0); }
    if (x0 == 0) { goto L_70001a4f08; }
    { uint64_t ea = x19 + 0x70ull; c->v[3] = LD32(ea); }
    c->v[5] = 0x0ull;
    x1 = (uint64_t)(0ull | x0);
L_70001a4edc:;
    c->v[4] = 0u;
    fp_op_s(c, FOP_MUL, 0, 8, 4);
    c->v[1] = VS32(8) ^ 0x80000000u;
    ((sa32 *)&c->v[5])[0] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    ((sa32 *)&c->v[5])[1] = ((sa32 *)&c->v[1])[0];
    x0 = (uint64_t)(0ull | c->x[20]);
    ((sa32 *)&c->v[5])[2] = ((sa32 *)&c->v[0])[0];
    c->x[2] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[5]); }
    c->x[30] = 0x70001a4f08ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_7000198950(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
L_70001a4f08:;
    x0 = (uint64_t)(0ull | c->x[20]);
    x1 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a4f14ull; c->x[0] = x0; c->x[1] = x1; f_700019beb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1eull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    x8 = (uint32_t)(0u | 0x4ull);
    x9 = (uint32_t)(0u | 0x2ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    goto L_70001a5014;
L_70001a4f34:;
    { uint64_t ea = x19 + 64; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000cca000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = x19 + 0x48ull; c->v[3] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[9] = LD32(ea); }
    c->v[2] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    c->v[2] = 0x0ull;
    FP_SETS(3, fromint_s(c, VS32(3), 32, 0, 0));
    c->v[8] = 0u;
    x1 = (uint32_t)(0x1aull);
    c->x[2] = (uint64_t)(sp_ + 0x0ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    fp_op_s(c, FOP_MUL, 0, 9, 0);
    x0 = (uint64_t)(0ull | c->x[20]);
    ((sa32 *)&c->v[2])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 9, 1);
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 0, 9, 3);
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[2]); }
    c->x[30] = 0x70001a4f98ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_70001986f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x80ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    if (x1 == 0) { goto L_70001a4fd8; }
    fp_op_s(c, FOP_MUL, 0, 9, 8);
    c->v[1] = 0x0ull;
    c->v[2] = VS32(9) ^ 0x80000000u;
    ((sa32 *)&c->v[1])[0] = ((sa32 *)&c->v[0])[0];
    x8 = (uint64_t)(0x7000719000ull);
    ((sa32 *)&c->v[1])[1] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x8 + 0xbe0ull; c->v[3] = LD32(ea); }
    ((sa32 *)&c->v[1])[2] = ((sa32 *)&c->v[2])[0];
    VW(vu64, 1, 4, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[1]); }
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[2] = (uint64_t)(0ull | 0ull);
    c->x[30] = 0x70001a4fd8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; f_7000198950(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
L_70001a4fd8:;
    c->v[8] = 0u;
    c->v[0] = 0x41200000ull;
    x1 = (uint32_t)(0u | 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[2] = (uint64_t)(0ull | c->x[21]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[30] = 0x70001a4ff8ull; c->x[0] = x0; c->x[1] = x1; f_700019a4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x1 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001a5010ull; c->x[0] = x0; c->x[1] = x1; f_70001983b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    x8 = (uint32_t)(0u | 0x3ull);
L_70001a5014:;
    { uint64_t ea = x19 + 0x6cull; ST32(ea, (uint32_t)x8); }
L_70001a5018:;
    x0 = (uint64_t)(0ull | x19);
    c->x[30] = 0x70001a5020ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_70001a49f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a4d2c; }
L_70001a502c:;
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 88; ST32(ea, (uint32_t)c->x[22]); ST32(ea + 4, (uint32_t)c->x[23]); }
    { uint64_t ea = x19 + 0x60ull; ST32(ea, (uint32_t)c->x[24]); }
L_70001a5038:;
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x70ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; return;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; rt_udf(c, 0x70001a5054ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; rt_udf(c, 0x70001a5058ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; rt_udf(c, 0x70001a505cull);
}
