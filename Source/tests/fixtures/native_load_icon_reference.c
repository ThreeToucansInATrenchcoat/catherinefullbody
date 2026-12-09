void f_70000736f0(Cpu *c) {
    FN_ENTER(0x70000736f0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x40ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 32; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    x0 = (uint64_t)(0ull | x8);
    x19 = (uint64_t)(0ull | x8);
    x30 = 0x7000073710ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009da10(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x30ull);
    x30 = 0x7000073718ull; c->x[0] = x0; c->x[30] = x30; f_700009ce70(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x70009f5000ull);
    x8 = (uint64_t)(x8 + 0x3c0ull);
    c->x[21] = (uint64_t)(x0 + 0x10ull);
    x20 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x7000073734ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_700009da10(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = x20 + 0x28ull; ST32(ea, 0u); }
    catherine_qa_load_icon_retire(x20);
    c->x[22] = (uint64_t)(0ull | x20);
    { uint64_t ea = c->x[22] + 24; uint64_t v = LD64(ea); c->x[22] = ea; x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000073750; }
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x7000073750ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009de70(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_7000073750:;
    c->x[1] = (uint64_t)(0x700073a000ull);
    c->x[1] = (uint64_t)(c->x[1] + 0xc0eull);
    c->x[5] = (uint64_t)(0x7000073000ull);
    c->x[5] = (uint64_t)(c->x[5] + 0x7d0ull);
    c->x[6] = (uint64_t)(0x7000073000ull);
    c->x[6] = (uint64_t)(c->x[6] + 0x940ull);
    x8 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = c->x[22] + 0; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    c->x[2] = (uint32_t)(0u | 0x4ull);
    x0 = (uint64_t)(0ull | 0ull);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    c->x[7] = (uint64_t)(0ull | x20);
    x30 = 0x7000073788ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009eb30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000073798; }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000073798ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009de70(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_7000073798:;
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x8ull; ST64(ea, x8); }
    if (x8 == 0) { goto L_70000737ac; }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x70000737acull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009ddf0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_70000737ac:;
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x70000737b4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x40ull);
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000737c8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70000737ccull);
}

void f_70000737d0(Cpu *c) {
    FN_ENTER(0x70000737d0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x60ull);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, VS64(8)); }
    { uint64_t ea = sp_ + 0x38ull; ST64(ea, c->x[21]); }
    { uint64_t ea = sp_ + 64; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x50ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[21] = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x20ull);
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[21]); ST64(ea + 8, x8); }
    x30 = 0x7000073808ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_700009eeb0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x20ull);
    x30 = 0x7000073814ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x20 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[21]); ST64(ea + 8, x8); }
    { uint64_t ea = x19 + 0x8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000073858; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700007390c; }
    if ((uint32_t)x8 != 0) { goto L_7000073914; }
    x0 = (uint64_t)(0x7000734000ull);
    x0 = (uint64_t)(x0 + 0x686ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x20 = (uint32_t)(0u | 0x1ull);
    x30 = 0x700007384cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70002f0240(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x20ull; ST64(ea, x0); }
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x20); }
    goto L_7000073914;
L_7000073858:;
    { uint64_t ea = x19 + 0x28ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    const unsigned catherine_load_hold=catherine_high_refresh_active() &&
        !(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick();
    const uint32_t catherine_load_age=(uint32_t)x8;
    /* Draw again using the last native preincrement sample on a held render. */
    if (catherine_load_hold && (uint32_t)x8>0u) x8=(uint32_t)((uint32_t)x8-1u);

    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    catherine_qa_load_icon_begin(c,x20,x19,catherine_load_age,(uint32_t)x8,VS32(0));
    c->x[9] = (uint32_t)(catherine_load_age + !catherine_load_hold);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xb24ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = x8 + 0x70cull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x19 + 0x28ull; ST32(ea, (uint32_t)c->x[9]); }
    catherine_qa_load_icon_sine(VS32(0),0);
    x30 = 0x7000073884ull; c->x[8] = x8; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    catherine_qa_load_icon_sine(VS32(0),1);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xdccull; c->v[1] = LD32(ea); }
    c->v[0] = VS32(0) & ~0x80000000u;
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = x8 + 0x414ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 3, 1);
    x20 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 1));
    catherine_qa_load_icon_texture(x0);
    x30 = 0x70000738b0ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_7000305b30(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(8, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    { uint64_t ea = x8 + 0x8ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    catherine_qa_load_icon_texture(x0);
    x30 = 0x70000738c0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000305b40(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    FP_SETS(3, fromint_s(c, (uint32_t)x0, 32, 0, 0));
    x8 = (uint64_t)(0x7000719000ull);
    c->x[9] = (uint64_t)(0x7000719000ull);
    c->v[4] = 0u;
    { uint64_t ea = x8 + 0xf74ull; c->v[0] = LD32(ea); }
    { uint64_t ea = c->x[9] + 0xb28ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    c->v[7] = 0x3f800000ull;
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 5, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 6, VREG(vu64, 4) | VREG(vu64, 4));
    x0 = (uint32_t)((uint32_t)x20 | 0xffffff00ull);
    c->x[10] = (uint32_t)(0u | 0x3f800000ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)c->x[10]); }
    catherine_qa_load_icon_argument((uint32_t)x0,catherine_load_age+!catherine_load_hold);
    x30 = 0x7000073908ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700007b490(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    catherine_qa_load_icon_finish(c);
    goto L_7000073914;
L_700007390c:;
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
L_7000073914:;
    x0 = (uint64_t)(sp_ + 0x10ull);
    x30 = 0x700007391cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x30ull; c->v[8] = LD64(ea); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | 0ull);
    { uint64_t ea = sp_ + 0x38ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    sp_ = (uint64_t)(sp_ + 0x60ull);
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000073938ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007393cull);
}

void f_7000073940(Cpu *c) {
    FN_ENTER(0x7000073940ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x30ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x20ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x8); }
    x30 = 0x7000073970ull; c->x[0] = x0; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700009eeb0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x700007397cull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x19 == 0) { goto L_7000073990; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000073990ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_7000073990:;
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x10ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    sp_ = (uint64_t)(sp_ + 0x30ull);
    c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000073a60(Cpu *c) {
    FN_ENTER(0x7000073a60ull);
    catherine_qa_load_icon_retire(c->x[0]);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x70009f5000ull);
    x8 = (uint64_t)(x8 + 0x3c0ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x20ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000073a8c; }
    x30 = 0x7000073a88ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70002f08a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x20ull; ST64(ea, 0ull); }
L_7000073a8c:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(x19 + 0x10ull);
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700009dad0(c);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000073a9cull);
}

