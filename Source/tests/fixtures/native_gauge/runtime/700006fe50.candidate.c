void f_700006fe50(Cpu *c) {
    FN_ENTER(0x700006fe50ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 80; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[28]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x40ull);
    sp_ = (uint64_t)(sp_ - 0x220ull);
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x700006fe78ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700008bdb0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->x[20] = (uint64_t)(0ull | x0);
    if (x0 == 0) { goto L_700006feb0; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x700006fe90ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_700006feac; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x658ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_700006fe9c:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700006feb0; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_700006fe9c; }
L_700006feac:;
    c->x[20] = (uint64_t)(0ull | 0ull);
L_700006feb0:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->x[29] - 80; ST64(ea, x8); ST64(ea + 8, 0ull); }
    c->x[22] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[22] + 0x80ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    { uint64_t ea = c->x[29] - 112; ST64(ea, x8); }
    c->x[21] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[21] + 0x650ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = c->x[29] - 144; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70000700ac; }
    { uint64_t ea = x8 + 0x450ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70000700ac; }
    x1 = (uint64_t)(c->x[29] - 0x90ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700006fefcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000080300(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x19 + 0x88ull; c->v[0] = LD32(ea); }
    c->v[2] = 0x41200000ull;
    { uint64_t ea = x8 + 0x7c4ull; c->v[1] = LD32(ea); }
    x1 = (uint64_t)(c->x[29] - 0x70ull);
    c->x[2] = (uint64_t)(c->x[29] - 0x50ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700006ff1cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000080060(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    catherine_native_gauge_prepare(c,x19,0);
    { uint64_t ea = x19 + 0x80ull; c->v[0] = LD128(ea); }
    c->v[1] = VS32(0) ^ 0x80000000u;
    c->v[2] = 0u;
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 128; c->v[1] = LD128(ea); }
    VW(vu8, 1, 7, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[2])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 4, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    ((sa64 *)&c->v[2])[1] = ((sa64 *)&c->v[3])[0];
    VW(vu8, 1, 3, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 17, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 16, SHUF(VREG(vu32, 1), VREG(vu32, 7), 0, 4, 1, 5));
    VW(vu32, 1, 6, SHUF(VREG(vu32, 0), VREG(vu32, 3), 0, 4, 1, 5));
    VW(vu8, 0, 17, SHUF(VREG(vu8, 17), VREG(vu8, 17), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[17])[0];
    SV_FOP_S(FOP_MUL, 1, 17, VREG(vf32, 0), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 6), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 16), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 6), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 17), VREG(vf32, 3), (vf32){});
    x1 = (uint64_t)(c->x[29] - 0x70ull);
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    VW(vu8, 1, 7, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 0), VREG(vf32, 5), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 4), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 4), VREG(vu8, 4), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 3), VREG(vu32, 4), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    c->x[2] = (uint32_t)(0u | 0x1ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 5), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[16])[0];
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 3), VREG(vu8, 4), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 6), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    { uint64_t ea = c->x[29] - 96; c->v[1] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    { uint64_t ea = c->x[29] - 96; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000070000ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70000887c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xa0ull; c->v[0] = LD128(ea); }
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = c->x[29] - 128; c->v[2] = LD128(ea); }
    VW(vu8, 1, 5, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 0), vsplat_s(VREG(vf32, 2), 3, 1), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 5), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 6, SHUF(VREG(vu8, 6), VREG(vu8, 6), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 4, SHUF(VREG(vu32, 2), VREG(vu32, 3), 0, 4, 1, 5));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 2), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 4), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 6, VREG(vf32, 6), VREG(vf32, 16), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 4), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu32, 1, 16, SHUF(VREG(vu32, 0), VREG(vu32, 7), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 16), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 6), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    x1 = (uint64_t)(c->x[29] - 0x90ull);
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 3), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[1];
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = c->x[29] - 128; ST128(ea, c->v[1]); }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000700a4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000088be0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000700acull; c->x[0] = x0; c->x[30] = x30; f_7000087a60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_70000700ac:;
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000070940; }
    { uint64_t ea = x8 + 0x450ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000070940; }
    x30 = 0x70000700c0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_70000700f8; }
    x30 = 0x70000700e4ull; c->x[8] = x8; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0x3f000000ull;
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[8] = fc_logic32(&F, CC_NE) ? VS32(1) : VS32(0);
    goto L_70000700fc;
L_70000700f8:;
    c->v[8] = 0u;
