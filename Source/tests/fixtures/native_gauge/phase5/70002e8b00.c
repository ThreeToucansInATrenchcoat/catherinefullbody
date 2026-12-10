void f_70002e8b00(Cpu *c) {
    FN_ENTER(0x70002e8b00ull);
    uint64_t x0 = c->x[0];
    x0 = (uint64_t)(x0 + 0xb0ull);
    c->x[0] = x0; return;
    c->x[0] = x0; rt_udf(c, 0x70002e8b08ull);
    c->x[0] = x0; rt_udf(c, 0x70002e8b0cull);
}
