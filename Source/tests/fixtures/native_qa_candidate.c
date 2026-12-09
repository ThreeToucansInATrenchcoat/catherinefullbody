void f_700007cab0(Cpu *c) {
    FN_ENTER(0x700007cab0ull);
    const uint64_t native_qa_caller=c->x[30];
    uint64_t x0 = c->x[0], x8 = c->x[8], x21 = c->x[21], x22 = c->x[22], x29 = c->x[29], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x1e0ull);
    { uint64_t ea = sp_ + 336; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 0x190ull; ST64(ea, c->x[28]); }
    { uint64_t ea = sp_ + 352; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 368; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 384; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 416; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 432; ST64(ea, x22); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 448; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 464; ST64(ea, x29); ST64(ea + 8, c->x[30]); }
    x29 = (uint64_t)(sp_ + 0x1d0ull);
    VW(vu64, 1, 15, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x29 + 0x50ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x29 - 52; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 + 0x48ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x29 - 56; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 + 0x40ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x2cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 + 0x38ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x28ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 + 0x30ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x24ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 + 0x28ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 + 0x20ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(7)); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x29 + 0x18ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 9, VREG(vu64, 6) | VREG(vu64, 6));
    VW(vu64, 1, 10, VREG(vu64, 5) | VREG(vu64, 5));
    VW(vu64, 1, 11, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 12, VREG(vu64, 3) | VREG(vu64, 3));
    VW(vu64, 1, 13, VREG(vu64, 2) | VREG(vu64, 2));
    VW(vu64, 1, 14, VREG(vu64, 1) | VREG(vu64, 1));
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x29 + 0x10ull; c->v[0] = LD32(ea); }
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[1]);
    c->x[24] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[1] = (uint64_t)(0ull | c->x[4]);
    x8 = (uint64_t)(x8 + 0x10ull);
    x21 = (uint32_t)(0u | (uint32_t)c->x[3]);
    x22 = (uint32_t)(0u | (uint32_t)c->x[2]);
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = x29 - 224; ST64(ea, x8); }
    { uint64_t ea = x29 - 200; ST64(ea, x8); }
    { uint64_t ea = x29 - 176; ST64(ea, x8); }
    { uint64_t ea = x29 - 152; ST64(ea, x8); }
    c->x[30] = 0x700007cb78ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[22] = x22; c->x[29] = x29; c->sp = sp_; f_700007b270(c); x0 = c->x[0]; x8 = c->x[8];
    c->x[1] = (uint32_t)(0u | 0x4ull);
    c->x[19] = (uint64_t)(0ull | x0);
    c->x[30] = 0x700007cb84ull; f_7000083fb0(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint32_t)(ROR32((uint32_t)c->x[24], 24) & 0xffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)c->x[24], 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[2] = LD32(ea); }
    x8 = (uint32_t)(ROR32((uint32_t)c->x[24], 8) & 0xffull);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)c->x[24] & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)c->x[23], 24) & 0xffull);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    c->x[20] = (uint64_t)(0ull | x0);
    c->x[2] = (uint64_t)(x29 - 0xe0ull);
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint64_t)(0ull | c->x[20]);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = x29 - 216; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)c->x[23], 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)c->x[23], 8) & 0xffull);
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 4, 4, 2);
    { uint64_t ea = x29 - 208; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)c->x[23] & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x22, 24) & 0xffull);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = x29 - 192; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x22, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x22, 8) & 0xffull);
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 4, 4, 2);
    { uint64_t ea = x29 - 184; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x22 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x21, 24) & 0xffull);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = x29 - 168; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x21, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x21, 8) & 0xffull);
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 4, 4, 2);
    { uint64_t ea = x29 - 160; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x21 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = x29 - 144; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 0, 4, 2);
    { uint64_t ea = x29 - 136; ST32(ea, VS32(3)); ST32(ea + 4, VS32(0)); }
    c->x[30] = 0x700007cc80ull; c->x[0] = x0; c->x[8] = x8; f_7000084490(c); catherine_native_qa_colors(c,c->x[20],native_qa_caller); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x270ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xea4ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x0ull; c->v[5] = LD128(ea); }
    fp_op_s(c, FOP_DIV, 4, 15, 0);
    c->v[2] = 0x0ull;
    VW(vu64, 1, 3, VREG(vu64, 2) | VREG(vu64, 2));
    ((sa32 *)&c->v[3])[0] = ((sa32 *)&c->v[4])[0];
    fp_op_s(c, FOP_DIV, 4, 14, 1);
    ((sa32 *)&c->v[3])[1] = ((sa32 *)&c->v[4])[0];
    VW(vu64, 1, 4, VREG(vu64, 2) | VREG(vu64, 2));
    ((sa32 *)&c->v[3])[2] = ((sa32 *)&c->v[5])[0];
    { uint64_t ea = sp_ + 0x80ull; ST128(ea, c->v[3]); }
    fp_op_s(c, FOP_DIV, 3, 13, 0);
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[3])[0];
    fp_op_s(c, FOP_DIV, 3, 12, 1);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[3])[0];
    fp_op_s(c, FOP_DIV, 3, 11, 0);
    fp_op_s(c, FOP_DIV, 0, 9, 0);
    x8 = (uint64_t)(x8 + 0x10ull);
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[5])[0];
    c->x[2] = (uint64_t)(sp_ + 0x70ull);
    { uint64_t ea = sp_ + 0xa0ull; ST128(ea, c->v[4]); }
    VW(vu64, 1, 4, VREG(vu64, 2) | VREG(vu64, 2));
    ((sa32 *)&c->v[2])[0] = ((sa32 *)&c->v[0])[0];
    { uint64_t ea = sp_ + 0x18ull; c->v[0] = LD32(ea); }
    ((sa32 *)&c->v[4])[0] = ((sa32 *)&c->v[3])[0];
    fp_op_s(c, FOP_DIV, 3, 10, 1);
    ((sa32 *)&c->v[4])[1] = ((sa32 *)&c->v[3])[0];
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    ((sa32 *)&c->v[2])[1] = ((sa32 *)&c->v[0])[0];
    ((sa32 *)&c->v[4])[2] = ((sa32 *)&c->v[5])[0];
    x0 = (uint64_t)(0ull | c->x[19]);
    ((sa32 *)&c->v[2])[2] = ((sa32 *)&c->v[5])[0];
    c->x[1] = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = sp_ + 0x70ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x90ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0xb0ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0xc0ull; ST128(ea, c->v[4]); }
    { uint64_t ea = sp_ + 0xd0ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0xe0ull; ST128(ea, c->v[2]); }
    c->x[30] = 0x700007cd34ull; c->x[0] = x0; c->x[8] = x8; f_7000084200(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x1cull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 56; ST32(ea, VS32(8)); ST32(ea + 4, VS32(0)); }
    { uint64_t ea = sp_ + 0x20ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x48ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x24ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x28ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x58ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x2cull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x5cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 - 56; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x68ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x29 - 52; c->v[0] = LD32(ea); }
    c->x[3] = (uint64_t)(sp_ + 0x30ull);
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint64_t)(0ull | c->x[20]);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x50ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x6cull; ST32(ea, VS32(0)); }
    c->x[30] = 0x700007cd9cull; c->x[0] = x0; c->x[8] = x8; f_7000084520(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = sp_ + 384; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x190ull; uint64_t v = LD64(ea); c->x[28] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 368; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 352; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 336; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 464; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 448; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 432; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 416; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x1e0ull);
    c->x[21] = x21; c->x[22] = x22; c->x[29] = x29; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[22] = x22; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x700007cdc8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[22] = x22; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x700007cdccull);
}

void f_7000083fb0(Cpu *c) {
    FN_ENTER(0x7000083fb0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x22 = c->x[22], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, x22); ST64(ea + 8, c->x[21]); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xe58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x22 = (uint32_t)(0u | (uint32_t)c->x[1]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[30] = 0x7000083fdcull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[22] = x22; c->sp = sp_; f_700029b2e0(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x10ull; ST32(ea, (uint32_t)x22); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xe40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[21] = (uint64_t)(0ull | x0);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | (uint32_t)x22);
    c->x[30] = 0x7000083ffcull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; f_700029b2e0(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x20 + 0x8ull; ST64(ea, x0); }
    if (x0 == 0) { goto L_700008400c; }
L_7000084004:;
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000084004; }
L_700008400c:;
    x0 = (uint64_t)(x19 + 0x20ull);
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    c->x[30] = 0x7000084018ull; c->x[0] = x0; f_700029ae50(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x20 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[9] + (uint32_t)x8);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x20 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + ((uint32_t)x8 << 1));
    x8 = (uint32_t)((uint32_t)x8 - 0x6ull);
    { uint64_t ea = x20 + 0x24ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[9] + (uint32_t)x8);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, (uint32_t)x8); }
    catherine_qa_stage_alpha_alloc(x19,x20);
    catherine_native_load_icon_alloc(x19,x20);
    catherine_native_stage_alpha_alloc(x19,x20);
    catherine_qa_bar_alloc(x19,x20); /* BAR_QA */
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 48; x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->sp = sp_; rt_udf(c, 0x7000084058ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->sp = sp_; rt_udf(c, 0x700008405cull);
}

void f_7000084200(Cpu *c) {
    FN_ENTER(0x7000084200ull);
    Flags F = {0};
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x13 = c->x[13], x14 = c->x[14];
    { uint64_t ea = x1 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084274; }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x498ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(0ull | 0ull);
    x13 = (uint64_t)(x1 + 0x8ull);
    x10 = (uint64_t)(c->x[2] + 0x18ull);
    c->x[11] = (uint32_t)(0x6480ull);
    c->x[12] = (uint32_t)(0x6484ull);
L_7000084228:;
    { uint64_t ea = x9 + c->x[11]; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    { uint64_t ea = x10 - 8; c->v[0] = LD32(ea); }
    { uint64_t ea = x13 + 0x0ull; uint64_t v = LD64(ea); x13 = (uint64_t)(v); }
    { uint64_t ea = x13 + 0x18ull; uint64_t v = LD64(ea); x14 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x1ull);
    x13 = (uint64_t)(x13 + 0x30ull);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x14 + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x9 + c->x[12]; c->v[1] = LD32(ea); }
    { uint64_t ea = x10 - 4; c->v[0] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = x14 + 0x14ull; ST32(ea, VS32(3)); }
    { uint64_t ea = x10; uint64_t v = LD32(ea); x10 = x10 + 32; c->x[15] = (uint64_t)(v); }
    { uint64_t ea = x14 + 0x18ull; ST32(ea, (uint32_t)c->x[15]); }
    { uint64_t ea = x1 + 0x10ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x14 = (uint64_t)(v); }
    (void)(fsub64(&F, x8, (uint64_t)(x14)));
    if (fc_sub64(&F, CC_LT)) { goto L_7000084228; }
L_7000084274:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[13] = x13; c->x[14] = x14; return;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[13] = x13; c->x[14] = x14; rt_udf(c, 0x7000084278ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[13] = x13; c->x[14] = x14; rt_udf(c, 0x700008427cull);
}

void f_7000084490(Cpu *c) {
    FN_ENTER(0x7000084490ull);
    Flags F = {0};
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12];
    { uint64_t ea = x1 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70000844cc; }
    x8 = (uint64_t)(0ull | 0ull);
    x10 = (uint64_t)(x1 + 0x8ull);
    x9 = (uint64_t)(c->x[2] + 0x8ull);
L_70000844a8:;
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x18ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x1ull);
    { uint64_t ea = x9; uint64_t a = LD64(ea), b = LD64(ea + 8); x9 = ea + 24; x12 = (uint64_t)(a); c->x[13] = (uint64_t)(b); }
    { uint64_t ea = x11 + 40; ST64(ea, x12); ST64(ea + 8, c->x[13]); }
    { uint64_t ea = x1 + 0x10ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x11 = (uint64_t)(v); }
    x10 = (uint64_t)(x10 + 0x30ull);
    (void)(fsub64(&F, x8, (uint64_t)(x11)));
    if (fc_sub64(&F, CC_LT)) { goto L_70000844a8; }
L_70000844cc:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; return;
}

