void f_700009dfc0(Cpu *c) {
    FN_ENTER(0x700009dfc0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x10 = c->x[10], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x40ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    { uint64_t ea = x0 + 0x48ull; uint64_t v = LD64(ea); c->x[9] = (uint64_t)(v); }
    { uint64_t ea = c->x[9] + 0x150ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700009e074; }
    { uint64_t ea = c->x[9] + 0x120ull; uint64_t v = LD8(ea); x10 = (uint64_t)(v); }
    if (((x10 >> 0) & 1) != 0) { goto L_700009e074; }
    c->x[22] = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = c->x[22] + 0x6b0ull; ST64(ea, c->x[9]); }
    x10 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x10 + 0x58ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    x20 = (uint64_t)(x10 + 0x10ull);
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0; ST64(ea, x20); ST64(ea + 8, c->x[9]); }
    c->pc = x8; x30 = 0x700009e008ull; c->x[0] = x0; c->x[8] = x8; c->x[10] = x10; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x20); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    c->x[19] = (uint64_t)(0ull | x0);
    if (x20 == 0) { goto L_700009e06c; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700009e028ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x30 = c->x[30];
    if (x0 == 0) { goto L_700009e044; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xfc8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_700009e034:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700009e048; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_700009e034; }
L_700009e044:;
    x20 = (uint64_t)(0ull | 0ull);
L_700009e048:;
    c->x[21] = (uint64_t)(x20 + 0x128ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x700009e054ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700032ac10(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x30 = c->x[30];
    x0 = (uint64_t)(x20 + 0x130ull);
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700009e064ull; c->x[0] = x0; c->x[30] = x30; f_700029b150(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x700009e06cull; c->x[0] = x0; c->x[30] = x30; f_700032ac20(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x30 = c->x[30];
L_700009e06c:;
    { uint64_t ea = c->x[22] + 0x6b0ull; ST64(ea, 0ull); }
    goto L_700009e078;
L_700009e074:;
    c->x[19] = (uint64_t)(0ull | 0ull);
L_700009e078:;
    x0 = (uint64_t)(0ull | c->x[19]);
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x40ull);
    c->x[0] = x0; c->x[8] = x8; c->x[10] = x10; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
}