void f_700007b270(Cpu *c) {
    FN_ENTER(0x700007b270ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x21 = c->x[21], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, c->x[23]); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    c->x[22] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[22] + 0xac8ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(0ull | c->x[1]);
    c->x[19] = (uint32_t)(0u | (uint32_t)x0);
    if ((uint32_t)x8 != 0) { goto L_700007b2c4; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xca8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)c->x[19] << 3); uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x8, (uint64_t)(c->x[20])));
    if (fc_sub64(&F, CC_NE)) { goto L_700007b2c4; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xca0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | (uint32_t)c->x[19]);
    { uint64_t ea = x8 + (x9 << 3); uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    if (x21 != 0) { goto L_700007b370; }
L_700007b2c4:;
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0xc98ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xbfull));
    if (fc_sub32(&F, CC_HI)) { goto L_700007b308; }
    x10 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x10 + 0xc90ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    c->x[11] = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x9 + 0x0ull; ST32(ea, (uint32_t)c->x[11]); }
    c->x[11] = (uint64_t)(0x7000cc9000ull);
    x9 = (uint32_t)(0u | 0x600ull);
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = c->x[11] + 0xc80ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    x10 = (uint64_t)(x10 & 0x1ull);
    x9 = (uint64_t)(c->x[11] + x10 * x9);
    { uint64_t ea = x9 + (x8 << 3); uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    goto L_700007b330;
L_700007b308:;
    x0 = (uint32_t)(0xb8ull);
    c->x[30] = 0x700007b310ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; c->sp = sp_; f_700009ce70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    x21 = (uint64_t)(0ull | x0);
    c->x[30] = 0x700007b318ull; c->x[21] = x21; f_7000083d40(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    x0 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x0 + 0xc88ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint64_t)(0ull | x21);
    c->x[30] = 0x700007b330ull; c->x[0] = x0; f_700029ad90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
L_700007b330:;
    x0 = (uint64_t)(0ull | x21);
    c->x[30] = 0x700007b338ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[21] = x21; c->sp = sp_; f_700007b390(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    x8 = (uint32_t)(0u | (uint32_t)c->x[19]);
    { uint64_t ea = x21 + 0x48ull; ST64(ea, c->x[20]); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[23] = (uint64_t)(ROR64(x8, 61) & 0xfffffffffffffff8ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xca8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[23]; ST64(ea, c->x[20]); }
    { uint64_t ea = c->x[22] + 0x0ull; ST8(ea, 0u); }
    c->x[30] = 0x700007b35cull; c->x[0] = x0; c->x[8] = x8; f_700009c820(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    c->x[1] = (uint64_t)(0ull | x21);
    c->x[30] = 0x700007b364ull; f_700007d0e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xca0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[23]; ST64(ea, x21); }
L_700007b370:;
    x0 = (uint64_t)(0ull | x21);
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 64; c->x[23] = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[21] = x21; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[21] = x21; c->sp = sp_; rt_udf(c, 0x700007b388ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[21] = x21; c->sp = sp_; rt_udf(c, 0x700007b38cull);
}

void f_700007b390(Cpu *c) {
    FN_ENTER(0x700007b390ull);
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcb0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    x30 = 0x700007b3b0ull; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_7000084a40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcb8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcc0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b3d0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084a60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcc8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b3e4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcd0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD16(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b3f8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084a80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcd8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b40cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084a90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xce0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b420ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084aa0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcf0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b434ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084ab0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xcf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b448ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084ac0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xd00ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD16(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b45cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084ad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xd08ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007b470ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000084a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xd10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x1 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_7000084ae0(c);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007b48cull);
}

void f_700007b490(Cpu *c) {
    FN_ENTER(0x700007b490ull);
    uint64_t x3 = c->x[3], x4 = c->x[4], x8 = c->x[8], sp_ = c->sp;
    { uint64_t ea = sp_ + 0x0ull; c->v[16] = LD32(ea); }
    x8 = (uint32_t)(0u | (uint32_t)~(uint32_t)x4);
    x3 = (uint32_t)((uint32_t)x3 & 0x1ull);
    x4 = (uint32_t)((uint32_t)x8 & 0x1ull);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, VS32(16)); }
    c->x[3] = x3; c->x[4] = x4; c->x[8] = x8; __attribute__((musttail)) return f_700007b4b0(c);
    c->x[3] = x3; c->x[4] = x4; c->x[8] = x8; rt_udf(c, 0x700007b4a8ull);
    c->x[3] = x3; c->x[4] = x4; c->x[8] = x8; rt_udf(c, 0x700007b4acull);
}

void f_700007b4b0(Cpu *c) {
    FN_ENTER(0x700007b4b0ull);
    const uint64_t qa_load_icon_caller=c->x[30];
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x90ull);
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, c->x[21]); }
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 80; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 112; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x80ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] + 0x10ull; c->v[14] = LD32(ea); }
    VW(vu64, 1, 9, VREG(vu64, 7) | VREG(vu64, 7));
    VW(vu64, 1, 11, VREG(vu64, 6) | VREG(vu64, 6));
    VW(vu64, 1, 12, VREG(vu64, 5) | VREG(vu64, 5));
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x8); }
    { uint64_t ea = c->x[29] - 20; ST32(ea, VS32(4)); }
    if (((c->x[3] >> 0) & 1) == 0) { goto L_700007b544; }
    c->v[4] = 0x3fc00000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 4);
    fp_op_s(c, FOP_MUL, 1, 1, 4);
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x270ull; c->v[5] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 10, 0, 5);
    { uint64_t ea = x8 + 0xea4ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 13, 1, 0);
    if (((c->x[4] >> 0) & 1) == 0) { goto L_700007b56c; }
    fp_op_s(c, FOP_MUL, 2, 2, 4);
    fp_op_s(c, FOP_MUL, 3, 3, 4);
    goto L_700007b56c;
L_700007b544:;
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x270ull; c->v[4] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 10, 0, 4);
    { uint64_t ea = x8 + 0xea4ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 13, 1, 0);
L_700007b56c:;
    x8 = (uint32_t)(toint_s(c, VSF32(3), 3, 0, 32, 0));
    x0 = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->x[9] = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    x8 = (uint64_t)(0x7000719000ull);
    FP_SETS(1, fromint_s(c, (uint32_t)c->x[9], 32, 0, 0));
    { uint64_t ea = x8 + 0xea4ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_DIV, 15, 0, 2);
    { uint64_t ea = x8 + 0x270ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 8, 1, 0);
    x30 = 0x700007b59cull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700007b270(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[1] = (uint32_t)(0u | 0x4ull);
    x20 = (uint64_t)(0ull | x0);
    x30 = 0x700007b5a8ull; c->x[20] = x20; c->x[30] = x30; f_7000083fb0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 12) | VREG(vu64, 12));
    VW(vu64, 1, 1, VREG(vu64, 11) | VREG(vu64, 11));
    VW(vu64, 1, 2, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 3, VREG(vu64, 14) | VREG(vu64, 14));
    c->x[21] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700007b5ccull; c->x[0] = x0; c->x[30] = x30; f_70000844d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(ROR32((uint32_t)x19, 24) & 0xffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x19, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[2] = LD32(ea); }
    x8 = (uint32_t)(ROR32((uint32_t)x19, 8) & 0xffull);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x19 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    c->x[2] = (uint64_t)(sp_ + 0x8ull);
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = sp_ + 16; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 0, 4, 2);
    { uint64_t ea = sp_ + 24; ST32(ea, VS32(3)); ST32(ea + 4, VS32(0)); }
    x30 = 0x700007b61cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000084450(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = c->x[29] - 20; c->v[4] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 1, VREG(vu64, 13) | VREG(vu64, 13));
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 3, VREG(vu64, 15) | VREG(vu64, 15));
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    x30 = 0x700007b63cull; c->x[0] = x0; c->x[30] = x30; f_7000084350(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    catherine_qa_load_icon_tag(c->x[20],c->x[21],qa_load_icon_caller);
    { uint64_t ea = sp_ + 80; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x60ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x90ull);
    c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000083fb0(Cpu *c) {
    FN_ENTER(0x7000083fb0ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x22 = c->x[22], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, x22); ST64(ea + 8, c->x[21]); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xe58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x22 = (uint32_t)(0u | (uint32_t)c->x[1]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[30] = 0x7000083fdcull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[22] = x22; c->sp = sp_; f_700029b2e0(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x10ull; ST32(ea, (uint32_t)x22); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xe40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[21] = (uint64_t)(0ull | x0);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | (uint32_t)x22);
    c->x[30] = 0x7000083ffcull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; f_700029b2e0(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x20 + 0x8ull; ST64(ea, x0); }
    if (x0 == 0) { goto L_700008400c; }
L_7000084004:;
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000084004; }
L_700008400c:;
    x0 = (uint64_t)(x19 + 0x20ull);
    c->x[1] = (uint64_t)(0ull | c->x[21]);
    c->x[30] = 0x7000084018ull; c->x[0] = x0; f_700029ae50(c); x0 = c->x[0]; x8 = c->x[8];
    { uint64_t ea = x20 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x40ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[9] + (uint32_t)x8);
    { uint64_t ea = x19 + 0x40ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x20 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + ((uint32_t)x8 << 1));
    x8 = (uint32_t)((uint32_t)x8 - 0x6ull);
    { uint64_t ea = x20 + 0x24ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x44ull; uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)c->x[9] + (uint32_t)x8);
    { uint64_t ea = x19 + 0x44ull; ST32(ea, (uint32_t)x8); }
    catherine_qa_stage_alpha_alloc(x19,x20);
    catherine_qa_load_icon_alloc(x19,x20);
    catherine_native_stage_alpha_alloc(x19,x20);
    catherine_qa_bar_alloc(x19,x20); /* BAR_QA */
    x0 = (uint64_t)(0ull | x20);
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 48; x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->sp = sp_; rt_udf(c, 0x7000084058ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->sp = sp_; rt_udf(c, 0x700008405cull);
}

void f_7000084350(Cpu *c) {
    FN_ENTER(0x7000084350ull);
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12];
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x1 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x498ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x11 = (uint32_t)(0x6480ull);
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x9 + x11; c->v[5] = LD32(ea); }
    FP_SETS(5, fromint_s(c, VS32(5), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 5, 5, 0);
    { uint64_t ea = x10 + 0x10ull; ST32(ea, VS32(5)); }
    x12 = (uint32_t)(0x6484ull);
    { uint64_t ea = x9 + x12; c->v[5] = LD32(ea); }
    FP_SETS(5, fromint_s(c, VS32(5), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 6, 5, 1);
    { uint64_t ea = x10 + 20; ST32(ea, VS32(6)); ST32(ea + 4, VS32(4)); }
    { uint64_t ea = x9 + x11; c->v[5] = LD32(ea); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(5, fromint_s(c, VS32(5), 32, 0, 0));
    fp_op_s(c, FOP_ADD, 2, 0, 2);
    fp_op_s(c, FOP_MUL, 0, 5, 0);
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x9 + x12; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_ADD, 3, 1, 3);
    fp_op_s(c, FOP_MUL, 5, 3, 0);
    { uint64_t ea = x10 + 20; ST32(ea, VS32(5)); ST32(ea + 4, VS32(4)); }
    { uint64_t ea = x9 + x11; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    { uint64_t ea = x10 + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x9 + x12; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 5, 3, 0);
    { uint64_t ea = x10 + 20; ST32(ea, VS32(5)); ST32(ea + 4, VS32(4)); }
    { uint64_t ea = x9 + x11; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 0, 2, 0);
    { uint64_t ea = x8 + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x9 + x12; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    fp_op_s(c, FOP_MUL, 3, 0, 1);
    { uint64_t ea = x8 + 20; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; return;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; rt_udf(c, 0x700008440cull);
}

void f_7000084450(Cpu *c) {
    FN_ENTER(0x7000084450ull);
    Flags F = {0};
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12];
    { uint64_t ea = x1 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_700008448c; }
    x8 = (uint32_t)(0u | 0u);
    x10 = (uint64_t)(x1 + 0x8ull);
    x9 = (uint64_t)(c->x[2] + 0x8ull);
L_7000084468:;
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x18ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x9 + 0; uint64_t a = LD64(ea), b = LD64(ea + 8); x12 = (uint64_t)(a); c->x[13] = (uint64_t)(b); }
    x10 = (uint64_t)(x10 + 0x30ull);
    { uint64_t ea = x11 + 40; ST64(ea, x12); ST64(ea + 8, c->x[13]); }
    { uint64_t ea = x1 + 0x10ull; uint64_t v = LD32(ea); x11 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x11)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084468; }
L_700008448c:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; return;
}

void f_70000844d0(Cpu *c) {
    FN_ENTER(0x70000844d0ull);
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9];
    { uint64_t ea = x1 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x40ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x9 + 0x44ull; ST32(ea, VS32(1)); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x40ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x9 + 0x44ull; ST32(ea, VS32(3)); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x40ull; ST32(ea, VS32(2)); }
    { uint64_t ea = x9 + 0x44ull; ST32(ea, VS32(3)); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x40ull; ST32(ea, VS32(2)); }
    { uint64_t ea = x8 + 0x44ull; ST32(ea, VS32(1)); }
    c->x[8] = x8; c->x[9] = x9; return;
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x7000084514ull);
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x7000084518ull);
    c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x700008451cull);
}

