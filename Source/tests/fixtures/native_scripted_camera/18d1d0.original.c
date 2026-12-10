void f_700018d1d0(Cpu *c) {
    FN_ENTER(0x700018d1d0ull);
    const uint64_t qa_class9_owner=c->x[0],qa_class9_caller=c->x[30];const unsigned qa_class9_mode=(unsigned)c->x[1];
    catherine_native_actor_observe(c->x[0]);
    catherine_native_class9_observe(c->x[0],(unsigned)c->x[1],c->x[30]);
    if(c->x[1]!=2u)catherine_native_environment_reset(c->x[0]);
    const unsigned class9_native_environment = catherine_native_environment_active() &&
        c->x[30]==0x700018bd04ull && c->x[1]==2u && c->x[0] && LD64(c->x[0])==0x7000ac2fd0ull;
    const unsigned class9_environment_authored_scope = catherine_high_refresh_active() &&
        !(LD8(0x7000d06360ull)&1u) && c->x[30] == 0x700018bd04ull &&
        c->x[1] == 2u && c->x[0] && LD64(c->x[0]) == 0x7000ac2fd0ull &&
        LD32(c->x[0]+0xe0ull) == 3u && LD32(c->x[0]+0xe4ull) == 9u;
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0x50ull);
    { uint64_t ea = c->sp + 32; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 48; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 64; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x40ull);
    x19 = (uint64_t)(0ull | x0);
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018d27c; }
    (void)(fsub32(&F, (uint32_t)c->x[1], 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700018d2a0; }
    if ((uint32_t)c->x[1] != 0) { goto L_700018d288; }
    c->v[8] = 0u;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x4ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffffdull);
    { uint64_t ea = x19 + 0x5e0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018d228ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[9] = 0x41200000ull;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018d24cull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018d268ull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4d0ull);
    c->pc = x8; x30 = 0x700018d278ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018d288;
L_700018d27c:;
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x2ull);
L_700018d284:;
    { uint64_t ea = x19 + 0x14cull; ST32(ea, (uint32_t)x8); }
