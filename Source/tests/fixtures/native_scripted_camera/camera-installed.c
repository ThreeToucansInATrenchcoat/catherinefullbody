void f_7000196850(Cpu *c) {
    FN_ENTER(0x7000196850ull);
    CatherineScriptedCameraFrame scripted_frame={0}; unsigned scripted_filter=0; uint32_t scripted_eye[4],scripted_target[3];
    const unsigned native_camera=catherine_native_camera_active()&&!(LD32(c->x[0]+16)&32u);
    const unsigned native_camera_layout=(unsigned)catherine_config_setting(PC_CAMERA_INPUT_LAYOUT,0);
    catherine_native_camera_note(c->x[0],native_camera_layout);
    uint32_t campaign_mouse_y_previous=LD32(c->x[0]+0x344ull),campaign_mouse_x_previous=LD32(c->x[0]+0x3b0ull),campaign_mouse_base_angle=0;
    int32_t campaign_mouse_y_input=0,campaign_mouse_x_input=0;
    unsigned camera_y_neutral=0,camera_x_neutral=0;
    /* Controller offsets retain native30 updates; mouse and scripted view stay live. */
    const unsigned controller_camera_hold = !native_camera && catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) && catherine_config_setting(PC_CAMERA_INPUT_LAYOUT,0)!=0 && !(LD32(c->x[0]+16)&32u) && !catherine_timing_tick();
    const u128 controller_view_previous=controller_camera_hold?LD128(c->x[0]+0x360ull):0;
    const uint64_t controller_target_previous=controller_camera_hold?LD64(c->x[0]+0x380ull):0;
    const uint32_t controller_target_z_previous=controller_camera_hold?LD32(c->x[0]+0x388ull):0;
    uint32_t boss_sampled_eye[8] __attribute__((aligned(16))) = {0};
    uint32_t boss_sampled_target[3] = {0};
    unsigned boss_presentation_ready = 0;
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xc0ull);
    { uint64_t ea = sp_ + 0x70ull; ST64(ea, VS64(8)); }
    { uint64_t ea = sp_ + 0x78ull; ST64(ea, c->x[25]); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 160; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 176; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0xb0ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | 0u);
    x8 = (uint64_t)(x8 + 0x10ull);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[1]);
    { uint64_t ea = sp_ + 0x50ull; ST64(ea, x8); }
    x30 = 0x7000196890ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700012ebe0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) == 0) { goto L_70001971cc; }
    { uint64_t ea = x19 + 0x1a4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70001968cc; }
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0xa38ull; c->v[0] = LD32(ea); }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x75cull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x70001968c0ull: goto L_70001968c0; case 0x70001968c8ull: goto L_70001968c8; case 0x70001971ccull: goto L_70001971cc; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_70001968c0:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xcacull; c->v[0] = LD32(ea); }
L_70001968c8:;
    { uint64_t ea = x19 + 0x1acull; ST32(ea, VS32(0)); }
L_70001968cc:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70001968d4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008bdb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[20] = (uint64_t)(0ull | x0);
    if (x0 == 0) { goto L_700019690c; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; x30 = 0x70001968ecull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000196908; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x658ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001968f8:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700019690c; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001968f8; }
L_7000196908:;
    c->x[20] = (uint64_t)(0ull | 0ull);
L_700019690c:;
    { uint64_t ea = x19 + 0x1b0ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700019695c; }
    x30 = 0x700019691cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0x1b0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_HI)) { goto L_700019695c; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_700019695c:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000196964ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint64_t)(0ull | x0);
    if (((c->x[22] >> 0) & 1) == 0) { goto L_7000196978; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffffffdfull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
L_7000196978:;
    { uint64_t ea = x19 + 0x1acull; c->v[0] = LD32(ea); }
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000196988ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700007f750(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) == 0) { goto L_70001969d0; }
    { uint64_t ea = x19 + 0x1a8ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) != 0) { goto L_70001969d0; }
    { uint64_t ea = x19 + 0x318ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x68ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x310ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, x8); }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) == 0) { goto L_7000196a70; }
L_70001969b4:;
    { uint64_t ea = x19 + 0x1a8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_7000196a44; }
    { uint64_t ea = x19 + 0x1d0ull; c->v[1] = LD128(ea); }
    { uint64_t ea = x19 + 0x1f0ull; c->v[0] = LD128(ea); }
    VW(vu64, 1, 2, VREG(vu64, 1) | VREG(vu64, 1));
    { uint64_t ea = sp_ + 0x30ull; ST128(ea, c->v[0]); }
    goto L_7000196b60;