void f_7000084560(Cpu *c) {
    FN_ENTER(0x7000084560ull);
    const uint32_t qa_load_icon_start=catherine_qa_load_icon_first(c->x[3]);
    Flags F = {0};
    uint64_t x1 = c->x[1], x3 = c->x[3], x9 = c->x[9], x10 = c->x[10], x12 = c->x[12], x13 = c->x[13];
    { uint64_t ea = c->x[2] + 0x10ull; uint64_t v = LD32(ea); c->x[8] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[8], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084644; }
    x12 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x12 + 0x190ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    c->x[8] = (uint32_t)(0u | 0u);
    c->x[11] = (uint64_t)(c->x[2] + 0x8ull);
    x9 = (uint32_t)(0u | 0x18ull);
L_7000084584:;
    { uint64_t ea = c->x[11] + 0x0ull; uint64_t v = LD64(ea); c->x[11] = (uint64_t)(v); }
    { uint64_t ea = c->x[11] + 0x18ull; uint64_t v = LD64(ea); x12 = (uint64_t)(v); }
    c->x[11] = (uint64_t)(c->x[11] + 0x30ull);
    { uint64_t ea = x12 + 0x10ull; uint64_t v = LD32(ea); x13 = (uint64_t)(v); }
    x10 = (uint64_t)(0ull + (uint64_t)((int64_t)(int32_t)(uint32_t)x10 * (int64_t)(int32_t)(uint32_t)x9));
    c->x[8] = (uint32_t)((uint32_t)c->x[8] + 0x1ull);
    { uint64_t ea = x1 + x10; ST32(ea, (uint32_t)x13); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x13 = (uint64_t)(v); }
    x13 = (uint64_t)(x1 + x13 * x9);
    { uint64_t ea = x12 + 0x14ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x13 + 0x4ull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x13 = (uint64_t)(v); }
    x13 = (uint64_t)(x1 + x13 * x9);
    { uint64_t ea = x12 + 0x18ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x13 + 0x8ull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = x12 + 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    fp_op_s(c, FOP_MUL, 2, 2, 0);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    { uint64_t ea = x12 + 48; u128 a = LD32(ea), b = LD32(ea + 4); c->v[3] = a; c->v[4] = b; }
    catherine_qa_load_icon_vertex_alpha(c,c->x[0],c->x[2],(uint32_t)c->x[8]-1,x12,VS32(4));
    x13 = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 0);
    x10 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    { uint64_t ea = c->x[0] + 0x50ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 4, 1);
    x10 = (uint32_t)(ROR32((uint32_t)x10, 8) & 0xff000000ull);
    x10 = (uint32_t)(((uint32_t)x10 & 0xff000000ull) | ((((uint32_t)x10 & 0xff00ffffull) | (ROR32((uint32_t)x13, 16) & 0xff0000ull)) & 0xffffffull));
    x13 = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    x10 = (uint32_t)(((uint32_t)x10 & 0xffff0000ull) | ((((uint32_t)x10 & 0xffff00ffull) | (ROR32((uint32_t)x13, 24) & 0xff00ull)) & 0xffffull));
    x13 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    x10 = (uint32_t)((uint32_t)x10 | (uint32_t)x13);
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x13 = (uint64_t)(v); }
    x13 = (uint64_t)(x1 + x13 * x9);
    { uint64_t ea = x13 + 0xcull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x13 = (uint64_t)(v); }
    x13 = (uint64_t)(x1 + x13 * x9);
    { uint64_t ea = x12 + 0x40ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x13 + 0x10ull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = x12 + 0x44ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x12 = (uint64_t)(v); }
    x12 = (uint64_t)(x1 + x12 * x9);
    { uint64_t ea = x12 + 0x14ull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    x10 = (uint32_t)((uint32_t)x10 + 0x1ull);
    { uint64_t ea = x3 + 0x0ull; ST32(ea, (uint32_t)x10); }
    { uint64_t ea = c->x[2] + 0x10ull; uint64_t v = LD32(ea); x12 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[8], (uint32_t)((uint32_t)x12)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084584; }
L_7000084644:;
    catherine_qa_load_icon_pack(c,c->x[0],c->x[2],c->x[1],qa_load_icon_start);
    c->x[9] = x9; c->x[10] = x10; c->x[12] = x12; c->x[13] = x13; return;
    c->x[9] = x9; c->x[10] = x10; c->x[12] = x12; c->x[13] = x13; rt_udf(c, 0x7000084648ull);
    c->x[9] = x9; c->x[10] = x10; c->x[12] = x12; c->x[13] = x13; rt_udf(c, 0x700008464cull);
}

void f_7000084650(Cpu *c) {
    FN_ENTER(0x7000084650ull);
    const uint32_t bar_start=catherine_qa_bar_first(c->x[3]); /* BAR_QA */
    uint64_t native_stage_alpha_vertex=0;
    const uint32_t qa_stage_alpha_start=catherine_qa_stage_alpha_first(c->x[3]);
    Flags F = {0};
    uint64_t x3 = c->x[3], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12];
    { uint64_t ea = c->x[2] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084710; }
    x11 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x11 + 0x190ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0u | 0u);
    x10 = (uint64_t)(c->x[2] + 0x8ull);
