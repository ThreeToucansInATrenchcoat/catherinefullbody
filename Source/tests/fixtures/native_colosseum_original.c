/* Frozen authored Colosseum producers and initializers before native presentation hooks. */
void f_7000203e00(Cpu *c) {
    FN_ENTER(0x7000203e00ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, c->x[23]); }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    x19 = (uint64_t)(0ull | x0);
    c->x[22] = (uint64_t)(0ull | 0ull);
    x20 = (uint32_t)(0u | 0u);
    x21 = (uint64_t)(x0 + 0x88ull);
L_7000203e30:;
    c->x[23] = (uint64_t)(x19 + c->x[22]);
    x0 = (uint64_t)(c->x[23] + 0xb8ull);
    x30 = 0x7000203e3cull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0xf0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x21);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000203e58ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[23] + 0x128ull);
    x30 = 0x7000203e60ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x160ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000203e7cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[23] + 0x198ull);
    x30 = 0x7000203e84ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x1d0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000203ea0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[23] + 0x208ull);
    x30 = 0x7000203ea8ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x240ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000203ec4ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[22] = (uint64_t)(c->x[22] + 0x1c0ull);
    x20 = (uint32_t)((uint32_t)x20 + 0x1ull);
    (void)(fsub64(&F, c->x[22], 0xe00ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000203e30; }
    x20 = (uint64_t)(0ull | 0ull);
    x21 = (uint64_t)(x19 + 0xa0ull);
    x19 = (uint64_t)(x19 + 0xeb8ull);
L_7000203ee0:;
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000203ee8ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[8] = (uint64_t)(x19 - 0xdc8ull);
    { uint64_t ea = c->x[8] + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000203f08ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x70ull);
    x30 = 0x7000203f10ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[8] = (uint64_t)(x19 - 0xd58ull);
    { uint64_t ea = c->x[8] + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000203f30ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0xe0ull);
    x30 = 0x7000203f38ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[8] = (uint64_t)(x19 - 0xce8ull);
    { uint64_t ea = c->x[8] + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000203f58ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x150ull);
    x30 = 0x7000203f60ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[8] = (uint64_t)(x19 - 0xc78ull);
    { uint64_t ea = c->x[8] + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    c->x[2] = (uint32_t)(0u | 0x3ull);
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000203f80ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x20 = (uint64_t)(x20 + 0x1ull);
    x19 = (uint64_t)(x19 + 0x1c0ull);
    (void)(fsub64(&F, x20, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000203ee0; }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 64; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000203facull);
}

void f_7000204000(Cpu *c) {
    FN_ENTER(0x7000204000ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x20 = c->x[20], x21 = c->x[21], x23 = c->x[23], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x23); }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    c->x[19] = (uint64_t)(0ull | x0);
    c->x[22] = (uint64_t)(0ull | 0ull);
    x20 = (uint32_t)(0u | 0u);
    x21 = (uint64_t)(x0 + 0x88ull);
L_7000204030:;
    x23 = (uint64_t)(c->x[19] + c->x[22]);
    x0 = (uint64_t)(x23 + 0xa0ull);
    x30 = 0x700020403cull; c->x[0] = x0; c->x[20] = x20; c->x[21] = x21; c->x[23] = x23; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0xd8ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x21);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204058ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x23 + 0x110ull);
    x30 = 0x7000204060ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0x148ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x700020407cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x23 + 0x180ull);
    x30 = 0x7000204084ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0x1b8ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70002040a0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x23 + 0x1f0ull);
    x30 = 0x70002040a8ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0x228ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70002040c4ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[22] = (uint64_t)(c->x[22] + 0x1c0ull);
    x20 = (uint32_t)((uint32_t)x20 + 0x1ull);
    (void)(fsub64(&F, c->x[22], 0xe00ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000204030; }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x23 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 64; }
    c->x[0] = x0; c->x[20] = x20; c->x[21] = x21; c->x[23] = x23; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000204140(Cpu *c) {
    FN_ENTER(0x7000204140ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x20 = c->x[20], x21 = c->x[21], x23 = c->x[23], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x23); }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    c->x[19] = (uint64_t)(0ull | x0);
    c->x[22] = (uint64_t)(0ull | 0ull);
    x20 = (uint32_t)(0u | 0u);
    x21 = (uint64_t)(x0 + 0x88ull);