L_70001969d0:;
    x0 = (uint64_t)(c->x[21] + 0x3d0ull);
    c->x[1] = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x70001969dcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) == 0) { goto L_70001969fc; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x64ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = sp_ + 0x64ull; ST32(ea, VS32(0)); }
L_70001969fc:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = sp_ + 0x60ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x5e0ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_7000196a20; }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) == 0) { goto L_7000196a70; }
    goto L_70001969b4;
L_7000196a20:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x618ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LE)) { goto L_7000196a5c; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x4fcull; c->v[8] = LD32(ea); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) != 0) { goto L_70001969b4; }
    goto L_7000196a70;
L_7000196a44:;
    if (((x8 >> 3) & 1) == 0) { goto L_7000196a70; }
    c->x[22] = (uint64_t)(x19 + 0x200ull);
    c->x[23] = (uint64_t)(x19 + 0x240ull);
    c->x[24] = (uint64_t)(x19 + 0x280ull);
    c->x[25] = (uint64_t)(x19 + 0x2c0ull);
    goto L_7000196ad0;
L_7000196a5c:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb64ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 8, 0, 1);
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) != 0) { goto L_70001969b4; }
L_7000196a70:;
    { uint64_t ea = x19 + 0x1a4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint32_t)((uint32_t)x8 - 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000196a84ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019da80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x1a4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    x0 = (uint32_t)((uint32_t)x8 - 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000196a9cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019da80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x1a4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[23] = (uint64_t)(0ull | x0);
    x0 = (uint32_t)((uint32_t)x8 - 0x1ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000196ab4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019da80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x1a4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[24] = (uint64_t)(0ull | x0);
    x0 = (uint32_t)((uint32_t)x8 - 0x1ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000196accull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019da80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[25] = (uint64_t)(0ull | x0);
L_7000196ad0:;
    c->x[1] = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000196ae0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    FP_SETS(0, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    c->v[1] = 0x41200000ull;
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_PL)) { goto L_7000196afc; }
    c->v[0] = 0u;
    goto L_7000196b0c;
L_7000196afc:;
    c->v[1] = 0x3f800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LE)) { goto L_7000196b0c; }
    VW(vu64, 1, 0, VREG(vu64, 1) | VREG(vu64, 1));
L_7000196b0c:;
    { uint64_t ea = c->x[24] + 0x10ull; c->v[1] = LD128(ea); }
    { uint64_t ea = c->x[22] + 0x10ull; c->v[2] = LD128(ea); }
    { uint64_t ea = c->x[25] + 0x10ull; c->v[3] = LD128(ea); }
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    { uint64_t ea = c->x[23] + 0x10ull; c->v[4] = LD128(ea); }
    { uint64_t ea = c->x[24] + 0x30ull; c->v[5] = LD128(ea); }
    { uint64_t ea = c->x[22] + 0x30ull; c->v[6] = LD128(ea); }
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 5, VREG(vf32, 5), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 3), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 5), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 6), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 4), VREG(vf32, 2), (vf32){});
    { uint64_t ea = c->x[23] + 0x30ull; c->v[4] = LD128(ea); }
    { uint64_t ea = sp_ + 0x30ull; ST128(ea, c->v[3]); }
    { uint64_t ea = c->x[25] + 0x30ull; c->v[3] = LD128(ea); }
    SV_FOP_S(FOP_SUB, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 3), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 4), VREG(vf32, 0), (vf32){});
L_7000196b60:;
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[0]); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x4fcull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 8, 0);
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[0]); }
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 2), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    { uint64_t ea = sp_ + 0x40ull; ST128(ea, c->v[0]); }
    x30 = 0x7000196b88ull; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x2f5ull; uint64_t v = LD8(ea); c->x[22] = (uint64_t)(v); }
    x30 = 0x7000196b90ull; c->x[30] = x30; f_7000236790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], 0x0ull));
    x8 = (uint32_t)((fc_sub32(&F, CC_NE)) ? (uint32_t)x0 : (uint32_t)(-(uint32_t)x0));
    campaign_mouse_y_input=(int32_t)x8;
    (void)(fsub32(&F, (uint32_t)x8, 0x32ull));
    x9 = (uint32_t)((uint32_t)x9 & 0x20ull);
    if (fc_sub32(&F, CC_LT)) { goto L_7000196bfc; }
    if ((uint32_t)x9 != 0) { goto L_7000196bfc; }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbc0ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0x61cull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[3] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0x344ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 0, 2);
    fp_op_s(c, FOP_MUL, 5, 0, 3);
    fp_op_s(c, FOP_ADD, 0, 2, 5);
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    { uint64_t ea = x19 + 0x344ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LE)) { goto L_7000196c84; }
    x8 = (uint32_t)(0x8000ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x44220000ull);
    { uint64_t ea = x19 + 0x344ull; ST32(ea, (uint32_t)x8); }
    goto L_7000196c84;
