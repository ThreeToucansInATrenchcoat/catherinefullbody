void f_7000196010(Cpu *c) {
    FN_ENTER(0x7000196010ull);
    sdkqa_bind(c,c->x[0]);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0x50ull);
    { uint64_t ea = c->sp + 0x20ull; ST64(ea, c->x[21]); }
    { uint64_t ea = c->sp + 48; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 64; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x40ull);
    { uint64_t ea = x0 + 0x194ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    if ((uint32_t)x8 == 0) { goto L_7000196044; }
    { uint64_t ea = x19 + 0x190ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000196238; }
L_7000196038:;
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000196258; }
    goto L_70001962b4;
L_7000196044:;
    x1 = (uint64_t)(x19 + 0x158ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000196050ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700019d8a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_7000196060; }
    { uint64_t ea = x19 + 0x168ull; ST32(ea, (uint32_t)x0); }
    goto L_7000196064;
L_7000196060:;
    { uint64_t ea = x19 + 0x168ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
L_7000196064:;
    { uint64_t ea = x19 + 0x160ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x164ull; c->v[1] = LD32(ea); }
    c->x[11] = (uint64_t)(0x7000cc9000ull);
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    c->v[3] = 0x0ull;
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    x1 = (uint64_t)(c->sp + 0x0ull);
    FP_SETS(2, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[10] = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    { uint64_t ea = x19 + 0x168ull; ST32(ea, (uint32_t)c->x[10]); }
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    { uint64_t ea = x19 + 0x160ull; ST32(ea, (uint32_t)x8); }
    c->x[9] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    { uint64_t ea = x19 + 0x164ull; ST32(ea, (uint32_t)c->x[9]); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x7000cca000ull);
    FP_SETS(2, fromint_s(c, (uint32_t)c->x[9], 32, 0, 0));
    { uint64_t ea = c->x[11] + 0x80ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xc98ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[0])[0];
    fp_op_s(c, FOP_MUL, 2, 1, 2);
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[10], 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[2])[0];
    c->x[11] = (uint64_t)(c->x[11] + 0x10ull);
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, c->x[11]); }
    { uint64_t ea = x19 + 0x180ull; c->v[0] = LD128(ea); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 0), VREG(vf32, 3), (vf32){});
    { uint64_t ea = c->sp + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x20 = (uint32_t)(0u | 0x1ull);
    c->pc = x8; x30 = 0x70001960fcull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000196104ull; c->x[0] = x0; c->x[30] = x30; f_7000196730(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x130ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000196118ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint32_t)(0x90ull);
    { uint64_t ea = x19 + 0x194ull; ST32(ea, (uint32_t)x20); }
    x30 = 0x7000196124ull; c->x[0] = x0; c->x[30] = x30; f_700009ce70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[0] = 0u;
    c->v[1] = 0x41200000ull;
    x1 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x20 = (uint64_t)(0ull | x0);
    x30 = 0x7000196140ull; c->x[1] = x1; c->x[20] = x20; c->x[30] = x30; f_700019ea70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x3d0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001961ac; }
    x1 = (uint64_t)(0ull | x20);
    x30 = 0x7000196150ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700024f960(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x3d0ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    if (x20 == 0) { goto L_70001961c4; }
L_7000196158:;
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x7000196160ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700024f8e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_70001961c4; }
    c->x[21] = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = c->x[21] + 0x18ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    x20 = (uint64_t)(0ull | x0);
L_7000196170:;
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x7000196180ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    (void)(fsub64(&F, x0, (uint64_t)(c->x[21])));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000196194; }
L_7000196188:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(c->x[21])));
    if (fc_sub64(&F, CC_NE)) { goto L_7000196188; }
L_7000196194:;
    { uint64_t ea = x20 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001961b8; }
    { uint64_t ea = x20 + 0x18ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    if (x20 != 0) { goto L_7000196170; }
    goto L_70001961c4;
L_70001961ac:;
    { uint64_t ea = x19 + 0x3d0ull; ST64(ea, x20); }
    if (x20 != 0) { goto L_7000196158; }
    goto L_70001961c4;
L_70001961b8:;
    { uint64_t ea = x20 + 0x40ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_PL)) { goto L_7000196200; }
L_70001961c4:;
    x0 = (uint32_t)(0x90ull);
    x30 = 0x70001961ccull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700009ce70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->v[0] = 0u;
    c->v[1] = 0x41200000ull;
    c->x[2] = (uint32_t)(0x5ull);
    x1 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | 0u);
    x20 = (uint64_t)(0ull | x0);
    x30 = 0x70001961e8ull; c->x[1] = x1; c->x[20] = x20; c->x[30] = x30; f_700019ea70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x3d0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001961fc; }
    x1 = (uint64_t)(0ull | x20);
    x30 = 0x70001961f8ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700024f960(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    goto L_7000196200;
L_70001961fc:;
    { uint64_t ea = x19 + 0x3d0ull; ST64(ea, x20); }
L_7000196200:;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700019620cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700019be70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000196218ull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xd8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x7000196230ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x190ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_7000196038; }
L_7000196238:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x19cull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + 0x128ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000196250ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x190ull; ST32(ea, (uint32_t)x8); }
L_7000196258:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x19cull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x8 + 0x128ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000196270ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 3) & 1) == 0) { goto L_70001962b4; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x19cull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x8 + 0x128ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000196290ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x19cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x198ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1a0ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x19cull; ST32(ea, (uint32_t)c->x[9]); }
    { uint64_t ea = x19 + 0x1a0ull; ST32(ea, 0u); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffff7ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x190ull; ST32(ea, 0u); }
L_70001962b4:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x130ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x70001962c8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    catherine_native_actor_observe(x19);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x70001962d4ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000196850(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->sp + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 0x20ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = c->sp + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0x50ull);
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; return;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x70001962e8ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x70001962ecull);
}
