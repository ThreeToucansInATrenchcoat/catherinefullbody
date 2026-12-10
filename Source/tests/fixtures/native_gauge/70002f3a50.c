void f_70002f3a50(Cpu *c) {
    FN_ENTER(0x70002f3a50ull);
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x20 = c->x[20], x29 = c->x[29], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x90ull);
    { uint64_t ea = sp_ + 112; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 128; ST64(ea, x29); ST64(ea + 8, c->x[30]); }
    x29 = (uint64_t)(sp_ + 0x80ull);
    { uint64_t ea = c->x[1] + 0; u128 a = LD128(ea), b = LD128(ea + 16); c->v[16] = a; c->v[6] = b; }
    c->v[0] = ((sa32 *)&c->v[6])[1];
    { uint64_t ea = c->x[1] + 0x20ull; c->v[7] = LD128(ea); }
    c->v[1] = ((sa32 *)&c->v[7])[2];
    c->v[4] = VS32(16) ^ 0x80000000u;
    fp_op_s(c, FOP_SUB, 5, 0, 16);
    fp_op_s(c, FOP_SUB, 2, 16, 0);
    fp_op_s(c, FOP_SUB, 4, 4, 0);
    fp_op_s(c, FOP_ADD, 0, 16, 0);
    fp_op_s(c, FOP_SUB, 2, 2, 1);
    fp_op_s(c, FOP_SUB, 5, 5, 1);
    c->v[3] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 4, 4, 1);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    fp_op_s(c, FOP_ADD, 5, 5, 3);
    fp_op_s(c, FOP_ADD, 2, 2, 3);
    fp_op_s(c, FOP_ADD, 4, 4, 3);
    fp_op_s(c, FOP_ADD, 0, 0, 3);
    { uint64_t ea = x29 - 40; ST32(ea, VS32(4)); ST32(ea + 4, VS32(0)); }
    F.nz = cmp_s(c, VSF32(5), VSF32(2));
    { uint64_t ea = x29 - 48; ST32(ea, VS32(2)); ST32(ea + 4, VS32(5)); }
    x8 = (uint32_t)((fc_nz(&F, CC_LE)) ? 0u : (uint32_t)(0u + 1));
    x9 = (uint64_t)(x29 - 0x30ull);
    { uint64_t ea = x9 + ((uint64_t)(uint32_t)x8 << 2); c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(4), VSF32(1));
    x10 = (uint32_t)(0u | 0x2ull);
    x8 = (uint32_t)((fc_nz(&F, CC_GT)) ? (uint32_t)x10 : (uint32_t)((uint32_t)x8));
    x10 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x9 + ((uint64_t)(uint32_t)x8 << 2); c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    x20 = (uint32_t)((fc_nz(&F, CC_GT)) ? (uint32_t)x10 : (uint32_t)((uint32_t)x8));
    { uint64_t ea = x9 + ((uint64_t)(uint32_t)x20 << 2); c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    c->x[19] = (uint64_t)(0ull | c->x[0]);
    if (fc_nz(&F, CC_PL)) { goto L_70002f3af8; }
    x8 = (uint64_t)(0x700078f000ull);
    { uint64_t ea = x8 + 0x1b0ull; c->v[0] = LD128(ea); }
    goto L_70002f3c1c;
L_70002f3af8:;
    fp_op_s(c, FOP_SQRT, 1, 0, 0);
    x8 = (uint64_t)(x29 - 0x14ull);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    x8 = (uint64_t)(x29 - 0x18ull);
    { uint64_t ea = sp_ + 0x38ull; ST64(ea, x8); }
    x8 = (uint64_t)(x29 - 0x1cull);
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, x8); }
    x8 = (uint64_t)(x29 - 0x20ull);
    { uint64_t ea = sp_ + 0x48ull; ST64(ea, x8); }
    F.nz = cmp_s(c, VSF32(1), VSF32(1));
    if (fc_nz(&F, CC_VC)) { goto L_70002f3b3c; }
    { uint64_t ea = sp_ + 16; ST128(ea, c->v[7]); ST128(ea + 16, c->v[6]); }
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[16]); }
    c->x[30] = 0x70002f3b30ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; f_70005c8290(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    { uint64_t ea = sp_ + 0; u128 a = LD128(ea), b = LD128(ea + 16); c->v[16] = a; c->v[7] = b; }
    { uint64_t ea = sp_ + 0x20ull; c->v[6] = LD128(ea); }
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
L_70002f3b3c:;
    c->v[0] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    x8 = (uint64_t)(sp_ + 0x30ull);
    { uint64_t ea = x8 + (x20 << 3); uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[1] = 0x3e800000ull;
    c->v[2] = ((sa32 *)&c->v[16])[1];
    (void)(fsub32(&F, (uint32_t)x20, 0x1ull));
    c->v[3] = ((sa32 *)&c->v[16])[2];
    { uint64_t ea = x8 + 0x0ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_DIV, 0, 1, 0);
    c->v[4] = ((sa32 *)&c->v[6])[2];
    c->v[5] = ((sa32 *)&c->v[7])[1];
    if (fc_sub32(&F, CC_EQ)) { goto L_70002f3ba4; }
    (void)(fsub32(&F, (uint32_t)x20, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002f3bc4; }
    (void)(fsub32(&F, (uint32_t)x20, 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002f3be0; }
    fp_op_s(c, FOP_SUB, 1, 4, 5);
    fp_op_s(c, FOP_SUB, 3, 7, 3);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    fp_op_s(c, FOP_MUL, 4, 3, 0);
    { uint64_t ea = x29 - 24; ST32(ea, VS32(4)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_SUB, 1, 2, 6);
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    { uint64_t ea = x29 - 28; ST32(ea, VS32(0)); }
    goto L_70002f3c00;
L_70002f3ba4:;
    fp_op_s(c, FOP_ADD, 1, 2, 6);
    fp_op_s(c, FOP_ADD, 2, 4, 5);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    fp_op_s(c, FOP_MUL, 2, 2, 0);
    { uint64_t ea = x29 - 20; ST32(ea, VS32(1)); }
    { uint64_t ea = x29 - 28; ST32(ea, VS32(2)); }
    fp_op_s(c, FOP_SUB, 1, 7, 3);
    goto L_70002f3bf8;
L_70002f3bc4:;
    fp_op_s(c, FOP_ADD, 1, 3, 7);
    fp_op_s(c, FOP_ADD, 3, 4, 5);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    fp_op_s(c, FOP_MUL, 4, 3, 0);
    { uint64_t ea = x29 - 24; ST32(ea, VS32(4)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_SUB, 1, 2, 6);
    goto L_70002f3bf8;
L_70002f3be0:;
    fp_op_s(c, FOP_ADD, 1, 2, 6);
    fp_op_s(c, FOP_ADD, 2, 3, 7);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    fp_op_s(c, FOP_MUL, 2, 2, 0);
    { uint64_t ea = x29 - 28; ST32(ea, VS32(2)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_SUB, 1, 4, 5);
L_70002f3bf8:;
    fp_op_s(c, FOP_MUL, 0, 1, 0);
    { uint64_t ea = x29 - 32; ST32(ea, VS32(0)); }
L_70002f3c00:;
    { uint64_t ea = x29 - 20; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(x29 - 0x18ull);
    { uint64_t ea = x8; sl_lds(c, 2, 1, 1, 0, ea); }
    x8 = (uint64_t)(x29 - 0x1cull);
    { uint64_t ea = x8; sl_lds(c, 2, 1, 2, 0, ea); }
    x8 = (uint64_t)(x29 - 0x20ull);
    { uint64_t ea = x8; sl_lds(c, 2, 1, 3, 0, ea); }
L_70002f3c1c:;
    { uint64_t ea = c->x[19] + 0x0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x90ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; return;
}