void f_7000084520(Cpu *c) {
    FN_ENTER(0x7000084520ull);
    Flags F = {0};
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12];
    { uint64_t ea = x1 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_700008455c; }
    x8 = (uint64_t)(0ull | 0ull);
    x10 = (uint64_t)(x1 + 0x8ull);
    x9 = (uint64_t)(c->x[3] + 0x8ull);
L_7000084538:;
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x18ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x1ull);
    { uint64_t ea = x9; uint64_t v = LD64(ea); x9 = x9 + 16; x12 = (uint64_t)(v); }
    { uint64_t ea = x11 + 0x40ull; ST64(ea, x12); }
    { uint64_t ea = x1 + 0x10ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x11 = (uint64_t)(v); }
    x10 = (uint64_t)(x10 + 0x30ull);
    (void)(fsub64(&F, x8, (uint64_t)(x11)));
    if (fc_sub64(&F, CC_LT)) { goto L_7000084538; }
L_700008455c:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; return;
}

void f_70000ed230(Cpu *c) {
    FN_ENTER(0x70000ed230ull);
    const unsigned native_qa_token=catherine_native_qa_begin(c,c->x[0],1);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x20 = c->x[20], x22 = c->x[22], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xb0ull);
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 64; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 128; ST64(ea, x22); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 144; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 160; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0xa0ull);
    x8 = (uint32_t)(0xfc30ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x250000ull);
    c->x[23] = (uint64_t)(x0 + x8);
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x7ull));
    c->x[9] = (uint32_t)((fc_sub32(&F, CC_GE)) ? 0u : (uint32_t)(0u + 1));
    x22 = (uint32_t)((uint32_t)x8 - (uint32_t)c->x[9]);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[10] = LD32(ea); }
    c->v[8] = 0x40800000ull;
    c->v[9] = 0x3e800000ull;
    c->v[11] = 0x40400000ull;
    x20 = (uint64_t)(0ull | x0);
    c->x[21] = (uint64_t)(0ull | 0ull);
    c->x[19] = (uint64_t)(x0 + 0x120ull);
    c->x[24] = (uint64_t)(x0 + 0x170ull);
L_70000ed2a0:;
    x30 = 0x70000ed2a4ull; c->x[8] = x8; c->x[20] = x20; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000ed2b4; }
    x0 = (uint64_t)(c->x[24] - 0x38ull);
    x30 = 0x70000ed2b4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70000ed2b4:;
    { uint64_t ea = c->x[24] + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    fp_op_s(c, FOP_MUL, 0, 1, 9);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70000ed2d8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70000ed2dcull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000ed2ec; }
    x0 = (uint64_t)(c->x[24] + 0x38ull);
    x30 = 0x70000ed2ecull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70000ed2ec:;
    { uint64_t ea = c->x[24] + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 11);
    fp_op_s(c, FOP_MUL, 0, 1, 9);
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70000ed310ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70000ed314ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000ed324; }
    x0 = (uint64_t)(c->x[24] + 0xa8ull);
    x30 = 0x70000ed324ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70000ed324:;
    { uint64_t ea = c->x[24] + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    fp_op_s(c, FOP_MUL, 1, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70000ed348ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70000ed34cull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000ed35c; }
    x0 = (uint64_t)(c->x[24] + 0x118ull);
    x30 = 0x70000ed35cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70000ed35c:;
    { uint64_t ea = c->x[24] + 0x150ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    fp_op_s(c, FOP_MUL, 1, 0, 10);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70000ed37cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[21] = (uint64_t)(c->x[21] + 0x1ull);
    c->x[24] = (uint64_t)(c->x[24] + 0x1c0ull);
    (void)(fsub64(&F, c->x[21], 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70000ed2a0; }
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000ed774; }
    { uint64_t ea = x20 + 0x100ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[24] = (uint32_t)((uint32_t)x22 & (uint32_t)~(uint32_t)((int32_t)(uint32_t)x22 >> 31));
    if (x0 == 0) { goto L_70000ed580; }
    x30 = 0x70000ed3a8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002f0a30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70000ed580; }
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[25] = (uint32_t)(0xfbb8ull);
    c->x[25] = (uint32_t)((c->x[25] & 0xffffffff0000ffffull) | 0x250000ull);
    c->x[26] = (uint32_t)(0xfbe8ull);
    c->x[26] = (uint32_t)((c->x[26] & 0xffffffff0000ffffull) | 0x250000ull);
    { uint64_t ea = x20 + c->x[25]; c->v[1] = LD32(ea); }
    { uint64_t ea = x20 + c->x[26]; c->v[2] = LD32(ea); }
    c->x[27] = (uint32_t)(0xfbbcull);
    c->x[27] = (uint32_t)((c->x[27] & 0xffffffff0000ffffull) | 0x250000ull);
    c->x[28] = (uint32_t)(0xfbecull);
    c->x[28] = (uint32_t)((c->x[28] & 0xffffffff0000ffffull) | 0x250000ull);
    { uint64_t ea = x20 + c->x[28]; c->v[3] = LD32(ea); }
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    c->x[9] = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[13] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x20 + c->x[27]; c->v[2] = LD32(ea); }
    c->v[8] = 0u;
    c->x[10] = (uint64_t)(0x700079f000ull);
    c->x[10] = (uint64_t)(c->x[10] + 0x9d0ull);
    { uint64_t ea = c->x[10] + ((uint64_t)(uint32_t)c->x[9] << 2); c->v[9] = LD32(ea); }
    c->x[9] = (uint64_t)(0x7000d04000ull);
    c->x[9] = (uint64_t)(c->x[9] + 0xd88ull);
    x22 = (uint64_t)(c->x[9] + ((uint64_t)(uint32_t)c->x[24] << 4));
    { uint64_t ea = x22 + 0x118ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbf0ull; c->v[15] = LD32(ea); }
    { uint64_t ea = x20 + 0x100ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 2, 2, 3);
    c->v[3] = fc_sub32(&F, CC_EQ) ? VS32(13) : VS32(8);
    fp_op_s(c, FOP_ADD, 1, 3, 1);
    c->v[3] = fc_sub32(&F, CC_EQ) ? VS32(15) : VS32(8);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    c->v[14] = 0x3fc00000ull;
    fp_op_s(c, FOP_MUL, 10, 0, 14);
    { uint64_t ea = x22 + 0x11cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 3, 2);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    fp_op_s(c, FOP_MUL, 11, 0, 14);
    x30 = 0x70000ed458ull; c->x[0] = x0; c->x[8] = x8; c->x[22] = x22; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x100ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(12, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000ed468ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x108ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 0, 9, 0);
    c->v[9] = 0x3f800000ull;
    { uint64_t ea = x20 + 0x100ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 1));
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    FP_SETS(3, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    VW(vu64, 1, 1, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 2, VREG(vu64, 12) | VREG(vu64, 12));
    VW(vu64, 1, 4, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 5, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 6, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 7, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[2] = (uint32_t)(0u | 0x4ull);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    x0 = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70000ed4bcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700007b490(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[9] = (uint64_t)(0x7000719000ull);
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[1] = 0x3f000000ull;
    { uint64_t ea = c->x[9] + 0xaf8ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x20 + 0x100ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    c->v[12] = fc_sub32(&F, CC_EQ) ? VS32(0) : VS32(1);
    { uint64_t ea = x20 + c->x[25]; c->v[1] = LD32(ea); }
    { uint64_t ea = x20 + c->x[26]; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x20 + c->x[27]; c->v[2] = LD32(ea); }
    { uint64_t ea = x20 + c->x[28]; c->v[3] = LD32(ea); }
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    { uint64_t ea = x22 + 0x118ull; c->v[0] = LD32(ea); }
    { uint64_t ea = c->x[21] + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 2, 2, 3);
    c->v[3] = fc_sub32(&F, CC_EQ) ? VS32(13) : VS32(8);
    fp_op_s(c, FOP_ADD, 1, 3, 1);
    c->v[3] = fc_sub32(&F, CC_EQ) ? VS32(15) : VS32(8);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    fp_op_s(c, FOP_ADD, 1, 3, 2);
    fp_op_s(c, FOP_MUL, 10, 0, 14);
    { uint64_t ea = x22 + 0x11cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 11, 0, 14);
    x30 = 0x70000ed524ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x100ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x22 = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000ed534ull; c->x[0] = x0; c->x[8] = x8; c->x[22] = x22; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x108ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 1, 12, 0);
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    x8 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 1));
    VW(vu64, 1, 1, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 4, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 5, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[3] = (uint32_t)(0u | (uint32_t)x0);
    c->x[7] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | c->x[19]);
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    c->x[2] = (uint32_t)(0u | (uint32_t)x22);
    c->x[5] = (uint32_t)(0u | 0u);
    c->x[6] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    x30 = 0x70000ed580ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f00a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70000ed580:;
    { uint64_t ea = x20 + 0x110ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000ed774; }
    x30 = 0x70000ed58cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002f0a30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70000ed774; }
    c->x[25] = (uint32_t)(0xfbb8ull);
    c->x[25] = (uint32_t)((c->x[25] & 0xffffffff0000ffffull) | 0x250000ull);
    c->x[26] = (uint32_t)(0xfbe8ull);
    c->x[26] = (uint32_t)((c->x[26] & 0xffffffff0000ffffull) | 0x250000ull);
    { uint64_t ea = x20 + c->x[25]; c->v[0] = LD32(ea); }
    { uint64_t ea = x20 + c->x[26]; c->v[1] = LD32(ea); }
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    c->x[27] = (uint32_t)(0xfbbcull);
    c->x[27] = (uint32_t)((c->x[27] & 0xffffffff0000ffffull) | 0x250000ull);
    c->x[28] = (uint32_t)(0xfbecull);
    c->x[28] = (uint32_t)((c->x[28] & 0xffffffff0000ffffull) | 0x250000ull);
    { uint64_t ea = x20 + c->x[28]; c->v[2] = LD32(ea); }
    (void)(fsub32(&F, (uint32_t)c->x[9], 0xaull));
    c->x[9] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[9] + 0x714ull; c->v[13] = LD32(ea); }
    c->x[9] = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x20 + c->x[27]; c->v[1] = LD32(ea); }
    c->v[8] = 0u;
    x8 = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    x22 = (uint64_t)(0x7000d04000ull);
    x22 = (uint64_t)(x22 + 0xe98ull);
    x8 = (uint64_t)(x22 + ((uint64_t)(uint32_t)x8 << 4));
    c->v[15] = 0x3fc00000ull;
    { uint64_t ea = x8 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[3] = a; c->v[4] = b; }
    { uint64_t ea = x20 + 0x110ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    c->v[2] = fc_sub32(&F, CC_EQ) ? VS32(13) : VS32(8);
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    { uint64_t ea = c->x[9] + 0xbf0ull; c->v[14] = LD32(ea); }
    c->v[2] = fc_sub32(&F, CC_EQ) ? VS32(14) : VS32(8);
    fp_op_s(c, FOP_ADD, 0, 3, 0);
    fp_op_s(c, FOP_MUL, 9, 0, 15);
    fp_op_s(c, FOP_ADD, 0, 1, 2);
    fp_op_s(c, FOP_ADD, 0, 4, 0);
    fp_op_s(c, FOP_MUL, 10, 0, 15);
    x30 = 0x70000ed628ull; c->x[0] = x0; c->x[8] = x8; c->x[22] = x22; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x110ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(11, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000ed638ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x108ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x7d8ull; c->v[1] = LD32(ea); }
    c->v[12] = 0x3f800000ull;
    FP_SETS(3, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = x20 + 0x110ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 4, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 5, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 6, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 7, VREG(vu64, 12) | VREG(vu64, 12));
    c->x[2] = (uint32_t)(0u | 0x4ull);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    VW(vu64, 1, 1, VREG(vu64, 10) | VREG(vu64, 10));
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 1));
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70000ed694ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700007b490(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + c->x[25]; c->v[0] = LD32(ea); }
    { uint64_t ea = x20 + c->x[26]; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x20 + c->x[27]; c->v[1] = LD32(ea); }
    { uint64_t ea = x20 + c->x[28]; c->v[2] = LD32(ea); }
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[9], 0xaull));
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    c->v[2] = fc_sub32(&F, CC_EQ) ? VS32(13) : VS32(8);
    x8 = (uint64_t)(x22 + ((uint64_t)(uint32_t)c->x[24] << 4));
    { uint64_t ea = x8 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[3] = a; c->v[4] = b; }
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    c->v[2] = fc_sub32(&F, CC_EQ) ? VS32(14) : VS32(8);
    fp_op_s(c, FOP_ADD, 0, 3, 0);
    fp_op_s(c, FOP_MUL, 9, 0, 15);
    fp_op_s(c, FOP_ADD, 0, 1, 2);
    { uint64_t ea = x20 + 0x110ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = c->x[21] + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 4, 0);
    fp_op_s(c, FOP_MUL, 10, 0, 15);
    x30 = 0x70000ed6e8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x110ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x22 = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000ed6f8ull; c->x[0] = x0; c->x[8] = x8; c->x[22] = x22; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x108ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    VW(vu64, 1, 1, VREG(vu64, 10) | VREG(vu64, 10));
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    VW(vu64, 1, 4, VREG(vu64, 12) | VREG(vu64, 12));
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    VW(vu64, 1, 5, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    c->x[3] = (uint32_t)(0u | (uint32_t)x0);
    x8 = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 1));
    VW(vu64, 1, 3, VREG(vu64, 12) | VREG(vu64, 12));
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    x0 = (uint64_t)(0ull | c->x[19]);
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    c->x[2] = (uint32_t)(0u | (uint32_t)x22);
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    c->x[7] = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->x[4] = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    c->x[5] = (uint32_t)(0u | 0u);
    c->x[6] = (uint32_t)(0u | 0u);
    sp_ = (uint64_t)(sp_ + 0xb0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; catherine_native_qa_tail(native_qa_token); __attribute__((musttail)) return f_70001f00a0(c);
L_70000ed774:;
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xb0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; catherine_native_qa_end(native_qa_token); return;
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000ed7a4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000ed7a8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000ed7acull);
}

