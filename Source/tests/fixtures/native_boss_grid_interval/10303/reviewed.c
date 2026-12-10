void f_70001a1d80(Cpu *c) {
    FN_ENTER(0x70001a1d80ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xc0ull);
    { uint64_t ea = sp_ + 0x70ull; ST64(ea, VS64(8)); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 160; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 176; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0xb0ull);
    c->x[22] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0xc88ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x80ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    c->x[21] = (uint32_t)(0u | (uint32_t)c->x[1]);
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x58ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    x30 = 0x70001a1dd4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x1ull));
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x68ull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_EQ)) { goto L_70001a1e14; }
    if ((uint32_t)c->x[21] != 0) { goto L_70001a231c; }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x5cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x70ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x68ull; ST8(ea, 0u); }
    if (((x8 >> 3) & 1) != 0) { goto L_70001a231c; }
    if (((x8 >> 0) & 1) != 0) { goto L_70001a1ec4; }
    if (((x8 >> 1) & 1) != 0) { goto L_70001a1ee8; }
L_70001a1e0c:;
    if (((x8 >> 2) & 1) != 0) { goto L_70001a1f0c; }
    goto L_70001a231c;
L_70001a1e14:;
    { uint64_t ea = x19 + 0x54ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_70001a1e4c; }
    x30 = 0x70001a1e24ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x54ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x54ull; ST32(ea, VS32(0)); }
    goto L_70001a231c;
L_70001a1e4c:;
    { uint64_t ea = x19 + 0x68ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001a1e8c; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x68ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) == 0) { goto L_70001a1e8c; }
    if (((x8 >> 0) & 1) != 0) { goto L_70001a2218; }
    if (((x8 >> 1) & 1) != 0) { goto L_70001a223c; }
L_70001a1e6c:;
    if (((x8 >> 2) & 1) == 0) { goto L_70001a1e8c; }
L_70001a1e70:;
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a1e7cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x48ull; ST32(ea, (uint32_t)x8); }
L_70001a1e8c:;
    { uint64_t ea = x19 + 0x58ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_70001a1f2c; }
    x30 = 0x70001a1e9cull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x58ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0x58ull; ST32(ea, VS32(0)); }
    goto L_70001a231c;
L_70001a1ec4:;
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a1ed0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 1) & 1) == 0) { goto L_70001a1e0c; }
L_70001a1ee8:;
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a1ef4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) == 0) { goto L_70001a231c; }
L_70001a1f0c:;
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a1f18ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x48ull; ST32(ea, (uint32_t)x8); }
    goto L_70001a231c;
L_70001a1f2c:;
    { uint64_t ea = x19 + 0x5cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70001a231c; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x860ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x70001a1f4cull: goto L_70001a1f4c; case 0x70001a1fe0ull: goto L_70001a1fe0; case 0x70001a1fe8ull: goto L_70001a1fe8; case 0x70001a21e0ull: goto L_70001a21e0; case 0x70001a231cull: goto L_70001a231c; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_70001a1f4c:;
    c->v[8] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[21] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x5cull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x70001a1f70ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x40ull; c->v[0] = LD32(ea); }
    x8 = (uint32_t)(0xaull);
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x60ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0xaull);
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x9 + 0xc98ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    c->v[3] = 0x0ull;
    FP_SETS(2, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_MUL, 2, 1, 2);
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x19 + 0x48ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[2])[0];
    c->x[1] = (uint32_t)(0u | 0x1ull);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint64_t)(sp_ + 0x30ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST128(ea, c->v[3]); }
    x30 = 0x70001a1fd8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x70ull; ST64(ea, x0); }
    { uint64_t ea = x0 + 0x68ull; ST8(ea, (uint32_t)c->x[21]); }
