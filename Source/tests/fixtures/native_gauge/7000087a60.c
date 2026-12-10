void f_7000087a60(Cpu *c) {
    catherine_qa_native_model_observe(c->x[0],c->x[30]);
    FN_ENTER(0x7000087a60ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x25 = c->x[25], sp_ = c->sp;
    { uint64_t ea = x0 + 0x5b8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 11) & 1) != 0) { goto L_7000087f8c; }
    sp_ = (uint64_t)(sp_ - 0xd0ull);
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, VS64(10)); }
    { uint64_t ea = sp_ + 112; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[26]); ST64(ea + 8, x25); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 160; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 176; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0xc0ull);
    x19 = (uint64_t)(0ull | x0);
    if (((x8 >> 20) & 1) == 0) { goto L_7000087aa4; }
    { uint64_t ea = x19 + 0x998ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x9, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000087aa4; }
    { uint64_t ea = x19 + 0x998ull; ST32(ea, (uint32_t)x9); }
L_7000087aa4:;
    if (((x8 >> 22) & 1) != 0) { goto L_7000087ae0; }
    { uint64_t ea = x19 + 0x650ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x5d0ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_NE)) { goto L_7000087ad8; }
    { uint64_t ea = x19 + 0x654ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x5d4ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_NE)) { goto L_7000087ad8; }
    { uint64_t ea = x19 + 0x658ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x5d8ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_EQ)) { goto L_7000087ae0; }
L_7000087ad8:;
    x8 = (uint32_t)((uint32_t)x8 | 0x400000ull);
    { uint64_t ea = x19 + 0x5b8ull; ST32(ea, (uint32_t)x8); }
L_7000087ae0:;
    { uint64_t ea = x19 + 0x450ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    if (x9 == 0) { goto L_7000087f50; }
    if (((x8 >> 22) & 1) != 0) { goto L_7000087b8c; }
    c->x[20] = (uint64_t)(x19 + 0x8e0ull);
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000087da8; }
L_7000087afc:;
    { uint64_t ea = x19 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x7000087b04ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_70002e71d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x684ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_7000087da8; }
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[30] = 0x7000087b14ull; c->x[8] = x8; f_70002af830(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_7000087da8; }
    { uint64_t ea = x19 + 0x7a0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_7000087da8; }
    c->x[20] = (uint64_t)(x19 + 0x7a0ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint64_t)(0ull | c->x[20]);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x7000087b34ull; c->x[0] = x0; c->x[8] = x8; f_7000087f90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = c->x[20] + 0; uint64_t a = LD64(ea), b = LD64(ea + 8); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x660ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 29; uint64_t v = LD64(ea); c->x[12] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    x8 = (uint64_t)(x19 + 0x67dull);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[12]); }
    x8 = (uint64_t)(0ull | 0xfffffffeull);
    { uint64_t ea = x19 + 0x670ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x19 + 0x668ull; ST64(ea, x9); }
    x9 = (uint64_t)(0ull | 0x3f80000000000000ull);
    c->x[10] = (uint64_t)(x19 + 0x7bdull);
    { uint64_t ea = x19 + 0x678ull; ST64(ea, c->x[11]); }
    { uint64_t ea = x19 + 0x7a8ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x7b0ull; ST64(ea, 0ull); }
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x3f80000000000000ull);
    { uint64_t ea = x19 + 0x7a0ull; ST64(ea, x8); }
    { uint64_t ea = c->x[10] + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x7b8ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x8e8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_GE)) { goto L_7000087db4; }
    goto L_7000087f50;