void f_70000f1680(Cpu *c) {
    FN_ENTER(0x70000f1680ull);
    const unsigned native_qa_token=catherine_native_qa_begin(c,c->x[0],0);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xa0ull);
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, c->x[23]); }
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 80; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x90ull);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f1d3c; }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000f1d3c; }
    { uint64_t ea = x19 + 0x28ull; c->v[0] = LD16(ea); }
    sl_gen(c, LOP_SHLLI, 1, 4, 0, 2, 0, 0, 0, 1, 0, -1, 0, 0, -1, 0x0ull);
    { uint64_t ea = x19 + 0x99ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    FP_SETS(15, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0x2aull; c->v[0] = LD16(ea); }
    sl_gen(c, LOP_SHLLI, 1, 4, 0, 2, 0, 0, 0, 1, 0, -1, 0, 0, -1, 0x0ull);
    FP_SETS(14, fromint_s(c, VS32(0), 32, 0, 0));
    if (((x9 >> 3) & 1) == 0) { goto L_70000f1704; }
    { uint64_t ea = x19 + 0x50ull; c->v[0] = LD16(ea); }
    sl_gen(c, LOP_SHLLI, 1, 4, 0, 2, 0, 0, 0, 1, 0, -1, 0, 0, -1, 0x0ull);
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_ADD, 15, 15, 0);
    { uint64_t ea = x19 + 0x52ull; c->v[0] = LD16(ea); }
    sl_gen(c, LOP_SHLLI, 1, 4, 0, 2, 0, 0, 0, 1, 0, -1, 0, 0, -1, 0x0ull);
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_ADD, 14, 14, 0);
L_70000f1704:;
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f170cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_7000090610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[8] = 0x3fc00000ull;
    fp_op_s(c, FOP_DIV, 9, 0, 8);
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_NE)) { goto L_70000f1744; }
    { uint64_t ea = x19 + 0x30ull; c->v[0] = LD32(ea); }
    c->v[10] = 0u;
    VW(vu64, 1, 11, VREG(vu64, 10) | VREG(vu64, 10));
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    fp_op_s(c, FOP_SUB, 0, 9, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 9, 0, 1);
    goto L_70000f17ec;
L_70000f1744:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000f17c8; }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f1754ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[1] = 0xbfc00000ull;
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x19 + 0x30ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_ADD, 0, 9, 0);
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[11] = 0u;
    fp_op_s(c, FOP_MUL, 9, 0, 1);
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f17c0; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000f17c0; }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f1794ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090630(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    fp_op_s(c, FOP_DIV, 10, 0, 8);
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f17ec; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000f17e8; }
L_70000f17b0:;
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f17b8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090630(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    fp_op_s(c, FOP_DIV, 11, 0, 8);
    goto L_70000f17ec;
L_70000f17c0:;
    VW(vu64, 1, 10, VREG(vu64, 11) | VREG(vu64, 11));
    goto L_70000f17ec;
L_70000f17c8:;
    { uint64_t ea = x19 + 0x30ull; c->v[0] = LD32(ea); }
    c->v[10] = 0u;
    fp_op_s(c, FOP_MUL, 0, 0, 10);
    fp_op_s(c, FOP_SUB, 0, 9, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 9, 0, 1);
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70000f17b0; }
L_70000f17e8:;
    c->v[11] = 0u;
L_70000f17ec:;
    { uint64_t ea = x19 + 0x1cull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_ADD, 12, 9, 0);
    { uint64_t ea = x8 + 0xaecull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(12), VSF32(0));
    if (fc_nz(&F, CC_GE)) { goto L_70000f1d3c; }
    { uint64_t ea = x19 + 0x34ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 11, 0);
    fp_op_s(c, FOP_SUB, 0, 10, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 10, 0, 1);
    { uint64_t ea = x19 + 0x20ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x944ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 10, 0);
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_GE)) { goto L_70000f1d3c; }
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0u;
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f1858; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000f1858; }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f1854ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    fp_op_s(c, FOP_DIV, 0, 0, 8);
L_70000f1858:;
    fp_op_s(c, FOP_ADD, 0, 12, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_70000f1d3c; }
    { uint64_t ea = x19 + 0x20ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 11, 10, 0);
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0u;
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f1894; }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70000f1894; }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f1890ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090630(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    fp_op_s(c, FOP_DIV, 0, 0, 8);
L_70000f1894:;
    fp_op_s(c, FOP_ADD, 0, 11, 0);
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_70000f1d3c; }
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f18c0; }
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x1001ull);
    (void)(flogic32(&F, (uint32_t)((uint32_t)x8 & (uint32_t)x9)));
    if (fc_logic32(&F, CC_EQ)) { goto L_70000f1a30; }
L_70000f18c0:;
    c->x[20] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 15) & 1) != 0) { goto L_70000f1ba0; }
L_70000f18cc:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x60000ull));
    if (fc_logic32(&F, CC_EQ)) { goto L_70000f1a8c; }
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x70000f18e0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090600(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    c->x[21] = (uint32_t)(0u | (uint32_t)x0);
    x30 = 0x70000f18f0ull; c->x[8] = x8; c->x[30] = x30; f_700008dca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f1904ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008ddb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000f1910ull; c->x[0] = x0; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    FP_SETS(11, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = c->x[21] + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000f191cull; c->x[0] = x0; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 32; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    FP_SETS(0, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 1, 1, 11);
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 1, 0));
    { uint64_t ea = c->x[29] - 36; ST32(ea, VS32(1)); }
    { uint64_t ea = c->x[22] + 40; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); c->x[22] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[10] + (uint32_t)x8);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 2, 2, 0);
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, VS32(2)); }
    fp_op_s(c, FOP_DIV, 1, 1, 11);
    x8 = (uint32_t)((uint32_t)c->x[11] + (uint32_t)x9);
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[22]);
    { uint64_t ea = c->x[29] - 40; ST32(ea, VS32(1)); }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    { uint64_t ea = x19 + 0x9aull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_DIV, 0, 1, 0);
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(0)); }
    if (((x8 >> 2) & 1) == 0) { goto L_70000f19a0; }
    { uint64_t ea = x19 + 0xa0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffull);
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    x9 = (uint32_t)((fc_sub32(&F, CC_CC)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    c->x[11] = (uint32_t)((uint32_t)x8 + 0x1ull);
    c->x[10] = (uint32_t)((uint32_t)c->x[22] & 0xffffff00ull);
    c->x[11] = (uint32_t)((uint32_t)c->x[11] & 0xffull);
    (void)(fsub32(&F, (uint32_t)x8, 0xfeull));
    c->x[22] = (uint32_t)(((uint32_t)c->x[22] & 0xffffff00ull) | ((((uint32_t)c->x[22] & 0xffffff00ull) | ((uint32_t)x9 & 0xffull)) & 0xffull));
    x8 = (uint32_t)((fc_sub32(&F, CC_HI)) ? (uint32_t)c->x[11] : (uint32_t)(0u));
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[22] = (uint32_t)((uint32_t)x8 | (uint32_t)c->x[10]);
L_70000f19a0:;
    { uint64_t ea = x19 + 28; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 9, 0);
    fp_op_s(c, FOP_MUL, 11, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 10, 1);
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    fp_op_s(c, FOP_MUL, 12, 0, 8);
    x30 = 0x70000f19c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    VW(vu64, 1, 13, VREG(vu64, 0) | VREG(vu64, 0));
    x30 = 0x70000f19d8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000090630(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 3, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = sp_ + 24; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[6] = b; }
    { uint64_t ea = x19 + 0x24ull; c->v[4] = LD32(ea); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); c->x[5] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[29] - 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[7] = a; c->v[5] = b; }
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 12) | VREG(vu64, 12));
    VW(vu64, 1, 2, VREG(vu64, 13) | VREG(vu64, 13));
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[23]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[23]);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[4] = (uint64_t)(0ull | c->x[21]);
    c->x[6] = (uint32_t)(0u | 0u);
    c->x[7] = (uint32_t)(0u | 0u);
    x30 = 0x70000f1a1cull; c->x[0] = x0; c->x[30] = x30; f_700007b660(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f1d3c; }
    goto L_70000f1ca4;
L_70000f1a30:;
    if (((x8 >> 9) & 1) != 0) { goto L_70000f1b18; }
    if (((x8 >> 10) & 1) == 0) { goto L_70000f18c0; }
    x30 = 0x70000f1a3cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1f88; }
    x30 = 0x70000f1a48ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xcccdull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xcccc0000ull);
    x8 = (uint64_t)(0ull + (uint64_t)(uint32_t)x0 * (uint64_t)(uint32_t)x8);
    x8 = (uint64_t)(ROR64(x8, 35) & 0x1fffffffull);
    x9 = (uint32_t)(0xaull);
    x8 = (uint32_t)((uint32_t)x0 - (uint32_t)x8 * (uint32_t)x9);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x7c4ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0x89cull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    // Phase advances in authored 30 Hz units while every render still draws.
    if (catherine_qa_art_scaled())
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0xc0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    { uint64_t ea = x19 + 0xc0ull; ST32(ea, VS32(0)); }
    goto L_70000f1f8c;
L_70000f1a8c:;
    { uint64_t ea = x19 + 28; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 9, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    { uint64_t ea = c->x[29] - 36; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_ADD, 0, 10, 1);
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    { uint64_t ea = x19 + 0x24ull; c->v[0] = LD32(ea); }
    { uint64_t ea = c->x[29] - 40; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 44; u128 a = LD32(ea), b = LD32(ea + 4); c->v[13] = a; c->v[0] = b; }
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x34ull; c->v[0] = LD32(ea); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x1ull);
    fp_op_s(c, FOP_MUL, 11, 15, 8);
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[23] = (uint64_t)(a); x0 = (uint64_t)(b); }
    fp_op_s(c, FOP_MUL, 12, 14, 8);
    x30 = 0x70000f1ad8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090660(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[29] - 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[0] = b; }
    { uint64_t ea = sp_ + 0x14ull; c->v[7] = LD32(ea); }
    { uint64_t ea = sp_ + 24; u128 a = LD32(ea), b = LD32(ea + 4); c->v[6] = a; c->v[2] = b; }
    VW(vu64, 1, 3, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 4, VREG(vu64, 12) | VREG(vu64, 12));
    VW(vu64, 1, 5, VREG(vu64, 13) | VREG(vu64, 13));
    c->x[3] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[23]);
    x30 = 0x70000f1b04ull; c->x[0] = x0; c->x[30] = x30; f_7000090030(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f1d3c; }
    goto L_70000f1ca4;
