void f_700019f940(Cpu *c) {
    FN_ENTER(0x700019f940ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x21 = c->x[21], x22 = c->x[22], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x70ull);
    { uint64_t ea = sp_ + 64; ST64(ea, x22); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    x22 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = x22 + 0x650ull; uint64_t v = LD64(ea); x22 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x1ull));
    x8 = (uint64_t)(x22 + 0x10ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    if (fc_sub32(&F, CC_EQ)) { goto L_700019f988; }
    if ((uint32_t)c->x[1] != 0) { goto L_700019fc68; }
    { uint64_t ea = x19 + 0x38ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0xb0ull; ST32(ea, 0u); }
    goto L_700019fc68;
L_700019f988:;
    { uint64_t ea = x19 + 0xb8ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700019f9c0; }
    c->x[30] = 0x700019f998ull; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[22] = x22; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0xb8ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = x19 + 0xb8ull; ST32(ea, VS32(0)); }
    goto L_700019fc68;
L_700019f9c0:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_700019fa9c; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x38ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x39ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700019fa9c; }
    { uint64_t ea = x21 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x68ull; ST64(ea, x8); }
    { uint64_t ea = x21 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x60ull; ST64(ea, x8); }
    { uint64_t ea = x21 + 16; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[3] = b; }
    c->v[3] = VS32(3) ^ 0x80000000u;
    c->v[2] = VS32(2) ^ 0x80000000u;
    { uint64_t ea = x21 + 24; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    c->v[0] = VS32(0) ^ 0x80000000u;
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[3])[0];
    { uint64_t ea = x19 + 0x80ull; c->v[3] = LD128(ea); }
    VW(vu8, 1, 4, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[0])[0];
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 1, 5, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 5, SHUF(VREG(vu8, 5), VREG(vu8, 5), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[5])[0];
    ((sa32 *)&c->v[2])[3] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 1, 6, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 0, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 6), VREG(vu8, 6), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 2), VREG(vu32, 0), 0, 4, 1, 5));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[7])[0];
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 2), vsplat_s(VREG(vf32, 3), 3, 1), (vf32){});
    VW(vu8, 1, 5, SHUF(VREG(vu8, 5), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 7), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 5), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu32, 1, 7, SHUF(VREG(vu32, 3), VREG(vu32, 16), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 4), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 7), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 4), VREG(vu8, 16), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 3), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[1])[0] = ((sa32 *)&c->v[2])[0];
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    { uint64_t ea = x19 + 0x80ull; ST128(ea, c->v[0]); }
L_700019fa9c:;
    c->x[30] = 0x700019faa0ull; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[22] = x22; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    c->x[1] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x19 + 176; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    c->x[2] = (uint64_t)(x19 + 0x70ull);
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    x8 = (uint64_t)(x22 + 0x10ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    { uint64_t ea = x19 + 0xb0ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_MIN, 0, 0, 1);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = c->x[1] + 0x668ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    c->x[3] = (uint64_t)(sp_ + 0x0ull);
    c->x[30] = 0x700019faf0ull; c->x[0] = x0; c->x[8] = x8; f_700019fc90(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x19 + 160; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[3] = b; }
    c->v[2] = VS32(2) ^ 0x80000000u;
    c->v[3] = VS32(3) ^ 0x80000000u;
    { uint64_t ea = x19 + 168; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    c->v[0] = VS32(0) ^ 0x80000000u;
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[3])[0];
    { uint64_t ea = sp_ + 0x10ull; c->v[3] = LD128(ea); }
    VW(vu8, 1, 4, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[0])[0];
    VW(vu8, 1, 5, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[0])[1] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 0, 5, SHUF(VREG(vu8, 5), VREG(vu8, 5), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[9] = (uint64_t)(a); x8 = (uint64_t)(b); }
    VW(vu8, 0, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa32 *)&c->v[2])[3] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 1, 6, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[5])[0];
    VW(vu8, 1, 7, SHUF(VREG(vu8, 6), VREG(vu8, 6), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 2), VREG(vu32, 0), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    { uint64_t ea = x19 + 160; ST64(ea, c->x[9]); ST64(ea + 8, x8); }
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[7])[0];
    VW(vu8, 1, 5, SHUF(VREG(vu8, 5), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 2), vsplat_s(VREG(vf32, 3), 3, 1), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 5), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 4), VREG(vf32, 0), (vf32){});
    x0 = (uint64_t)(sp_ + 0x20ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 7), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 7, SHUF(VREG(vu32, 3), VREG(vu32, 16), 0, 4, 1, 5));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 7), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 4), VREG(vu8, 16), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu64, 1, 6, VREG(vu64, 0) | VREG(vu64, 0));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 0), VREG(vu32, 0), 0, 4, 1, 5));
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 3), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[2])[0];
    VW(vu8, 0, 2, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[3])[0];
    VW(vu8, 1, 3, SHUF(VREG(vu8, 5), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = x21 + 0x10ull; c->v[5] = LD128(ea); }
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu32, 1, 4, SHUF(VREG(vu32, 0), VREG(vu32, 2), 0, 4, 1, 5));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 5), VREG(vu8, 5), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 0, SHUF(VREG(vu8, 4), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 6), vsplat_s(VREG(vf32, 5), 3, 1), (vf32){});
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 5), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[16])[0];
    VW(vu8, 1, 16, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 4), (vf32){});
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[3])[1] = ((sa64 *)&c->v[16])[0];
    VW(vu8, 1, 16, SHUF(VREG(vu8, 5), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 7), VREG(vf32, 0), (vf32){});
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 4, SHUF(VREG(vu32, 5), VREG(vu32, 16), 0, 4, 1, 5));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 4), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 2), VREG(vu8, 16), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 3), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[1])[0] = ((sa32 *)&c->v[2])[0];
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    { uint64_t ea = sp_ + 0x30ull; ST128(ea, c->v[0]); }
    c->x[30] = 0x700019fc4cull; c->x[0] = x0; c->x[8] = x8; f_70000f5590(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = sp_ + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x18ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 176; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_GE)) { goto L_700019fc80; }
L_700019fc68:;
    x0 = (uint32_t)(0u | 0u);
L_700019fc6c:;
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); x21 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x70ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[22] = x22; c->sp = sp_; return;
L_700019fc80:;
    x0 = (uint32_t)(0u | 0x1ull);
    goto L_700019fc6c;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[22] = x22; c->sp = sp_; rt_udf(c, 0x700019fc88ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[22] = x22; c->sp = sp_; rt_udf(c, 0x700019fc8cull);
}