L_7000204170:;
    x23 = (uint64_t)(c->x[19] + c->x[22]);
    x0 = (uint64_t)(x23 + 0xa0ull);
    x30 = 0x700020417cull; c->x[0] = x0; c->x[20] = x20; c->x[21] = x21; c->x[23] = x23; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0xd8ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x21);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204198ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x23 + 0x110ull);
    x30 = 0x70002041a0ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0x148ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70002041bcull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x23 + 0x180ull);
    x30 = 0x70002041c4ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0x1b8ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x70002041e0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x23 + 0x1f0ull);
    x30 = 0x70002041e8ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x23 + 0x228ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x21);
    c->x[1] = (uint32_t)(0u | (uint32_t)x20);
    x30 = 0x7000204204ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    c->x[22] = (uint64_t)(c->x[22] + 0x1c0ull);
    x20 = (uint32_t)((uint32_t)x20 + 0x1ull);
    (void)(fsub64(&F, c->x[22], 0xe00ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000204170; }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x23 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 64; }
    c->x[0] = x0; c->x[20] = x20; c->x[21] = x21; c->x[23] = x23; c->x[30] = x30; c->sp = sp_; return;
}

void f_700020a150(Cpu *c) {
    FN_ENTER(0x700020a150ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    x19 = (uint64_t)(0ull | 0ull);
    x20 = (uint64_t)(x0 + 0x70ull);
    x21 = (uint64_t)(x0 + 0x130ull);
L_700020a178:;
    x0 = (uint64_t)(x21 - 0xa8ull);
    x30 = 0x700020a180ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 - 112; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x20);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700020a19cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 - 0x38ull);
    x30 = 0x700020a1a4ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a1c0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0x38ull);
    x30 = 0x700020a1c8ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a1e4ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0xa8ull);
    x30 = 0x700020a1ecull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a208ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x1c0ull);
    (void)(fsub64(&F, x19, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_700020a178; }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
}

void f_700020a230(Cpu *c) {
    FN_ENTER(0x700020a230ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    x19 = (uint64_t)(0ull | 0ull);
    x20 = (uint64_t)(x0 + 0x70ull);
    x21 = (uint64_t)(x0 + 0x130ull);
L_700020a258:;
    x0 = (uint64_t)(x21 - 0xa8ull);
    x30 = 0x700020a260ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 - 112; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x20);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700020a27cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 - 0x38ull);
    x30 = 0x700020a284ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a2a0ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0x38ull);
    x30 = 0x700020a2a8ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a2c4ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0xa8ull);
    x30 = 0x700020a2ccull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a2e8ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x1c0ull);
    (void)(fsub64(&F, x19, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_700020a258; }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
}

void f_700020a310(Cpu *c) {
    FN_ENTER(0x700020a310ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    x19 = (uint64_t)(0ull | 0ull);
    x20 = (uint64_t)(x0 + 0x70ull);
    x21 = (uint64_t)(x0 + 0x130ull);
L_700020a338:;
    x0 = (uint64_t)(x21 - 0xa8ull);
    x30 = 0x700020a340ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 - 112; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x20);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700020a35cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 - 0x38ull);
    x30 = 0x700020a364ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a380ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0x38ull);
    x30 = 0x700020a388ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a3a4ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0xa8ull);
    x30 = 0x700020a3acull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a3c8ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x1c0ull);
    (void)(fsub64(&F, x19, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_700020a338; }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
}