L_70000f1b18:;
    x30 = 0x70000f1b1cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1b6c; }
    x30 = 0x70000f1b28ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xcccdull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0xcccc0000ull);
    x8 = (uint64_t)(0ull + (uint64_t)(uint32_t)x0 * (uint64_t)(uint32_t)x8);
    x8 = (uint64_t)(ROR64(x8, 35) & 0x1fffffffull);
    x9 = (uint32_t)(0xaull);
    x8 = (uint32_t)((uint32_t)x0 - (uint32_t)x8 * (uint32_t)x9);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xbc0ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0x198ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    // Phase advances in authored 30 Hz units while every render still draws.
    if (catherine_qa_art_scaled())
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 0xc0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    { uint64_t ea = x19 + 0xc0ull; ST32(ea, VS32(0)); }
    goto L_70000f1b70;
L_70000f1b6c:;
    { uint64_t ea = x19 + 0xc0ull; c->v[0] = LD32(ea); }
L_70000f1b70:;
    x30 = 0x70000f1b74ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xdf0ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x8 + 0xd74ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    { uint64_t ea = x19 + 0xbcull; ST32(ea, VS32(0)); }
    c->x[20] = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 15) & 1) == 0) { goto L_70000f18cc; }
L_70000f1ba0:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000f1ba8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090600(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    c->x[21] = (uint32_t)(0u | (uint32_t)x0);
    x30 = 0x70000f1bb8ull; c->x[8] = x8; c->x[30] = x30; f_700008dca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    x30 = 0x70000f1bccull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008ddb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000f1bd8ull; c->x[0] = x0; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    FP_SETS(11, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = c->x[21] + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70000f1be4ull; c->x[0] = x0; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 32; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    FP_SETS(0, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 1, 1, 11);
    FP_SETS(2, fromint_s(c, (uint32_t)x9, 32, 1, 0));
    { uint64_t ea = c->x[29] - 36; ST32(ea, VS32(1)); }
    { uint64_t ea = c->x[22] + 40; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[10] = (uint64_t)(a); c->x[11] = (uint64_t)(b); }
    x8 = (uint32_t)((uint32_t)c->x[10] + (uint32_t)x8);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 2, 2, 0);
    { uint64_t ea = c->x[29] - 40; ST32(ea, VS32(2)); }
    fp_op_s(c, FOP_DIV, 1, 1, 11);
    x8 = (uint32_t)((uint32_t)c->x[11] + (uint32_t)x9);
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, VS32(1)); }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    fp_op_s(c, FOP_DIV, 0, 1, 0);
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 28; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 9, 0);
    fp_op_s(c, FOP_MUL, 11, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 10, 1);
    fp_op_s(c, FOP_MUL, 12, 0, 8);
    x30 = 0x70000f1c4cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000090610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)((uint32_t)x8 + 0x1ull);
    VW(vu64, 1, 13, VREG(vu64, 0) | VREG(vu64, 0));
    x30 = 0x70000f1c60ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000090630(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 3, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = sp_ + 24; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[5] = b; }
    { uint64_t ea = x19 + 0x24ull; c->v[4] = LD32(ea); }
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); c->x[2] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[29] - 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[6] = a; c->v[7] = b; }
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 12) | VREG(vu64, 12));
    VW(vu64, 1, 2, VREG(vu64, 13) | VREG(vu64, 13));
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x70000f1c94ull; c->x[0] = x0; c->x[30] = x30; f_700007b490(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_EQ)) { goto L_70000f1d3c; }
L_70000f1ca4:;
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) != 0) { goto L_70000f1d3c; }
    x0 = (uint32_t)(0u | 0x4ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x30 = 0x70000f1cb8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700007ce30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 9) & 1) != 0) { goto L_70000f1d64; }
    if (((x8 >> 10) & 1) == 0) { goto L_70000f1f58; }
    { uint64_t ea = x19 + 28; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 9, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    { uint64_t ea = c->x[29] - 36; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_ADD, 0, 10, 1);
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x24ull; c->v[10] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 11, 15, 8);
    fp_op_s(c, FOP_MUL, 12, 14, 8);
    { uint64_t ea = x19 + 44; u128 a = LD32(ea), b = LD32(ea + 4); c->v[13] = a; c->v[14] = b; }
    { uint64_t ea = x19 + 0x34ull; c->v[15] = LD32(ea); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    c->x[22] = (uint32_t)((uint32_t)x8 + 0x1ull);
    fp_op_s(c, FOP_MUL, 9, 0, 8);
    x30 = 0x70000f1d04ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000090660(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[29] - 36; c->v[0] = LD32(ea); }
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 3, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 4, VREG(vu64, 12) | VREG(vu64, 12));
    VW(vu64, 1, 5, VREG(vu64, 13) | VREG(vu64, 13));
    VW(vu64, 1, 6, VREG(vu64, 14) | VREG(vu64, 14));
    VW(vu64, 1, 7, VREG(vu64, 15) | VREG(vu64, 15));
    c->x[3] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70000f1d38ull; c->x[0] = x0; c->x[30] = x30; f_7000090030(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_70000f1f58;
L_70000f1d3c:;
    { uint64_t ea = sp_ + 80; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xa0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; catherine_native_qa_end(native_qa_token); return;
L_70000f1d64:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[13] = LD32(ea); }
    c->v[12] = 0x3e800000ull;
    c->v[11] = 0x40400000ull;
    c->x[22] = (uint64_t)(0ull | 0ull);
    c->x[21] = (uint64_t)(x19 + 0x130ull);
    c->x[23] = (uint64_t)(x19 + 0x180ull);
L_70000f1d80:;
    x30 = 0x70000f1d84ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1d94; }
    x0 = (uint64_t)(c->x[23] - 0x38ull);
    x30 = 0x70000f1d94ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; if (catherine_qa_art_tick()) f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70000f1d94:;
    { uint64_t ea = x19 + 0x99ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) != 0) { goto L_70000f1e80; }
    { uint64_t ea = c->x[23] + 0x0ull; c->v[0] = LD32(ea); }
    c->v[1] = 0x40800000ull;
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    fp_op_s(c, FOP_MUL, 0, 3, 12);
    fp_op_s(c, FOP_MUL, 0, 0, 13);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70000f1dc4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70000f1dc8ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1dd8; }
L_70000f1dd0:;
    x0 = (uint64_t)(c->x[23] + 0x38ull);
    x30 = 0x70000f1dd8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; if (catherine_qa_art_tick()) f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70000f1dd8:;
    { uint64_t ea = x19 + 0x99ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) != 0) { goto L_70000f1ea4; }
    { uint64_t ea = c->x[23] + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 11);
    fp_op_s(c, FOP_MUL, 0, 1, 12);
    fp_op_s(c, FOP_MUL, 0, 0, 13);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    x30 = 0x70000f1e04ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70000f1e08ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1e18; }
L_70000f1e10:;
    x0 = (uint64_t)(c->x[23] + 0xa8ull);
    x30 = 0x70000f1e18ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; if (catherine_qa_art_tick()) f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70000f1e18:;
    { uint64_t ea = x19 + 0x99ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) != 0) { goto L_70000f1ec8; }
    { uint64_t ea = c->x[23] + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_MUL, 1, 0, 13);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    x30 = 0x70000f1e44ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70000f1e48ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1e58; }
L_70000f1e50:;
    x0 = (uint64_t)(c->x[23] + 0x118ull);
    x30 = 0x70000f1e58ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; if (catherine_qa_art_tick()) f_70001f0410(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70000f1e58:;
    { uint64_t ea = x19 + 0x99ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) != 0) { goto L_70000f1eec; }
    { uint64_t ea = c->x[23] + 0x150ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_MUL, 1, 0, 13);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    goto L_70000f1efc;
L_70000f1e80:;
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70000f1e94ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70000f1e98ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1dd8; }
    goto L_70000f1dd0;
L_70000f1ea4:;
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70000f1eb8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70000f1ebcull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1e18; }
    goto L_70000f1e10;
L_70000f1ec8:;
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70000f1edcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70000f1ee0ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x11ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 2) & 1) != 0) { goto L_70000f1e58; }
    goto L_70000f1e50;
L_70000f1eec:;
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint32_t)(0u | 0u);
L_70000f1efc:;
    x30 = 0x70000f1f00ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint64_t)(c->x[22] + 0x1ull);
    c->x[23] = (uint64_t)(c->x[23] + 0x1c0ull);
    (void)(fsub64(&F, c->x[22], 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70000f1d80; }
    { uint64_t ea = x19 + 28; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_MUL, 3, 15, 8);
    fp_op_s(c, FOP_MUL, 6, 14, 8);
    fp_op_s(c, FOP_ADD, 0, 9, 0);
    fp_op_s(c, FOP_ADD, 1, 10, 1);
    c->x[4] = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 0));
    fp_op_s(c, FOP_MUL, 1, 1, 8);
    c->x[5] = (uint32_t)(toint_s(c, VSF32(6), 3, 0, 32, 0));
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); c->x[6] = (uint64_t)(v); }
    { uint64_t ea = x19 + 44; u128 a = LD32(ea), b = LD32(ea + 4); c->v[5] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    { uint64_t ea = x19 + 0x24ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x19 + 0x34ull; c->v[4] = LD32(ea); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0xcull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x30 = 0x70000f1f58ull; c->x[0] = x0; c->x[30] = x30; f_70001efd10(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70000f1f58:;
    { uint64_t ea = sp_ + 80; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    c->x[1] = (uint32_t)(0x5ull);
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    x0 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xa0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; catherine_native_qa_end(native_qa_token); __attribute__((musttail)) return f_700007ce30(c);
L_70000f1f88:;
    { uint64_t ea = x19 + 0xc0ull; c->v[0] = LD32(ea); }
L_70000f1f8c:;
    x30 = 0x70000f1f90ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x4ccull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffffff00ull);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    x9 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[20] = (uint32_t)((uint32_t)x8 | (uint32_t)x9);
    { uint64_t ea = x19 + 0xbcull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 15) & 1) != 0) { goto L_70000f1ba0; }
    goto L_70000f18cc;
}

