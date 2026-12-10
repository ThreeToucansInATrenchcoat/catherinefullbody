void f_700008a870(Cpu *c) {
    FN_ENTER(0x700008a870ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    c->x[10] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x80ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x650ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    x8 = (uint32_t)(0u | 0x100ull);
    { uint64_t ea = x0 + 0x70ull; ST16(ea, (uint32_t)x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    x9 = (uint64_t)(c->x[10] + 0x10ull);
    { uint64_t ea = x0 + 0x72ull; ST8(ea, 0u); }
    { uint64_t ea = x0 + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x30ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0xd88ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x50ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = x0 + 0; ST64(ea, x8); ST64(ea + 8, c->x[1]); }
    if (c->x[1] == 0) { goto L_700008a900; }
    x0 = (uint64_t)(0ull | c->x[1]);
    x30 = 0x700008a8ccull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002e8ae0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x20ull; ST128(ea, c->v[0]); }
    x30 = 0x700008a8dcull; c->x[0] = x0; c->x[30] = x30; f_70002e8b00(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x40ull; ST128(ea, c->v[0]); }
    x30 = 0x700008a8ecull; c->x[0] = x0; c->x[30] = x30; f_70002e8b20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x19 + 0x60ull; ST128(ea, c->v[0]); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
L_700008a900:;
    x8 = (uint64_t)(0ull | 0x3f80000000000000ull);
    { uint64_t ea = x19 + 64; ST64(ea, 0ull); ST64(ea + 8, x8); }
    x8 = (uint64_t)(0ull | 0x3f8000003f800000ull);
    { uint64_t ea = x19 + 0x60ull; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x20ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x28ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x68ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008a92cull);
}