L_7000084670:;
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x18ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    x10 = (uint64_t)(x10 + 0x30ull);
    { uint64_t ea = x11 + 0x10ull; uint64_t v = LD32(ea); x12 = (uint64_t)(v); }
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((x9 >> 31) & 1)) & 0xfffffff000000000ull) | (ROR64(x9, 60) & 0xffffffff0ull));
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = c->x[1] + x9; ST32(ea, (uint32_t)x12); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x12 = (uint64_t)(v); }
    { uint64_t ea = x11 + 0x14ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x12 = (uint64_t)(c->x[1] + (x12 << 4));
    { uint64_t ea = x12 + 0x4ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x12 = (uint64_t)(v); }
    { uint64_t ea = x11 + 0x18ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x12 = (uint64_t)(c->x[1] + (x12 << 4));
    { uint64_t ea = x12 + 0x8ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x11 + 40; u128 a = LD32(ea), b = LD32(ea + 4); c->v[1] = a; c->v[2] = b; }
    fp_op_s(c, FOP_MUL, 2, 2, 0);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    { uint64_t ea = c->x[0] + 0x50ull; c->v[5] = LD32(ea); }
    { uint64_t ea = x11 + 48; u128 a = LD32(ea), b = LD32(ea + 4); c->v[3] = a; c->v[4] = b; }
    catherine_qa_bar_alpha(c,c->x[0],c->x[2],(uint32_t)x8-1,x11,VS32(4),VS32(5)); /* BAR_QA */
    native_stage_alpha_vertex=x11;
    catherine_qa_stage_alpha_vertex_alpha(c,c->x[0],c->x[2],(uint32_t)x8-1,x11,VS32(4));
    x11 = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    fp_op_s(c, FOP_MUL, 2, 3, 0);
    x9 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    fp_op_s(c, FOP_MUL, 1, 4, 5);
    fp_op_s(c, FOP_MUL, 1, 1, 0);
    x9 = (uint32_t)(ROR32((uint32_t)x9, 8) & 0xff000000ull);
    x9 = (uint32_t)(((uint32_t)x9 & 0xff000000ull) | ((((uint32_t)x9 & 0xff00ffffull) | (ROR32((uint32_t)x11, 16) & 0xff0000ull)) & 0xffffffull));
    x11 = (uint32_t)(toint_s(c, VSF32(2), 3, 0, 32, 0));
    x9 = (uint32_t)(((uint32_t)x9 & 0xffff0000ull) | ((((uint32_t)x9 & 0xffff00ffull) | (ROR32((uint32_t)x11, 24) & 0xff00ull)) & 0xffffull));
    x12 = (uint32_t)(toint_s(c, VSF32(1), 3, 0, 32, 0));
    { uint64_t ea = x3 + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x11 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | (uint32_t)x12);
    x11 = (uint64_t)(c->x[1] + (x11 << 4));
    { uint64_t ea = x11 + 0xcull; ST32(ea, catherine_native_stage_alpha_bits_qa(c,c->x[0],c->x[2],(uint32_t)x8-1,native_stage_alpha_vertex,(uint32_t)x9,VS32(4),VS32(5),0)); }
    { uint64_t ea = x3 + 0x0ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x3 + 0x0ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = c->x[2] + 0x10ull; uint64_t v = LD32(ea); x11 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x11)));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084670; }