L_7000196bfc:;
    (void)(fadd32(&F, (uint32_t)x8, 0x32ull));
    if (fc_add32(&F, CC_GT)) { goto L_7000196c60; }
    if ((uint32_t)x9 != 0) { goto L_7000196c60; }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbc0ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0x5f8ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0x344ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 3, 0, 2);
    fp_op_s(c, FOP_ADD, 0, 1, 3);
    { uint64_t ea = x8 + 0xa88ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    { uint64_t ea = x19 + 0x344ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_PL)) { goto L_7000196c84; }
    x8 = (uint32_t)(0x8000ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xc43b0000ull);
    { uint64_t ea = x19 + 0x344ull; ST32(ea, (uint32_t)x8); }
    goto L_7000196c84;
L_7000196c60:;
    camera_y_neutral=1;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x19 + 0x344ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x5f8ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0x344ull; ST32(ea, VS32(0)); }
L_7000196c84:;
    if(!native_camera||native_camera_layout==0||!camera_y_neutral)catherine_camera_neutral_forget(x19,0);
    if(controller_camera_hold) ST32(x19+0x344ull,campaign_mouse_y_previous);
    if(native_camera&&native_camera_layout!=0) ST32(x19+0x344ull,(camera_y_neutral && catherine_boss_camera_known_vptr(LD64(x19)) ? catherine_native_camera_neutral(c,x19,0,campaign_mouse_y_previous,LD32(x19+0x344ull),LD32(0x70007195f8ull),LD32(0x7000719c50ull),LD32(0x70031cc1e8ull)) : catherine_native_camera_response(campaign_mouse_y_previous,LD32(x19+0x344ull),LD32(0x7000719c50ull),LD32(0x70031cc1e8ull))));
    else ST32(x19+0x344ull,catherine_campaign_mouse_axis(x19,campaign_mouse_y_previous,campaign_mouse_y_input,LD32(x19+0x344ull),0,0));
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x40ull; c->v[4] = LD128(ea); }
    { uint64_t ea = x8 + 0x10ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(0x7000788000ull);
    { uint64_t ea = x8 + 0xe10ull; c->v[1] = LD128(ea); }
    x8 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x8 + 0x1a0ull; c->v[5] = LD128(ea); }
    x8 = (uint64_t)(0x7000782000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    c->x[22] = (uint64_t)(0x7000719000ull);
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 5), vsplat_s(VREG(vf32, 0), 1, 1), (vf32){});
    { uint64_t ea = sp_ + 0x20ull; ST128(ea, c->v[5]); }
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    { uint64_t ea = x8 + 0x330ull; c->v[2] = LD128(ea); }
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 2), vsplat_s(VREG(vf32, 0), 2, 1), (vf32){});
    VW(vu64, 1, 2, VREG(vu64, 4) | VREG(vu64, 4));
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu32, 0, 1, SHUF(VREG(vu32, 4), VREG(vu32, 4), 2, 2, 2, 2));
    ((sa64 *)&c->v[2])[1] = ((sa64 *)&c->v[1])[0];
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), VREG(vf32, 2), (vf32){});
    VW(vu32, 0, 2, SHUF(VREG(vu32, 1), VREG(vu32, 1), 2, 2, 2, 2));
    SV_FOP_S(FOP_ADD, 0, 1, SHUF(VQ(vf32, 0, 1), VQ(vf32, 0, 1), 0, 4, 2, 2), SHUF(VQ(vf32, 0, 1), VQ(vf32, 0, 1), 1, 5, 2, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 0, 1, VQ(vf32, 0, 2), VQ(vf32, 0, 1), (vf32){});
    VW(vu32, 1, 1, SHUF(VREG(vu32, 1), VREG(vu32, 1), 0, 0, 0, 0));
    VW(vf32, 1, 2, vrsqrte_s(c, VREG(vf32, 1)));
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_RSQRTS, 1, 3, vneg_s(VREG(vf32, 3)), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 2), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_RSQRTS, 1, 1, vneg_s(VREG(vf32, 3)), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 4), VREG(vf32, 1), (vf32){});
    VW(vu32, 0, 2, SHUF(VREG(vu32, 1), VREG(vu32, 1), 2, 2, 2, 2));
    ((sa64 *)&c->v[1])[1] = ((sa64 *)&c->v[2])[0];
    VW(vu32, 0, 2, SHUF(VREG(vu32, 0), VREG(vu32, 0), 2, 2, 2, 2));
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[2])[0];
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    VW(vu32, 0, 1, SHUF(VREG(vu32, 0), VREG(vu32, 0), 2, 2, 2, 2));
    SV_FOP_S(FOP_ADD, 0, 0, SHUF(VQ(vf32, 0, 0), VQ(vf32, 0, 0), 0, 4, 2, 2), SHUF(VQ(vf32, 0, 0), VQ(vf32, 0, 0), 1, 5, 2, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 0, 0, VQ(vf32, 0, 0), VQ(vf32, 0, 1), (vf32){});
    c->v[1] = 0xbf800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LE)) { goto L_7000196d4c; }
    c->v[1] = 0x3f800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_7000196d54; }
    x30 = 0x7000196d44ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c82c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    goto L_7000196d58;
