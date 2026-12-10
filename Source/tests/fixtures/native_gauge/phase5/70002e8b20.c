void f_70002e8b20(Cpu *c) {
    FN_ENTER(0x70002e8b20ull);
    uint64_t x0 = c->x[0];
    x0 = (uint64_t)(x0 + 0xc0ull);
    c->x[0] = x0; return;
    c->x[0] = x0; rt_udf(c, 0x70002e8b28ull);
    c->x[0] = x0; rt_udf(c, 0x70002e8b2cull);
}