void f_70000e23f0(Cpu *c) {
    FN_ENTER(0x70000e23f0ull);
    const uint64_t native_qa_entry=c->x[0];
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x13 = c->x[13], x19 = c->x[19], x30 = c->x[30];
    { uint64_t ea = c->sp - 32; ST64(ea, c->x[20]); ST64(ea + 8, x19); c->sp = ea; }
    { uint64_t ea = c->sp + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0x10ull);
    x8 = (uint64_t)(0ull | 0x800000008ull);
    x9 = (uint64_t)(0ull | 0x600000006ull);
    c->x[20] = (uint32_t)(0u | 0x1ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 112; ST64(ea, x8); ST64(ea + 8, x9); }
    { uint64_t ea = x0 + 0x80ull; ST8(ea, (uint32_t)c->x[20]); }
    x0 = (uint64_t)(x0 + 0xa0ull);
    { uint64_t ea = x19 + 144; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    x30 = 0x70000e2420ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70000f2bb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x110ull);
    x30 = 0x70000e2428ull; c->x[0] = x0; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x1e70ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2434ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x3bd0ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2440ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x5930ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e244cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x7690ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2458ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x93f0ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2464ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xb150ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2470ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xceb0ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e247cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xec10ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2488ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x970ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2498ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x26d0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e24a8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x4430ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e24b8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x6190ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e24c8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x7ef0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e24d8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x9c50ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e24e8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xb9b0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e24f8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xd710ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2508ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xf470ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x10000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2518ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x11d0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2528ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x2f30ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2538ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x4c90ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2548ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x69f0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2558ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x8750ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2568ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xa4b0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2578ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xc210ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2588ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xdf70ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e2598ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f0910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0xfcd0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x20000ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70000e25a8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70000f3ca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x13 = c->x[13]; x30 = c->x[30];
    x8 = (uint32_t)(0x988ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    x9 = (uint64_t)(0ull | 0x1ffffffffull);
    { uint64_t ea = x19 + x8; ST64(ea, 0ull); }
    x8 = (uint32_t)(0x990ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST32(ea, 0u); }
    x8 = (uint32_t)(0x99cull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    c->x[10] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + x8; ST8(ea, 0u); }
    x8 = (uint32_t)(0x9a8ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST16(ea, 0u); }
    x8 = (uint32_t)(0x9a0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    c->x[11] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + x8; ST64(ea, 0ull); }
    x8 = (uint32_t)(0x9aaull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST8(ea, (uint32_t)c->x[20]); }
    x8 = (uint32_t)(0x9acull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    c->x[12] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + x8; ST64(ea, x9); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0x530ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0x9e0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    x8 = (uint64_t)(x19 + x8);
    x9 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, x9); }
    { uint64_t ea = c->x[10] + 0x518ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    x9 = (uint32_t)(0x9f8ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x30000ull);
    x9 = (uint64_t)(x19 + x9);
    c->x[10] = (uint64_t)(c->x[10] + 0x10ull);
    { uint64_t ea = x9 + 0x0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = c->x[11] + 0x520ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    c->x[10] = (uint32_t)(0xa38ull);
    c->x[10] = (uint32_t)((c->x[10] & 0xffffffff0000ffffull) | 0x30000ull);
    c->x[10] = (uint64_t)(x19 + c->x[10]);
    c->x[11] = (uint64_t)(c->x[11] + 0x10ull);
    { uint64_t ea = c->x[10] + 0x0ull; ST64(ea, c->x[11]); }
    { uint64_t ea = c->x[12] + 0x528ull; uint64_t v = LD64(ea); c->x[12] = (uint64_t)(v); }
    c->x[11] = (uint32_t)(0xa48ull);
    c->x[11] = (uint32_t)((c->x[11] & 0xffffffff0000ffffull) | 0x30000ull);
    c->x[11] = (uint64_t)(x19 + c->x[11]);
    c->x[12] = (uint64_t)(c->x[12] + 0x10ull);
    { uint64_t ea = c->x[11] + 0x0ull; ST64(ea, c->x[12]); }
    x13 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x13 + 0x538ull; uint64_t v = LD64(ea); x13 = (uint64_t)(v); }
    c->x[14] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[14] + 0x540ull; uint64_t v = LD64(ea); c->x[14] = (uint64_t)(v); }
    c->x[12] = (uint32_t)(0xa58ull);
    c->x[12] = (uint32_t)((c->x[12] & 0xffffffff0000ffffull) | 0x30000ull);
    c->x[12] = (uint64_t)(x19 + c->x[12]);
    x13 = (uint64_t)(x13 + 0x10ull);
    { uint64_t ea = c->x[12] + 0x0ull; ST64(ea, x13); }
    { uint64_t ea = x19 + 0; ST64(ea, c->x[14]); ST64(ea + 8, 0ull); }
    x13 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x13 + 0x548ull; uint64_t v = LD64(ea); x13 = (uint64_t)(v); }
    { uint64_t ea = x19 + 16; ST64(ea, x13); ST64(ea + 8, 0ull); }
    x13 = (uint64_t)(0x7000cca000ull);
    c->x[14] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x13 + 0x550ull; uint64_t v = LD64(ea); x13 = (uint64_t)(v); }
    { uint64_t ea = c->x[14] + 0x558ull; uint64_t v = LD64(ea); c->x[14] = (uint64_t)(v); }
    { uint64_t ea = x19 + 32; ST64(ea, x13); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + 48; ST64(ea, c->x[14]); ST64(ea + 8, 0ull); }
    x13 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x13 + 0x560ull; uint64_t v = LD64(ea); x13 = (uint64_t)(v); }
    { uint64_t ea = x19 + 64; ST64(ea, x13); ST64(ea + 8, 0ull); }
    x13 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x13 + 0x568ull; uint64_t v = LD64(ea); x13 = (uint64_t)(v); }
    c->x[14] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[14] + 0x570ull; uint64_t v = LD64(ea); c->x[14] = (uint64_t)(v); }
    { uint64_t ea = x19 + 80; ST64(ea, x13); ST64(ea + 8, 0ull); }
    x13 = (uint32_t)(0x9b8ull);
    x13 = (uint32_t)((x13 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + 96; ST64(ea, c->x[14]); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + x13; ST64(ea, x8); }
    x8 = (uint32_t)(0x9c0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST64(ea, x9); }
    x8 = (uint32_t)(0x9c8ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST64(ea, c->x[10]); }
    x8 = (uint32_t)(0x9d0ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST64(ea, c->x[11]); }
    x8 = (uint32_t)(0x9d8ull);
    x8 = (uint32_t)((x8 & 0xffffffff0000ffffull) | 0x30000ull);
    { uint64_t ea = x19 + x8; ST64(ea, c->x[12]); }
    { uint64_t ea = c->sp + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = c->sp; uint64_t a = LD64(ea), b = LD64(ea + 8); c->sp = ea + 32; c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->x[8] = x8; c->x[9] = x9; c->x[13] = x13; c->x[19] = x19; c->x[30] = x30; catherine_native_qa_construct(native_qa_entry); return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[13] = x13; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x70000e2728ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[13] = x13; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x70000e272cull);
}