L_70000700fc:;
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700007010cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000089380(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000070120; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x7000070120ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002e7230(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_7000070120:;
    x1 = (uint64_t)(c->x[29] - 0x90ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[23] = (uint64_t)(c->x[29] - 0x90ull);
    x30 = 0x7000070130ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000080300(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x19 + 0xc8ull; c->v[0] = LD32(ea); }
    c->v[2] = 0x41200000ull;
    { uint64_t ea = x8 + 0x7c4ull; c->v[1] = LD32(ea); }
    x1 = (uint64_t)(c->x[29] - 0x70ull);
    c->x[2] = (uint64_t)(c->x[29] - 0x50ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000070150ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000080060(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    catherine_native_gauge_prepare(c,x19,1);
    { uint64_t ea = x19 + 0xc0ull; c->v[0] = LD128(ea); }
    c->v[1] = VS32(0) ^ 0x80000000u;
    c->v[2] = 0u;
    ((sa32 *)&c->v[0])[0] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = c->x[29] - 128; c->v[1] = LD128(ea); }
    VW(vu8, 1, 7, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[0])[2] = ((sa32 *)&c->v[2])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 4, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    ((sa64 *)&c->v[2])[1] = ((sa64 *)&c->v[3])[0];
    VW(vu8, 1, 3, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 17, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 16, SHUF(VREG(vu32, 1), VREG(vu32, 7), 0, 4, 1, 5));
    VW(vu32, 1, 6, SHUF(VREG(vu32, 0), VREG(vu32, 3), 0, 4, 1, 5));
    VW(vu8, 0, 17, SHUF(VREG(vu8, 17), VREG(vu8, 17), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[17])[0];
    SV_FOP_S(FOP_MUL, 1, 17, VREG(vf32, 0), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 6), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 16), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 6), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 6), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 17), VREG(vf32, 3), (vf32){});
    x1 = (uint64_t)(c->x[29] - 0x70ull);
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    VW(vu8, 1, 7, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 0), VREG(vf32, 5), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 4), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 4), VREG(vu8, 4), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 3), VREG(vu32, 4), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    c->x[2] = (uint32_t)(0u | 0x1ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 3), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 5), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[16])[0];
    c->x[20] = (uint64_t)(c->x[23] + 0x10ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 1, SHUF(VREG(vu8, 3), VREG(vu8, 4), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 6), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    { uint64_t ea = c->x[29] - 96; c->v[1] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    { uint64_t ea = c->x[29] - 96; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000070238ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70000887c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xe0ull; c->v[0] = LD128(ea); }
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = c->x[29] - 128; c->v[2] = LD128(ea); }
    VW(vu8, 1, 5, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 0), vsplat_s(VREG(vf32, 2), 3, 1), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 5), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 6, SHUF(VREG(vu8, 6), VREG(vu8, 6), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 4, SHUF(VREG(vu32, 2), VREG(vu32, 3), 0, 4, 1, 5));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 0, 7, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 2), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 4), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 6, VREG(vf32, 6), VREG(vf32, 16), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 4), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu32, 1, 16, SHUF(VREG(vu32, 0), VREG(vu32, 7), 0, 4, 1, 5));
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 16), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 6), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    x1 = (uint64_t)(c->x[29] - 0x90ull);
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 3), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[1];
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = c->x[29] - 128; ST128(ea, c->v[1]); }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000702dcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000088be0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0xd0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(0x700072d000ull);
    x1 = (uint64_t)(x1 + 0xca7ull);
    x30 = 0x70000702fcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000088650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x150ull);
    x30 = 0x7000070308ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xf0ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0xdull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    c->v[3] = VS32(0) ^ 0x80000000u;
    catherine_native_gauge_D_prepare(c,x19,sp_+0x150ull);
    if ((uint32_t)x8 == 0) { goto L_70000704cc; }
    { uint64_t ea = x19 + 0x3cull; c->v[0] = LD32(ea); }
    FP_SETS(9, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[3]); }
    x30 = 0x7000070328ull; c->x[8] = x8; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc6cull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc80ull; c->v[1] = LD32(ea); }
    (void)(flogic32(&F, (uint32_t)x0 & 0x1ull));
    c->v[0] = fc_logic32(&F, CC_NE) ? VS32(1) : VS32(0);
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    x30 = 0x7000070348ull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0xbfc00000ull;
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = x8 + 0xd48ull; c->v[1] = LD32(ea); }
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    fp_op_s(c, FOP_MUL, 0, 3, 1);
    { uint64_t ea = sp_ + 0x0ull; c->v[2] = LD128(ea); }
    fp_op_s(c, FOP_ADD, 0, 2, 0);
    VW(vu32, 1, 1, (vu32){} + (uint32_t)x8);
    c->v[2] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    VW(vu32, 1, 0, SHUF(VREG(vu32, 0), VREG(vu32, 0), 0, 0, 0, 0));
    VW(vu64, 1, 2, VREG(vu64, 1) & VREG(vu64, 2));
    VW(vu64, 1, 2, VREG(vu64, 2) | 0x3f0000003f000000ull);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    VW(vu32, 1, 1, vtoint_s(c, VREG(vf32, 1), 3, 0, 0));
    VW(vf32, 1, 2, vfromint_s(c, VREG(vu32, 1), 0, 0));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 0), VREG(vf32, 0), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xffdfull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xaaa1ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x700078f000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    c->v[4] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    VW(vu64, 1, 6, VREG(vu64, 1) & VREG(vu64, 6));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    c->v[5] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, VREG(vu32, 6) + VREG(vu32, 5));
    VW(vu64, 1, 6, VREG(vu64, 1) & VREG(vu64, 5));
    VW(vu64, 1, 5, VREG(vu64, 3) & VREG(vu64, 5));
    VW(vu32, 1, 6, (vu32)(VREG(vs32, 6) == 0));
    VW(vu32, 1, 5, (vu32)(VREG(vs32, 5) == 0));
    VW(vu64, 1, 6, (VREG(vu64, 6) & VREG(vu64, 0)) | (~VREG(vu64, 6) & VREG(vu64, 2)));
    VW(vu64, 1, 5, (VREG(vu64, 5) & VREG(vu64, 0)) | (~VREG(vu64, 5) & VREG(vu64, 2)));
    c->v[0] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    VW(vu64, 1, 1, VREG(vu64, 1) & VREG(vu64, 0));
    VW(vu64, 1, 0, VREG(vu64, 3) & VREG(vu64, 0));
    { uint64_t ea = x8 + 0x1a0ull; c->v[3] = LD128(ea); }
    VW(vu32, 1, 1, (vu32)(VREG(vs32, 1) == 0));
    VW(vu32, 1, 2, VREG(vu32, 6) ^ 0x80000000u);
    VW(vu32, 1, 0, (vu32)(VREG(vs32, 0) == 0));
    VW(vu64, 1, 1, (VREG(vu64, 1) & VREG(vu64, 6)) | (~VREG(vu64, 1) & VREG(vu64, 2)));
    VW(vu32, 1, 2, VREG(vu32, 5) ^ 0x80000000u);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu32, 0, 7, SHUF(VREG(vu32, 1), VREG(vu32, 1), 0, 0, 0, 0));
    VW(vu64, 1, 0, (VREG(vu64, 0) & VREG(vu64, 5)) | (~VREG(vu64, 0) & VREG(vu64, 2)));
    VW(vu32, 0, 5, SHUF(VREG(vu32, 1), VREG(vu32, 1), 2, 2, 2, 2));
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 4), VREG(vf32, 0), (vf32){});
    VW(vu32, 1, 4, VREG(vu32, 1) ^ 0x80000000u);
    ((sa32 *)&c->v[5])[0] = ((sa32 *)&c->v[0])[0];
    VW(vu8, 0, 6, SHUF(VREG(vu8, 4), VREG(vu8, 1), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 1, 6, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 1), VREG(vu8, 4), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa32 *)&c->v[6])[1] = ((sa32 *)&c->v[0])[1];
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[7])[0];
    ((sa32 *)&c->v[7])[0] = ((sa32 *)&c->v[0])[0];
    goto L_7000070630;