void f_700020a3f0(Cpu *c) {
    FN_ENTER(0x700020a3f0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    x19 = (uint64_t)(0ull | 0ull);
    x20 = (uint64_t)(x0 + 0x70ull);
    x21 = (uint64_t)(x0 + 0x130ull);
L_700020a418:;
    x0 = (uint64_t)(x21 - 0xa8ull);
    x30 = 0x700020a420ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 - 112; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x20);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700020a43cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 - 0x38ull);
    x30 = 0x700020a444ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a460ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0x38ull);
    x30 = 0x700020a468ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a484ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0xa8ull);
    x30 = 0x700020a48cull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a4a8ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x1c0ull);
    (void)(fsub64(&F, x19, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_700020a418; }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
}

void f_700020a4d0(Cpu *c) {
    FN_ENTER(0x700020a4d0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, VS64(8)); sp_ = ea; }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = (uint64_t)(0x700071a000ull);
    { uint64_t ea = c->x[8] + 0x190ull; c->v[8] = LD32(ea); }
    x19 = (uint64_t)(0ull | 0ull);
    x20 = (uint64_t)(x0 + 0x70ull);
    x21 = (uint64_t)(x0 + 0x130ull);
L_700020a4f8:;
    x0 = (uint64_t)(x21 - 0xa8ull);
    x30 = 0x700020a500ull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 - 112; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    x0 = (uint64_t)(0ull | x20);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700020a51cull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 - 0x38ull);
    x30 = 0x700020a524ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a540ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0x38ull);
    x30 = 0x700020a548ull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0x70ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a564ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint64_t)(x21 + 0xa8ull);
    x30 = 0x700020a56cull; c->x[0] = x0; c->x[30] = x30; f_70001f0410(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x21 + 0xe0ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 8);
    c->x[2] = (uint32_t)(0u | 0x3ull);
    c->x[3] = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    x30 = 0x700020a588ull; c->x[0] = x0; c->x[30] = x30; f_70001ef0e0(c); x0 = c->x[0]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x1c0ull);
    (void)(fsub64(&F, x19, 0x10ull));
    if (fc_sub64(&F, CC_NE)) { goto L_700020a4f8; }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; c->v[8] = LD64(ea); sp_ = sp_ + 48; }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000201c40(Cpu *c) {
    FN_ENTER(0x7000201c40ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    c->v[0] = 0x3f800000ull;
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(x0 + 0x78ull);
    x30 = 0x7000201c64ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xb8ull);
    { uint64_t ea = x19 + 0x28ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x6cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x10ull; ST32(ea, 0u); }
    x30 = 0x7000201ca4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x128ull);
    x30 = 0x7000201cbcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x198ull);
    x30 = 0x7000201cd4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x208ull);
    x30 = 0x7000201cecull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x278ull);
    x30 = 0x7000201d04ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x2e8ull);
    x30 = 0x7000201d1cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x358ull);
    x30 = 0x7000201d34ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x3c8ull);
    x30 = 0x7000201d4cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x438ull);
    x30 = 0x7000201d64ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x4a8ull);
    x30 = 0x7000201d7cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x518ull);
    x30 = 0x7000201d94ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x588ull);
    x30 = 0x7000201dacull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x5f8ull);
    x30 = 0x7000201dc4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x668ull);
    x30 = 0x7000201ddcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x6d8ull);
    x30 = 0x7000201df4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x748ull);
    x30 = 0x7000201e0cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x7b8ull);
    x30 = 0x7000201e24ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x828ull);
    x30 = 0x7000201e3cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x898ull);
    x30 = 0x7000201e54ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x908ull);
    x30 = 0x7000201e6cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x978ull);
    x30 = 0x7000201e84ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x9e8ull);
    x30 = 0x7000201e9cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xa58ull);
    x30 = 0x7000201eb4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xac8ull);
    x30 = 0x7000201eccull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xb38ull);
    x30 = 0x7000201ee4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xba8ull);
    x30 = 0x7000201efcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xc18ull);
    x30 = 0x7000201f14ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xc88ull);
    x30 = 0x7000201f2cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xcf8ull);
    x30 = 0x7000201f44ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xd68ull);
    x30 = 0x7000201f5cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xdd8ull);
    x30 = 0x7000201f74ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xe48ull);
    x30 = 0x7000201f8cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0xeb8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_7000201f94:;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000201facull; c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x70ull);
    x30 = 0x7000201fc4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xe0ull);
    x30 = 0x7000201fdcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x150ull);
    x30 = 0x7000201ff4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000201f94; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000202014ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000202018ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700020201cull);
}