void f_70000f0ad0(Cpu *c) {
    FN_ENTER(0x70000f0ad0ull);
    const uint64_t native_qa_entry=c->x[0];
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 80; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, c->x[21]); }
    { uint64_t ea = sp_ + 48; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x40ull);
    x20 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x10ull; ST64(ea, c->x[1]); }
    { uint64_t ea = x0 + 0x8ull; ST32(ea, (uint32_t)c->x[2]); }
    x8 = (uint64_t)(0ull | 0x600000006ull);
    x0 = (uint64_t)(x0 + 0x130ull);
    c->x[1] = (uint32_t)(0u | 0x10ull);
    c->x[2] = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x20 + 0x90ull; ST64(ea, x8); }
    c->x[21] = (uint32_t)(0u | 0x10ull);
    x30 = 0x70000f0b10ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_70001ef020(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(0x1d54ull);
    { uint64_t ea = x20 + x8; ST64(ea, 0ull); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x20 + 168; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x8 + 0x714ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc9cull; c->v[10] = LD32(ea); }
    c->v[11] = 0x40000000ull;
    x19 = (uint64_t)(x20 + 0x298ull);
    { uint64_t ea = x20 + 0x1d4cull; ST32(ea, 0u); }
    { uint64_t ea = x20 + 0xb8ull; ST32(ea, 0u); }
    { uint64_t ea = x20 + 152; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
L_70000f0b48:;
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    x30 = 0x70000f0b60ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    x30 = 0x70000f0b78ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    x30 = 0x70000f0b90ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 1, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x70000f0ba8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    c->x[21] = (uint64_t)(fsub64(&F, c->x[21], 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70000f0b48; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 80; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; catherine_native_qa_rebind(native_qa_entry); return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000f0bccull);
}

void f_70000f0910(Cpu *c) {
    FN_ENTER(0x70000f0910ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x9 = c->x[9], x11 = c->x[11], x12 = c->x[12], x14 = c->x[14];
    c->x[10] = (uint64_t)(0x7000cca000ull);
    x11 = (uint64_t)(0x7000cca000ull);
    x14 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[10] + 0x5e0ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x11 + 0x5e8ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    c->x[8] = (uint64_t)(0ull | 0x600000006ull);
    x9 = (uint64_t)(0ull | 0xffff0000ffffull);
    { uint64_t ea = x0 + 0x90ull; ST64(ea, c->x[8]); }
    c->x[8] = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 8; ST64(ea, x9); ST64(ea + 8, 0ull); }
    x9 = (uint64_t)(0x7000cca000ull);
    c->x[10] = (uint64_t)(c->x[10] + 0x10ull);
    x11 = (uint64_t)(x11 + 0x10ull);
    { uint64_t ea = x0 + 0x98ull; ST32(ea, 0u); }
    { uint64_t ea = x0 + 188; ST64(ea, 0ull); }
    c->x[16] = (uint32_t)(0u | 0x3f800000ull);
    c->x[17] = (uint64_t)(0ull | 0xffffff0000000000ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, c->x[10]); }
    x12 = (uint64_t)(0ull | 0ull);
    c->x[15] = (uint64_t)(0ull | 0x3f80000000000000ull);
    { uint64_t ea = c->x[8] + 240; ST64(ea, x11); c->x[8] = ea; }
    { uint64_t ea = x9 + 0x5f8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(x9 + 0x10ull);
    x9 = (uint64_t)(0ull | x0);
    { uint64_t ea = x9 + 248; ST64(ea, c->x[10]); x9 = ea; }
    x11 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x11 + 0x600ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    { uint64_t ea = x14 + 0x5f0ull; uint64_t v = LD64(ea); x14 = (uint64_t)(v); }
    c->x[13] = (uint64_t)(x11 + 0x10ull);
    x14 = (uint64_t)(x14 + 0x10ull);
    c->x[10] = (uint64_t)(x0 + 0x100ull);
    { uint64_t ea = x0 + 256; ST64(ea, c->x[13]); ST64(ea + 8, x14); }
    x14 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x14 + 0x608ull; uint64_t v = LD64(ea); x14 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x140ull; ST64(ea, 0ull); }
    x14 = (uint64_t)(x14 + 0x10ull);
    { uint64_t ea = x0 + 0x120ull; ST64(ea, x14); }
    x14 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x14 + 0x88ull; uint64_t v = LD64(ea); x14 = (uint64_t)(v); }
    x11 = (uint64_t)(x0 + 0x108ull);
    c->x[13] = (uint64_t)(x0 + 0x120ull);
    x14 = (uint64_t)(x14 + 0x10ull);
    c->x[18] = (uint32_t)(0u | 0x1c00ull);
    { uint64_t ea = x0 + 304; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
L_70000f09c0:;
    x1 = (uint64_t)(x0 + x12);
    x12 = (uint64_t)(x12 + 0x70ull);
    c->x[3] = (uint64_t)(x1 + 0x19cull);
    { uint64_t ea = x1 + 368; ST64(ea, x14); ST64(ea + 8, 0ull); }
    { uint64_t ea = x1 + 0x1a4ull; ST16(ea, 0u); }
    { uint64_t ea = x1 + 352; ST64(ea, x14); ST64(ea + 8, 0ull); }
    c->x[2] = (uint64_t)(x1 + 0x18cull);
    (void)(fsub64(&F, x12, (uint64_t)(c->x[18])));
    { uint64_t ea = x1 + 0x180ull; ST64(ea, c->x[15]); }
    { uint64_t ea = x1 + 0x188ull; ST32(ea, (uint32_t)c->x[16]); }
    { uint64_t ea = x1 + 336; ST64(ea, x14); ST64(ea + 8, 0ull); }
    { uint64_t ea = c->x[3] + 0x0ull; ST64(ea, c->x[17]); }
    c->x[3] = (uint64_t)(x1 + 0x194ull);
    { uint64_t ea = c->x[3] + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = c->x[2] + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = x1 + 424; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    if (fc_sub64(&F, CC_NE)) { goto L_70000f09c0; }
    x12 = (uint32_t)(0u | 0x1eull);
    { uint64_t ea = x0 + 0x1d50ull; ST32(ea, (uint32_t)x12); }
    x12 = (uint64_t)(0ull | 0x3f8000003f800000ull);
    { uint64_t ea = x0 + 24; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    x14 = (uint64_t)(0xffffffffffff0000ull);
    { uint64_t ea = x0 + 40; ST64(ea, 0ull); ST64(ea + 8, x12); }
    x12 = (uint64_t)(0ull | 0x1ffffffffull);
    x14 = (uint64_t)((x14 & 0xffffffff0000ffffull) | 0x3f800000ull);
    { uint64_t ea = x0 + 0x1d48ull; ST64(ea, 0ull); }
    { uint64_t ea = x0 + 0x8cull; ST32(ea, 0u); }
    { uint64_t ea = x0 + 132; ST64(ea, 0ull); }
    { uint64_t ea = x0 + 124; ST64(ea, 0ull); }
    { uint64_t ea = x0 + 0xe8ull; ST64(ea, c->x[13]); }
    { uint64_t ea = x0 + 56; ST64(ea, x12); ST64(ea + 8, 0ull); }
    x12 = (uint64_t)(0ull | 0x3f80000000000000ull);
    { uint64_t ea = x0 + 104; ST64(ea, x12); ST64(ea + 8, x14); }
    x12 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x0 + 0x78ull; ST32(ea, (uint32_t)x12); }
    { uint64_t ea = x0 + 88; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x0 + 72; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x0 + 200; ST64(ea, c->x[8]); ST64(ea + 8, x9); }
    { uint64_t ea = x0 + 216; ST64(ea, c->x[10]); ST64(ea + 8, x11); }
    c->x[1] = x1; c->x[9] = x9; c->x[11] = x11; c->x[12] = x12; c->x[14] = x14; return;
}

void f_70000f2bb0(Cpu *c) {
    FN_ENTER(0x70000f2bb0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10];
    x8 = (uint32_t)(0u | 0x3ull);
    { uint64_t ea = x0 + 0x20ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0x48ull; ST64(ea, 0ull); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0xfull);
    { uint64_t ea = x0 + 0x50ull; ST32(ea, (uint32_t)x9); }
    x9 = (uint64_t)(0ull | 0x3f80000000000000ull);
    x10 = (uint32_t)(0u | 0xffull);
    { uint64_t ea = x0 + 56; ST64(ea, x9); ST64(ea + 8, 0ull); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x0 + 0x54ull; ST8(ea, (uint32_t)x10); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x28ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 88; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x618ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x610ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0; ST64(ea, x8); ST64(ea + 8, 0ull); }
    { uint64_t ea = x0 + 16; ST64(ea, x9); ST64(ea + 8, 0ull); }
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; return;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; rt_udf(c, 0x70000f2c04ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; rt_udf(c, 0x70000f2c08ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; rt_udf(c, 0x70000f2c0cull);
}

void f_70000f3ca0(Cpu *c) {
    FN_ENTER(0x70000f3ca0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint32_t)(0u | 0x1eull);
    { uint64_t ea = x0 + 0x90ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x620ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x0 + 0xcacull; ST32(ea, (uint32_t)c->x[9]); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0xcb4ull; ST8(ea, 0u); }
    c->x[2] = (uint32_t)(0u | 0xc00ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x0 + 0x38ull; ST64(ea, x8); }
    x0 = (uint64_t)(x0 + 0x94ull);
    { uint64_t ea = x19 + 104; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + 88; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + 72; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    x30 = 0x70000f3d00ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70005c7ff0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xc94ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0xc94ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xc98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0xc98ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xc9cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0xc9cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xca0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0xca0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xca4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0xca4ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xca8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1000ull);
    { uint64_t ea = x19 + 0xca8ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000f3d54ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000f3d58ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000f3d5cull);
}

void f_70001f17d0(Cpu *c) {
    FN_ENTER(0x70001f17d0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 16; ST64(ea, x29); ST64(ea + 8, x30); sp_ = ea; }
    x29 = (uint64_t)(sp_ + 0x0ull);
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_70001f17ec; }
    c->v[0] = 0u;
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001f17ec:;
    F.nz = cmp_s(c, VSF32(0), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_70001f182c; }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_SUB, 1, 2, 1);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    (void)(fsub32(&F, (uint32_t)x0, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001f1838; }
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70001f1860; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001f1858; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70005c8010(c);
L_70001f182c:;
    c->v[0] = 0x3f800000ull;
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001f1838:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x678ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x30 = 0x70001f1848ull; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70005c8020(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
L_70001f1858:;
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001f1860:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xf70ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x30 = 0x70001f1870ull; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70005c8020(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_SUB, 0, 1, 0);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_70001f0410(Cpu *c) {
    FN_ENTER(0x70001f0410ull);
    const uint64_t native_qa_entry_o=c->x[0];
    // Stage-name ornament tweens need elapsed time; the banner's hold uses a separate timestamp.
    const uint64_t caller = c->x[30];
    const int stage_name_glyph =
        caller == 0x7000216ac4ull || caller == 0x7000216af0ull ||
        caller == 0x7000216b1cull || caller == 0x7000216b48ull ||
        caller == 0x7000216b74ull || caller == 0x7000216ba0ull ||
        caller == 0x7000216bccull || caller == 0x7000216bf8ull;
    // Other UI ornaments retain their native 30 Hz update; drawing stays per render.
    // Stage-name channels already consume elapsed time at every render.
    if (!stage_name_glyph && catherine_high_refresh_active() &&
        !(LD8(0x7000d06360ull) & 1u) && !catherine_timing_tick()) {
        c->x[0] = 1;
        return;
    }
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 8; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x18ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x20ull);
    { uint64_t ea = x0 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x0 + 0x4cull; c->v[1] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    x19 = (uint64_t)(0ull | x0);
    if (fc_nz(&F, CC_LT)) { goto L_70001f04a4; }
    { uint64_t ea = x19 + 96; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = x19 + 0x44ull; ST32(ea, 0u); }
    fp_op_s(c, FOP_SUB, 8, 1, 0);
    x30 = 0x70001f0448ull; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_MUL, 0, 8, 0);
    { uint64_t ea = x19 + 0x60ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    { uint64_t ea = x19 + 0x48ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 104; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_SUB, 8, 1, 0);
    x30 = 0x70001f0484ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    fp_op_s(c, FOP_MUL, 3, 8, 0);
    { uint64_t ea = x19 + 0x68ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 1, 3);
    { uint64_t ea = x19 + 0x4cull; ST32(ea, VS32(0)); }
L_70001f04a4:;
    x30 = 0x70001f04a8ull; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x64ull; c->v[0] = LD32(ea); }
    if (stage_name_glyph && catherine_high_refresh_active())
        c->v[0] = catherine_app_elapsed_step(VS32(0), VS32(0), LD32(0x70031cc1e8ull));
    { uint64_t ea = x19 + 68; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[1] = b; }
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    { uint64_t ea = x19 + 0x4cull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    x0 = (uint32_t)(0u | 0x1ull);
    fp_op_s(c, FOP_SUB, 3, 2, 1);
    { uint64_t ea = x8 + 0x7d8ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 2, 3, 2);
    fp_op_s(c, FOP_MUL, 3, 3, 4);
    fp_op_s(c, FOP_ADD, 2, 1, 2);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_ADD, 8, 1, 3);
    x30 = 0x70001f04e8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 9, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x19 + 0x44ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x4cull; c->v[2] = LD32(ea); }
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x70001f0500ull; c->x[0] = x0; c->x[30] = x30; f_70001f17d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_SUB, 0, 9, 0);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x18ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 8; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[10] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; catherine_native_qa_actual_note(c,native_qa_entry_o,caller); return;
}

void f_70001ef0e0(Cpu *c) {
    FN_ENTER(0x70001ef0e0ull);
    uint64_t x0 = c->x[0], x1 = c->x[1], x2 = c->x[2], x3 = c->x[3], x8 = c->x[8], x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x1 + (uint32_t)x9 * (uint32_t)x2);
    { uint64_t ea = x8 + (uint64_t)(int64_t)(int32_t)x9; ST8(ea, (uint32_t)x3); }
    c->x[8] = x8; c->x[9] = x9; return;
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x70001ef0f4ull);
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x70001ef0f8ull);
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x70001ef0fcull);
}

void f_70001efd10(Cpu *c) {
    FN_ENTER(0x70001efd10ull);
    catherine_native_qa_geometry(c,0);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x21 = c->x[21], x25 = c->x[25], x28 = c->x[28], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x120ull);
    { uint64_t ea = sp_ + 128; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 144; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 160; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 176; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 192; ST64(ea, x28); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 208; ST64(ea, c->x[26]); ST64(ea + 8, x25); }
    { uint64_t ea = sp_ + 224; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 240; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 256; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 272; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x110ull);
    c->x[20] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | c->x[1]);
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[6]);
    VW(vu64, 1, 8, VREG(vu64, 5) | VREG(vu64, 5));
    x28 = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[4]);
    VW(vu64, 1, 12, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 13, VREG(vu64, 3) | VREG(vu64, 3));
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[3]);
    VW(vu64, 1, 15, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 14, VREG(vu64, 0) | VREG(vu64, 0));
    x21 = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->x[30] = 0x70001efd74ull; c->x[0] = x0; c->x[21] = x21; c->x[28] = x28; c->sp = sp_; f_7000090600(c); x0 = c->x[0]; x8 = c->x[8];
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[26] = (uint32_t)(0u | (uint32_t)x0);
    c->x[30] = 0x70001efd84ull; c->x[21] = x21; f_700008dca0(c); x0 = c->x[0]; x8 = c->x[8];
    x25 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | (uint32_t)c->x[26]);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[30] = 0x70001efd94ull; c->x[0] = x0; c->x[25] = x25; f_700008ddb0(c); x0 = c->x[0]; x8 = c->x[8];
    x21 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x70001efda0ull; c->x[0] = x0; c->x[21] = x21; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8];
    c->x[26] = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x21 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[30] = 0x70001efdacull; c->x[0] = x0; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xd48ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 9, 8, 0);
    { uint64_t ea = x25 + 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[10] = a; c->v[11] = b; }
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[27] = (uint32_t)(0u | (uint32_t)x0);
    c->x[30] = 0x70001efdc8ull; c->x[8] = x8; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[30] = 0x70001efdd4ull; f_70005c8020(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = sp_ + 0x60ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)x8 == 0) { goto L_70001f006c; }
    x8 = (uint32_t)((uint32_t)c->x[23] & 0xffull);
    c->x[23] = (uint32_t)((uint32_t)c->x[23] & 0xffffff00ull);
    VW(vu64, 1, 16, VREG(vu64, 14) | VREG(vu64, 14));
    FP_SETS(6, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[4] = LD32(ea); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_DIV, 14, 6, 4);
    FP_SETS(3, fromint_s(c, VS32(10), 32, 1, 0));
    c->x[9] = (uint32_t)(0u | (uint32_t)c->x[22]);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)c->x[9] >> 15) & 1)) & 0xffff0000ull) | ((uint32_t)c->x[9] & 0xffffull));
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[26], 32, 0, 0));
    { uint64_t ea = c->x[20] + 0x14ull; uint64_t v = LD32(ea); c->x[26] = (uint64_t)(v); }
    FP_SETS(2, fromint_s(c, (uint32_t)c->x[27], 32, 0, 0));
    c->x[27] = (uint32_t)((uint32_t)c->x[26] - 0x1ull);
    FP_SETS(5, fromint_s(c, VS32(11), 32, 1, 0));
    c->x[22] = (uint32_t)(0u | 0u);
    c->x[24] = (uint32_t)(0u | 0u);
    fp_op_s(c, FOP_DIV, 7, 3, 4);
    { uint64_t ea = x25 + 32; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[6] = b; }
    { uint64_t ea = sp_ + 0x74ull; ST32(ea, VS32(8)); }
    FP_SETS(3, fromint_s(c, (uint32_t)c->x[27], 32, 1, 0));
    fp_op_s(c, FOP_DIV, 3, 5, 3);
    FP_SETS(4, fromint_s(c, VS32(4), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 9, 3, 12);
    FP_SETS(5, fromint_s(c, VS32(6), 32, 1, 0));
    fp_op_s(c, FOP_DIV, 4, 4, 1);
    fp_op_s(c, FOP_DIV, 1, 7, 1);
    { uint64_t ea = sp_ + 88; ST32(ea, VS32(1)); ST32(ea + 4, VS32(4)); }
    fp_op_s(c, FOP_MUL, 1, 7, 13);
    { uint64_t ea = sp_ + 0x54ull; ST32(ea, VS32(1)); }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x28 >> 15) & 1)) & 0xffff0000ull) | ((uint32_t)x28 & 0xffffull));
    FP_SETS(20, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    { uint64_t ea = sp_ + 0x50ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_ADD, 1, 1, 16);
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_ADD, 1, 20, 15);
    { uint64_t ea = sp_ + 0x48ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_DIV, 17, 5, 2);
    fp_op_s(c, FOP_DIV, 10, 3, 2);
