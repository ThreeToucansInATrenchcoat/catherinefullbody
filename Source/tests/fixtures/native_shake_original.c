void f_shake(Cpu *c) {
    FN_ENTER(0x700007d9a0ull);
    const unsigned shake_tick = !catherine_high_refresh_active() ||
        (LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xd0ull);
    { uint64_t ea = sp_ + 112; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 128; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 144; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 160; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 176; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0xc0ull);
    { uint64_t ea = x0 + 0x3b8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    x20 = (uint32_t)(0u | (uint32_t)c->x[2]);
    x19 = (uint64_t)(0ull | x0);
    if ((uint32_t)c->x[3] != 0) { goto L_700007d9d8; }
    if (((x8 >> 0) & 1) != 0) { goto L_700007dc94; }
L_700007d9d8:;
    if (((c->x[1] >> 0) & 1) == 0) { goto L_700007d9fc; }
    c->x[9] = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x3b8ull; ST32(ea, (uint32_t)c->x[9]); }
    { uint64_t ea = x19 + 0x3c8ull; ST32(ea, (uint32_t)c->x[3]); }
    if (((x8 >> 1) & 1) == 0) { goto L_700007d9fc; }
    { uint64_t ea = x19 + 0x3c0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700007d9fc; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700007d9fcull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_700007e6d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700007d9fc:;
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007da04ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_700007ff50(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x634ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700007dc94; }
    if (((x20 >> 0) & 1) == 0) { goto L_700007dc94; }
    { uint64_t ea = x19 + 0x63cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 10, 8, 0);
    x30 = 0x700007da1cull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(10), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700007dc90; }
    { uint64_t ea = x0 + 0x64ull; c->v[12] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(12), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700007dc90; }
    { uint64_t ea = x19 + 0x638ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 8, 0);
    { uint64_t ea = x19 + 0x640ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    if (fc_nz(&F, CC_LE)) { goto L_700007da84; }
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x19 + 0x634ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x648ull; c->v[2] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(2));
    if (fc_nz(&F, CC_MI)) { goto L_700007da94; }
L_700007da5c:;
    { uint64_t ea = x19 + 0x64cull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 3, 0, 2);
    F.nz = cmp_s(c, VSF32(1), VSF32(3));
    if (fc_nz(&F, CC_LE)) { goto L_700007da98; }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    c->v[3] = 0u;
    F.nz = cmp_s(c, VSF32(2), 0);
    c->v[9] = fc_nz(&F, CC_LE) ? VS32(3) : VS32(0);
    goto L_700007da98;
L_700007da84:;
    c->v[9] = 0x3f800000ull;
    { uint64_t ea = x19 + 0x648ull; c->v[2] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_700007da5c; }
L_700007da94:;
    fp_op_s(c, FOP_DIV, 9, 1, 2);
L_700007da98:;
    { uint64_t ea = x19 + 0x644ull; c->v[0] = LD16(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 11, 0, 1);
    fp_op_s(c, FOP_ADD, 13, 11, 11);
    if (!shake_tick) goto L_700007db60;
    F.nz = cmp_s(c, VSF32(13), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700007db60; }
    x30 = 0x700007dabcull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[15] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 13, 2);
    fp_op_s(c, FOP_DIV, 0, 0, 15);
    fp_op_s(c, FOP_MUL, 0, 13, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 13, 1);
    fp_op_s(c, FOP_ADD, 14, 1, 0);
    { uint64_t ea = x19 + 0x650ull; c->v[0] = LD32(ea); }
    c->v[1] = VS32(0) & ~0x80000000u;
    F.nz = cmp_s(c, VSF32(1), VSF32(3));
    if (fc_nz(&F, CC_GE)) { goto L_700007db2c; }
    x30 = 0x700007db04ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 15);
    c->v[1] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x650ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 14, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    goto L_700007db3c;
L_700007db2c:;
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_SUB, 1, 0, 14);
    fp_op_s(c, FOP_ADD, 0, 0, 14);
    c->v[0] = fc_nz(&F, CC_HI) ? VS32(1) : VS32(0);
L_700007db3c:;
    c->v[1] = VS32(13) ^ 0x80000000u;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    { uint64_t ea = x19 + 0x650ull; ST32(ea, VS32(0)); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(1) : VS32(0);
    F.nz = fc_nz(&F, CC_PL) ? cmp_s(c, VSF32(0), VSF32(13)) : 0x0ull;
    if (fc_nz(&F, CC_LE)) { goto L_700007db60; }
    F.nz = cmp_s(c, VSF32(0), VSF32(13));
    c->v[0] = fc_nz(&F, CC_GT) ? VS32(13) : VS32(0);
    { uint64_t ea = x19 + 0x650ull; ST32(ea, VS32(0)); }
L_700007db60:;
    fp_op_s(c, FOP_DIV, 10, 10, 12);
    if (!shake_tick) goto L_700007dc14;
    F.nz = cmp_s(c, VSF32(11), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700007dc14; }
    x30 = 0x700007db70ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[13] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 11, 2);
    fp_op_s(c, FOP_DIV, 0, 0, 13);
    fp_op_s(c, FOP_MUL, 0, 11, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 11, 1);
    fp_op_s(c, FOP_ADD, 12, 1, 0);
    { uint64_t ea = x19 + 0x654ull; c->v[0] = LD32(ea); }
    c->v[1] = VS32(0) & ~0x80000000u;
    F.nz = cmp_s(c, VSF32(1), VSF32(3));
    if (fc_nz(&F, CC_GE)) { goto L_700007dbe0; }
    x30 = 0x700007dbb8ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 13);
    c->v[1] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x654ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 12, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    goto L_700007dbf0;
