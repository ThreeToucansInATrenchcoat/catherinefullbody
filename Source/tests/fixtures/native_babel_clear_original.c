/* Frozen authored Babel clear producer and initializer, captured before native presentation integration. */
void f_7000216010(Cpu *c) {
    FN_ENTER(0x7000216010ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 80; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 48; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x40ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[10] = LD32(ea); }
    c->v[8] = 0x40800000ull;
    c->v[9] = 0x3e800000ull;
    c->v[11] = 0x40400000ull;
    x19 = (uint64_t)(0ull | 0ull);
    x20 = (uint64_t)(x0 + 0x70ull);
    x21 = (uint64_t)(x0 + 0x130ull);
L_7000216048:;
    x0 = (uint64_t)(x21 - 0xa8ull);
    x30 = 0x7000216050ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 - 112; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    fp_op_s(c, FOP_MUL, 0, 1, 9);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000216074ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 - 0x38ull);
    x30 = 0x700021607cull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 11);
    fp_op_s(c, FOP_MUL, 0, 1, 9);
    fp_op_s(c, FOP_MUL, 1, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x70002160a0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0x38ull);
    x30 = 0x70002160a8ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    fp_op_s(c, FOP_MUL, 1, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x70002160ccull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0xa8ull);
    x30 = 0x70002160d4ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    fp_op_s(c, FOP_MUL, 1, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x70002160f4ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x1c0ull);
    (void)(fsub64(&F, x19, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000216048; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 80; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000214c60(Cpu *c) {
    FN_ENTER(0x7000214c60ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 112; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 80; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x2998ull; ST32(ea, 0u); }
    x0 = (uint64_t)(x0 + 0x60ull);
    x30 = 0x7000214c9cull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xda4ull; c->v[11] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc60ull; c->v[12] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x1f8ull; c->v[13] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x868ull; c->v[14] = LD32(ea); }
    x8 = (uint32_t)(0x1cecull);
    x20 = (uint64_t)(0ull | 0ull);
    c->x[21] = (uint64_t)(x19 + x8);
L_7000214cd8:;
    c->x[22] = (uint64_t)(c->x[21] + x20);
    { uint64_t ea = c->x[22] - 44; ST32(ea, 0u); }
    { uint64_t ea = c->x[22] - 32; ST32(ea, 0u); }
    x30 = 0x7000214ce8ull; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    c->v[1] = 0u;
    fp_op_s(c, FOP_ADD, 15, 0, 1);
    { uint64_t ea = c->x[22] - 28; ST32(ea, VS32(15)); }
    x30 = 0x7000214d0cull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_MUL, 0, 0, 11);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    fp_op_s(c, FOP_ADD, 0, 15, 0);
    { uint64_t ea = c->x[22] - 24; ST32(ea, VS32(0)); }
    x30 = 0x7000214d34ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_MUL, 15, 0, 12);
    { uint64_t ea = c->x[22] - 4; ST32(ea, VS32(15)); }
    x30 = 0x7000214d50ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    c->v[1] = 0xbf800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    c->v[2] = 0x41f00000ull;
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    F.nz = cmp_s(c, VSF32(0), VSF32(13));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(14) : VS32(1);
    fp_op_s(c, FOP_ADD, 0, 15, 0);
    x20 = (uint64_t)(x20 + 0x250ull);
    (void)(fsub64(&F, x20, 0xb90ull));
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_sub64(&F, CC_NE)) { goto L_7000214cd8; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb20ull; c->v[10] = LD32(ea); }
    c->v[11] = 0x3f800000ull;
    x19 = (uint64_t)(x19 + 0x1d8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_7000214dac:;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    x30 = 0x7000214dc4ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    x30 = 0x7000214ddcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    x30 = 0x7000214df4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000214e0cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000214dac; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; sp_ = ea + 112; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000214e38ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000214e3cull);
}
