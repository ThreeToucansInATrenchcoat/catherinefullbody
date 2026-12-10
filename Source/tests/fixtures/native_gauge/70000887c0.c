void f_70000887c0(Cpu *c) {
    const uint64_t qa_model_caller=c->x[30];
    catherine_c02_movement_begin(c->x[0],c->x[1],c->x[30],c->x[2]);
    FN_ENTER(0x70000887c0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x29 = c->x[29], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x80ull);
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 112; ST64(ea, x29); ST64(ea + 8, c->x[30]); }
    x29 = (uint64_t)(sp_ + 0x70ull);
    { uint64_t ea = c->x[1] + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[1] + 0x18ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x5d0ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x5d8ull; ST32(ea, (uint32_t)x9); }
    catherine_c02_movement_published(x0);
    catherine_qa_native_model_observe(x0,qa_model_caller);
    if (((c->x[2] >> 0) & 1) == 0) { goto L_70000889b8; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x650ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x29 - 0x30ull);
    c->x[2] = (uint64_t)(sp_ + 0x20ull);
    x0 = (uint64_t)(0ull | x19);
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x5d0ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x29 - 48; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[0]); }
    c->v[0] = 0u;
    c->x[3] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    c->x[30] = 0x700008882cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; f_70000884f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_700008899c; }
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
    { uint64_t ea = x29 - 32; c->v[3] = LD128(ea); }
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
    { uint64_t ea = x29 - 32; ST128(ea, c->v[0]); }
    SV_FOP_S(FOP_ADD, 1, 0, VREG(vf32, 6), VREG(vf32, 0), (vf32){});
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, VS64(0)); }
    { uint64_t ea = x8; sl_sts(c, 2, 1, 2, 0, ea); }
L_700008899c:;
    x0 = (uint64_t)(x19 + 0x4a0ull);
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[30] = 0x70000889a8ull; c->x[0] = x0; c->x[8] = x8; f_700008ace0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    sp_ = (uint64_t)(sp_ + 0x80ull);
    c->x[19] = x19; c->x[29] = x29; c->sp = sp_; return;
L_70000889b8:;
    { uint64_t ea = x19 + 0x5b8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x400000ull);
    { uint64_t ea = x19 + 0x5b8ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    sp_ = (uint64_t)(sp_ + 0x80ull);
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x70000889d4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x70000889d8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x70000889dcull);
}