void f_70001a49f0(Cpu *c) {
    FN_ENTER(0x70001a49f0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xe0ull);
    { uint64_t ea = sp_ + 0xb0ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 208; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0xd0ull);
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a4a18ull; c->x[0] = x0; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x70001a4a28ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[1] = (uint64_t)(x0 + 0x2d0ull);
    x0 = (uint64_t)(sp_ + 0x30ull);
    x30 = 0x70001a4a34ull; c->x[0] = x0; c->x[30] = x30; f_700008a930(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x80ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001a4b9c; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    x30 = 0x70001a4a50ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700019e020(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; c->v[0] = LD128(ea); }
    x21 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x30ull);
    c->x[1] = (uint64_t)(sp_ + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[0]); }
    x30 = 0x70001a4a68ull; c->x[0] = x0; c->x[21] = x21; c->x[30] = x30; f_700008b170(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x21 + 0x10ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x0ull; c->v[4] = LD128(ea); }
    { uint64_t ea = x8 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 2, 0, 1);
    { uint64_t ea = x21 + 0x18ull; c->v[3] = LD32(ea); }
    x8 = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    fp_op_s(c, FOP_DIV, 3, 3, 1);
    FP_SETS(2, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 0));
    fp_op_s(c, FOP_MUL, 2, 1, 2);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 1, 3);
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[2])[0];
    VW(vu64, 1, 3, VREG(vu64, 4) | VREG(vu64, 4));
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = sp_ + 0x20ull; c->v[1] = LD32(ea); }
    FP_SETS(1, op_s(c, FOP_ABD, VSF32(1), VSF32(2), 0));
    c->v[2] = 0x41200000ull;
    F.nz = cmp_s(c, VSF32(1), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_70001a4ac4; }
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(0)); }
L_70001a4ac4:;
    { uint64_t ea = sp_ + 0x20ull; c->v[0] = LD128(ea); }
    SV_FOP_S(FOP_SUB, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    VW(vu32, 0, 1, SHUF(VREG(vu32, 0), VREG(vu32, 0), 2, 2, 2, 2));
    ((sa64 *)&c->v[0])[1] = ((sa64 *)&c->v[1])[0];
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), VREG(vf32, 0), (vf32){});
    VW(vu32, 0, 1, SHUF(VREG(vu32, 0), VREG(vu32, 0), 2, 2, 2, 2));
    SV_FOP_S(FOP_ADD, 0, 0, SHUF(VQ(vf32, 0, 0), VQ(vf32, 0, 0), 0, 4, 2, 2), SHUF(VQ(vf32, 0, 0), VQ(vf32, 0, 0), 1, 5, 2, 2), (vf32){});
    SV_FOP_S(FOP_ADD, 0, 1, VQ(vf32, 0, 0), VQ(vf32, 0, 1), (vf32){});
    fp_op_s(c, FOP_SQRT, 0, 1, 1);
    F.nz = cmp_s(c, VSF32(0), VSF32(0));
    if (fc_nz(&F, CC_VC)) { goto L_70001a4af8; }
    VW(vu64, 1, 0, VREG(vu64, 1) | VREG(vu64, 1));
    x30 = 0x70001a4af8ull; c->x[8] = x8; c->x[30] = x30; f_70005c8290(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70001a4af8:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x400ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    x21 = (uint32_t)((fc_nz(&F, CC_PL)) ? 0u : (uint32_t)(0u + 1));
    { uint64_t ea = x19 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x44ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x7cull; ST32(ea, (uint32_t)c->x[9]); }
    if (((x8 >> 1) & 1) != 0) { goto L_70001a4b7c; }
L_70001a4b18:;
    if ((uint32_t)x21 == 0) { goto L_70001a4b7c; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x70001a4b2cull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 7) & 1) == 0) { goto L_70001a4b60; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x70001a4b44ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0xffffffffull);
    c->x[1] = (uint32_t)(0u | 0x18ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->pc = x8; x30 = 0x70001a4b60ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70001a4b60:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0xffffffffull);
    c->x[1] = (uint32_t)(0x1dull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->pc = x8; x30 = 0x70001a4b7cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70001a4b7c:;
    x0 = (uint64_t)(sp_ + 0x30ull);
    x30 = 0x70001a4b84ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_700008aa10(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint32_t)(0u | (uint32_t)x21);
    { uint64_t ea = sp_ + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0xb0ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    sp_ = (uint64_t)(sp_ + 0xe0ull);
    c->x[0] = x0; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
L_70001a4b9c:;
    x21 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x44ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x7cull; ST32(ea, (uint32_t)c->x[9]); }
    if (((x8 >> 1) & 1) == 0) { goto L_70001a4b18; }
    goto L_70001a4b7c;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001a4bb4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001a4bb8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001a4bbcull);
}
