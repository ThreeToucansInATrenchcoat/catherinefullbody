void f_7000271050(Cpu *c) {
    FN_ENTER(0x7000271050ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000271064ull; c->x[0] = x0; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_7000272ba0(c); x0 = c->x[0]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000271090; }
    x30 = 0x7000271070ull; c->x[30] = x30; f_7000272d50(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700027107cull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_7000272ba0(c); x0 = c->x[0]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, (uint32_t)((uint32_t)x0)));
    x0 = (uint32_t)((fc_sub32(&F, CC_LT)) ? 0u : (uint32_t)(0u + 1));
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_7000271090:;
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000272ba0(Cpu *c) {
    FN_ENTER(0x7000272ba0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11];
    x8 = (uint64_t)(0x7003195000ull);
    { uint64_t ea = x8 + 0xc88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1cull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x10 = (uint32_t)(0u | (uint32_t)~(uint32_t)x0);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x10);
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((x9 >> 31) & 1)) & 0xffffffff00000000ull) | (x9 & 0xffffffffull));
    x10 = (uint64_t)(x8 + x9);
    { uint64_t ea = x10 + 0x20ull; uint64_t v = (uint64_t)(int64_t)(int8_t)LD8(ea); x10 = (uint32_t)(v); }
    (void)(fsub32(&F, (uint32_t)x10, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000272be8; }
    x11 = (uint64_t)(0x70007f1000ull);
    x11 = (uint64_t)(x11 + 0x390ull);
    { uint64_t ea = x11 + (x10 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x10 = (uint64_t)(v); }
    x10 = (uint64_t)(x10 + x11);
    switch (x10) { case 0x7000272bdcull: goto L_7000272bdc; case 0x7000272bf0ull: goto L_7000272bf0; case 0x7000272c00ull: goto L_7000272c00; case 0x7000272c1cull: goto L_7000272c1c; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->pc = x10; __attribute__((musttail)) return rt_dispatch(c);
L_7000272bdc:;
    x8 = (uint64_t)(x8 + (x9 << 3));
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; return;
L_7000272be8:;
    x0 = (uint32_t)(0u | 0u);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; return;
L_7000272bf0:;
    x8 = (uint64_t)(x8 + (x9 << 3));
    { uint64_t ea = x8 + 0x50ull; c->v[0] = LD32(ea); }
    x0 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; return;
L_7000272c00:;
    x8 = (uint64_t)(x8 + (x9 << 3));
    x9 = (uint64_t)(0x7003195000ull);
    x9 = (uint64_t)(x9 + 0xc60ull);
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x9 + (x8 << 2));
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; return;
L_7000272c1c:;
    x8 = (uint64_t)(x8 + (x9 << 3));
    x9 = (uint64_t)(0x7003195000ull);
    x9 = (uint64_t)(x9 + 0xc60ull);
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x9 + (x8 << 2));
    { uint64_t ea = x8 + 0x430ull; c->v[0] = LD32(ea); }
    x0 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; rt_udf(c, 0x7000272c3cull);
}

void f_7000272d50(Cpu *c) {
    FN_ENTER(0x7000272d50ull);
    uint64_t x0 = c->x[0], x8 = c->x[8];
    x8 = (uint64_t)(0x7003195000ull);
    { uint64_t ea = x8 + 0xc88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x214ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; return;
}

void f_7000273080(Cpu *c) {
    FN_ENTER(0x7000273080ull);
    uint64_t x0 = c->x[0], x8 = c->x[8];
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x0 + 0x18ull; ST32(ea, (uint32_t)x8); }
    x0 = (uint32_t)(0u | 0x1ull);
    c->x[0] = x0; c->x[8] = x8; return;
    c->x[0] = x0; c->x[8] = x8; rt_udf(c, 0x7000273094ull);
    c->x[0] = x0; c->x[8] = x8; rt_udf(c, 0x7000273098ull);
    c->x[0] = x0; c->x[8] = x8; rt_udf(c, 0x700027309cull);
}