L_7000087b8c:;
    c->x[21] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[21] + 0x80ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x5d0ull; c->v[0] = LD128(ea); }
    c->x[20] = (uint64_t)(x19 + 0x8e0ull);
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x8e0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000087d90; }
    { uint64_t ea = x19 + 0x684ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000087bf0; }
    { uint64_t ea = x19 + 0x670ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_7000087bd4; }
    // Block climbers commit displacement before consuming the queued idle clip.
    // Consume that one-update handoff on the next model evaluation, including
    // an intermediate render, so stale root motion cannot add it a second time.
    // Katherine/Rin use follower variant 10; their bar and playable rigs differ.
    const uint32_t block_motion_kind = LD32(x19 + 0x5a0ull);
    const uint32_t block_motion_variant = LD32(x19 + 0x5a4ull);
    const int block_motion_actor =
        ((block_motion_kind == 13u || block_motion_kind == 21u ||
          block_motion_kind == 22u || block_motion_kind == 23u || block_motion_kind == 24u || block_motion_kind == 25u || block_motion_kind == 28u) &&
         block_motion_variant == 0u) ||
        ((block_motion_kind == 4u || block_motion_kind == 20u) &&
         block_motion_variant == 10u && LD32(x19 + 0x5acull) == 0u);
    const int block_motion_handoff =
        block_motion_actor && LD32(x19 + 0x5a8ull) == 1u &&
        LD32(x19 + 0x660ull) == 0u && VS32(0) == 0x3f800000u;
    if (fc_nz(&F, CC_GT) && catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u) && !catherine_timing_tick() && !block_motion_handoff)
        goto L_7000087bf0;
    c->v[1] = 0xbf800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x670ull; ST32(ea, VS32(0)); }
L_7000087bd4:;
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_7000087bf0; }
    c->x[1] = (uint64_t)(x19 + 0x660ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x7000087becull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_7000087f90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x684ull; ST8(ea, 0u); }