void f_7000202020(Cpu *c) {
    FN_ENTER(0x7000202020ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint64_t)(0x8000ull);
    x8 = (uint64_t)((x8 & 0xffffffff0000ffffull) | 0x43ba0000ull);
    x8 = (uint64_t)((x8 & 0xffffffffffffull) | 0x4352000000000000ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0xea8ull; ST64(ea, 0ull); }
    { uint64_t ea = x0 + 0x6cull; ST32(ea, 0u); }
    { uint64_t ea = x0 + 0x28ull; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x50ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xe04ull; c->v[0] = LD32(ea); }
    x0 = (uint64_t)(x0 + 0x78ull);
    x30 = 0x7000202068ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xa0ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, 0u); }
    x30 = 0x70002020a0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x110ull);
    x30 = 0x70002020b8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x180ull);
    x30 = 0x70002020d0ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x1f0ull);
    x30 = 0x70002020e8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x260ull);
    x30 = 0x7000202100ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x2d0ull);
    x30 = 0x7000202118ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x340ull);
    x30 = 0x7000202130ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x3b0ull);
    x30 = 0x7000202148ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x420ull);
    x30 = 0x7000202160ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x490ull);
    x30 = 0x7000202178ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x500ull);
    x30 = 0x7000202190ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x570ull);
    x30 = 0x70002021a8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x5e0ull);
    x30 = 0x70002021c0ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x650ull);
    x30 = 0x70002021d8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x6c0ull);
    x30 = 0x70002021f0ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x730ull);
    x30 = 0x7000202208ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x7a0ull);
    x30 = 0x7000202220ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x810ull);
    x30 = 0x7000202238ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x880ull);
    x30 = 0x7000202250ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x8f0ull);
    x30 = 0x7000202268ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x960ull);
    x30 = 0x7000202280ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x9d0ull);
    x30 = 0x7000202298ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xa40ull);
    x30 = 0x70002022b0ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xab0ull);
    x30 = 0x70002022c8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xb20ull);
    x30 = 0x70002022e0ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xb90ull);
    x30 = 0x70002022f8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xc00ull);
    x30 = 0x7000202310ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xc70ull);
    x30 = 0x7000202328ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xce0ull);
    x30 = 0x7000202340ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xd50ull);
    x30 = 0x7000202358ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xdc0ull);
    x30 = 0x7000202370ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0xe30ull);
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70001f03f0(c);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000202398ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700020239cull);
}