L_70001a1fe0:;
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x5cull; ST32(ea, (uint32_t)x8); }
L_70001a1fe8:;
    { uint64_t ea = x19 + 64; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[24] = (uint64_t)(a); x8 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[23] = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    c->v[1] = 0xbf800000ull;
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[23], 32, 0, 0));
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x18ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x28ull; ST32(ea, (uint32_t)c->x[21]); }
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    { uint64_t ea = sp_ + 32; ST32(ea, (uint32_t)c->x[24]); ST32(ea + 4, (uint32_t)x8); }
    x30 = 0x70001a201cull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u)) {
        uint32_t interval_framework_bits = LD32(0x70031cc1e8ull);
        uint32_t interval_abs_bits = interval_framework_bits & 0x7fffffffu;
        if (interval_abs_bits <= 0x3dcccccdu &&
            (!(interval_framework_bits & 0x80000000u) || !interval_abs_bits)) {
            if (!catherine_timing_tick()) goto L_70001a22cc;
        } else {
            c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, interval_framework_bits);
        }
    }
    { uint64_t ea = x19 + 0x64ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x19 + 0x64ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_HI)) { goto L_70001a22cc; }
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a2054ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70001a2058ull; c->x[30] = x30; f_7000138860(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[24], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a20c0; }
    if (((x0 >> 0) & 1) != 0) { goto L_70001a20c0; }
    { uint64_t ea = sp_ + 0x64ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[23], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a20c0; }
    { uint64_t ea = sp_ + 0x68ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[21], (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001a20c0; }
    { uint64_t ea = c->x[20] + 0x558ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[8] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + 0x8ull; c->v[1] = LD32(ea); }
    c->x[2] = (uint32_t)(0u | 0x4ull);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001a20a4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000196690(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0xaull);
    c->x[2] = (uint64_t)(sp_ + 0x58ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001a20c0ull; c->x[0] = x0; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001a20c0:;
    { uint64_t ea = x19 + 64; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[1] = (uint64_t)(a); x8 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); c->x[3] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + (uint32_t)x9);
    c->x[2] = (uint32_t)((uint32_t)x8 - 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x70001a20e0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    x8 = (uint32_t)((fc_add32(&F, CC_EQ)) ? 0u : (uint32_t)(0u + 1));
    (void)(fadd32(&F, (uint32_t)x9, 0xeull));
    x9 = (uint32_t)(0u | 0x2ull);
    c->x[21] = (uint32_t)((fc_add32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    x8 = (uint32_t)(0xcccdull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3dcc0000ull);
    { uint64_t ea = x19 + 0x64ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)c->x[21] == 0) { goto L_70001a2264; }
    { uint64_t ea = x19 + 0x70ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001a212c; }
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0u;
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70001a2124ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019e130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x68ull; ST8(ea, 0u); }
L_70001a212c:;
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x19 + 0x5cull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xaaabull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x1ull));
    { uint64_t ea = x19 + 0x64ull; ST32(ea, (uint32_t)x8); }
    if (fc_sub32(&F, CC_NE)) { goto L_70001a22cc; }
    { uint64_t ea = sp_ + 32; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[1] = (uint64_t)(a); c->x[2] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x28ull; uint64_t v = LD32(ea); c->x[3] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x70001a215cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019c930(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_70001a22cc; }
    { uint64_t ea = sp_ + 32; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[2] = b; }
    x8 = (uint64_t)(0x7000cca000ull);
    FP_SETS(2, fromint_s(c, VS32(2), 32, 0, 0));
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x8 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    c->v[3] = 0x0ull;
    fp_op_s(c, FOP_MUL, 2, 1, 2);
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = sp_ + 0x28ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[2])[0];
    c->v[8] = 0u;
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint64_t)(sp_ + 0x30ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST128(ea, c->v[3]); }
    x30 = 0x70001a21c0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001986f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x41200000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0xcull);
    c->x[2] = (uint64_t)(sp_ + 0x30ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x70001a21dcull; c->x[0] = x0; c->x[30] = x30; f_700019a5c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_70001a22cc;
L_70001a21e0:;
    x30 = 0x70001a21e4ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x64ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x19 + 0x64ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_HI)) { goto L_70001a231c; }
    x0 = (uint32_t)(0u | 0x1ull);
    goto L_70001a2320;
L_70001a2218:;
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a2224ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 1) & 1) == 0) { goto L_70001a1e6c; }
L_70001a223c:;
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a2248ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019beb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70001a1e70; }
    goto L_70001a1e8c;
L_70001a2264:;
    { uint64_t ea = sp_ + 32; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    x8 = (uint64_t)(0x7000cca000ull);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x8 + 0x0ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    { uint64_t ea = sp_ + 0x28ull; c->v[3] = LD32(ea); }
    c->v[4] = 0x0ull;
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[0])[0];
    FP_SETS(3, fromint_s(c, VS32(3), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 2, 1);
    fp_op_s(c, FOP_MUL, 2, 2, 3);
    { uint64_t ea = x8 + 0xc50ull; c->v[3] = LD32(ea); }
    x0 = (uint64_t)(0ull | c->x[20]);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[1])[0];
    c->x[2] = (uint64_t)(0ull | 0ull);
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[2])[0];
    { uint64_t ea = sp_ + 0x40ull; ST128(ea, c->v[4]); }
    { uint64_t ea = x19 + 0x70ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    c->v[4] = 0u;
    x30 = 0x70001a22c0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000198880(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = x19 + 0x60ull; ST32(ea, (uint32_t)x8); }
L_70001a22cc:;
    c->x[1] = (uint64_t)(sp_ + 0x18ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x70001a22d8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019d8b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_70001a231c; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x3f800000ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x48ull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0; ST64(ea, x8); ST64(ea + 8, x9); }
    x8 = (uint64_t)(0ull | 0x3f80000000000000ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x198ull; c->v[0] = LD32(ea); }
    c->x[3] = (uint64_t)(sp_ + 0x0ull);
    c->x[4] = (uint32_t)(0u | 0x8ull);
    x30 = 0x70001a231cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000199ae0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001a231c:;
    x0 = (uint32_t)(0u | 0u);
L_70001a2320:;
    { uint64_t ea = sp_ + 0x70ull; c->v[8] = LD64(ea); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xc0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001a233cull);
}