L_7000196d4c:;
    { uint64_t ea = c->x[22] + 0x678ull; c->v[8] = LD32(ea); }
    goto L_7000196d58;
L_7000196d54:;
    c->v[8] = 0u;
L_7000196d58:;
    { uint64_t ea = sp_ + 0x0ull; c->v[1] = LD128(ea); }
    { uint64_t ea = sp_ + 0x30ull; c->v[0] = LD128(ea); }
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 1), VREG(vf32, 0), (vf32){});
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[0]); }
    x30 = 0x7000196d6cull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x2f6ull; uint64_t v = LD8(ea); c->x[23] = (uint64_t)(v); }
    x30 = 0x7000196d74ull; c->x[30] = x30; f_7000236720(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x0ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_NE)) ? (uint32_t)x0 : (uint32_t)(-(uint32_t)x0));
    campaign_mouse_x_input=(int32_t)x9;campaign_mouse_base_angle=VS32(8);
    (void)(flogic32(&F, (uint32_t)x8 & 0x20ull));
    c->x[10] = (uint32_t)((fc_logic32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x9, 0x32ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000196df4; }
    if ((uint32_t)c->x[10] == 0) { goto L_7000196df4; }
    { uint64_t ea = c->x[22] + 0x678ull; c->v[0] = LD32(ea); }
    c->x[10] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[10] + 0x2ccull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    FP_SETS(1, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x9 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0xbc0ull; c->v[2] = LD32(ea); }
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0xc50ull; c->v[3] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = x19 + 0x3b0ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 1);
    fp_op_s(c, FOP_SUB, 1, 1, 2);
    fp_op_s(c, FOP_MUL, 4, 1, 3);
    fp_op_s(c, FOP_ADD, 1, 2, 4);
    { uint64_t ea = x19 + 0x3b0ull; ST32(ea, VS32(1)); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    { uint64_t ea = sp_ + 0; u128 a = LD128(ea), b = LD128(ea + 16); c->v[2] = a; c->v[1] = b; }
    if (fc_nz(&F, CC_LT)) { goto L_7000196e50; }
    { uint64_t ea = x19 + 0x3b0ull; ST32(ea, VS32(0)); }
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    if (((x8 >> 5) & 1) != 0) { goto L_7000196f00; }
    goto L_7000196e8c;
L_7000196df4:;
    (void)(fadd32(&F, (uint32_t)x9, 0x32ull));
    c->x[11] = (uint32_t)((fc_add32(&F, CC_LE)) ? 0u : (uint32_t)(0u + 1));
    c->x[10] = (uint32_t)((uint32_t)c->x[10] ^ 0x1ull);
    c->x[10] = (uint32_t)((uint32_t)c->x[11] | (uint32_t)c->x[10]);
    if (((c->x[10] >> 0) & 1) != 0) { goto L_7000196e5c; }
    x9 = (uint32_t)(0u - (uint32_t)x9);
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x9 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0x714ull; c->v[1] = LD32(ea); }
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0xc50ull; c->v[3] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 0, 1);
    c->v[0] = VS32(8) ^ 0x80000000u;
    fp_op_s(c, FOP_MUL, 1, 1, 8);
    { uint64_t ea = x19 + 0x3b0ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 1, 2);
    fp_op_s(c, FOP_MUL, 4, 1, 3);
    fp_op_s(c, FOP_ADD, 1, 2, 4);
    { uint64_t ea = x19 + 0x3b0ull; ST32(ea, VS32(1)); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    { uint64_t ea = sp_ + 0; u128 a = LD128(ea), b = LD128(ea + 16); c->v[2] = a; c->v[1] = b; }
    if (fc_nz(&F, CC_HI)) { goto L_7000196e50; }
    { uint64_t ea = x19 + 0x3b0ull; ST32(ea, VS32(0)); }
L_7000196e50:;
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    if (((x8 >> 5) & 1) == 0) { goto L_7000196e8c; }
    goto L_7000196f00;
L_7000196e5c:;
    camera_x_neutral=1;
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x19 + 0x3b0ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x9 + 0xf70ull; c->v[1] = LD32(ea); }
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0xc50ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 1, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x19 + 0x3b0ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0; u128 a = LD128(ea), b = LD128(ea + 16); c->v[2] = a; c->v[1] = b; }
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 2), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    if (((x8 >> 5) & 1) != 0) { goto L_7000196f00; }
L_7000196e8c:;
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[1]); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000196ea4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700022f2d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000196eb8; }
    { uint64_t ea = sp_ + 0x10ull; c->v[1] = LD128(ea); }
    c->v[17] = 0x3f800000ull;
    { uint64_t ea = x19 + 0x3bcull; ST32(ea, 0u); }
    goto L_7000196f04;
