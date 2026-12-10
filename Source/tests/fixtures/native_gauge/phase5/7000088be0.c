void f_7000088be0(Cpu *c) {
    catherine_p1_facing_begin(c->x[0],c->x[1]);
    catherine_c04_facing_begin(c->x[0],c->x[1]);
    FN_ENTER(0x7000088be0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x29 = c->x[29], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x20); ST64(ea + 8, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, c->x[30]); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x20 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(x0 + 0x4a0ull);
    x19 = (uint64_t)(0ull | c->x[1]);
    c->x[30] = 0x7000088bfcull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; f_700008ad30(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x5f8ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x5f0ull; ST64(ea, x8); }
    catherine_p1_facing_published(x20);
    catherine_c04_facing_published(x20);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 32; x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x7000088c18ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x7000088c1cull);
}