void f_70002023a0(Cpu *c) {
    FN_ENTER(0x70002023a0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x22 = c->x[22], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 96; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 48; ST64(ea, x22); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x50ull);
    c->x[20] = (uint64_t)(0xcccd00000000ull);
    x8 = (uint64_t)(x0 + 0xee4ull);
    c->x[21] = (uint32_t)(0x3333ull);
    c->x[21] = (uint32_t)((c->x[21] & 0xffffffff0000ffffull) | 0x3f330000ull);
    c->x[20] = (uint64_t)((c->x[20] & 0xffffffffffffull) | 0x3e4c000000000000ull);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[20]); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0xeecull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x70002023e0ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x1f8ull; c->v[12] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x2e4ull; c->v[13] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    c->v[9] = 0xbf800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    c->v[11] = 0x40a00000ull;
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0xeb0ull; ST32(ea, VS32(0)); }
    x30 = 0x7000202434ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[9] = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[9], 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    x22 = (uint64_t)(0ull | 0x3333333333333333ull);
    x8 = (uint32_t)(0xc3480000ull);
    x22 = (uint64_t)((x22 & 0xffffffff0000ffffull) | 0x3fb30000ull);
    { uint64_t ea = x19 + 0xf00ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(x19 + 0xedcull);
    x22 = (uint64_t)((x22 & 0xffffffffffffull) | 0x3fb3000000000000ull);
    { uint64_t ea = x19 + 0xeb4ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, x22); }
    x8 = (uint64_t)(x19 + 0xf4cull);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[20]); }
    { uint64_t ea = x19 + 0xf54ull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000202488ull; c->x[8] = x8; c->x[22] = x22; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0xf18ull; ST32(ea, VS32(0)); }
    x30 = 0x70002024b4ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(0xc22a0000ull);
    { uint64_t ea = x19 + 0xf68ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(x19 + 0xf44ull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    { uint64_t ea = x19 + 0xf1cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, x22); }
    x8 = (uint64_t)(x19 + 0xfb4ull);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[20]); }
    { uint64_t ea = x19 + 0xfbcull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x70002024fcull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0xf80ull; ST32(ea, VS32(0)); }
    x30 = 0x7000202528ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    x0 = (uint64_t)(x19 + 0x78ull);
    c->x[9] = (uint32_t)(0x42200000ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(x19 + 0xfacull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    { uint64_t ea = x19 + 0xfd0ull; ST32(ea, (uint32_t)c->x[9]); }
    c->x[9] = (uint64_t)(0ull | 0x3f8000003f800000ull);
    { uint64_t ea = x19 + 0xf84ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, c->x[9]); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x58ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x50ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xe04ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0xfe8ull; ST64(ea, 0ull); }
    x30 = 0x7000202584ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xa0ull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, 0u); }
    x30 = 0x70002025bcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x110ull);
    x30 = 0x70002025d4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x180ull);
    x30 = 0x70002025ecull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x1f0ull);
    x30 = 0x7000202604ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x260ull);
    x30 = 0x700020261cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x2d0ull);
    x30 = 0x7000202634ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x340ull);
    x30 = 0x700020264cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x3b0ull);
    x30 = 0x7000202664ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x420ull);
    x30 = 0x700020267cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x490ull);
    x30 = 0x7000202694ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x500ull);
    x30 = 0x70002026acull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x570ull);
    x30 = 0x70002026c4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x5e0ull);
    x30 = 0x70002026dcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x650ull);
    x30 = 0x70002026f4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x6c0ull);
    x30 = 0x700020270cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x730ull);
    x30 = 0x7000202724ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x7a0ull);
    x30 = 0x700020273cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x810ull);
    x30 = 0x7000202754ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x880ull);
    x30 = 0x700020276cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x8f0ull);
    x30 = 0x7000202784ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x960ull);
    x30 = 0x700020279cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0x9d0ull);
    x30 = 0x70002027b4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xa40ull);
    x30 = 0x70002027ccull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xab0ull);
    x30 = 0x70002027e4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xb20ull);
    x30 = 0x70002027fcull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xb90ull);
    x30 = 0x7000202814ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xc00ull);
    x30 = 0x700020282cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xc70ull);
    x30 = 0x7000202844ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xce0ull);
    x30 = 0x700020285cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xd50ull);
    x30 = 0x7000202874ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 + 0xdc0ull);
    x30 = 0x700020288cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    x0 = (uint64_t)(x19 + 0xe30ull);
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; sp_ = ea + 96; }
    c->x[0] = x0; c->x[19] = x19; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70001f03f0(c);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[22] = x22; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002028bcull);
}