L_7000196eb8:;
    { uint64_t ea = c->x[21] + 0x170ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x3bcull; ST32(ea, 0u); }
    { uint64_t ea = sp_ + 0x10ull; c->v[1] = LD128(ea); }
    { uint64_t ea = c->x[21] + 0x18cull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    if (((x9 >> 9) & 1) != 0) { goto L_7000196ef4; }
    c->x[10] = (uint32_t)(0xc1c0ull);
    (void)(flogic32(&F, (uint32_t)((uint32_t)x9 & (uint32_t)c->x[10])));
    if (fc_logic32(&F, CC_EQ)) { goto L_7000196f00; }
    if (((x9 >> 15) & 1) == 0) { goto L_7000196ee0; }
    { uint64_t ea = c->x[21] + 0x174ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_7000196ee0:;
    c->v[17] = 0x40000000ull;
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001971ec; }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000196f04; }
L_7000196ef4:;
    { uint64_t ea = x19 + 0x3bcull; ST32(ea, 0u); }
L_7000196ef8:;
    c->v[17] = 0x40000000ull;
    goto L_7000196f04;
L_7000196f00:;
    c->v[17] = 0x3f800000ull;
L_7000196f04:;
    if(!native_camera||native_camera_layout==0||!camera_x_neutral)catherine_camera_neutral_forget(x19,1);
    if(controller_camera_hold) ST32(x19+0x3b0ull,campaign_mouse_x_previous);
    if(native_camera&&native_camera_layout!=0) ST32(x19+0x3b0ull,(camera_x_neutral && catherine_boss_camera_known_vptr(LD64(x19)) ? catherine_native_camera_neutral(c,x19,1,campaign_mouse_x_previous,LD32(x19+0x3b0ull),LD32(0x7000719f70ull),LD32(0x7000719c50ull),LD32(0x70031cc1e8ull)) : catherine_native_camera_response(campaign_mouse_x_previous,LD32(x19+0x3b0ull),LD32(0x7000719c50ull),LD32(0x70031cc1e8ull))));
    else ST32(x19+0x3b0ull,catherine_campaign_mouse_axis(x19,campaign_mouse_x_previous,campaign_mouse_x_input,LD32(x19+0x3b0ull),1,campaign_mouse_base_angle));
    { uint64_t ea = sp_ + 0x30ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x19 + 0x3bcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    { uint64_t ea = c->x[22] + 0x678ull; c->v[3] = LD32(ea); }
    { uint64_t ea = x19 + 0x3b0ull; c->v[2] = LD32(ea); }
    x8 = (uint32_t)(0xf983ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3f220000ull);
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 1), (vf32){});
    c->v[1] = 0u;
    c->v[3] = fc_sub32(&F, CC_EQ) ? VS32(1) : VS32(3);
    fp_op_s(c, FOP_ADD, 2, 2, 3);
    VW(vu32, 1, 4, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xfdaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3fc90000ull);
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x2168ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x33a20000ull);
    SV_FOP_S(FOP_MUL, 1, 3, VREG(vf32, 4), vsplat_s(VREG(vf32, 2), 0, 1), (vf32){});
    c->v[4] = ((u128)0x8000000080000000ull << 64 | 0x8000000080000000ull);
    VW(vu64, 1, 4, VREG(vu64, 3) & VREG(vu64, 4));
    VW(vu64, 1, 4, VREG(vu64, 4) | 0x3f0000003f000000ull);
    VW(vu32, 1, 2, SHUF(VREG(vu32, 2), VREG(vu32, 2), 0, 0, 0, 0));
    SV_FOP_S(FOP_ADD, 1, 3, VREG(vf32, 3), VREG(vf32, 4), (vf32){});
    VW(vu32, 1, 3, vtoint_s(c, VREG(vf32, 3), 3, 0, 0));
    VW(vf32, 1, 4, vfromint_s(c, VREG(vu32, 3), 0, 0));
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    VW(vu32, 1, 5, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x4993ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbab20000ull);
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xa036ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3d2a0000ull);
    VW(vu32, 1, 7, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8c6eull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xb94c0000ull);
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 4), VREG(vf32, 5), (vf32){});
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 2), VREG(vf32, 2), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 2), VREG(vf32, 4), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 6, VREG(vf32, 6), VREG(vf32, 7), (vf32){});
    VW(vu32, 1, 7, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0x8342ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x3c080000ull);
    VW(vu32, 1, 16, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xffdfull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbeff0000ull);
    SV_FOP_S(FOP_MUL, 1, 6, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 4), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 7, VREG(vf32, 7), VREG(vf32, 16), (vf32){});
    VW(vu32, 1, 16, (vu32){} + (uint32_t)x8);
    x8 = (uint32_t)(0xaaa1ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xbe2a0000ull);
    SV_FOP_S(FOP_MUL, 1, 7, VREG(vf32, 4), VREG(vf32, 7), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 6, VREG(vf32, 6), VREG(vf32, 16), (vf32){});
    VW(vu32, 1, 16, (vu32){} + (uint32_t)x8);
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    SV_FOP_S(FOP_MUL, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    c->v[6] = ((u128)0x3f8000003f800000ull << 64 | 0x3f8000003f800000ull);
    SV_FOP_S(FOP_ADD, 1, 7, VREG(vf32, 7), VREG(vf32, 16), (vf32){});
    c->v[16] = ((u128)0x300000003ull << 64 | 0x300000003ull);
    SV_FOP_S(FOP_ADD, 1, 4, VREG(vf32, 4), VREG(vf32, 6), (vf32){});
    VW(vu64, 1, 6, VREG(vu64, 3) & VREG(vu64, 16));
    SV_FOP_S(FOP_MUL, 1, 5, VREG(vf32, 5), VREG(vf32, 7), (vf32){});
    c->v[7] = ((u128)0x100000001ull << 64 | 0x100000001ull);
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 2), VREG(vf32, 5), (vf32){});
    VW(vu32, 1, 5, VREG(vu32, 6) + VREG(vu32, 7));
    VW(vu64, 1, 6, VREG(vu64, 3) & VREG(vu64, 7));
    VW(vu64, 1, 7, VREG(vu64, 5) & VREG(vu64, 7));
    VW(vu32, 1, 6, (vu32)(VREG(vs32, 6) == 0));
    VW(vu32, 1, 7, (vu32)(VREG(vs32, 7) == 0));
    VW(vu64, 1, 6, (VREG(vu64, 6) & VREG(vu64, 2)) | (~VREG(vu64, 6) & VREG(vu64, 4)));
    VW(vu64, 1, 7, (VREG(vu64, 7) & VREG(vu64, 2)) | (~VREG(vu64, 7) & VREG(vu64, 4)));
    c->v[2] = ((u128)0x200000002ull << 64 | 0x200000002ull);
    VW(vu64, 1, 3, VREG(vu64, 3) & VREG(vu64, 2));
    VW(vu64, 1, 2, VREG(vu64, 5) & VREG(vu64, 2));
    VW(vu32, 1, 3, (vu32)(VREG(vs32, 3) == 0));
    VW(vu32, 1, 4, VREG(vu32, 6) ^ 0x80000000u);
    VW(vu32, 1, 2, (vu32)(VREG(vs32, 2) == 0));
    VW(vu64, 1, 3, (VREG(vu64, 3) & VREG(vu64, 6)) | (~VREG(vu64, 3) & VREG(vu64, 4)));
    VW(vu32, 1, 4, VREG(vu32, 7) ^ 0x80000000u);
    VW(vu64, 1, 2, (VREG(vu64, 2) & VREG(vu64, 7)) | (~VREG(vu64, 2) & VREG(vu64, 4)));
    VW(vu32, 1, 5, VREG(vu32, 3) ^ 0x80000000u);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[1])[0];
    VW(vu64, 1, 4, VREG(vu64, 2) | VREG(vu64, 2));
    VW(vu8, 1, 5, SHUF(VREG(vu8, 5), VREG(vu8, 5), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[1])[0];
    ((sa32 *)&c->v[5])[1] = ((sa32 *)&c->v[1])[0];
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[1])[0];
    ((sa64 *)&c->v[4])[1] = ((sa64 *)&c->v[5])[0];
    { uint64_t ea = sp_ + 0x40ull; c->v[5] = LD128(ea); }
    ((sa64 *)&c->v[3])[1] = ((sa64 *)&c->v[2])[0];
    { uint64_t ea = sp_ + 0x20ull; c->v[2] = LD128(ea); }
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 2), vsplat_s(VREG(vf32, 5), 1, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 4), vsplat_s(VREG(vf32, 5), 0, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 2, VREG(vf32, 3), vsplat_s(VREG(vf32, 5), 2, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 2), VREG(vf32, 1), (vf32){});
    if (((x8 >> 5) & 1) == 0) { goto L_70001970a0; }
    { uint64_t ea = x19 + 0x1a8ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    if (((x9 >> 1) & 1) != 0) { goto L_70001970ac; }
L_70001970a0:;
    { uint64_t ea = sp_ + 0x60ull; c->v[2] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 1), VREG(vf32, 2), (vf32){});
    goto L_70001970b0;