L_700007dbe0:;
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_SUB, 1, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 0, 12);
    c->v[0] = fc_nz(&F, CC_HI) ? VS32(1) : VS32(0);
L_700007dbf0:;
    c->v[1] = VS32(11) ^ 0x80000000u;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    { uint64_t ea = x19 + 0x654ull; ST32(ea, VS32(0)); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(1) : VS32(0);
    F.nz = fc_nz(&F, CC_PL) ? cmp_s(c, VSF32(0), VSF32(11)) : 0x0ull;
    if (fc_nz(&F, CC_LE)) { goto L_700007dc14; }
    F.nz = cmp_s(c, VSF32(0), VSF32(11));
    c->v[0] = fc_nz(&F, CC_GT) ? VS32(11) : VS32(0);
    { uint64_t ea = x19 + 0x654ull; ST32(ea, VS32(0)); }
L_700007dc14:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_MUL, 0, 10, 9);
    c->x[1] = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    x30 = 0x700007dc38ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700007fb60(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = sp_ + 0x40ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x50ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x650ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x60ull; c->v[3] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 5, 2, 1);
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    { uint64_t ea = x19 + 0x654ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 5, 0);
    { uint64_t ea = sp_ + 36; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = sp_ + 0x20ull; c->v[0] = LD128(ea); }
    { uint64_t ea = sp_ + 0x0ull; c->v[1] = LD128(ea); }
    x0 = (uint64_t)(x19 + 0x110ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    c->x[1] = (uint64_t)(sp_ + 0x10ull);
    { uint64_t ea = sp_ + 0x20ull; ST128(ea, c->v[0]); }
    x30 = 0x700007dc90ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008ace0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700007dc90:;
    { uint64_t ea = x19 + 0x63cull; ST32(ea, VS32(8)); }
L_700007dc94:;
    { uint64_t ea = sp_ + 160; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 144; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xd0ull);
    c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007dcb4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007dcb8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007dcbcull);
}
void f_old_700007d620(Cpu *c) {
    FN_ENTER(0x700007d620ull);
    uint64_t x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x19 = (uint64_t)(0ull | c->x[0]);
    x30 = 0x700007d634ull; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700007efe0(c); x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xd48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x19 + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x588ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x80ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x19 + 0x3b0ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 0x3d0ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x90ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x430ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x490ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x4f0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x560ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x610ull; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x6ull);
    { uint64_t ea = x19 + 0x3c0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x3c8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x3e0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x3e8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x428ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x420ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x418ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x410ull; ST64(ea, 0ull); }
    x9 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = x19 + 0x3f0ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x450ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x4b0ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x510ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x580ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x5d0ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x408ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x400ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x440ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x448ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x488ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x480ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x478ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x470ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x468ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x460ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4a0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4a8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x4e8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4e0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4d8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4d0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4c8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x4c0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x500ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x508ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x570ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x550ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x548ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x540ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x538ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x530ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x528ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x520ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x578ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x608ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x600ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5f8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5f0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5e8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5e0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x620ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5c0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x5b8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5b0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5a8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x5a0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x598ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x590ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x628ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x630ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x634ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x650ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x3b8ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d78cull);
}
void f_old_700007d790(Cpu *c) {
    FN_ENTER(0x700007d790ull);
    uint64_t x0 = c->x[0], x8 = c->x[8];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xd48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    c->x[8] = x8; __attribute__((musttail)) return f_700007f770(c);
    c->x[8] = x8; rt_udf(c, 0x700007d7a4ull);
    c->x[8] = x8; rt_udf(c, 0x700007d7a8ull);
    c->x[8] = x8; rt_udf(c, 0x700007d7acull);
}
void f_old_700007d7b0(Cpu *c) {
    FN_ENTER(0x700007d7b0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xd48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x30 = 0x700007d7d4ull; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700007f770(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700009ce90(c);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d7e4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d7e8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d7ecull);
}
void f_old_700007d7f0(Cpu *c) {
    FN_ENTER(0x700007d7f0ull);
    uint64_t x0 = c->x[0], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    x30 = 0x700007d804ull; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700007f640(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x110ull);
    { uint64_t ea = x19 + 0x634ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x650ull; ST64(ea, 0ull); }
    x30 = 0x700007d814ull; c->x[0] = x0; c->x[30] = x30; f_700008ac70(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700007d840(c);
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d824ull);
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d828ull);
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007d82cull);
}
void f_old_700007d830(Cpu *c) {
    FN_ENTER(0x700007d830ull);
    uint64_t x0 = c->x[0];
    { uint64_t ea = x0 + 0x634ull; ST8(ea, 0u); }
    { uint64_t ea = x0 + 0x650ull; ST64(ea, 0ull); }
    x0 = (uint64_t)(x0 + 0x110ull);
    c->x[0] = x0; __attribute__((musttail)) return f_700008ac70(c);
}
void f_old_700007e450(Cpu *c) {
    FN_ENTER(0x700007e450ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint32_t)(0u | 0x1ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x640ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x0 + 0x644ull; ST16(ea, (uint32_t)c->x[1]); }
    { uint64_t ea = x0 + 0x648ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x0 + 0x64cull; ST32(ea, VS32(2)); }
    { uint64_t ea = x0 + 0x634ull; ST8(ea, (uint32_t)x8); }
    x30 = 0x700007e47cull; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x6cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x638ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x63cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007e494ull);
    c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007e498ull);
    c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007e49cull);
}