L_70000704cc:;
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    c->v[1] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    VW(vu32, 1, 0, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    VW(vu32, 1, 2, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), vsplat_s(VREG(vf32, 3), 0, 1), (vf32){});
    VW(vu32, 1, 3, SHUF(VREG(vu32, 3), VREG(vu32, 3), 0, 0, 0, 0));
    VW(vu64, 1, 1, VREG(vu64, 0) & VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 1) | 0x3f0000003f000000ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 0, vtoint_s(c, VREG(vf32, 0), 3, 0, 0));
    VW(vf32, 1, 1, vfromint_s(c, VREG(vu32, 0), 0, 0));
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 3), VREG(vf32, 2), (vf32){});
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xffdfull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xaaa1ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x700078f000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    c->v[4] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    SV_FOP_S(FOP_ADD, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    VW(vu64, 1, 6, VREG(vu64, 0) & VREG(vu64, 6));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    c->v[5] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    VW(vu32, 1, 3, VREG(vu32, 6) + VREG(vu32, 5));
    VW(vu64, 1, 6, VREG(vu64, 0) & VREG(vu64, 5));
    VW(vu64, 1, 5, VREG(vu64, 3) & VREG(vu64, 5));
    VW(vu32, 1, 6, (vu32)(VREG(vs32, 6) == 0));
    VW(vu32, 1, 5, (vu32)(VREG(vs32, 5) == 0));
    VW(vu64, 1, 6, (VREG(vu64, 6) & VREG(vu64, 1)) | (~VREG(vu64, 6) & VREG(vu64, 2)));
    VW(vu64, 1, 5, (VREG(vu64, 5) & VREG(vu64, 1)) | (~VREG(vu64, 5) & VREG(vu64, 2)));
    c->v[1] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    VW(vu64, 1, 0, VREG(vu64, 0) & VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 3) & VREG(vu64, 1));
    { uint64_t ea = x8 + 0x1a0ull; c->v[3] = LD128(ea); }
    VW(vu32, 1, 0, (vu32)(VREG(vs32, 0) == 0));
    VW(vu32, 1, 2, VREG(vu32, 6) ^ 0x80000000u);
    VW(vu32, 1, 1, (vu32)(VREG(vs32, 1) == 0));
    VW(vu64, 1, 0, (VREG(vu64, 0) & VREG(vu64, 6)) | (~VREG(vu64, 0) & VREG(vu64, 2)));
    VW(vu32, 1, 2, VREG(vu32, 5) ^ 0x80000000u);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 0, 7, SHUF(VREG(vu32, 0), VREG(vu32, 0), 0, 0, 0, 0));
    VW(vu64, 1, 1, (VREG(vu64, 1) & VREG(vu64, 5)) | (~VREG(vu64, 1) & VREG(vu64, 2)));
    VW(vu32, 0, 5, SHUF(VREG(vu32, 0), VREG(vu32, 0), 2, 2, 2, 2));
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 4), VREG(vf32, 1), (vf32){});
    VW(vu32, 1, 4, VREG(vu32, 0) ^ 0x80000000u);
    ((sa32 *)&c->v[5])[0] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 0, 6, SHUF(VREG(vu8, 4), VREG(vu8, 0), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa64 *)&c->v[5])[1] = ((sa64 *)&c->v[6])[0];
    VW(vu8, 1, 6, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 0), VREG(vu8, 4), 4, 5, 6, 7, 16, 17, 18, 19, 0, 0, 0, 0, 0, 0, 0, 0));
    ((sa32 *)&c->v[6])[1] = ((sa32 *)&c->v[1])[1];
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[6])[1] = ((sa64 *)&c->v[7])[0];
    ((sa32 *)&c->v[7])[0] = ((sa32 *)&c->v[1])[0];
