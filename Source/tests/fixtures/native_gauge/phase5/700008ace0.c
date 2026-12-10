void f_700008ace0(Cpu *c) {
    FN_ENTER(0x700008ace0ull);
    uint64_t x0 = c->x[0], x1 = c->x[1], x19 = c->x[19], x20 = c->x[20], x29 = c->x[29], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x20); ST64(ea + 8, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, c->x[30]); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x20 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x1);
    x1 = (uint64_t)(x1 + 0x10ull);
    c->x[30] = 0x700008ad00ull; c->x[0] = x0; c->x[1] = x1; c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; f_70002e8ad0(c); x0 = c->x[0]; x1 = c->x[1];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); c->x[8] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x20ull; ST64(ea, c->x[8]); }
    { uint64_t ea = x20 + 0x28ull; ST32(ea, (uint32_t)c->x[9]); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 32; x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; return;
    c->x[0] = x0; c->x[1] = x1; c->x[19] = x19; c->x[20] = x20; c->x[29] = x29; c->sp = sp_; rt_udf(c, 0x700008ad1cull);
}