L_70001efe8c:;
    if ((uint32_t)c->x[27] == 0) { goto L_70001f0058; }
    FP_SETS(5, fromint_s(c, (uint32_t)c->x[24], 32, 1, 0));
    x25 = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    FP_SETS(2, fromint_s(c, (uint32_t)x25, 32, 1, 0));
    x28 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 80; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 1, 3, 5);
    fp_op_s(c, FOP_MUL, 6, 3, 2);
    fp_op_s(c, FOP_SUB, 1, 1, 4);
    fp_op_s(c, FOP_SUB, 3, 6, 4);
    fp_op_s(c, FOP_MUL, 4, 0, 1);
    { uint64_t ea = sp_ + 0x4cull; c->v[6] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 4, 6, 4);
    { uint64_t ea = sp_ + 0x70ull; ST32(ea, VS32(4)); }
    fp_op_s(c, FOP_MUL, 1, 8, 1);
    { uint64_t ea = sp_ + 0x48ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 4, 1);
    { uint64_t ea = sp_ + 0x6cull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_MUL, 1, 0, 3);
    fp_op_s(c, FOP_ADD, 1, 6, 1);
    fp_op_s(c, FOP_MUL, 6, 8, 3);
    { uint64_t ea = sp_ + 0x68ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_SUB, 1, 4, 6);
    { uint64_t ea = sp_ + 88; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[3] = b; }
    { uint64_t ea = sp_ + 0x64ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_MUL, 1, 4, 5);
    fp_op_s(c, FOP_MUL, 6, 4, 2);
    fp_op_s(c, FOP_ADD, 12, 3, 1);
    fp_op_s(c, FOP_ADD, 11, 3, 6);
L_70001eff00:;
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)((uint32_t)x28 - 0x1ull);
    c->x[10] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[24] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[24] & 0xffffffffull));
    c->x[11] = (uint64_t)(((uint64_t)(-(int64_t)((x25 >> 31) & 1)) & 0xffffffff00000000ull) | (x25 & 0xffffffffull));
    FP_SETS(7, fromint_s(c, (uint32_t)x28, 32, 1, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[9], 32, 1, 0));
    fp_op_s(c, FOP_MUL, 6, 9, 7);
    c->x[12] = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)x28);
    x8 = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)c->x[9]);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    c->x[12] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[12] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[12] & 0xffffffffull));
    c->x[13] = (uint64_t)(x8 + c->x[10]);
    c->x[10] = (uint64_t)(c->x[12] + c->x[10]);
    c->x[12] = (uint64_t)(c->x[12] + c->x[11]);
    x8 = (uint64_t)(x8 + c->x[11]);
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 104; u128 a = LD32(ea), b = LD32(ea + 4); c->v[23] = a; c->v[22] = b; }
    { uint64_t ea = c->x[11] + c->x[13]; c->v[2] = LD8(ea); catherine_native_qa_corner(0,ea,(uint32_t)c->v[2]); }
    { uint64_t ea = c->x[11] + c->x[10]; c->v[3] = LD8(ea); catherine_native_qa_corner(1,ea,(uint32_t)c->v[3]); }
    FP_SETS(2, fromint_s(c, VS32(2), 32, 1, 0));
    FP_SETS(3, fromint_s(c, VS32(3), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 16, 10, 7);
    fp_op_s(c, FOP_MUL, 7, 9, 1);
    { uint64_t ea = c->x[11] + c->x[12]; c->v[4] = LD8(ea); catherine_native_qa_corner(2,ea,(uint32_t)c->v[4]); }
    { uint64_t ea = c->x[11] + x8; c->v[5] = LD8(ea); catherine_native_qa_corner(3,ea,(uint32_t)c->v[5]); }
    fp_op_s(c, FOP_MUL, 1, 10, 1);
    fp_op_s(c, FOP_SUB, 6, 6, 20);
    fp_op_s(c, FOP_SUB, 18, 7, 20);
    { uint64_t ea = sp_ + 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[21] = a; c->v[7] = b; }
    fp_op_s(c, FOP_ADD, 16, 17, 16);
    FP_SETS(4, fromint_s(c, VS32(4), 32, 1, 0));
    VW(vu64, 1, 13, VREG(vu64, 17) | VREG(vu64, 17));
    FP_SETS(5, fromint_s(c, VS32(5), 32, 1, 0));
    fp_op_s(c, FOP_ADD, 17, 17, 1);
    fp_op_s(c, FOP_MUL, 1, 7, 6);
    fp_op_s(c, FOP_MUL, 6, 0, 6);
    fp_op_s(c, FOP_MUL, 7, 7, 18);
    VW(vu64, 1, 15, VREG(vu64, 0) | VREG(vu64, 0));
    fp_op_s(c, FOP_MUL, 18, 0, 18);
    fp_op_s(c, FOP_MUL, 0, 14, 3);
    fp_op_s(c, FOP_MUL, 3, 14, 2);
    fp_op_s(c, FOP_ADD, 2, 21, 1);
    fp_op_s(c, FOP_MUL, 19, 14, 4);
    x8 = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 0));
    VW(vu64, 1, 8, VREG(vu64, 20) | VREG(vu64, 20));
    fp_op_s(c, FOP_MUL, 20, 14, 5);
    c->x[9] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[10] = (uint32_t)(toint_s(c, VSF32(19), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 3, 22, 6);
    fp_op_s(c, FOP_ADD, 4, 23, 1);
    fp_op_s(c, FOP_ADD, 0, 21, 7);
    fp_op_s(c, FOP_ADD, 1, 22, 18);
    c->x[1] = (uint32_t)((uint32_t)c->x[23] | (uint32_t)c->x[9]);
    x0 = (uint32_t)((uint32_t)c->x[23] | (uint32_t)x8);
    { uint64_t ea = sp_ + 0x64ull; c->v[24] = LD32(ea); }
    x8 = (uint32_t)(toint_s(c, VSF32(20), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 5, 24, 6);
    fp_op_s(c, FOP_ADD, 6, 23, 7);
    fp_op_s(c, FOP_ADD, 7, 24, 18);
    c->x[2] = (uint32_t)((uint32_t)c->x[23] | (uint32_t)c->x[10]);
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(12)); }
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(12)); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, 0u); }
    c->x[3] = (uint32_t)((uint32_t)c->x[23] | (uint32_t)x8);
    c->x[4] = (uint64_t)(0ull | x21);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[19]);
    { uint64_t ea = sp_ + 0x40ull; ST32(ea, VS32(17)); }
    { uint64_t ea = sp_ + 0x38ull; ST32(ea, VS32(11)); }
    { uint64_t ea = sp_ + 0x30ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x28ull; ST32(ea, VS32(11)); }
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(17)); }
    c->x[30] = 0x70001f0024ull; c->x[0] = x0; c->x[8] = x8; c->x[25] = x25; c->x[28] = x28; catherine_native_qa_quad(c); f_700007cab0(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 20, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 17, VREG(vu64, 13) | VREG(vu64, 13));
    VW(vu64, 1, 0, VREG(vu64, 15) | VREG(vu64, 15));
    x28 = (uint32_t)((uint32_t)x28 + 0x1ull);
    c->x[22] = (uint32_t)((uint32_t)c->x[22] ^ 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[26], (uint32_t)((uint32_t)x28)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001eff00; }
    { uint64_t ea = sp_ + 0x74ull; c->v[8] = LD32(ea); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x25, (uint32_t)((uint32_t)x8)));
    c->x[24] = (uint32_t)(0u | (uint32_t)x25);
    if (fc_sub32(&F, CC_NE)) { goto L_70001efe8c; }
    goto L_70001f006c;
L_70001f0058:;
    x25 = (uint32_t)((uint32_t)c->x[24] + 0x1ull);
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x25, (uint32_t)((uint32_t)x8)));
    c->x[24] = (uint32_t)(0u | (uint32_t)x25);
    if (fc_sub32(&F, CC_NE)) { goto L_70001efe8c; }
L_70001f006c:;
    { uint64_t ea = sp_ + 176; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 160; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 144; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 272; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 256; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 240; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 224; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); x25 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); x28 = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x120ull);
    c->x[8] = x8; c->x[21] = x21; c->x[25] = x25; c->x[28] = x28; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[25] = x25; c->x[28] = x28; c->sp = sp_; rt_udf(c, 0x70001f009cull);
}

void f_70001f00a0(Cpu *c) {
    FN_ENTER(0x70001f00a0ull);
    const unsigned native_qa_tail=catherine_native_qa_take_tail(); catherine_native_qa_geometry(c,1);
    Flags F = {0};
    uint64_t x8 = c->x[8], x22 = c->x[22], x25 = c->x[25], x27 = c->x[27], x28 = c->x[28], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x120ull);
    { uint64_t ea = sp_ + 128; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 144; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 160; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 176; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 192; ST64(ea, x28); ST64(ea + 8, x27); }
    { uint64_t ea = sp_ + 208; ST64(ea, c->x[26]); ST64(ea + 8, x25); }
    { uint64_t ea = sp_ + 224; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 240; ST64(ea, x22); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 256; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 272; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x110ull);
    c->x[21] = (uint64_t)(0ull | c->x[0]);
    { uint64_t ea = c->x[1] + 0x8ull; uint64_t v = LD64(ea); c->x[0] = (uint64_t)(v); }
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[7]);
    VW(vu64, 1, 8, VREG(vu64, 5) | VREG(vu64, 5));
    x22 = (uint32_t)(0u | (uint32_t)c->x[6]);
    c->x[20] = (uint64_t)(0ull | c->x[1]);
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[5]);
    VW(vu64, 1, 12, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 13, VREG(vu64, 3) | VREG(vu64, 3));
    x25 = (uint32_t)(0u | (uint32_t)c->x[4]);
    x27 = (uint32_t)(0u | (uint32_t)c->x[3]);
    c->x[26] = (uint32_t)(0u | (uint32_t)c->x[2]);
    VW(vu64, 1, 11, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 15, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[30] = 0x70001f010cull; c->x[22] = x22; c->x[25] = x25; c->x[27] = x27; c->sp = sp_; f_7000305b30(c); x8 = c->x[8];
    c->x[24] = (uint32_t)(0u | (uint32_t)c->x[0]);
    { uint64_t ea = c->x[20] + 0x8ull; uint64_t v = LD64(ea); c->x[0] = (uint64_t)(v); }
    c->x[30] = 0x70001f0118ull; f_7000305b40(c); x8 = c->x[8];
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xd48ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 9, 8, 0);
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    x28 = (uint32_t)(0u | (uint32_t)c->x[0]);
    c->x[30] = 0x70001f0130ull; c->x[8] = x8; c->x[28] = x28; f_70005c8010(c); x8 = c->x[8];
    VW(vu64, 1, 10, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[30] = 0x70001f013cull; f_70005c8020(c); x8 = c->x[8];
    { uint64_t ea = c->x[21] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x1ull);
    { uint64_t ea = sp_ + 0x60ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)x8 == 0) { goto L_70001f03bc; }
    x8 = (uint32_t)((uint32_t)x25 & 0xffull);
    x25 = (uint32_t)((uint32_t)x25 & 0xffffff00ull);
    c->x[10] = (uint32_t)(0u | (uint32_t)x27);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[1] = LD32(ea); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_DIV, 14, 3, 1);
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[26], 32, 0, 0));
    c->x[9] = (uint32_t)(0u | (uint32_t)c->x[23]);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)c->x[9] >> 15) & 1)) & 0xffff0000ull) | ((uint32_t)c->x[9] & 0xffffull));
    FP_SETS(2, fromint_s(c, (uint32_t)c->x[24], 32, 0, 0));
    { uint64_t ea = c->x[21] + 0x14ull; uint64_t v = LD32(ea); c->x[24] = (uint64_t)(v); }
    c->x[26] = (uint32_t)((uint32_t)c->x[24] - 0x1ull);
    FP_SETS(3, fromint_s(c, (uint32_t)c->x[10], 32, 0, 0));
    FP_SETS(5, fromint_s(c, (uint32_t)x28, 32, 0, 0));
    c->x[23] = (uint32_t)(0u | 0u);
    x27 = (uint32_t)(0u | 0u);
    fp_op_s(c, FOP_DIV, 1, 1, 4);
    FP_SETS(4, fromint_s(c, (uint32_t)c->x[26], 32, 1, 0));
    fp_op_s(c, FOP_DIV, 3, 3, 4);
    fp_op_s(c, FOP_MUL, 9, 3, 12);
    fp_op_s(c, FOP_DIV, 4, 2, 2);
    fp_op_s(c, FOP_DIV, 2, 1, 2);
    fp_op_s(c, FOP_MUL, 1, 1, 13);
    { uint64_t ea = sp_ + 0x54ull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 88; ST32(ea, VS32(2)); ST32(ea + 4, VS32(4)); }
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x22 >> 15) & 1)) & 0xffff0000ull) | ((uint32_t)x22 & 0xffffull));
    FP_SETS(19, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    { uint64_t ea = sp_ + 0x50ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_ADD, 1, 1, 15);
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_ADD, 1, 19, 11);
    { uint64_t ea = sp_ + 0x48ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_DIV, 8, 3, 5);
    fp_op_s(c, FOP_DIV, 12, 5, 5);