L_7000084710:;
    catherine_qa_bar_pack(c,c->x[0],c->x[2],c->x[1],bar_start); /* BAR_QA */
    catherine_qa_stage_alpha_pack(c,c->x[0],c->x[2],c->x[1],qa_stage_alpha_start);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; return;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; rt_udf(c, 0x7000084714ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; rt_udf(c, 0x7000084718ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; rt_udf(c, 0x700008471cull);
}

void f_7000084720(Cpu *c) {
    FN_ENTER(0x7000084720ull);
    Flags F = {0};
    uint64_t x2 = c->x[2], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x60ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x50ull);
    { uint64_t ea = sp_ + 0xcull; ST32(ea, 0u); }
    { uint64_t ea = c->x[0] + 0x50ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_LS)) { goto L_7000084a20; }
    { uint64_t ea = c->x[0] + 0x40ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | c->x[0]);
    (void)(fsub32(&F, (uint32_t)c->x[20], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084a20; }
    { uint64_t ea = c->x[22] + 0x44ull; uint64_t v = LD32(ea); c->x[21] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084a20; }
    { uint64_t ea = c->x[22] + 0x48ull; uint64_t v = LD64(ea); x2 = (uint64_t)(v); }
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[1]);
    if (x2 == 0) { goto L_70000848cc; }
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[30] = 0x7000084780ull; c->x[2] = x2; c->sp = sp_; f_70002ea590(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    c->x[30] = 0x7000084784ull; f_7000308600(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    x8 = (uint32_t)((uint32_t)c->x[20] + ((uint32_t)c->x[20] << 1));
    c->x[1] = (uint32_t)(ROR32((uint32_t)x8, 29) & 0xfffffff8ull);
    c->x[30] = 0x7000084790ull; c->x[8] = x8; f_70002d8db0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    c->x[23] = (uint64_t)(0ull | c->x[0]);
    c->x[30] = 0x7000084798ull; f_7000308600(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    c->x[1] = (uint32_t)(ROR32((uint32_t)c->x[21], 31) & 0xfffffffeull);
    c->x[30] = 0x70000847a0ull; f_70002d8db0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    { uint64_t ea = sp_ + 0xcull; ST32(ea, 0u); }
    { uint64_t ea = c->x[22] + 0x28ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    c->x[24] = (uint64_t)(0ull | c->x[0]);
    if (c->x[25] == 0) { goto L_7000084898; }
    x8 = (uint32_t)(0u | 0u);
L_70000847b4:;
    { uint64_t ea = c->x[25] + 0x18ull; uint64_t v = LD64(ea); x2 = (uint64_t)(v); }
    { uint64_t ea = x2 + 0x18ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    if (x9 == 0) { goto L_700008482c; }
    { uint64_t ea = x2 + 0x24ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x10, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000084878; }
    { uint64_t ea = x2 + 0x20ull; uint64_t v = LD16(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD16(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x10);
    { uint64_t ea = c->x[24] + ((uint64_t)(int64_t)(int32_t)x8 << 1); ST16(ea, (uint32_t)x9); }
    c->x[26] = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x2 + 0x24ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_LT)) { goto L_700008487c; }
    x8 = (uint64_t)(c->x[24] + ((uint64_t)(int64_t)(int32_t)c->x[26] << 1));
    x9 = (uint64_t)(0ull | 0ull);
L_70000847f4:;
    { uint64_t ea = x2 + 0x18ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    c->x[12] = (uint64_t)(ROR64(x9, 63) & 0xfffffffffffffffeull);
    x10 = (uint64_t)(x10 + c->x[12]);
    { uint64_t ea = x2 + 0x20ull; uint64_t v = LD16(ea); x11 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x2ull; uint64_t v = LD16(ea); x10 = (uint64_t)(v); }
    x10 = (uint32_t)((uint32_t)x10 + (uint32_t)x11);
    x11 = (uint64_t)(x9 + 0x2ull);
    x9 = (uint64_t)(x9 + 0x1ull);
    { uint64_t ea = x8 + c->x[12]; ST16(ea, (uint32_t)x10); }
    { uint64_t ea = x2 + 0x24ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x10 = (uint64_t)(v); }
    (void)(fsub64(&F, x11, (uint64_t)(x10)));
    if (fc_sub64(&F, CC_LT)) { goto L_70000847f4; }
    c->x[26] = (uint32_t)((uint32_t)c->x[26] + (uint32_t)x9);
    goto L_700008487c;
L_700008482c:;
    { uint64_t ea = sp_ + 0xcull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[12] = (uint64_t)(c->x[24] + ((uint64_t)(int64_t)(int32_t)x8 << 1));
    { uint64_t ea = c->x[12] + 0x0ull; ST16(ea, (uint32_t)x9); }
    x11 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = c->x[12] + 0x2ull; ST16(ea, (uint32_t)x11); }
    x11 = (uint32_t)((uint32_t)x9 + 0x2ull);
    { uint64_t ea = c->x[12] + 0x4ull; ST16(ea, (uint32_t)x11); }
    { uint64_t ea = x2 + 0x10ull; uint64_t v = LD32(ea); c->x[12] = (uint64_t)(v); }
    x10 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    c->x[26] = (uint64_t)(x10 + 0x3ull);
    (void)(fsub32(&F, (uint32_t)c->x[12], 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700008487c; }
    x10 = (uint64_t)(c->x[24] + (x10 << 1));
    { uint64_t ea = c->x[24] + (c->x[26] << 1); ST16(ea, (uint32_t)x11); }
    x11 = (uint32_t)((uint32_t)x9 + 0x3ull);
    c->x[26] = (uint32_t)((uint32_t)x8 + 0x6ull);
    { uint64_t ea = x10 + 0x8ull; ST16(ea, (uint32_t)x11); }
    { uint64_t ea = x10 + 0xaull; ST16(ea, (uint32_t)x9); }
    goto L_700008487c;
L_7000084878:;
    c->x[26] = (uint32_t)(0u | (uint32_t)x8);
L_700008487c:;
    c->x[3] = (uint64_t)(sp_ + 0xcull);
    c->x[0] = (uint64_t)(0ull | c->x[22]);
    c->x[1] = (uint64_t)(0ull | c->x[23]);
    c->x[30] = 0x700008488cull; c->x[2] = x2; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; f_7000084560(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    { uint64_t ea = c->x[25] + 0x30ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    x8 = (uint32_t)(0u | (uint32_t)c->x[26]);
    if (c->x[25] != 0) { goto L_70000847b4; }
L_7000084898:;
    { uint64_t ea = c->x[22] + 0xb0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD8(ea); c->x[1] = (uint64_t)(v); }
    c->x[6] = (uint32_t)(0u | 0x1ull);
    c->x[7] = (uint32_t)(0u | 0x1ull);
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[19]);
    x2 = (uint64_t)(0ull | c->x[23]);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[4] = (uint64_t)(0ull | c->x[24]);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[21]);
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_7000084a14; }
    catherine_qa_load_icon_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x70002de4c0ull);
    c->x[30] = 0x70000848c8ull; c->x[2] = x2; c->x[8] = x8; f_70002de4c0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    goto L_7000084a20;
L_70000848cc:;
    c->x[30] = 0x70000848d0ull; c->x[2] = x2; c->sp = sp_; f_7000308600(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    c->x[1] = (uint32_t)(ROR32((uint32_t)c->x[20], 28) & 0xfffffff0ull);
    c->x[30] = 0x70000848d8ull; f_70002d8db0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    c->x[23] = (uint64_t)(0ull | c->x[0]);
    c->x[30] = 0x70000848e0ull; f_7000308600(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    c->x[1] = (uint32_t)(ROR32((uint32_t)c->x[21], 31) & 0xfffffffeull);
    c->x[30] = 0x70000848e8ull; f_70002d8db0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    { uint64_t ea = sp_ + 0xcull; ST32(ea, 0u); }
    { uint64_t ea = c->x[22] + 0x28ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    c->x[24] = (uint64_t)(0ull | c->x[0]);
    if (c->x[25] == 0) { goto L_70000849e0; }
    x8 = (uint32_t)(0u | 0u);
L_70000848fc:;
    { uint64_t ea = c->x[25] + 0x18ull; uint64_t v = LD64(ea); x2 = (uint64_t)(v); }
    { uint64_t ea = x2 + 0x18ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    if (x9 == 0) { goto L_7000084974; }
    { uint64_t ea = x2 + 0x24ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x10, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70000849c0; }
    { uint64_t ea = x2 + 0x20ull; uint64_t v = LD16(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD16(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x10);
    { uint64_t ea = c->x[24] + ((uint64_t)(int64_t)(int32_t)x8 << 1); ST16(ea, (uint32_t)x9); }
    c->x[26] = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x2 + 0x24ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70000849c4; }
    x8 = (uint64_t)(c->x[24] + ((uint64_t)(int64_t)(int32_t)c->x[26] << 1));
    x9 = (uint64_t)(0ull | 0ull);
L_700008493c:;
    { uint64_t ea = x2 + 0x18ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    c->x[12] = (uint64_t)(ROR64(x9, 63) & 0xfffffffffffffffeull);
    x10 = (uint64_t)(x10 + c->x[12]);
    { uint64_t ea = x2 + 0x20ull; uint64_t v = LD16(ea); x11 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x2ull; uint64_t v = LD16(ea); x10 = (uint64_t)(v); }
    x10 = (uint32_t)((uint32_t)x10 + (uint32_t)x11);
    x11 = (uint64_t)(x9 + 0x2ull);
    x9 = (uint64_t)(x9 + 0x1ull);
    { uint64_t ea = x8 + c->x[12]; ST16(ea, (uint32_t)x10); }
    { uint64_t ea = x2 + 0x24ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x10 = (uint64_t)(v); }
    (void)(fsub64(&F, x11, (uint64_t)(x10)));
    if (fc_sub64(&F, CC_LT)) { goto L_700008493c; }
    c->x[26] = (uint32_t)((uint32_t)c->x[26] + (uint32_t)x9);
    goto L_70000849c4;
L_7000084974:;
    { uint64_t ea = sp_ + 0xcull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[12] = (uint64_t)(c->x[24] + ((uint64_t)(int64_t)(int32_t)x8 << 1));
    { uint64_t ea = c->x[12] + 0x0ull; ST16(ea, (uint32_t)x9); }
    x11 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = c->x[12] + 0x2ull; ST16(ea, (uint32_t)x11); }
    x11 = (uint32_t)((uint32_t)x9 + 0x2ull);
    { uint64_t ea = c->x[12] + 0x4ull; ST16(ea, (uint32_t)x11); }
    { uint64_t ea = x2 + 0x10ull; uint64_t v = LD32(ea); c->x[12] = (uint64_t)(v); }
    x10 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    c->x[26] = (uint64_t)(x10 + 0x3ull);
    (void)(fsub32(&F, (uint32_t)c->x[12], 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70000849c4; }
    x10 = (uint64_t)(c->x[24] + (x10 << 1));
    { uint64_t ea = c->x[24] + (c->x[26] << 1); ST16(ea, (uint32_t)x11); }
    x11 = (uint32_t)((uint32_t)x9 + 0x3ull);
    c->x[26] = (uint32_t)((uint32_t)x8 + 0x6ull);
    { uint64_t ea = x10 + 0x8ull; ST16(ea, (uint32_t)x11); }
    { uint64_t ea = x10 + 0xaull; ST16(ea, (uint32_t)x9); }
    goto L_70000849c4;
L_70000849c0:;
    c->x[26] = (uint32_t)(0u | (uint32_t)x8);
L_70000849c4:;
    c->x[3] = (uint64_t)(sp_ + 0xcull);
    c->x[0] = (uint64_t)(0ull | c->x[22]);
    c->x[1] = (uint64_t)(0ull | c->x[23]);
    c->x[30] = 0x70000849d4ull; c->x[2] = x2; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; f_7000084650(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    { uint64_t ea = c->x[25] + 0x30ull; uint64_t v = LD64(ea); c->x[25] = (uint64_t)(v); }
    x8 = (uint32_t)(0u | (uint32_t)c->x[26]);
    if (c->x[25] != 0) { goto L_70000848fc; }
L_70000849e0:;
    { uint64_t ea = c->x[22] + 0xb0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD8(ea); c->x[1] = (uint64_t)(v); }
    c->x[6] = (uint32_t)(0u | 0x1ull);
    c->x[7] = (uint32_t)(0u | 0x1ull);
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[19]);
    x2 = (uint64_t)(0ull | c->x[23]);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[4] = (uint64_t)(0ull | c->x[24]);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[21]);
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_7000084a1c; }
    catherine_qa_stage_alpha_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x70002de7e0ull);
    catherine_qa_bar_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x70002de7e0ull); /* BAR_QA */
    c->x[30] = 0x7000084a10ull; c->x[2] = x2; c->x[8] = x8; f_70002de7e0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    goto L_7000084a20;
L_7000084a14:;
    catherine_qa_load_icon_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x70002de360ull);
    c->x[30] = 0x7000084a18ull; c->x[2] = x2; c->x[8] = x8; f_70002de360(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
    goto L_7000084a20;
L_7000084a1c:;
    catherine_qa_stage_alpha_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x70002de6b0ull);
    catherine_qa_bar_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x70002de6b0ull); /* BAR_QA */
    c->x[30] = 0x7000084a20ull; c->x[2] = x2; c->x[8] = x8; f_70002de6b0(c); x2 = c->x[2]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11];
L_7000084a20:;
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x60ull);
    c->sp = sp_; return;
    c->x[2] = x2; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->sp = sp_; rt_udf(c, 0x7000084a3cull);
}

void f_700009dad0(Cpu *c) {
    FN_ENTER(0x700009dad0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, x21); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    if (x20 == 0) { goto L_700009db5c; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[19] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(0ull | x20);
    c->pc = x8; x30 = 0x700009db0cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_700009db28; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xfc8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_700009db18:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700009db2c; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_700009db18; }
L_700009db28:;
    x20 = (uint64_t)(0ull | 0ull);
L_700009db2c:;
    x21 = (uint64_t)(x20 + 0x128ull);
    x0 = (uint64_t)(0ull | x21);
    x30 = 0x700009db38ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; f_700032ac10(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(x20 + 0x130ull);
    c->x[1] = (uint64_t)(0ull | c->x[19]);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x700009db48ull; c->x[0] = x0; c->x[30] = x30; f_700029b150(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x21);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 48; x21 = (uint64_t)(v); }
    c->x[0] = x0; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700032ac20(c);
L_700009db5c:;
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 48; x21 = (uint64_t)(v); }
    c->x[8] = x8; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700009db6cull);
}

void f_700009eeb0(Cpu *c) {
    FN_ENTER(0x700009eeb0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    if (x19 == 0) { goto L_700009ef00; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x700009eed4ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xfc8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700009eef0; }
L_700009eee4:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_700009eee4; }
L_700009eef0:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_700009ef00:;
    x0 = (uint64_t)(0ull | 0ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_70002de360(Cpu *c) {
    FN_ENTER(0x70002de360ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x24 = c->x[24], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x80ull);
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 64; ST64(ea, x24); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x70ull);
    c->x[26] = (uint32_t)(0u | (uint32_t)c->x[7]);
    c->x[25] = (uint32_t)(0u | (uint32_t)c->x[6]);
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[27] = (uint64_t)(0ull | c->x[4]);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[3]);
    c->x[23] = (uint64_t)(0ull | c->x[2]);
    c->x[19] = (uint32_t)(0u | (uint32_t)x1);
    c->x[21] = (uint32_t)(0u | (uint32_t)x0);
    if (((c->x[7] >> 0) & 1) != 0) { goto L_70002de414; }
    x8 = (uint32_t)((uint32_t)c->x[22] + ((uint32_t)c->x[22] << 1));
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, c->x[27]); }
    c->x[27] = (uint32_t)(ROR32((uint32_t)x8, 29) & 0xfffffff8ull);
    x8 = (uint32_t)((uint32_t)c->x[25] & 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    x8 = (uint32_t)(0u | 0x4ull);
    c->x[9] = (uint32_t)(0u | 0x2ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)c->x[9] : (uint32_t)((uint32_t)x8));
    c->x[28] = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)c->x[20]);
    x30 = 0x70002de3ccull; c->x[8] = x8; c->x[30] = x30; c->sp = sp_; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint32_t)((uint32_t)c->x[28] + (uint32_t)c->x[27]);
    x30 = 0x70002de3d4ull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x18ull);
    x1 = (uint64_t)(0ull | c->x[23]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[27]);
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, (uint32_t)c->x[20]); }
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[25]);
    c->x[25] = (uint64_t)(0ull | x0);
    x24 = (uint64_t)(x0 + (uint64_t)((int64_t)(int32_t)(uint32_t)c->x[22] * (int64_t)(int32_t)(uint32_t)x8));
    x30 = 0x70002de3f4ull; c->x[1] = x1; c->x[8] = x8; c->x[24] = x24; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 0x10ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x24);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[28]);
    x30 = 0x70002de404ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->x[23] = (uint64_t)(0ull | c->x[25]);
    c->x[25] = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = sp_ + 0x1cull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    c->x[27] = (uint64_t)(0ull | x24);