void f_7000205920(Cpu *c) {
    FN_ENTER(0x7000205920ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x21 = c->x[21], sp_ = c->sp;
    { uint64_t ea = sp_ - 144; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, c->x[25]); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 112; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x80ull);
    x8 = (uint32_t)(0x1cecull);
    x21 = (uint64_t)(x0 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc14ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x1f8ull; c->v[11] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x5dcull; c->v[12] = LD32(ea); }
    c->v[0] = 0u;
    c->v[13] = 0xbf800000ull;
    c->v[14] = 0x41200000ull;
    c->v[15] = 0x3fc00000ull;
    x19 = (uint64_t)(0ull | x0);
    x20 = (uint64_t)(0ull | 0ull);
    c->x[22] = (uint32_t)(0xaaabull);
    c->x[22] = (uint32_t)((c->x[22] & 0xffffffff0000ffffull) | 0xaaaa0000ull);
    c->x[23] = (uint64_t)(0x70007cc000ull);
    c->x[23] = (uint64_t)(c->x[23] + 0xd70ull);
    c->x[24] = (uint32_t)(0u | 0xcull);
    { uint64_t ea = x0 + 0x5cull; ST16(ea, (uint32_t)c->x[1]); }
    { uint64_t ea = x0 + 0x48ull; ST32(ea, 0u); }
    goto L_70002059bc;
L_70002059b0:;
    { uint64_t ea = x19 + 0x48ull; c->v[0] = LD32(ea); }
    x20 = (uint64_t)(x20 + 0x1ull);
    x21 = (uint64_t)(x21 + 0x68ull);
L_70002059bc:;
    x8 = (uint32_t)((uint32_t)x20 & 0xffull);
    c->x[9] = (uint64_t)(0ull + (uint64_t)(uint32_t)x8 * (uint64_t)(uint32_t)c->x[22]);
    c->x[9] = (uint64_t)(ROR64(c->x[9], 33) & 0x7fffffffull);
    c->x[9] = (uint32_t)((uint32_t)c->x[9] + ((uint32_t)c->x[9] << 1));
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)c->x[9]);
    c->x[25] = (uint64_t)(c->x[23] + (uint64_t)(uint32_t)x8 * (uint64_t)(uint32_t)c->x[24]);
    { uint64_t ea = x21 - 32; ST32(ea, 0u); }
    fp_op_s(c, FOP_ADD, 0, 0, 8);
    { uint64_t ea = c->x[25] + 0x0ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    { uint64_t ea = x21 - 28; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    c->x[30] = 0x70002059ecull; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 13);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 14);
    F.nz = cmp_s(c, VSF32(0), VSF32(11));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(12) : VS32(1);
    { uint64_t ea = x21 - 84; ST32(ea, VS32(0)); }
    c->x[30] = 0x7000205a18ull; c->x[8] = x8; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 13);
    F.nz = cmp_s(c, VSF32(0), VSF32(11));
    fp_op_s(c, FOP_MIN, 0, 0, 10);
    { uint64_t ea = x21 - 4; ST32(ea, 0u); }
    { uint64_t ea = c->x[25] + 0x8ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 1, 15);
    { uint64_t ea = c->x[25] + 0x4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x21 - 40; ST32(ea, VS32(1)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_MUL, 0, 0, 14);
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(12) : VS32(0);
    (void)(fsub64(&F, x20, 0x5ull));
    { uint64_t ea = x21 - 80; ST32(ea, VS32(0)); }
    if (fc_sub64(&F, CC_NE)) { goto L_70002059b0; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x19 + 0x48ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x714ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    x0 = (uint64_t)(x19 + 0x60ull);
    c->x[30] = 0x7000205a78ull; c->x[0] = x0; c->x[8] = x8; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    x19 = (uint64_t)(x19 + 0x1d8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_7000205a9c:;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    c->x[30] = 0x7000205ab4ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    c->x[30] = 0x7000205accull; c->x[0] = x0; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    c->x[30] = 0x7000205ae4ull; c->x[0] = x0; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    c->x[30] = 0x7000205afcull; c->x[0] = x0; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000205a9c; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x40ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; sp_ = ea + 144; }
    c->x[19] = x19; c->x[20] = x20; c->x[21] = x21; c->sp = sp_; return;
}

void f_7000205b30(Cpu *c) {
    FN_ENTER(0x7000205b30ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 96; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 64; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x50ull);
    x20 = (uint64_t)(0xaaab00000000ull);
    x8 = (uint32_t)(0x1cccull);
    c->x[21] = (uint32_t)(0xaaabull);
    c->x[21] = (uint32_t)((c->x[21] & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    x20 = (uint64_t)((x20 & 0xffffffffffffull) | 0x3e2a000000000000ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + x8; ST64(ea, x20); }
    { uint64_t ea = x0 + 0x1cd4ull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000205b70ull; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x1f8ull; c->v[12] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x5dcull; c->v[13] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    c->v[9] = 0xbf800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    c->v[11] = 0x41200000ull;
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0x1c98ull; ST32(ea, VS32(0)); }
    x30 = 0x7000205bc4ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[9] = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[9], 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->x[22] = (uint64_t)(0ull | 0x6666666666666666ull);
    c->x[22] = (uint64_t)((c->x[22] & 0xffffffff0000ffffull) | 0x40060000ull);
    c->x[22] = (uint64_t)((c->x[22] & 0xffffffffffffull) | 0x4006000000000000ull);
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    x8 = (uint64_t)(0xc348000000000000ull);
    { uint64_t ea = x19 + 0x1ce8ull; ST64(ea, x8); }
    x8 = (uint32_t)(0x1cc4ull);
    { uint64_t ea = x19 + 0x1c9cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + x8; ST64(ea, c->x[22]); }
    x8 = (uint32_t)(0x1d34ull);
    { uint64_t ea = x19 + x8; ST64(ea, x20); }
    { uint64_t ea = x19 + 0x1d3cull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000205c18ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0x1d00ull; ST32(ea, VS32(0)); }
    x30 = 0x7000205c44ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0xc22a000000000000ull);
    { uint64_t ea = x19 + 0x1d50ull; ST64(ea, x8); }
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(0x1d2cull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    { uint64_t ea = x19 + 0x1d04ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + x8; ST64(ea, c->x[22]); }
    x8 = (uint32_t)(0x1d9cull);
    { uint64_t ea = x19 + x8; ST64(ea, x20); }
    { uint64_t ea = x19 + 0x1da4ull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000205c8cull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0x1d68ull; ST32(ea, VS32(0)); }
    x30 = 0x7000205cb8ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    x0 = (uint64_t)(x19 + 0x60ull);
    c->x[9] = (uint32_t)(0x1d94ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x4220000000000000ull);
    { uint64_t ea = x19 + 0x1db8ull; ST64(ea, x8); }
    x8 = (uint64_t)(0ull | 0x3fc000003fc00000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    { uint64_t ea = x19 + 0x1d6cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + c->x[9]; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[0] = LD32(ea); }
    x30 = 0x7000205d0cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    x19 = (uint64_t)(x19 + 0x1d8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_7000205d30:;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    x30 = 0x7000205d48ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    x30 = 0x7000205d60ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    x30 = 0x7000205d78ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000205d90ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000205d30; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; sp_ = ea + 96; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000205db8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000205dbcull);
}

void f_7000205dc0(Cpu *c) {
    FN_ENTER(0x7000205dc0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x0 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[0] = LD32(ea); }
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(x0 + 0x60ull);
    x30 = 0x7000205df0ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    x19 = (uint64_t)(x19 + 0x1d8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_7000205e14:;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    x30 = 0x7000205e2cull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    x30 = 0x7000205e44ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    x30 = 0x7000205e5cull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000205e74ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000205e14; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000205e94ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000205e98ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000205e9cull);
}

void f_7000205ea0(Cpu *c) {
    FN_ENTER(0x7000205ea0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 96; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 64; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x50ull);
    x20 = (uint64_t)(0xaaab00000000ull);
    x8 = (uint32_t)(0x1cccull);
    c->x[21] = (uint32_t)(0xaaabull);
    c->x[21] = (uint32_t)((c->x[21] & 0xffffffff0000ffffull) | 0x3f2a0000ull);
    x20 = (uint64_t)((x20 & 0xffffffffffffull) | 0x3e2a000000000000ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + x8; ST64(ea, x20); }
    { uint64_t ea = x0 + 0x1cd4ull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000205ee0ull; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb10ull; c->v[10] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x1f8ull; c->v[12] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x5dcull; c->v[13] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    c->v[9] = 0xbf800000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    c->v[11] = 0x41200000ull;
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0x1c98ull; ST32(ea, VS32(0)); }
    x30 = 0x7000205f34ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[9] = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)c->x[9], 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->x[22] = (uint64_t)(0ull | 0x6666666666666666ull);
    c->x[22] = (uint64_t)((c->x[22] & 0xffffffff0000ffffull) | 0x40060000ull);
    c->x[22] = (uint64_t)((c->x[22] & 0xffffffffffffull) | 0x4006000000000000ull);
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    x8 = (uint64_t)(0xc348000000000000ull);
    { uint64_t ea = x19 + 0x1ce8ull; ST64(ea, x8); }
    x8 = (uint32_t)(0x1cc4ull);
    { uint64_t ea = x19 + 0x1c9cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + x8; ST64(ea, c->x[22]); }
    x8 = (uint32_t)(0x1d34ull);
    { uint64_t ea = x19 + x8; ST64(ea, x20); }
    { uint64_t ea = x19 + 0x1d3cull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000205f88ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0x1d00ull; ST32(ea, VS32(0)); }
    x30 = 0x7000205fb4ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0xc22a000000000000ull);
    { uint64_t ea = x19 + 0x1d50ull; ST64(ea, x8); }
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(0x1d2cull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    { uint64_t ea = x19 + 0x1d04ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + x8; ST64(ea, c->x[22]); }
    x8 = (uint32_t)(0x1d9cull);
    { uint64_t ea = x19 + x8; ST64(ea, x20); }
    { uint64_t ea = x19 + 0x1da4ull; ST32(ea, (uint32_t)c->x[21]); }
    x30 = 0x7000205ffcull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 1, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(1);
    { uint64_t ea = x19 + 0x1d68ull; ST32(ea, VS32(0)); }
    x30 = 0x7000206028ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    x0 = (uint64_t)(x19 + 0x60ull);
    c->x[9] = (uint32_t)(0x1d94ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x4220000000000000ull);
    { uint64_t ea = x19 + 0x1db8ull; ST64(ea, x8); }
    x8 = (uint64_t)(0ull | 0x3fc000003fc00000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    { uint64_t ea = x19 + 0x1d6cull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + c->x[9]; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[0] = LD32(ea); }
    x30 = 0x700020607cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    x19 = (uint64_t)(x19 + 0x1d8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_70002060a0:;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    x30 = 0x70002060b8ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    x30 = 0x70002060d0ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    x30 = 0x70002060e8ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000206100ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70002060a0; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; sp_ = ea + 96; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000206128ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700020612cull);
}

void f_7000206130(Cpu *c) {
    FN_ENTER(0x7000206130ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint32_t)(0u | 0x3f800000ull);
    { uint64_t ea = x0 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[0] = LD32(ea); }
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(x0 + 0x60ull);
    x30 = 0x7000206160ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x328ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x730ull; c->v[9] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[10] = LD32(ea); }
    c->v[11] = 0u;
    x19 = (uint64_t)(x19 + 0x1d8ull);
    x20 = (uint32_t)(0u | 0x10ull);
L_7000206184:;
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x150ull);
    x30 = 0x700020619cull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0xe0ull);
    x30 = 0x70002061b4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(x19 - 0x70ull);
    x30 = 0x70002061ccull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 1, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 10) | VREG(vu64, 10));
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x70002061e4ull; c->x[0] = x0; c->x[30] = x30; f_70001f03f0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(x19 + 0x1c0ull);
    x20 = (uint64_t)(fsub64(&F, x20, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_7000206184; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000206204ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000206208ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700020620cull);
}