L_7000070630:;
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    c->v[0] = 0x0ull;
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[7])[0];
    x8 = (uint64_t)(sp_ + 0xd0ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    x1 = (uint64_t)(x8 + 0x10ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    x0 = (uint64_t)(0ull | c->x[20]);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    { uint64_t ea = sp_ + 224; ST128(ea, c->v[0]); ST128(ea + 16, c->v[1]); }
    { uint64_t ea = sp_ + 0x100ull; ST128(ea, c->v[2]); }
    x30 = 0x7000070664ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002f3a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x150ull);
    x1 = (uint64_t)(c->x[29] - 0x90ull);
    x30 = 0x7000070670ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008ad30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x150ull);
    x30 = 0x7000070678ull; c->x[0] = x0; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700007093c; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700007093c; }
    { uint64_t ea = x8 + 0x450ull; uint64_t v = LD64(ea); c->x[9] = (uint64_t)(v); }
    if (c->x[9] == 0) { goto L_700007093c; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | x8);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70000706a0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000089380(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000706b4; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x70000706b4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002e7230(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_70000706b4:;
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(0x7000724000ull);
    x1 = (uint64_t)(x1 + 0x9bull);
    x30 = 0x70000706c4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000088650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x150ull);
    x30 = 0x70000706d0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(0x7000741000ull);
    x1 = (uint64_t)(x1 + 0x39bull);
    x30 = 0x70000706e0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000088650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0xd0ull);
    x30 = 0x70000706ecull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0xd8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x118ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000706f8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002dc8a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x52ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x2ull);
    x1 = (uint32_t)(0u | 0xc00ull);
    c->x[20] = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x52ull; ST16(ea, (uint32_t)x8); }
    x30 = 0x7000070710ull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002e1980(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[20]);
    x1 = (uint64_t)(0ull | 0ull);
    x30 = 0x700007071cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002e28a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700007072c; }
    { uint64_t ea = x19 + 0xfull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000070824; }