L_70002de414:;
    x24 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x24 + 0xd98ull; uint64_t v = LD64(ea); x24 = (uint64_t)(v); }
    if (((c->x[26] >> 1) & 1) != 0) { goto L_70002de434; }
    { uint64_t ea = x24 + 0x10a0ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de42cull; c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; f_70002ef4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x1228ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    goto L_70002de444;
L_70002de434:;
    { uint64_t ea = x24 + 0x1198ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de440ull; c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; f_70002ef4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x14e8ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
L_70002de444:;
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de44cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002ef8c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70002de450ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x40ull);
    x30 = 0x70002de458ull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x24 = (uint64_t)(0ull | x0);
    x30 = 0x70002de460ull; c->x[24] = x24; c->x[30] = x30; f_70002eb850(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70002de464ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(0x142ull);
    c->x[7] = (uint32_t)(0u | 0x18ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint64_t)(0ull | c->x[27]);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    c->x[4] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[25]);
    c->x[6] = (uint64_t)(0ull | c->x[23]);
    x30 = 0x70002de48cull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002fa4b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x0ull; ST64(ea, x0); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x1 = (uint64_t)(0ull | x24);
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); x24 = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x80ull);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70002eb020(c);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002de4b8ull);
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002de4bcull);
}

void f_70002de4c0(Cpu *c) {
    FN_ENTER(0x70002de4c0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x24 = c->x[24], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x70ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 48; ST64(ea, x24); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[6]);
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[23] = (uint64_t)(0ull | c->x[4]);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[3]);
    c->x[25] = (uint64_t)(0ull | c->x[2]);
    c->x[26] = (uint32_t)(0u | (uint32_t)x1);
    c->x[21] = (uint32_t)(0u | (uint32_t)x0);
    if (((c->x[7] >> 0) & 1) != 0) { goto L_70002de564; }
    x8 = (uint32_t)((uint32_t)c->x[22] + ((uint32_t)c->x[22] << 1));
    { uint64_t ea = sp_ + 0xcull; ST32(ea, (uint32_t)c->x[26]); }
    c->x[26] = (uint32_t)(ROR32((uint32_t)x8, 29) & 0xfffffff8ull);
    x8 = (uint32_t)((uint32_t)c->x[19] & 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    x8 = (uint32_t)(0u | 0x4ull);
    c->x[9] = (uint32_t)(0u | 0x2ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)c->x[9] : (uint32_t)((uint32_t)x8));
    c->x[27] = (uint32_t)(0u + (uint32_t)x8 * (uint32_t)c->x[20]);
    x30 = 0x70002de528ull; c->x[8] = x8; c->x[30] = x30; c->sp = sp_; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint32_t)((uint32_t)c->x[27] + (uint32_t)c->x[26]);
    x30 = 0x70002de530ull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[26]);
    { uint64_t ea = sp_ + 0xcull; uint64_t v = LD32(ea); c->x[26] = (uint64_t)(v); }
    x8 = (uint32_t)(0u | 0x18ull);
    x1 = (uint64_t)(0ull | c->x[25]);
    c->x[28] = (uint64_t)(0ull | x0);
    x24 = (uint64_t)(x0 + (uint64_t)((int64_t)(int32_t)(uint32_t)c->x[22] * (int64_t)(int32_t)(uint32_t)x8));
    x30 = 0x70002de54cull; c->x[1] = x1; c->x[8] = x8; c->x[24] = x24; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x24);
    x1 = (uint64_t)(0ull | c->x[23]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[27]);
    x30 = 0x70002de55cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    c->x[23] = (uint64_t)(0ull | x24);
    c->x[25] = (uint64_t)(0ull | c->x[28]);
L_70002de564:;
    x24 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x24 + 0xd98ull; uint64_t v = LD64(ea); x24 = (uint64_t)(v); }
    { uint64_t ea = x24 + 0x11d0ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de578ull; c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; f_70002ef4f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x1580ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de584ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002ef8c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70002de588ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x40ull);
    x30 = 0x70002de590ull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x24 = (uint64_t)(0ull | x0);
    x30 = 0x70002de598ull; c->x[24] = x24; c->x[30] = x30; f_70002eb850(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70002de59cull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)(0x142ull);
    c->x[7] = (uint32_t)(0u | 0x18ull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[26]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint64_t)(0ull | c->x[23]);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    c->x[4] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[6] = (uint64_t)(0ull | c->x[25]);
    x30 = 0x70002de5c4ull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002fa4b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x0ull; ST64(ea, x0); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x1 = (uint64_t)(0ull | x24);
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x24 = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x70ull);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70002eb020(c);
}

void f_70002de6b0(Cpu *c) {
    FN_ENTER(0x70002de6b0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x24 = c->x[24], x26 = c->x[26], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x70ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 32; ST64(ea, x26); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 48; ST64(ea, x24); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[6]);
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[23] = (uint64_t)(0ull | c->x[4]);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[3]);
    c->x[25] = (uint64_t)(0ull | c->x[2]);
    x26 = (uint32_t)(0u | (uint32_t)x1);
    c->x[21] = (uint32_t)(0u | (uint32_t)x0);
    if (((c->x[7] >> 0) & 1) != 0) { goto L_70002de74c; }
    c->x[8] = (uint32_t)((uint32_t)c->x[19] & 0xffffull);
    (void)(fsub32(&F, (uint32_t)c->x[8], 0x1ull));
    c->x[8] = (uint32_t)(0u | 0x4ull);
    c->x[9] = (uint32_t)(0u | 0x2ull);
    c->x[8] = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)c->x[9] : (uint32_t)((uint32_t)c->x[8]));
    { uint64_t ea = sp_ + 0xcull; ST32(ea, (uint32_t)x26); }
    x26 = (uint32_t)(ROR32((uint32_t)c->x[22], 28) & 0xfffffff0ull);
    c->x[27] = (uint32_t)(0u + (uint32_t)c->x[8] * (uint32_t)c->x[20]);
    x30 = 0x70002de714ull; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x1 = (uint32_t)((uint32_t)c->x[27] + (uint32_t)x26);
    x30 = 0x70002de71cull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    c->x[2] = (uint32_t)(0u | (uint32_t)x26);
    { uint64_t ea = sp_ + 0xcull; uint64_t v = LD32(ea); x26 = (uint64_t)(v); }
    x1 = (uint64_t)(0ull | c->x[25]);
    c->x[28] = (uint64_t)(0ull | x0);
    x24 = (uint64_t)(x0 + ((uint64_t)(int64_t)(int32_t)c->x[22] << 4));
    x30 = 0x70002de734ull; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x24);
    x1 = (uint64_t)(0ull | c->x[23]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[27]);
    x30 = 0x70002de744ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    c->x[23] = (uint64_t)(0ull | x24);
    c->x[25] = (uint64_t)(0ull | c->x[28]);
