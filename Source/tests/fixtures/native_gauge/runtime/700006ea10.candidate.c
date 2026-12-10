void f_700006ea10(Cpu *c) {
    FN_ENTER(0x700006ea10ull);
    catherine_native_gauge_reset();
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x30ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc00ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x80ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x650ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = x0 + 0x70ull; ST64(ea, x9); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x90ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0xd0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0xb0ull; ST64(ea, x9); }
    { uint64_t ea = x0 + 0x130ull; ST64(ea, x9); }
    x8 = (uint64_t)(x8 + 0x10ull);
    c->x[20] = (uint64_t)(x0 + 0x168ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0xf8ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x110ull; ST64(ea, x8); }
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700006ea80ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009da10(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x8ull);
    { uint64_t ea = x19 + 0x8ull; ST64(ea, x8); }
    x8 = (uint64_t)(0ull | 0x8000000080ull);
    { uint64_t ea = x19 + 0x10ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 88; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + 76; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x80ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 132; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0xc0ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0xc8ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0xf0ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 344; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + 160; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x19 + 224; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    x30 = 0x700006eabcull; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x700006eac4ull; c->x[30] = x30; f_700009ac00(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    FP_SETS(0, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xa20ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(sp_ + 0x0ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    c->v[1] = 0x3f800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    c->x[1] = (uint64_t)(0x70009f5000ull);
    c->x[1] = (uint64_t)(c->x[1] + 0x2b8ull);
    c->x[5] = (uint64_t)(0x700006e000ull);
    c->x[5] = (uint64_t)(c->x[5] + 0xb60ull);
    c->x[2] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | 0ull);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    c->x[6] = (uint64_t)(0ull | 0ull);
    c->x[7] = (uint64_t)(0ull | x19);
    { uint64_t ea = x19 + 0x14ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x18ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x1cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x178ull; ST8(ea, 0u); }
    x30 = 0x700006eb1cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009eb30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x170ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700006eb2c; }
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700006eb2cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009de70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006eb2c:;
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x170ull; ST64(ea, x8); }
    if (x8 == 0) { goto L_700006eb40; }
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x700006eb40ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009ddf0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700006eb40:;
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x700006eb48ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x30ull);
    c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700006eb58ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700006eb5cull);
}