L_700018d288:;
    catherine_qa_native_boss_event(qa_class9_owner,qa_class9_mode,1,qa_class9_caller);
    { uint64_t ea = c->sp + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->sp + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x50ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; return;
L_700018d2a0:;
    { uint64_t ea = x19 + 0x5e0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700018d288; }
    x9 = (uint64_t)(0x70007cb000ull);
    x9 = (uint64_t)(x9 + 0x3f8ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x700018d2c0ull: goto L_700018d2c0; case 0x700018d2e4ull: goto L_700018d2e4; case 0x700018d380ull: goto L_700018d380; case 0x700018d4dcull: goto L_700018d4dc; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700018d2c0:;
    x8 = (uint64_t)(0x1ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x3f80000000000000ull);
    { uint64_t ea = x19 + 0x5e0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(x19 + 0x4d0ull);
    x20 = (uint64_t)(x19 + 0x5e4ull);
    c->pc = x8; x30 = 0x700018d2e0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018d2e8;
L_700018d2e4:;
    x20 = (uint64_t)(x19 + 0x5e4ull);
L_700018d2e8:;
    x30 = 0x700018d2ecull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    x9 = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x20 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    { uint64_t ea = x20 + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_GT)) { goto L_700018d288; }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x5e0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xd90ull; c->v[1] = LD32(ea); }
    c->v[0] = 0x3f800000ull;
    c->x[1] = (uint32_t)(0x5ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700018d33cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x41200000ull;
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x20 = (uint64_t)(x19 + 0x158ull);
    c->x[1] = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018d364ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700019a4f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[1] = (uint32_t)(0u | 0x8ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint64_t)(0ull | x20);
    c->x[3] = (uint64_t)(0ull | 0ull);
    x30 = 0x700018d380ull; c->x[0] = x0; c->x[30] = x30; f_700019a790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018d380:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018d38cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0x41200000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018d474; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4d0ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018d3b0ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018d474; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018d3c8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7003185000ull);
    x8 = (uint64_t)(x8 + 0x930ull);
    x8 = (uint64_t)(lda8(x8));
    if (((x8 >> 0) & 1) == 0) { goto L_700018d6f0; }
L_700018d3d8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x160ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x0ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x164ull; c->v[1] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    c->v[3] = 0x0ull;
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = x19 + 0x168ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 2, 1);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x19 + 0x180ull; c->v[1] = LD128(ea); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffbffull);
    x8 = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    x9 = (uint64_t)(0x7003185000ull);
    x9 = (uint64_t)(x9 + 0xa10ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    x0 = (uint64_t)(0ull | x19);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 1), VREG(vf32, 3), (vf32){});
    { uint64_t ea = x19 + 0x310ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x9 + 0x8ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d8ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1d0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x9 + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    { uint64_t ea = x19 + 496; ST64(ea, x9); ST64(ea + 8, c->x[10]); }
    x9 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x320ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x1a8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018d474ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018d474:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018d480ull; c->x[0] = x0; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x950ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018d288; }
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x8 = (uint32_t)(0u | 0x3ull);
    c->x[1] = (uint32_t)(0u | 0x2ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x5e0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018d4b0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001983b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700018d4c4ull; c->x[0] = x0; c->x[30] = x30; f_7000198270(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x600ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x600ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x14cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    goto L_700018d284;
L_700018d4dc:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018d4e8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bfc90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xa38ull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_LT)) { goto L_700018d548; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(x19 + 0x4d0ull);
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018d510ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_700018d548; }
    { uint64_t ea = x19 + 0x4d0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700018d528ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xfffffbdfull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x1b0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700018d548ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700019bef0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700018d548:;
    if (class9_environment_authored_scope && !class9_native_environment && !catherine_timing_tick()) goto L_catherine_class9_environment_ready;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    x0 = (uint64_t)(c->sp + 0x18ull);
    { uint64_t ea = c->sp + 0x8ull; ST64(ea, x8); }
    x30 = 0x700018d560ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000306c80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->sp + 0x18ull; c->v[0] = LD8(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    x9 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0x190ull; c->v[3] = LD32(ea); }
    { uint64_t ea = c->sp + 0x19ull; c->v[1] = LD8(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 1, 0));
    { uint64_t ea = c->sp + 0x1aull; c->v[2] = LD8(ea); }
    FP_SETS(2, fromint_s(c, VS32(2), 32, 1, 0));
    c->x[10] = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 2, 2, 3);
    c->v[9] = 0x3f800000ull;
    { uint64_t ea = c->x[10] + 0xc50ull; c->v[8] = LD32(ea); }
    c->x[11] = (uint64_t)(0x7000719000ull);
    c->x[10] = (uint64_t)(0x700071a000ull);
    x8 = (uint64_t)(c->sp + 0x8ull);
    x0 = (uint64_t)(x8 + 0x8ull);
    fp_op_s(c, FOP_DIV, 0, 0, 3);
    fp_op_s(c, FOP_SUB, 4, 9, 0);
    fp_op_s(c, FOP_MUL, 4, 4, 8);
    fp_op_s(c, FOP_DIV, 1, 1, 3);
    fp_op_s(c, FOP_ADD, 0, 0, 4);
    { uint64_t ea = c->x[11] + 0x968ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 4, 4, 1);
    fp_op_s(c, FOP_MUL, 5, 4, 8);
    { uint64_t ea = c->x[10] + 0xd20ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 4, 4, 2);
    fp_op_s(c, FOP_MUL, 4, 4, 8);
    fp_op_s(c, FOP_ADD, 1, 1, 5);
    fp_op_s(c, FOP_MUL, 1, 1, 3);
    fp_op_s(c, FOP_ADD, 2, 2, 4);
    fp_op_s(c, FOP_MUL, 0, 0, 3);
    x9 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    { uint64_t ea = c->sp + 0x10ull; ST8(ea, (uint32_t)x9); }
    fp_op_s(c, FOP_MUL, 5, 2, 3);
    c->x[11] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    { uint64_t ea = c->sp + 0x11ull; ST8(ea, (uint32_t)c->x[11]); }
    c->x[10] = (uint32_t)(toint_s(c, VSF32(5), 3, 0, 32, 0));
    { uint64_t ea = c->sp + 0x12ull; ST8(ea, (uint32_t)c->x[10]); }
    if(class9_native_environment){
        uint32_t source=LD8(c->sp+0x18ull)|(LD8(c->sp+0x19ull)<<8)|(LD8(c->sp+0x1aull)<<16);
        uint32_t rgb=catherine_native_environment_rgb(x19,source,LD32(0x7000719968ull),LD32(0x700071ad20ull),VS32(8));
        ST8(c->sp+0x10ull,rgb);ST8(c->sp+0x11ull,rgb>>8);ST8(c->sp+0x12ull,rgb>>16);
    }
    x30 = 0x700018d5fcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70003058c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if(class9_native_environment)c->v[8]=catherine_native_camera_response(0,VS32(8),VS32(8),LD32(0x70031cc1e8ull));
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xf50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x8 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_SUB, 3, 9, 0);
    fp_op_s(c, FOP_MUL, 3, 3, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 3);
    fp_op_s(c, FOP_SUB, 3, 9, 1);
    fp_op_s(c, FOP_MUL, 4, 3, 8);
    fp_op_s(c, FOP_SUB, 3, 9, 2);
    fp_op_s(c, FOP_MUL, 3, 3, 8);
    fp_op_s(c, FOP_ADD, 1, 1, 4);
    fp_op_s(c, FOP_ADD, 2, 2, 3);
    { uint64_t ea = x8 + 0x8ull; ST32(ea, VS32(0)); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0xf58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 12; ST32(ea, VS32(1)); ST32(ea + 4, VS32(2)); }
    { uint64_t ea = x9 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_SUB, 2, 9, 0);
    fp_op_s(c, FOP_MUL, 2, 2, 8);
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    { uint64_t ea = x8 + 0xd4cull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_SUB, 2, 2, 1);
    fp_op_s(c, FOP_MUL, 2, 2, 8);
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x8 + 0x7d8ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x9 + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x9 + 0x10ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 2, 2, 0);
    fp_op_s(c, FOP_MUL, 1, 2, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x9 + 0x10ull; ST32(ea, VS32(0)); }
    x30 = 0x700018d688ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000061620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x31ull; uint64_t v = LD8(ea); x20 = (uint64_t)(v); }
    x30 = 0x700018d690ull; c->x[20] = x20; c->x[30] = x30; f_7000061620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x96ull);
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)x20);
    FP_SETS(0, fromint_s(c, (uint32_t)x20, 32, 1, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_MUL, 1, 1, 8);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    c->x[1] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    if(class9_native_environment)c->x[1]=catherine_native_environment_brightness(x19,(uint32_t)x20,150u,LD32(0x7000719c50ull));
    x30 = 0x700018d6b0ull; c->x[8] = x8; c->x[30] = x30; f_7000063b70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_catherine_class9_environment_ready:;
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700018d6bcull; c->x[0] = x0; c->x[30] = x30; f_70001bfcc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700018d288; }
    c->v[0] = 0x3f800000ull;
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[1] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)(0u | 0x2ull);
    x30 = 0x700018d6dcull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_70001965b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x8ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, (uint32_t)x20); }
    goto L_700018d288;
L_700018d6f0:;
    x20 = (uint64_t)(0x7003185000ull);
    x20 = (uint64_t)(x20 + 0x930ull);
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x700018d700ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70005c83b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_700018d3d8; }
    x9 = (uint64_t)(0x700078a000ull);
    { uint64_t ea = x9 + 0x4c0ull; c->v[0] = LD128(ea); }
    x8 = (uint64_t)(0x7000cc9000ull);
    c->x[10] = (uint64_t)(0x7000790000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x20 + 0xe0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = c->x[10] + 0xf70ull; c->v[0] = LD128(ea); }
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = x20 + 0xd0ull; ST64(ea, x8); }
    { uint64_t ea = x20 + 0xf0ull; ST64(ea, x8); }
    { uint64_t ea = x20 + 0x100ull; ST128(ea, c->v[0]); }
    x30 = 0x700018d738ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c83c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700018d3d8;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x700018d73cull);
}