L_70001f01e4:;
    if ((uint32_t)c->x[26] == 0) { goto L_70001f03a8; }
    FP_SETS(5, fromint_s(c, (uint32_t)x27, 32, 1, 0));
    x28 = (uint32_t)((uint32_t)x27 + 0x1ull);
    FP_SETS(2, fromint_s(c, (uint32_t)x28, 32, 1, 0));
    x22 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 80; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 1, 3, 5);
    fp_op_s(c, FOP_MUL, 6, 3, 2);
    fp_op_s(c, FOP_SUB, 1, 1, 4);
    fp_op_s(c, FOP_SUB, 3, 6, 4);
    fp_op_s(c, FOP_MUL, 4, 0, 1);
    { uint64_t ea = sp_ + 0x4cull; c->v[6] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 4, 6, 4);
    { uint64_t ea = sp_ + 0x74ull; ST32(ea, VS32(4)); }
    fp_op_s(c, FOP_MUL, 1, 10, 1);
    { uint64_t ea = sp_ + 0x48ull; c->v[4] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 4, 1);
    { uint64_t ea = sp_ + 0x70ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_MUL, 1, 0, 3);
    fp_op_s(c, FOP_ADD, 1, 6, 1);
    fp_op_s(c, FOP_MUL, 6, 10, 3);
    { uint64_t ea = sp_ + 0x6cull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_SUB, 1, 4, 6);
    { uint64_t ea = sp_ + 88; u128 a = LD32(ea), b = LD32(ea + 4); c->v[4] = a; c->v[3] = b; }
    { uint64_t ea = sp_ + 0x68ull; ST32(ea, VS32(1)); }
    fp_op_s(c, FOP_MUL, 1, 4, 5);
    fp_op_s(c, FOP_MUL, 6, 4, 2);
    fp_op_s(c, FOP_ADD, 1, 3, 1);
    fp_op_s(c, FOP_ADD, 13, 3, 6);
    { uint64_t ea = sp_ + 0x64ull; ST32(ea, VS32(1)); }
L_70001f025c:;
    { uint64_t ea = c->x[21] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)((uint32_t)x22 - 0x1ull);
    c->x[10] = (uint64_t)(((uint64_t)(-(int64_t)((x27 >> 31) & 1)) & 0xffffffff00000000ull) | (x27 & 0xffffffffull));
    c->x[11] = (uint64_t)(((uint64_t)(-(int64_t)((x28 >> 31) & 1)) & 0xffffffff00000000ull) | (x28 & 0xffffffffull));
    FP_SETS(7, fromint_s(c, (uint32_t)x22, 32, 1, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[9], 32, 1, 0));
    fp_op_s(c, FOP_MUL, 6, 9, 7);
    c->x[12] = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)x22);
    x8 = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)c->x[9]);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    c->x[12] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[12] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[12] & 0xffffffffull));
    c->x[13] = (uint64_t)(x8 + c->x[10]);
    c->x[10] = (uint64_t)(c->x[12] + c->x[10]);
    c->x[12] = (uint64_t)(c->x[12] + c->x[11]);
    x8 = (uint64_t)(x8 + c->x[11]);
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 112; u128 a = LD32(ea), b = LD32(ea + 4); c->v[22] = a; c->v[21] = b; }
    { uint64_t ea = c->x[11] + c->x[13]; c->v[2] = LD8(ea); catherine_native_qa_corner(0,ea,(uint32_t)c->v[2]); }
    { uint64_t ea = c->x[11] + c->x[10]; c->v[3] = LD8(ea); catherine_native_qa_corner(1,ea,(uint32_t)c->v[3]); }
    FP_SETS(2, fromint_s(c, VS32(2), 32, 1, 0));
    FP_SETS(3, fromint_s(c, VS32(3), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 16, 8, 7);
    fp_op_s(c, FOP_MUL, 7, 9, 1);
    { uint64_t ea = c->x[11] + c->x[12]; c->v[4] = LD8(ea); catherine_native_qa_corner(2,ea,(uint32_t)c->v[4]); }
    { uint64_t ea = c->x[11] + x8; c->v[5] = LD8(ea); catherine_native_qa_corner(3,ea,(uint32_t)c->v[5]); }
    fp_op_s(c, FOP_MUL, 1, 8, 1);
    fp_op_s(c, FOP_SUB, 6, 6, 19);
    fp_op_s(c, FOP_SUB, 18, 7, 19);
    FP_SETS(4, fromint_s(c, VS32(4), 32, 1, 0));
    fp_op_s(c, FOP_ADD, 17, 12, 1);
    FP_SETS(5, fromint_s(c, VS32(5), 32, 1, 0));
    fp_op_s(c, FOP_MUL, 1, 10, 6);
    fp_op_s(c, FOP_MUL, 6, 0, 6);
    VW(vu64, 1, 15, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 11, VREG(vu64, 19) | VREG(vu64, 19));
    { uint64_t ea = sp_ + 104; u128 a = LD32(ea), b = LD32(ea + 4); c->v[24] = a; c->v[23] = b; }
    fp_op_s(c, FOP_MUL, 19, 14, 4);
    fp_op_s(c, FOP_MUL, 7, 10, 18);
    fp_op_s(c, FOP_MUL, 18, 0, 18);
    fp_op_s(c, FOP_MUL, 0, 14, 3);
    fp_op_s(c, FOP_MUL, 3, 14, 2);
    fp_op_s(c, FOP_ADD, 2, 21, 1);
    fp_op_s(c, FOP_MUL, 20, 14, 5);
    x8 = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 0));
    c->x[0] = (uint32_t)((uint32_t)x25 | (uint32_t)x8);
    c->x[9] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 16, 12, 16);
    c->x[10] = (uint32_t)(toint_s(c, VSF32(19), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 3, 22, 6);
    x8 = (uint32_t)(toint_s(c, VSF32(20), 3, 0, 32, 0));
    fp_op_s(c, FOP_ADD, 4, 23, 1);
    fp_op_s(c, FOP_ADD, 5, 24, 6);
    fp_op_s(c, FOP_ADD, 0, 21, 7);
    fp_op_s(c, FOP_ADD, 1, 22, 18);
    fp_op_s(c, FOP_ADD, 6, 23, 7);
    fp_op_s(c, FOP_ADD, 7, 24, 18);
    { uint64_t ea = sp_ + 0x30ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x64ull; c->v[16] = LD32(ea); }
    c->x[1] = (uint32_t)((uint32_t)x25 | (uint32_t)c->x[9]);
    c->x[2] = (uint32_t)((uint32_t)x25 | (uint32_t)c->x[10]);
    c->x[4] = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST32(ea, VS32(17)); }
    { uint64_t ea = sp_ + 0x38ull; ST32(ea, VS32(13)); }
    { uint64_t ea = sp_ + 0x28ull; ST32(ea, VS32(13)); }
    { uint64_t ea = sp_ + 0x18ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(17)); }
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(16)); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, 0u); }
    c->x[3] = (uint32_t)((uint32_t)x25 | (uint32_t)x8);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[30] = 0x70001f037cull; c->x[8] = x8; c->x[22] = x22; c->x[25] = x25; c->x[27] = x27; c->x[28] = x28; catherine_native_qa_quad(c); f_700007cab0(c); x8 = c->x[8];
    VW(vu64, 1, 19, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 0, VREG(vu64, 15) | VREG(vu64, 15));
    x22 = (uint32_t)((uint32_t)x22 + 0x1ull);
    c->x[23] = (uint32_t)((uint32_t)c->x[23] ^ 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[24], (uint32_t)((uint32_t)x22)));
    if (fc_sub32(&F, CC_NE)) { goto L_70001f025c; }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x28, (uint32_t)((uint32_t)x8)));
    x27 = (uint32_t)(0u | (uint32_t)x28);
    if (fc_sub32(&F, CC_NE)) { goto L_70001f01e4; }
    goto L_70001f03bc;
L_70001f03a8:;
    x28 = (uint32_t)((uint32_t)x27 + 0x1ull);
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x28, (uint32_t)((uint32_t)x8)));
    x27 = (uint32_t)(0u | (uint32_t)x28);
    if (fc_sub32(&F, CC_NE)) { goto L_70001f01e4; }
L_70001f03bc:;
    { uint64_t ea = sp_ + 176; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 160; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 144; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 272; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 256; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 240; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 224; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); x25 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); x28 = (uint64_t)(a); x27 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x120ull);
    c->x[8] = x8; c->x[22] = x22; c->x[25] = x25; c->x[27] = x27; c->x[28] = x28; c->sp = sp_; if(native_qa_tail!=UINT32_MAX)catherine_native_qa_end(native_qa_tail); return;
    c->x[8] = x8; c->x[22] = x22; c->x[25] = x25; c->x[27] = x27; c->x[28] = x28; c->sp = sp_; rt_udf(c, 0x70001f03ecull);
}

void f_70001ef020(Cpu *c) {
    FN_ENTER(0x70001ef020ull);
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, c->x[22]); ST64(ea + 8, x21); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x20 = (uint32_t)(0u | (uint32_t)c->x[2]);
    x21 = (uint32_t)(0u | (uint32_t)c->x[1]);
    if (x0 == 0) { goto L_70001ef04c; }
    x30 = 0x70001ef048ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70002f26c0(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; ST64(ea, 0ull); }
L_70001ef04c:;
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001ef05c; }
    x30 = 0x70001ef058ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70002f26c0(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; ST64(ea, 0ull); }
L_70001ef05c:;
    c->x[22] = (uint32_t)(0u + (uint32_t)x20 * (uint32_t)x21);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 16; ST32(ea, (uint32_t)x21); ST32(ea + 4, (uint32_t)x20); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    x30 = 0x70001ef070ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70002f26b0(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; ST64(ea, x0); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    x30 = 0x70001ef080ull; c->x[0] = x0; c->x[30] = x30; f_70002f26b0(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; ST64(ea, x0); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 48; c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001ef094ull);
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001ef098ull);
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001ef09cull);
}

void f_70001f03f0(Cpu *c) {
    FN_ENTER(0x70001f03f0ull);
    uint64_t x0 = c->x[0];
    { uint64_t ea = x0 + 0x60ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x0 + 0x64ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x0 + 0x68ull; ST32(ea, VS32(2)); }
    { uint64_t ea = x0 + 0x6cull; ST32(ea, VS32(3)); }
    return;
    rt_udf(c, 0x70001f0404ull);
    rt_udf(c, 0x70001f0408ull);
    rt_udf(c, 0x70001f040cull);
}
