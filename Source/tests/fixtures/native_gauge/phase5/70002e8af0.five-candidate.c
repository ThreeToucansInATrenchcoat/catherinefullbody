void f_70002e8af0(Cpu *c) {
    FN_ENTER(0x70002e8af0ull);
    uint64_t x0 = c->x[0], x1 = c->x[1];
    { uint64_t ea = x1 + 0x0ull; c->v[0] = LD128(ea); }
    { uint64_t ea = x0 + 0xb0ull; ST128(ea, catherine_native_gauge_rotation_bits(c,x0,c->v[0])); }
    return;
    rt_udf(c, 0x70002e8afcull);
}