L_70002de74c:;
    x24 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x24 + 0xd98ull; uint64_t v = LD64(ea); x24 = (uint64_t)(v); }
    { uint64_t ea = x24 + 0x1098ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de760ull; c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; f_70002ef4f0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x1220ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de76cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002ef8c0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x30 = 0x70002de770ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x40ull);
    x30 = 0x70002de778ull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x24 = (uint64_t)(0ull | x0);
    x30 = 0x70002de780ull; c->x[24] = x24; c->x[30] = x30; f_70002eb850(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x30 = 0x70002de784ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    c->x[8] = (uint32_t)(0x42ull);
    c->x[7] = (uint32_t)(0u | 0x10ull);
    x1 = (uint32_t)(0u | (uint32_t)x26);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint64_t)(0ull | c->x[23]);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)c->x[8]); }
    c->x[4] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[6] = (uint64_t)(0ull | c->x[25]);
    x30 = 0x70002de7acull; c->x[1] = x1; c->x[30] = x30; f_70002fa4b0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x0ull; ST64(ea, x0); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x1 = (uint64_t)(0ull | x24);
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x24 = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x26 = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x70ull);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70002eb020(c);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002de7d8ull);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002de7dcull);
}

void f_70002de7e0(Cpu *c) {
    FN_ENTER(0x70002de7e0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x24 = c->x[24], x26 = c->x[26], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x70ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 32; ST64(ea, x26); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 48; ST64(ea, x24); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x60ull);
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[6]);
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[5]);
    c->x[23] = (uint64_t)(0ull | c->x[4]);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[3]);
    c->x[25] = (uint64_t)(0ull | c->x[2]);
    x26 = (uint32_t)(0u | (uint32_t)x1);
    c->x[21] = (uint32_t)(0u | (uint32_t)x0);
    if (((c->x[7] >> 0) & 1) != 0) { goto L_70002de87c; }
    c->x[8] = (uint32_t)((uint32_t)c->x[19] & 0xffffull);
    (void)(fsub32(&F, (uint32_t)c->x[8], 0x1ull));
    c->x[8] = (uint32_t)(0u | 0x4ull);
    c->x[9] = (uint32_t)(0u | 0x2ull);
    c->x[8] = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)c->x[9] : (uint32_t)((uint32_t)c->x[8]));
    { uint64_t ea = sp_ + 0xcull; ST32(ea, (uint32_t)x26); }
    x26 = (uint32_t)(ROR32((uint32_t)c->x[22], 28) & 0xfffffff0ull);
    c->x[27] = (uint32_t)(0u + (uint32_t)c->x[8] * (uint32_t)c->x[20]);
    x30 = 0x70002de844ull; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x1 = (uint32_t)((uint32_t)c->x[27] + (uint32_t)x26);
    x30 = 0x70002de84cull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    c->x[2] = (uint32_t)(0u | (uint32_t)x26);
    { uint64_t ea = sp_ + 0xcull; uint64_t v = LD32(ea); x26 = (uint64_t)(v); }
    x1 = (uint64_t)(0ull | c->x[25]);
    c->x[28] = (uint64_t)(0ull | x0);
    x24 = (uint64_t)(x0 + ((uint64_t)(int64_t)(int32_t)c->x[22] << 4));
    x30 = 0x70002de864ull; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x24);
    x1 = (uint64_t)(0ull | c->x[23]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[27]);
    x30 = 0x70002de874ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002fd9a0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    c->x[23] = (uint64_t)(0ull | x24);
    c->x[25] = (uint64_t)(0ull | c->x[28]);
L_70002de87c:;
    x24 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x24 + 0xd98ull; uint64_t v = LD64(ea); x24 = (uint64_t)(v); }
    { uint64_t ea = x24 + 0x11d0ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de890ull; c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; f_70002ef4f0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x1580ull; uint64_t v = LD64(ea); x1 = (uint64_t)(v); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x30 = 0x70002de89cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_70002ef8c0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x30 = 0x70002de8a0ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x40ull);
    x30 = 0x70002de8a8ull; c->x[1] = x1; c->x[30] = x30; f_70002d8db0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x24 = (uint64_t)(0ull | x0);
    x30 = 0x70002de8b0ull; c->x[24] = x24; c->x[30] = x30; f_70002eb850(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    x30 = 0x70002de8b4ull; c->x[30] = x30; f_7000308600(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    c->x[8] = (uint32_t)(0x42ull);
    c->x[7] = (uint32_t)(0u | 0x10ull);
    x1 = (uint32_t)(0u | (uint32_t)x26);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[3] = (uint64_t)(0ull | c->x[23]);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)c->x[8]); }
    c->x[4] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[5] = (uint32_t)(0u | (uint32_t)c->x[19]);
    c->x[6] = (uint64_t)(0ull | c->x[25]);
    x30 = 0x70002de8dcull; c->x[1] = x1; c->x[30] = x30; f_70002fa4b0(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    { uint64_t ea = x24 + 0x0ull; ST64(ea, x0); }
    x0 = (uint32_t)(0u | (uint32_t)c->x[21]);
    x1 = (uint64_t)(0ull | x24);
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x24 = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x26 = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x70ull);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_70002eb020(c);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002de908ull);
    c->x[0] = x0; c->x[1] = x1; c->x[24] = x24; c->x[26] = x26; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70002de90cull);
}

void f_70002fa4b0(Cpu *c) {
    FN_ENTER(0x70002fa4b0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12], sp_ = c->sp;
    { uint64_t ea = sp_ - 80; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x40ull);
    c->x[24] = (uint32_t)(0u | (uint32_t)c->x[1]);
    c->x[1] = (uint32_t)(0x58ull);
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[7]);
    c->x[20] = (uint64_t)(0ull | c->x[6]);
    c->x[21] = (uint32_t)(0u | (uint32_t)c->x[4]);
    c->x[22] = (uint64_t)(0ull | c->x[3]);
    c->x[23] = (uint32_t)(0u | (uint32_t)c->x[2]);
    c->x[26] = (uint32_t)((uint32_t)c->x[5] & 0xffffull);
    c->x[30] = 0x70002fa4ecull; c->sp = sp_; f_70002d8db0(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x11 = c->x[11]; x12 = c->x[12];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x498ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x6210ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    x10 = (uint32_t)(0u + (uint32_t)c->x[19] * (uint32_t)c->x[23]);
    x12 = (uint64_t)(0x70002fc000ull);
    x12 = (uint64_t)(x12 + 0x100ull);
    c->x[14] = (uint64_t)(c->x[24] & 0xffull);
    (void)(fsub32(&F, (uint32_t)c->x[26], 0x1ull));
    c->x[13] = (uint64_t)(0x70002fc000ull);
    c->x[13] = (uint64_t)(c->x[13] + 0x1d0ull);
    { uint64_t ea = x11 + 0x0ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x12); }
    { uint64_t ea = x0 + 0x20ull; ST64(ea, x10); }
    x10 = (uint64_t)(0x7000cce000ull);
    { uint64_t ea = x10 + 0xf60ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    c->x[9] = (uint32_t)(0u | (uint32_t)c->x[19]);
    x12 = (uint32_t)(0u | 0x1ull);
    x11 = (uint64_t)(c->x[20] - x11);
    { uint64_t ea = x0 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = x0 + 16; ST64(ea, x11); ST64(ea + 8, c->x[9]); }
    { uint64_t ea = x10 + (c->x[14] << 2); uint64_t v = LD32(ea); c->x[9] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x6210ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    x11 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)x12 : (uint32_t)((uint32_t)x12 + 1));
    { uint64_t ea = x0 + 48; ST32(ea, (uint32_t)x11); ST32(ea + 4, (uint32_t)c->x[9]); }
    c->x[9] = (uint32_t)(0x6c88ull);
    c->x[25] = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x28ull; ST64(ea, c->x[13]); }
    { uint64_t ea = x0 + 72; ST32(ea, (uint32_t)c->x[21]); ST32(ea + 4, 0u); }
    c->x[1] = (uint64_t)(x0 + 0x38ull);
    x0 = (uint64_t)(x8 + c->x[9]);
    c->x[19] = (uint64_t)(c->x[22] - x10);
    c->x[30] = 0x70002fa570ull; c->x[0] = x0; c->x[8] = x8; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; f_700032b2dc(c); x0 = c->x[0]; x8 = c->x[8]; x10 = c->x[10]; x11 = c->x[11]; x12 = c->x[12];
    { uint64_t ea = c->x[25] + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[19] + x8);
    { uint64_t ea = c->x[25] + 0x38ull; ST64(ea, x8); }
    { uint64_t ea = c->x[25] + 0x50ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | c->x[25]);
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 80; c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    c->x[0] = x0; c->x[8] = x8; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; c->sp = sp_; rt_udf(c, 0x70002fa59cull);
}