L_70001970ac:;
    { uint64_t ea = sp_ + 0x60ull; c->v[2] = LD128(ea); }
L_70001970b0:;
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    { uint64_t ea = x19 + 0x340ull; c->v[2] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 2, VREG(vf32, 0), VREG(vf32, 2), (vf32){});
    c->v[0] = ((sa32 *)&c->v[2])[1];
    c->v[3] = ((sa32 *)&c->v[2])[2];
    { uint64_t ea = sp_ + 0x60ull; ST128(ea, c->v[2]); }
    if (((x8 >> 5) & 1) == 0) { goto L_70001970d0; }
    { uint64_t ea = x19 + 0x320ull; c->v[17] = LD32(ea); }
L_70001970d0:;
    memcpy(scripted_eye,&c->v[1],16);memcpy(scripted_target,&c->v[2],12);
    scripted_filter=catherine_scripted_boss_camera_begin(c,x19,(uint32_t)x8,catherine_boss_camera_generation(),scripted_eye,scripted_target,VS32(17),&scripted_frame);
    { uint64_t ea = x19 + 0x360ull; c->v[5] = LD128(ea); }
    x9 = (uint32_t)(0xcccdull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x3d4c0000ull);
    x9 = catherine_campaign_view_filter_weight(x19, (uint32_t)x9, VSF32(17));
    scripted_frame.base[0]=(uint32_t)x9;
    VW(vu32, 1, 6, (vu32){} + (uint32_t)x9);
    { uint64_t ea = x19 + 0x380ull; c->v[7] = LD32(ea); }
    SV_FOP_S(FOP_SUB, 1, 1, VREG(vf32, 1), VREG(vf32, 5), (vf32){});
    c->x[10] = (uint64_t)(0x700071a000ull);
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), VREG(vf32, 6), (vf32){});
    { uint64_t ea = x19 + 0x388ull; c->v[6] = LD32(ea); }
    SV_FOP_S(FOP_MUL, 1, 1, VREG(vf32, 1), vsplat_s(VREG(vf32, 17), 0, 1), (vf32){});
    fp_op_s(c, FOP_SUB, 2, 2, 7);
    SV_FOP_S(FOP_ADD, 1, 1, VREG(vf32, 5), VREG(vf32, 1), (vf32){});
    { uint64_t ea = c->x[10] + 0x198ull; c->v[5] = LD32(ea); }
    c->v[5] = catherine_campaign_view_filter_weight(x19, VS32(5), VSF32(17));
    scripted_frame.base[1]=scripted_frame.base[3]=VS32(5);
    { uint64_t ea = x19 + 0x384ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 3, 3, 6);
    x9 = (uint64_t)(0x700079f000ull);
    x9 = (uint64_t)(x9 + 0x988ull);
    fp_op_s(c, FOP_MUL, 2, 2, 5);
    F.nz = cmp_s(c, VSF32(4), VSF32(0));
    c->x[10] = (uint32_t)((fc_nz(&F, CC_LE)) ? 0u : (uint32_t)(0u + 1));
    fp_op_s(c, FOP_MUL, 3, 3, 5);
    fp_op_s(c, FOP_SUB, 5, 0, 4);
    { uint64_t ea = x19 + 0x360ull; ST128(ea, c->v[1]); }
    { uint64_t ea = x9 + ((uint64_t)(uint32_t)c->x[10] << 2); c->v[1] = LD32(ea); }
    c->v[1] = catherine_campaign_view_filter_weight(x19, VS32(1), VSF32(17));
    scripted_frame.base[2]=VS32(1);
    fp_op_s(c, FOP_MUL, 1, 5, 1);
    fp_op_s(c, FOP_MUL, 2, 17, 2);
    fp_op_s(c, FOP_ADD, 2, 7, 2);
    fp_op_s(c, FOP_MUL, 1, 17, 1);
    fp_op_s(c, FOP_ADD, 1, 4, 1);
    { uint64_t ea = x19 + 0x380ull; ST32(ea, VS32(2)); }
    fp_op_s(c, FOP_MUL, 2, 17, 3);
    fp_op_s(c, FOP_ADD, 2, 6, 2);
    c->x[21] = (uint64_t)(x19 + 0x350ull);
    { uint64_t ea = x19 + 0x384ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x19 + 0x388ull; ST32(ea, VS32(2)); }
    scripted_filter=catherine_scripted_boss_camera_finish(c,&scripted_frame);
    if (((x8 >> 5) & 1) == 0) { goto L_7000197178; }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_7000197178; }
    if(!scripted_filter || scripted_frame.logical_update){
    x8 = (uint32_t)((uint32_t)x8 | 0x400ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    }
L_7000197178:;
    if(controller_camera_hold){ST128(x19+0x360ull,controller_view_previous);ST64(x19+0x380ull,controller_target_previous);ST32(x19+0x388ull,controller_target_z_previous);}
    {
        uint64_t holder = LD64(0x7000cca5d8ull), manager = holder ? LD64(holder) : 0;
        uint64_t stage = manager ? LD64(manager + 0x668ull) : 0;
        uint64_t units = LD64(0x7000ccac98ull); float unit = 0.f;
        uint32_t unit_bits = units ? LD32(units) : 0; memcpy(&unit, &unit_bits, 4);
        CatherineBossCameraKey key = {0};
        key.owner = x19; key.component = c->x[20]; key.stage = stage; key.vptr = LD64(x19);
        key.generation = catherine_boss_camera_generation();
        key.stage_id = stage ? LD32(stage + 0x18ull) : 0; key.floor = stage ? LD32(stage + 0x1cull) : 0;
        key.kind = LD32(x19 + 0x148ull); key.mode = LD32(x19 + 0x1a4ull);
        key.layout = (unsigned)catherine_config_setting(PC_CAMERA_INPUT_LAYOUT, 0);
        uint32_t row[6] = {LD32(x19+0x360ull), LD32(x19+0x364ull), LD32(x19+0x368ull),
            LD32(x19+0x380ull), LD32(x19+0x384ull), LD32(x19+0x388ull)};
        if (!native_camera && catherine_boss_camera_sample(&catherine_boss_camera_presentation_context, &key,
                catherine_camera_render_clock(), catherine_high_refresh_active(),
                LD8(0x7000d06360ull)&1u, LD32(x19+0x10ull), unit*5.f, row)) {
            memcpy(boss_sampled_eye, (const void *)(uintptr_t)(x19+0x350ull), sizeof boss_sampled_eye);
            for (unsigned i=0; i<3; ++i) { boss_sampled_eye[4+i]=row[i]; boss_sampled_target[i]=row[3+i]; }
            boss_presentation_ready = 1;
        }
    }

    if(scripted_filter && scripted_frame.render_valid){
        memcpy(boss_sampled_eye,(const void*)(uintptr_t)(x19+0x350ull),sizeof boss_sampled_eye);
        memcpy(boss_sampled_eye+4,scripted_frame.render,16);memcpy(boss_sampled_target,scripted_frame.render+4,12);boss_presentation_ready=1;
    }
    x0 = (uint64_t)(c->x[20] + 0x90ull);
    x30 = 0x7000197180ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008ac70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[1] = boss_presentation_ready ? (uint64_t)(uintptr_t)boss_sampled_eye : (uint64_t)(0ull | c->x[21]);
    x30 = 0x700019718cull; c->x[0] = x0; c->x[30] = x30; f_700007fa00(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x380ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x388ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    if (boss_presentation_ready) { x8=(uint64_t)boss_sampled_target[0] | ((uint64_t)boss_sampled_target[1]<<32); x9=boss_sampled_target[2]; }
    c->x[1] = (uint64_t)(c->x[20] + 0x2a0ull);
    c->x[2] = (uint64_t)(c->x[20] + 0x2c0ull);
    c->x[3] = (uint64_t)(c->x[20] + 0x2e0ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0x2d0ull; ST64(ea, x8); }
    { uint64_t ea = c->x[20] + 0x2d8ull; ST32(ea, (uint32_t)x9); }
    x30 = 0x70001971b0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700007fb80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70001971b4ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70001971ccull; c->x[0] = x0; c->x[30] = x30; f_700007d9a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70001971cc:;
    { uint64_t ea = sp_ + 0x70ull; c->v[8] = LD64(ea); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x78ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xc0ull);
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
L_70001971ec:;
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x3bcull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70001971f8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700012ebe0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x10ull; c->v[1] = LD128(ea); }
    goto L_7000196ef8;
}