L_7000087bf0:;
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x650ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->v[0] = 0u;
    x8 = (uint64_t)(c->x[21] + 0x10ull);
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    c->x[1] = (uint64_t)(sp_ + 0x40ull);
    c->x[2] = (uint64_t)(sp_ + 0x20ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    c->x[30] = 0x7000087c20ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_70000884f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_7000087d90; }
    { uint64_t ea = sp_ + 0x30ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x19 + 0x5f0ull; c->v[1] = LD128(ea); }
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 0), vsplat_s(VREG(vf32, 1), 3, 1), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 1), VREG(vu8, 1), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    VW(vu8, 1, 18, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 0, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    VW(vu8, 1, 6, SHUF(VREG(vu8, 16), VREG(vu8, 16), 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27));
    VW(vu8, 1, 5, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 0), VREG(vu8, 0), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 0, 5, SHUF(VREG(vu8, 5), VREG(vu8, 5), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 0, 18, SHUF(VREG(vu8, 18), VREG(vu8, 18), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_SUB, 1, 17, VREG(vf32, 16), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 6, VREG(vf32, 16), VREG(vf32, 6), (vf32){});
    x8 = (uint64_t)(sp_ + 0x0ull);
    VW(vu32, 1, 16, SHUF(VREG(vu32, 0), VREG(vu32, 2), 0, 4, 1, 5));
    VW(vu32, 1, 19, SHUF(VREG(vu32, 1), VREG(vu32, 5), 0, 4, 1, 5));
    ((sa64 *)&c->v[3])[1] = ((sa64 *)&c->v[18])[0];
    VW(vu8, 1, 18, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 19), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 16), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 0, SHUF(VREG(vu8, 18), VREG(vu8, 18), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 1), VREG(vu8, 5), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[0])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 16), VREG(vu8, 2), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 3), VREG(vf32, 2), (vf32){});
    { uint64_t ea = sp_ + 0x50ull; c->v[3] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 4), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 7), (vf32){});
    VW(vu8, 1, 0, SHUF(VREG(vu8, 6), VREG(vu8, 6), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 17), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 4, SHUF(VREG(vu8, 4), VREG(vu8, 4), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    VW(vu8, 1, 2, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 6, SHUF(VREG(vu8, 1), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 17, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    ((sa32 *)&c->v[6])[1] = ((sa32 *)&c->v[2])[1];
    VW(vu8, 0, 7, SHUF(VREG(vu8, 6), VREG(vu8, 6), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 2, SHUF(VREG(vu32, 1), VREG(vu32, 1), 0, 4, 1, 5));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 6), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 1), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu32, 1, 5, SHUF(VREG(vu32, 3), VREG(vu32, 4), 0, 4, 1, 5));
    VW(vu8, 1, 5, SHUF(VREG(vu8, 5), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_MUL, 1, 18, VREG(vf32, 17), VREG(vf32, 2), (vf32){});
    VW(vu8, 1, 4, SHUF(VREG(vu8, 5), VREG(vu8, 4), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 5, SHUF(VREG(vu8, 17), VREG(vu8, 17), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 5, SHUF(VREG(vu8, 5), VREG(vu8, 5), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[17])[1] = ((sa64 *)&c->v[5])[0];
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    ((sa64 *)&c->v[2])[1] = ((sa64 *)&c->v[16])[0];
    x8 = (uint64_t)(x8 + 0x18ull);
    VW(vu32, 1, 16, SHUF(VREG(vu32, 1), VREG(vu32, 7), 0, 4, 1, 5));
    VW(vu8, 1, 5, SHUF(VREG(vu8, 16), VREG(vu8, 1), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[6])[0];
    SV_FOP_S(FOP_MUL, 1, 16, VREG(vf32, 3), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    VW(vu8, 1, 5, SHUF(VREG(vu8, 5), VREG(vu8, 7), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 4), VREG(vf32, 2), (vf32){});
    { uint64_t ea = x19 + 0x5d0ull; c->v[6] = LD128(ea); }
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 17), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 16), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 3), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 4, VREG(vf32, 4), VREG(vf32, 7), (vf32){});
    VW(vu8, 1, 7, SHUF(VREG(vu8, 4), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    SV_FOP_S(FOP_ADD, 1, 16, VREG(vf32, 3), VREG(vf32, 18), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    { uint64_t ea = sp_ + 0x30ull; ST128(ea, c->v[1]); }
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 4), vsplat_s(VREG(vf32, 0), 3, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 16), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), vsplat_s(VREG(vf32, 3), 0, 1), (vf32){});
    VW(vu8, 0, 3, SHUF(VREG(vu8, 7), VREG(vu8, 7), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 7, SHUF(VREG(vu8, 4), VREG(vu8, 4), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    VW(vu8, 1, 16, SHUF(VREG(vu8, 7), VREG(vu8, 7), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 0, 16, SHUF(VREG(vu8, 16), VREG(vu8, 16), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu32, 1, 17, SHUF(VREG(vu32, 4), VREG(vu32, 3), 0, 4, 1, 5));
    VW(vu8, 1, 4, SHUF(VREG(vu8, 17), VREG(vu8, 4), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa64 *)&c->v[7])[1] = ((sa64 *)&c->v[16])[0];
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    VW(vu8, 1, 3, SHUF(VREG(vu8, 4), VREG(vu8, 3), 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19));
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 5), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    { uint64_t ea = sp_ + 0x50ull; ST128(ea, c->v[0]); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 6), VREG(vf32, 0), (vf32){});
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, VS64(0)); }
    { uint64_t ea = x8; sl_sts(c, 2, 1, 2, 0, ea); }
L_7000087d90:;
    x0 = (uint64_t)(x19 + 0x4a0ull);
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[30] = 0x7000087d9cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->sp = sp_; f_700008ace0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_GE)) { goto L_7000087afc; }
L_7000087da8:;
    { uint64_t ea = x19 + 0x8e8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000087f50; }
L_7000087db4:;
    c->v[9] = 0x3f800000ull;
    c->v[10] = 0xbf800000ull;
    c->x[21] = (uint64_t)(0ull | 0ull);
    c->x[22] = (uint32_t)(0x241ull);
    c->x[23] = (uint32_t)(0u | 0xfffffffeull);
    c->x[24] = (uint32_t)(0u | 0x3f800000ull);
L_7000087dcc:;
    x25 = (uint64_t)(x19 + c->x[21]);
    { uint64_t ea = x25 + 0x6acull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000087e0c; }
    { uint64_t ea = x25 + 0x698ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_7000087dec; }
    fp_op_s(c, FOP_ADD, 0, 0, 10);
    { uint64_t ea = x25 + 0x698ull; ST32(ea, VS32(0)); }
L_7000087dec:;
    { uint64_t ea = x19 + 0x670ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_HI)) { goto L_7000087e0c; }
    c->x[1] = (uint64_t)(x25 + 0x688ull);
    c->x[2] = (uint32_t)((uint32_t)c->x[22] - 0x240ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[30] = 0x7000087e08ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[25] = x25; c->sp = sp_; f_70000880b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x25 + 0x6acull; ST8(ea, 0u); }
L_7000087e0c:;
    { uint64_t ea = x19 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x7000087e14ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[25] = x25; c->sp = sp_; f_70002e71d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_7000087ee4; }
    c->x[20] = (uint64_t)(c->x[22] - 0x240ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[30] = 0x7000087e24ull; f_70002af760(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_7000087ee4; }
    { uint64_t ea = x19 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x7000087e30ull; c->x[0] = x0; f_70002e71d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x25 + 0x6acull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_7000087eac; }
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[30] = 0x7000087e40ull; c->x[8] = x8; f_70002af830(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_7000087eac; }
    x8 = (uint64_t)(x25 + 0x68cull);
    c->x[26] = (uint64_t)(x25 + 0x6a5ull);
    { uint64_t ea = x25 + 0x688ull; ST32(ea, (uint32_t)c->x[23]); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[24]); }
    { uint64_t ea = x25 + 0x694ull; ST32(ea, (uint32_t)c->x[24]); }
    { uint64_t ea = x25 + 0x6a0ull; ST64(ea, 0ull); }
    { uint64_t ea = c->x[26] + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = x25 + 0x7c8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x25 + 0x698ull; ST64(ea, 0ull); }
    if (((x8 >> 31) & 1) != 0) { goto L_7000087ef8; }
    c->x[1] = (uint64_t)(x25 + 0x7c8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[30] = 0x7000087e7cull; c->x[0] = x0; c->x[8] = x8; f_70000880b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x25 + 0x7c8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x25 + 0x7e5ull);
    { uint64_t ea = x25 + 0x688ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[26] + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x25 + 0x7e0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x25 + 0x7d8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x25 + 0x6a0ull; ST64(ea, x8); }
    { uint64_t ea = x25 + 0x7d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x25 + 0x698ull; ST64(ea, x9); }
    { uint64_t ea = x25 + 0x690ull; ST64(ea, x8); }
    goto L_7000087f20;
L_7000087eac:;
    { uint64_t ea = x25 + 0x6a4ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x25 + 0x6a8ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_7000087ee4; }
    c->x[30] = 0x7000087ec0ull; c->x[8] = x8; f_70002b7240(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x25 + 0x6a4ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x25 + 0x6a8ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x25 + 0x6a4ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x25 + 0x6a0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MIN, 0, 0, 9);
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    { uint64_t ea = x25 + 0x694ull; ST32(ea, VS32(0)); }
L_7000087ee4:;
    c->x[21] = (uint64_t)(c->x[21] + 0x28ull);
    c->x[22] = (uint64_t)(c->x[22] + 0x1ull);
    (void)(fsub64(&F, c->x[21], 0x118ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000087dcc; }
    goto L_7000087f50;
L_7000087ef8:;
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000087f20; }
    { uint64_t ea = x25 + 0x7d0ull; c->v[8] = LD32(ea); }
    { uint64_t ea = x19 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x7000087f0cull; c->x[0] = x0; c->x[8] = x8; f_70002e71d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_7000087f20; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[30] = 0x7000087f1cull; f_70002addb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + (c->x[22] << 2); ST32(ea, 0u); }
L_7000087f20:;
    x8 = (uint64_t)(x25 + 0x7ccull);
    { uint64_t ea = x25 + 0x7c8ull; ST32(ea, (uint32_t)c->x[23]); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[24]); }
    x8 = (uint64_t)(x25 + 0x7e5ull);
    { uint64_t ea = x25 + 0x7d4ull; ST32(ea, (uint32_t)c->x[24]); }
    { uint64_t ea = x25 + 0x7e0ull; ST64(ea, 0ull); }
    { uint64_t ea = x25 + 0x7d8ull; ST64(ea, 0ull); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, 0ull); }
    c->x[21] = (uint64_t)(c->x[21] + 0x28ull);
    c->x[22] = (uint64_t)(c->x[22] + 0x1ull);
    (void)(fsub64(&F, c->x[21], 0x118ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000087dcc; }
L_7000087f50:;
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x658ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x5d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x650ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x5b8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x800ull);
    { uint64_t ea = x19 + 0x5b8ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x60ull; c->v[10] = LD64(ea); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); x25 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xd0ull);
L_7000087f8c:;
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[25] = x25; c->sp = sp_; return;
}