void f_70054f7e08(Cpu *c) {
    FN_ENTER(0x70054f7e08ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x30ull);
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x20 = (uint32_t)(VS32(0));
    x19 = (uint64_t)(0ull | x0);
    x9 = (uint32_t)(0xfdaull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x4dc90000ull);
    x8 = (uint32_t)((uint32_t)x20 & 0x7fffffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f7e84; }
    x8 = (uint64_t)(0x7005a13000ull);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    { uint64_t ea = x8 + 0x288ull; c->v[1] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x118ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 1, 0, 1);
    fp_op_d(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x8 + 0x680ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = x8 + 0x120ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x2f0ull; c->v[3] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 2, 1, 2);
    x0 = (uint32_t)(toint_d(c, VSF64(1), 3, 0, 32, 0));
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    fp_op_d(c, FOP_MUL, 2, 1, 3);
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    goto L_70054f7ed8;
L_70054f7e84:;
    x9 = (uint32_t)(ROR32((uint32_t)x8, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x9, 0xffull));
    if (fc_sub32(&F, CC_CC)) { goto L_70054f7ea0; }
    fp_op_s(c, FOP_SUB, 0, 0, 0);
    x0 = (uint32_t)(0u | 0u);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    goto L_70054f7ed8;
L_70054f7ea0:;
    c->x[2] = (uint32_t)((uint32_t)x9 - 0x96ull);
    x0 = (uint64_t)(sp_ + 0x8ull);
    x8 = (uint32_t)((uint32_t)x8 - ((uint32_t)c->x[2] << 23));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->v[0] = (uint32_t)x8;
    c->x[4] = (uint32_t)(0u | 0u);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, VS64(0)); }
    c->x[30] = 0x70054f7ec8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; f_7005540140(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = sp_ + 0x0ull; c->v[0] = LD64(ea); }
    if (((x20 >> 31) & 1) == 0) { goto L_70054f7ed8; }
    c->v[0] = VS64(0) ^ 0x8000000000000000ull;
    x0 = (uint32_t)(0u - (uint32_t)x0);
L_70054f7ed8:;
    { uint64_t ea = x19 + 0x0ull; ST64(ea, VS64(0)); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x30ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; rt_udf(c, 0x70054f7eecull);
}

void f_70054f8de8(Cpu *c) {
    FN_ENTER(0x70054f8de8ull);
    uint64_t x8 = c->x[8], x9 = c->x[9];
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 1, 0, 0);
    x9 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x218ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x9 + 0x1a8ull; c->v[4] = LD64(ea); }
    { uint64_t ea = x8 + 0x740ull; c->v[3] = LD64(ea); }
    x8 = (uint64_t)(0x7005a12000ull);
    fp_op_d(c, FOP_MUL, 2, 1, 2);
    fp_op_d(c, FOP_MUL, 5, 1, 1);
    fp_op_d(c, FOP_MUL, 6, 1, 4);
    { uint64_t ea = x8 + 0xe60ull; c->v[4] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 2, 2, 3);
    fp_op_d(c, FOP_MUL, 3, 1, 0);
    fp_op_d(c, FOP_ADD, 1, 6, 4);
    fp_op_d(c, FOP_MUL, 2, 3, 2);
    fp_op_d(c, FOP_MUL, 3, 3, 5);
    fp_op_d(c, FOP_ADD, 0, 2, 0);
    fp_op_d(c, FOP_MUL, 2, 3, 1);
    fp_op_d(c, FOP_ADD, 0, 2, 0);
    FP_SETS(0, simd_d2s(c, VSF64(0)));
    c->x[8] = x8; c->x[9] = x9; return;
}

void f_70054f74e0(Cpu *c) {
    FN_ENTER(0x70054f74e0ull);
    uint64_t x8 = c->x[8], x9 = c->x[9];
    x8 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 0, 0, 0);
    x9 = (uint64_t)(0x7005a13000ull);
    c->v[1] = 0x3ff0000000000000ull;
    { uint64_t ea = x8 + 0x498ull; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x9 + 0x88ull; c->v[3] = LD64(ea); }
    x9 = (uint64_t)(0x7005a13000ull);
    fp_op_d(c, FOP_MUL, 4, 0, 0);
    { uint64_t ea = x8 + 0xa80ull; c->v[5] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 2, 0, 2);
    { uint64_t ea = x9 + 0x398ull; c->v[6] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 3, 0, 3);
    fp_op_d(c, FOP_ADD, 2, 2, 5);
    fp_op_d(c, FOP_MUL, 5, 4, 6);
    fp_op_d(c, FOP_ADD, 1, 3, 1);
    fp_op_d(c, FOP_MUL, 3, 0, 4);
    fp_op_d(c, FOP_ADD, 1, 1, 5);
    fp_op_d(c, FOP_MUL, 0, 3, 2);
    fp_op_d(c, FOP_ADD, 0, 1, 0);
    FP_SETS(0, simd_d2s(c, VSF64(0)));
    c->x[8] = x8; c->x[9] = x9; return;
}

void f_700553ff10(Cpu *c) {
    FN_ENTER(0x700553ff10ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9c0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9c0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_700553fef0(Cpu *c) {
    FN_ENTER(0x700553fef0ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9b0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9b0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_70054f6928(Cpu *c) {
    FN_ENTER(0x70054f6928ull);
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x20ull);
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x9 = (uint32_t)(VS32(0));
    x10 = (uint32_t)(0xfdaull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x3f490000ull);
    x8 = (uint32_t)((uint32_t)x9 & 0x7fffffffull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6988; }
    x9 = (uint32_t)(ROR32((uint32_t)x8, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x9, 0x72ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f69c4; }
    x9 = (uint64_t)(0x70059f5000ull);
    x10 = (uint64_t)(0x70059f5000ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x800000ull));
    { uint64_t ea = x9 + 0xa88ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x10 + 0x500ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 1, 0, 1);
    fp_op_s(c, FOP_ADD, 2, 0, 2);
    c->v[1] = fc_sub32(&F, CC_CC) ? VS32(1) : VS32(2);
    { uint64_t ea = sp_ + 0x4ull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6988:;
    x10 = (uint32_t)(0x53d1ull);
    x9 = (uint32_t)(ROR32((uint32_t)x9, 31) & 0x1ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x407b0000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f69d8; }
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x10 = (uint32_t)(0xcbe3ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40160000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6a0c; }
    if ((uint32_t)x9 == 0) { goto L_70054f6aa0; }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x4f8ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    goto L_70054f6aec;
L_70054f69c4:;
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x30 = 0x70054f69ccull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f69d8:;
    x10 = (uint32_t)(0x31d5ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40e20000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6a30; }
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x10 = (uint32_t)(0xeddfull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40af0000ull);
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f6a4c; }
    if ((uint32_t)x9 == 0) { goto L_70054f6abc; }
    x8 = (uint64_t)(0x7005a12000ull);
    { uint64_t ea = x8 + 0x8e8ull; c->v[1] = LD64(ea); }
    goto L_70054f6aa8;
L_70054f6a0c:;
    x8 = (uint64_t)(0x70059f2000ull);
    x8 = (uint64_t)(x8 + 0x2b0ull);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)x9 << 3); c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 1, 0);
L_70054f6a1c:;
    c->v[0] = VS64(0) ^ 0x8000000000000000ull;
    x30 = 0x70054f6a24ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6a30:;
    x8 = (uint32_t)(ROR32((uint32_t)x8, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_CC)) { goto L_70054f6a6c; }
    fp_op_s(c, FOP_SUB, 0, 0, 0);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6a4c:;
    x8 = (uint64_t)(0x70059f2000ull);
    x8 = (uint64_t)(x8 + 0x2a0ull);
    { uint64_t ea = x8 + ((uint64_t)(uint32_t)x9 << 3); c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 1, 0);
    x30 = 0x70054f6a60ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6a6c:;
    c->x[0] = (uint64_t)(sp_ + 0x8ull);
    x30 = 0x70054f6a74ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff10(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)c->x[0] & 0x3ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054f6acc; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054f6ad4; }
    if ((uint32_t)x8 != 0) { goto L_70054f6ae8; }
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    x30 = 0x70054f6a94ull; c->x[8] = x8; c->x[30] = x30; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6aa0:;
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x110ull; c->v[1] = LD64(ea); }
L_70054f6aa8:;
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    x30 = 0x70054f6ab0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6abc:;
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x348ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    goto L_70054f6aec;
L_70054f6acc:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    goto L_70054f6a1c;
L_70054f6ad4:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    x30 = 0x70054f6adcull; c->x[8] = x8; c->x[30] = x30; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054f6ae8:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
L_70054f6aec:;
    x30 = 0x70054f6af0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    c->v[0] = VS32(0) ^ 0x80000000u;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_700553ff00(Cpu *c) {
    FN_ENTER(0x700553ff00ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9b8ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9b8ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_70005c8010(Cpu *c) {
    FN_ENTER(0x70005c8010ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7000cc8000ull);
    { uint64_t ea = x16 + 0x98ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x98ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}
