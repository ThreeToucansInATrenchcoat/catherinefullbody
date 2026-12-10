void f_70000884f0(Cpu *c) {
    FN_ENTER(0x70000884f0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x21 = c->x[21], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    x21 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[3]);
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[19] = (uint64_t)(0ull | c->x[2]);
    c->x[20] = (uint64_t)(0ull | c->x[1]);
    c->x[30] = 0x7000088520ull; c->x[0] = x0; c->x[21] = x21; c->sp = sp_; f_70002e71d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    if (x0 == 0) { goto L_7000088638; }
    { uint64_t ea = x21 + 0x8f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70000885e4; }
    { uint64_t ea = x21 + 0x8e4ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    if (((x9 >> 31) & 1) != 0) { goto L_70000885e4; }
    { uint64_t ea = x21 + 0x8f8ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_GE)) { goto L_70000885e4; }
    x9 = (uint64_t)(ROR64(x9, 60) & 0xfffffffffffffff0ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70000885e4; }
    { uint64_t ea = x21 + 0x468ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x7000088554ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; f_70002e71d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[30] = 0x700008855cull; f_70002af320(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    c->v[1] = 0x41f00000ull;
    fp_op_s(c, FOP_MUL, 1, 0, 1);
    { uint64_t ea = x21 + 0x8f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x10 = (uint32_t)(toint_s(c, VSF32(1), 4, 0, 32, 0));
    { uint64_t ea = x21 + 0x8e4ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    c->x[11] = (uint64_t)(x8 + (x9 << 4));
    { uint64_t ea = c->x[11] + 0x8ull; uint64_t v = LD32(ea); c->x[12] = (uint64_t)(v); }
    c->x[11] = (uint32_t)((uint32_t)c->x[12] - 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[12], (uint32_t)((uint32_t)x10)));
    x10 = (uint32_t)((fc_sub32(&F, CC_GT)) ? (uint32_t)x10 : (uint32_t)((uint32_t)c->x[11]));
    x10 = (uint64_t)(((uint64_t)(-(int64_t)((x10 >> 31) & 1)) & 0xffffffff00000000ull) | (x10 & 0xffffffffull));
    c->x[11] = (uint64_t)(x10 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[11], (uint32_t)((uint32_t)c->x[12])));
    if (fc_sub32(&F, CC_GE)) { goto L_7000088610; }
    FP_SETS(1, fromint_s(c, (uint32_t)x10, 32, 0, 0));
    c->v[2] = 0xc1f00000ull;
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    c->x[12] = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = c->x[12] + 0xe00ull; c->v[1] = LD32(ea); }
    x9 = (uint64_t)(ROR64(x9, 60) & 0xfffffffffffffff0ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x8 + (c->x[11] << 5));
    x8 = (uint64_t)(x8 + (x10 << 5));
    { uint64_t ea = x9 + 0x10ull; c->v[2] = LD128(ea); }
    { uint64_t ea = x8 + 0x10ull; c->v[3] = LD128(ea); }
    SV_FOP_S(FOP_SUB, 1, 2, VREG(vf32, 2), VREG(vf32, 3), (vf32){});
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 2), vsplat_s(VREG(vf32, 0), 0, 1), (vf32){});
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 3), VREG(vf32, 0), (vf32){});
    x9 = (uint32_t)(VS32(0));
    x8 = (uint32_t)(((sa32 *)&c->v[0])[1]);
    x10 = (uint32_t)(((sa32 *)&c->v[0])[2]);
    goto L_7000088624;
L_70000885e4:;
    x8 = (uint64_t)(c->x[20] + 0x10ull);
    (void)(fsub64(&F, c->x[20], 0x0ull));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint64_t)((fc_sub64(&F, CC_EQ)) ? 0ull : (uint64_t)(x8));
    x8 = (uint64_t)(c->x[19] + 0x10ull);
    (void)(fsub64(&F, c->x[19], 0x0ull));
    c->x[2] = (uint64_t)((fc_sub64(&F, CC_EQ)) ? 0ull : (uint64_t)(x8));
    c->x[30] = 0x7000088604ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; f_70002afa90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    if (((x0 >> 0) & 1) != 0) { goto L_7000088634; }
    x0 = (uint32_t)(0u | 0u);
    goto L_7000088638;
L_7000088610:;
    x9 = (uint64_t)(ROR64(x9, 60) & 0xfffffffffffffff0ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x10 = (uint64_t)(x8 + (x10 << 5));
    { uint64_t ea = x10 + 16; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); x8 = (uint64_t)(b); }
    { uint64_t ea = x10 + 0x18ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
L_7000088624:;
    { uint64_t ea = c->x[20] + 16; ST32(ea, (uint32_t)x9); ST32(ea + 4, (uint32_t)x8); }
    x8 = (uint64_t)(0ull | 0x3f80000000000000ull);
    { uint64_t ea = c->x[20] + 0x18ull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = c->x[19] + 16; ST64(ea, 0ull); ST64(ea + 8, x8); }
L_7000088634:;
    x0 = (uint32_t)(0u | 0x1ull);
L_7000088638:;
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 64; }
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[21] = x21; c->sp = sp_; catherine_native_gauge_clip(c); return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[21] = x21; c->sp = sp_; rt_udf(c, 0x700008864cull);
}
