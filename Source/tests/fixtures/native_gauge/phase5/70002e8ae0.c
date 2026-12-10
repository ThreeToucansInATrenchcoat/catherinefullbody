void f_70002e8ae0(Cpu *c) {
    FN_ENTER(0x70002e8ae0ull);
    uint64_t x0 = c->x[0];
    x0 = (uint64_t)(x0 + 0xa0ull);
    c->x[0] = x0; return;
    c->x[0] = x0; rt_udf(c, 0x70002e8ae8ull);
    c->x[0] = x0; rt_udf(c, 0x70002e8aecull);
}