void f_7000273430(Cpu *c) {
    FN_ENTER(0x7000273430ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); sp_ = ea; }
    c->x[29] = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = x0 + 24; uint64_t a = (int64_t)(int32_t)LD32(ea), b = (int64_t)(int32_t)LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x9 = (uint64_t)(x0 + x9);
    x10 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = x9 + 0x20ull; ST8(ea, (uint32_t)x10); }
    { uint64_t ea = x0 + 0x1cull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint64_t)(x0 + (x9 << 3));
    { uint64_t ea = x9 + 0x50ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 24; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x0 + 0x1f0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    x8 = (uint64_t)(x10 + (x8 << 2));
    { uint64_t ea = x0 + 0x1cull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x0 + 0x1e0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x2ull; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x9 + (x8 << 5));
    { uint64_t ea = x8 + 0x18ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x18ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(x10 + (x8 << 2));
    { uint64_t ea = x8 + 0x2ull; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x9 + (x8 << 5));
    x0 = (uint64_t)(0x7000753000ull);
    x0 = (uint64_t)(x0 + 0x568ull);
    x30 = 0x7000273498ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[30] = x30; c->sp = sp_; f_7000272910(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    x30 = 0x700027349cull; c->x[30] = x30; f_7000272540(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[0] = x0; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002734a8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002734acull);
}

void f_7000273330(Cpu *c) {
    FN_ENTER(0x7000273330ull);
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x19 = c->x[19], x29 = c->x[29], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, c->x[30]); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x19 = (uint64_t)(0ull | c->x[0]);
    c->x[30] = 0x7000273344ull; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; f_70002725d0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    { uint64_t ea = x19 + 0x1cull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000273384; }
    x8 = (uint64_t)(x8 - 0x1ull);
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
    x9 = (uint64_t)(x19 + x8);
    { uint64_t ea = x9 + 0x20ull; uint64_t v = (uint64_t)(int64_t)(int8_t)LD8(ea); x9 = (uint32_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000273394; }
    x10 = (uint64_t)(0x70007f1000ull);
    x10 = (uint64_t)(x10 + 0x3dcull);
    { uint64_t ea = x10 + (x9 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + x10);
    switch (x9) { case 0x7000273378ull: goto L_7000273378; case 0x700027339cull: goto L_700027339c; case 0x70002733a8ull: goto L_70002733a8; case 0x70002733c4ull: goto L_70002733c4; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->pc = x9; __attribute__((musttail)) return rt_dispatch(c);
L_7000273378:;
    x8 = (uint64_t)(x19 + (x8 << 3));
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_70002733e0;
L_7000273384:;
    c->x[0] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; return;
L_7000273394:;
    x8 = (uint32_t)(0u | 0u);
    goto L_70002733e0;
L_700027339c:;
    x8 = (uint64_t)(x19 + (x8 << 3));
    { uint64_t ea = x8 + 0x50ull; c->v[0] = LD32(ea); }
    goto L_70002733dc;
L_70002733a8:;
    x8 = (uint64_t)(x19 + (x8 << 3));
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7003195000ull);
    x9 = (uint64_t)(x9 + 0xc60ull);
    x8 = (uint64_t)(x9 + (x8 << 2));
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_70002733e0;
L_70002733c4:;
    x8 = (uint64_t)(x19 + (x8 << 3));
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7003195000ull);
    x9 = (uint64_t)(x9 + 0xc60ull);
    x8 = (uint64_t)(x9 + (x8 << 2));
    { uint64_t ea = x8 + 0x430ull; c->v[0] = LD32(ea); }
L_70002733dc:;
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
L_70002733e0:;
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    c->x[0] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x18ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; return;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x70002733f8ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x70002733fcull);
}

void f_7000273bc0(Cpu *c) {
    FN_ENTER(0x7000273bc0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10];
    { uint64_t ea = x0 + 24; uint64_t a = (int64_t)(int32_t)LD32(ea), b = (int64_t)(int32_t)LD32(ea + 4); x9 = (uint64_t)(a); x10 = (uint64_t)(b); }
    { uint64_t ea = x0 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + (x9 << 2));
    x9 = (uint64_t)(x0 + x10);
    { uint64_t ea = x8 + 0x2ull; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x20ull; ST8(ea, 0u); }
    { uint64_t ea = x0 + 0x1cull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint64_t)(x0 + (x9 << 3));
    { uint64_t ea = x9 + 0x50ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 24; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x0 + 24; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x9); }
    x0 = (uint32_t)(0u | 0x1ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; rt_udf(c, 0x7000273bfcull);
}
