/* Frozen pre-native-UV callback. Logical/RNG regression reference only. */
void f_original(Cpu *c) {
    FN_ENTER(0x700008c0a0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x90ull);
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 80; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x80ull);
    { uint64_t ea = x0 + 0x40ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x0 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    F.nz = cmp_s(c, VSF32(0), 0);
    x19 = (uint64_t)(0ull | x0);
    if (fc_nz(&F, CC_GT)) F.nz = nz_sub32((uint32_t)x8, 0x0ull); else F.nz = 0x40000000ull;
    if (fc_nz(&F, CC_NE)) { goto L_700008c2d4; }
    c->x[20] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[20] + 0xf10ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700008c30c; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700008c30c; }
    x8 = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = x8 + 0x2dcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x70ull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    if (fc_nz(&F, CC_EQ)) { goto L_700008c124; }
    x8 = (uint64_t)(0x7000d02000ull);
    x8 = (uint64_t)(x8 + 0x2dcull);
    c->x[9] = (uint64_t)(0x70009f5000ull);
    c->x[10] = (uint32_t)(0u | 0x3f000000ull);
    { uint64_t ea = x8 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[9] + 0xc38ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, VS32(0)); }
L_700008c124:;
    x30 = 0x700008c128ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700008c1fc; }
    x8 = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
    c->v[9] = 0x3f800000ull;
    /* Retain effect setup/output per-render; phase and random retargets use authored time. */
    if (!(!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) || catherine_timing_tick())) { goto L_700008c1fc; }
    { uint64_t ea = x8 + 0x2e4ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    F.nz = cmp_s(c, VSF32(1), VSF32(9));
    { uint64_t ea = x8 + 0x2e4ull; ST32(ea, VS32(1)); }
    if (fc_nz(&F, CC_LE)) { goto L_700008c1a8; }
    x21 = (uint64_t)(0x7000d02000ull);
    x21 = (uint64_t)(x21 + 0x2e4ull);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700008c178ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[10] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 10);
    { uint64_t ea = x21 + 0x4ull; ST32(ea, VS32(0)); }
    x30 = 0x700008c194ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 10);
    { uint64_t ea = x21 + 0x8ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
L_700008c1a8:;
    x8 = (uint64_t)(0x70009f5000ull);
    { uint64_t ea = x8 + 0xc38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(0), VSF32(9));
    { uint64_t ea = x8 + 0xc38ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LE)) { goto L_700008c1fc; }
    x21 = (uint64_t)(0x70009f5000ull);
    x21 = (uint64_t)(x21 + 0xc38ull);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700008c1d0ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    { uint64_t ea = x21 + 0x4ull; ST32(ea, VS32(0)); }
    x30 = 0x700008c1ecull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    { uint64_t ea = x21 + 0x8ull; ST32(ea, VS32(0)); }
L_700008c1fc:;
    x21 = (uint64_t)(0x7000d02000ull);
    x21 = (uint64_t)(x21 + 0x2e0ull);
    c->x[22] = (uint64_t)(0x70009f5000ull);
    c->x[22] = (uint64_t)(c->x[22] + 0xc38ull);
    { uint64_t ea = x21 + 0; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = x19 + 116; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 9, 1, 3);
    { uint64_t ea = c->x[22] + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 10, 3, 1);
    fp_op_s(c, FOP_DIV, 1, 9, 3);
    c->v[4] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 1, 1, 4);
    fp_op_s(c, FOP_DIV, 3, 10, 3);
    fp_op_s(c, FOP_ADD, 3, 3, 4);
    fp_op_s(c, FOP_ADD, 1, 1, 1);
    fp_op_s(c, FOP_MUL, 1, 1, 1);
    c->v[4] = 0x3f800000ull;
    /* Output the retained UV phase on intermediate renders. */
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) || catherine_timing_tick()) fp_op_s(c, FOP_ADD, 0, 2, 0);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_SUB, 11, 4, 1);
    fp_op_s(c, FOP_ADD, 1, 3, 3);
    fp_op_s(c, FOP_MUL, 6, 1, 1);
    { uint64_t ea = x19 + 0x6bull; c->v[1] = LD8(ea); }
    fp_op_s(c, FOP_SUB, 12, 4, 6);
    FP_SETS(13, fromint_s(c, VS32(1), 32, 1, 0));
    x30 = 0x700008c264ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_MUL, 0, 8, 0);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x21 + 8; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[11] = (uint64_t)(a); c->x[12] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x68ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x69ull; uint64_t v = LD8(ea); c->x[9] = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 0, 13);
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_MIN, 1, 0, 1);
    c->v[0] = 0u;
    { uint64_t ea = x19 + 0x6aull; uint64_t v = LD8(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 8; ST32(ea, (uint32_t)c->x[11]); ST32(ea + 4, (uint32_t)c->x[12]); }
    c->x[12] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 0; ST32(ea, VS32(9)); ST32(ea + 4, VS32(11)); }
    { uint64_t ea = c->x[22] + 4; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[13] = (uint64_t)(a); c->x[14] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; ST32(ea, VS32(10)); ST32(ea + 4, VS32(12)); }
    { uint64_t ea = sp_ + 24; ST32(ea, (uint32_t)c->x[13]); ST32(ea + 4, (uint32_t)c->x[14]); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(0) : VS32(1);
    x8 = (uint32_t)(((uint32_t)x8 & 0xffff0000ull) | ((((uint32_t)x8 & 0xffff00ffull) | (ROR32((uint32_t)c->x[9], 24) & 0xff00ull)) & 0xffffull));
    c->x[11] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x8 = (uint32_t)(((uint32_t)x8 & 0xff000000ull) | ((((uint32_t)x8 & 0xff00ffffull) | (ROR32((uint32_t)c->x[10], 16) & 0xff0000ull)) & 0xffffffull));
    x8 = (uint32_t)(((uint32_t)x8 & 0x0ull) | ((((uint32_t)x8 & 0xffffffull) | (ROR32((uint32_t)c->x[11], 8) & 0xff000000ull)) & 0xffffffffull));
    { uint64_t ea = sp_ + 32; ST32(ea, (uint32_t)c->x[12]); ST32(ea + 4, (uint32_t)x8); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x28ull; ST64(ea, x8); }
    x30 = 0x700008c2d0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002d3990(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700008c374;
L_700008c2d4:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x4ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x3f800000ull);
    x8 = (uint64_t)((x8 & 0xffff0000ffffffffull) | 0x100000000ull);
    { uint64_t ea = sp_ + 12; ST64(ea, x8); }
    x8 = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x18ull; ST8(ea, 0u); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700008c308ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002d3170(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700008c374;
L_700008c30c:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x498ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)(0x6480ull);
    { uint64_t ea = x8 + c->x[9]; c->v[0] = LD32(ea); }
    c->x[9] = (uint32_t)(0x6484ull);
    { uint64_t ea = x8 + c->x[9]; c->v[1] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    if ((uint32_t)x8 == 0) { goto L_700008c344; }
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x19 + 0x9cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_700008c368;
L_700008c344:;
    { uint64_t ea = x19 + 0xb0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700008c374; }
    { uint64_t ea = x19 + 0xb8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700008c35c; }
    if ((uint32_t)x8 != 0) { goto L_700008c374; }
L_700008c35c:;
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x19 + 0xb4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_700008c368:;
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700008c374ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002d3830(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700008c374:;
    { uint64_t ea = sp_ + 80; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x90ull);
    c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c394ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c398ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c39cull);
}