L_700007072c:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(0x7000744000ull);
    x1 = (uint64_t)(x1 + 0x63eull);
    x30 = 0x700007073cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000088650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x7000070748ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x7000070750ull; c->x[0] = x0; c->x[30] = x30; f_700008ad20(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000782000ull);
    { uint64_t ea = x0 + 0x10ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x8 + 0x2f0ull; c->v[1] = LD128(ea); }
    x0 = (uint64_t)(sp_ + 0x50ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    { uint64_t ea = sp_ + 0x40ull; ST128(ea, c->v[0]); }
    x30 = 0x7000070774ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008ad70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x28ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x20ull; c->v[0] = LD128(ea); }
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 1, SHUF(VREG(vu8, 1), VREG(vu8, 1), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 2, SHUF(VREG(vu32, 0), VREG(vu32, 1), 0, 4, 1, 5));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 2), VREG(vu8, 1), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    x8 = (uint32_t)(0x4f3ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f350000ull);
    ((sa64 *)&c->v[2])[1] = ((sa64 *)&c->v[3])[0];
    VW(vu32, 1, 3, (vu32){} + (uint32_t)x8);
    x8 = (uint64_t)(0x700078d000ull);
    { uint64_t ea = x8 + 0x9f0ull; c->v[4] = LD128(ea); }
    x8 = (uint64_t)(0x7000786000ull);
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 4), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 5), (vf32){});
    { uint64_t ea = x8 + 0x30ull; c->v[5] = LD128(ea); }
    x8 = (uint64_t)(0x7000785000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 3), VREG(vf32, 1), (vf32){});
    { uint64_t ea = x8 + 0x1a0ull; c->v[3] = LD128(ea); }
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 3), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[1];
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = sp_ + 0x20ull; ST128(ea, c->v[1]); }
    goto L_70000708f4;
L_7000070824:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700007089c; }
    { uint64_t ea = x8 + 0x70ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700007089c; }
    x30 = 0x700007083cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002afa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_700007089c; }
    x1 = (uint32_t)(0u | 0u);
    c->x[20] = (uint64_t)(0ull | x0);
    x30 = 0x700007084cull; c->x[1] = x1; c->x[30] = x30; f_70002ad730(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    x30 = 0x7000070854ull; c->x[30] = x30; f_70002b7240(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000070860ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002acf50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000070874ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002e6a80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x468ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700007088c; }
    { uint64_t ea = x8 + 0x28ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700007088c; }
    x30 = 0x700007088cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002e91f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_700007088c:;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(0ull | c->x[20]);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700007089cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002ad690(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_700007089c:;
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint64_t)(0x7000754000ull);
    x1 = (uint64_t)(x1 + 0x6aaull);
    x30 = 0x70000708acull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000088650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x70000708b8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008a870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x70000708c0ull; c->x[0] = x0; c->x[30] = x30; f_700008ad20(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(c->x[22] + 0x10ull);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000782000ull);
    { uint64_t ea = x0 + 0x10ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x8 + 0x2f0ull; c->v[1] = LD128(ea); }
    x0 = (uint64_t)(sp_ + 0x50ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    { uint64_t ea = sp_ + 0x40ull; ST128(ea, c->v[0]); }
    x30 = 0x70000708e4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008ad70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x8 = (uint64_t)(a); c->x[9] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; ST64(ea, x8); ST64(ea + 8, c->x[9]); }
L_70000708f4:;
    x0 = (uint64_t)(sp_ + 0x150ull);
    x1 = (uint64_t)(sp_ + 0x30ull);
    x30 = 0x7000070900ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700008ace0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x150ull);
    x1 = (uint64_t)(sp_ + 0x10ull);
    x30 = 0x700007090cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008ad30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x7000070914ull; c->x[0] = x0; c->x[30] = x30; f_700008adc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x150ull);
    x30 = 0x7000070920ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008ad80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x7000070928ull; c->x[0] = x0; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0xd0ull);
    x30 = 0x7000070930ull; c->x[0] = x0; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x150ull);
    x30 = 0x7000070938ull; c->x[0] = x0; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x60ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
L_700007093c:;
    x30 = 0x7000070940ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000087a60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
L_7000070940:;
    sp_ = (uint64_t)(sp_ + 0x220ull);
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; sp_ = ea + 80; }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007095cull);
}
