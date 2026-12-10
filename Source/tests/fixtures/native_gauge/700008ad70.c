void f_700008ad70(Cpu *c) {
    FN_ENTER(0x700008ad70ull);
    uint64_t x0 = c->x[0];
    x0 = (uint64_t)(x0 + 0x30ull);
    c->x[0] = x0; return;
    c->x[0] = x0; rt_udf(c, 0x700008ad78ull);
    c->x[0] = x0; rt_udf(c, 0x700008ad7cull);
}