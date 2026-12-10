void f_70001aa850(Cpu *c) {
    FN_ENTER(0x70001aa850ull);
    catherine_native_boss_feedback_reset(c->x[0]);qa_boss_feedback_reset(c->x[0]);
    uint64_t x0 = c->x[0], x8 = c->x[8];
    { uint64_t ea = x0 + 0x8ull; ST32(ea, 0u); }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x200ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5b0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x28ull; ST32(ea, 0u); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x10ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xef8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x50ull; ST32(ea, 0u); }
    { uint64_t ea = x0 + 0x18ull; ST32(ea, 0u); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 48; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x0 + 0x20ull; ST64(ea, x8); }
    { uint64_t ea = x0 + 0x48ull; ST64(ea, x8); }
    x8 = (uint64_t)(0ull | 0xffffffff00000000ull);
    { uint64_t ea = x0 + 108; ST64(ea, x8); }
    x8 = (uint32_t)(0xbull);
    { uint64_t ea = x0 + 88; ST64(ea, 0ull); ST64(ea + 8, 0ull); }
    { uint64_t ea = x0 + 0x78ull; ST64(ea, x8); }
    c->x[8] = x8; return;
}
void f_70001aa8b0(Cpu *c) {
    FN_ENTER(0x70001aa8b0ull);
    catherine_native_boss_feedback_reset(c->x[0]);qa_boss_feedback_reset(c->x[0]);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x200ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x30 = 0x70001aa8d0ull; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x70001aa8dcull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_70001aa90c; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70001aa8f0ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_70001aa90c; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aa8fc:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aa918; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aa8fc; }
L_70001aa90c:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70001aa918:;
    { uint64_t ea = x19 + 0x28ull; ST8(ea, 0u); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001aa928ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001aa92cull);
}
void f_70001aa930(Cpu *c) {
    FN_ENTER(0x70001aa930ull);
    catherine_native_boss_feedback_reset(c->x[0]);qa_boss_feedback_reset(c->x[0]);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x20); ST64(ea + 8, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x200ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x0 + 0x0ull; ST64(ea, x8); }
    x30 = 0x70001aa954ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x70001aa960ull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_70001aa990; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70001aa974ull; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x0 == 0) { goto L_70001aa990; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aa980:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aa9a0; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aa980; }
L_70001aa990:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 32; x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->nzcv = fnz_sub64(&F); c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700009ce90(c);
L_70001aa9a0:;
    { uint64_t ea = x20 + 0x28ull; ST8(ea, 0u); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 32; x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->nzcv = fnz_sub64(&F); c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700009ce90(c);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001aa9b4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001aa9b8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001aa9bcull);
}
void f_70001aaa60(Cpu *c) {
    FN_ENTER(0x70001aaa60ull);
    catherine_native_boss_feedback_reset(c->x[0]);qa_boss_feedback_reset(c->x[0]);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], sp_ = c->sp;
    { uint64_t ea = sp_ - 48; ST64(ea, c->x[21]); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x20ull);
    x19 = (uint64_t)(0ull | x0);
    c->x[30] = 0x70001aaa78ull; c->x[19] = x19; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    c->x[30] = 0x70001aaa84ull; c->x[0] = x0; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001aab14; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x20 = (uint64_t)(0ull | x0);
    c->pc = x8; c->x[30] = 0x70001aaa98ull; c->x[8] = x8; c->x[20] = x20; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001aab14; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aaaa4:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aaab8; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aaaa4; }
    goto L_70001aab14;
L_70001aaab8:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[21] = (uint32_t)(0u | 0x1ull);
    c->pc = x8; c->x[30] = 0x70001aaad0ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001aab14; }
    { uint64_t ea = x20 + 0x58ull; ST8(ea, (uint32_t)c->x[21]); }
    { uint64_t ea = x19 + 0x28ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x68ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x70ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x74ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x30ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x78ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x34ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x98ull; ST8(ea, 0u); }
    { uint64_t ea = x20 + 0x9cull; ST32(ea, 0u); }
    { uint64_t ea = x20 + 0x7cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x20 + 0x28ull; ST8(ea, 0u); }
    { uint64_t ea = x20 + 0x40ull; ST32(ea, 0u); }
    { uint64_t ea = x20 + 0x38ull; ST64(ea, 0ull); }
L_70001aab14:;
    { uint64_t ea = x19 + 0x28ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x50ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x58ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 56; uint64_t a = LD32(ea), b = LD32(ea + 4); x8 = (uint64_t)(a); x9 = (uint64_t)(b); }
    { uint64_t ea = x19 + 96; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x68ull; ST32(ea, 0u); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aab44ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    x9 = (uint32_t)(0xbull);
    { uint64_t ea = x19 + 0x78ull; ST32(ea, (uint32_t)x9); }
    x9 = (uint64_t)(0ull | 0x3f80000000000000ull);
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x70ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x18ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 128; ST64(ea, 0ull); ST64(ea + 8, x9); }
    x9 = (uint64_t)(0ull | 0x3f8000003f800000ull);
    { uint64_t ea = x19 + 0x90ull; ST64(ea, x9); }
    { uint64_t ea = x19 + 0x98ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 48; c->x[21] = (uint64_t)(v); }
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; rt_udf(c, 0x70001aab7cull);
}
void f_70001aab80(Cpu *c) {
    FN_ENTER(0x70001aab80ull);
    uint64_t native_caller=c->x[30],native_color_owner=c->x[0],native_color_model=0,native_color_block=0;uint32_t native_color_dirty=0;uint32_t native_current=0,native_target=0,native_gain=0,native_have=0;
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x21 = c->x[21], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xe0ull);
    { uint64_t ea = sp_ + 0x50ull; ST64(ea, VS64(12)); }
    { uint64_t ea = sp_ + 96; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 112; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 160; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 176; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 208; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0xd0ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; c->x[30] = 0x70001aabc0ull; c->x[8] = x8; c->x[19] = x19; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001ab3b8; }
    c->x[30] = 0x70001aabc8ull; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    c->x[30] = 0x70001aabd4ull; c->x[0] = x0; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001ab3b8; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x21 = (uint64_t)(0ull | x0);
    c->pc = x8; c->x[30] = 0x70001aabe8ull; c->x[8] = x8; c->x[21] = x21; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001ab3b8; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aabf4:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aac08; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aabf4; }
    goto L_70001ab3b8;
L_70001aac08:;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001aac10ull; c->x[0] = x0; c->x[8] = x8; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001ab3b8; }
    { uint64_t ea = x0 + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    if (((x8 >> 31) & 1) != 0) { goto L_70001ab3b8; }
    c->x[20] = (uint64_t)(0ull | x19);
    { uint64_t ea = c->x[20] + 16; uint64_t v = LD64(ea); c->x[20] = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 104; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->x[23] = (uint32_t)((uint32_t)x9 - (uint32_t)c->x[10]);
    c->pc = x8; c->x[30] = 0x70001aac40ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x1ull));
    if (fc_sub32(&F, CC_GT)) { goto L_70001aac80; }
    if (((x0 >> 0) & 1) != 0) { goto L_70001aac80; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aac60ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001aac78; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aac78ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001aac78:;
    x8 = (uint32_t)(0u | (uint32_t)c->x[23]);
    goto L_70001aac98;
L_70001aac80:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; c->x[30] = 0x70001aac94ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    x8 = (uint32_t)(0u | 0u);
L_70001aac98:;
    { uint64_t ea = x19 + 0x70ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x21 + 0x6aull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x5cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x70ull; c->v[9] = LD32(ea); }
    { uint64_t ea = x21 + 0x40ull; c->v[8] = LD32(ea); } c->v[8]=catherine_native_boss_feedback_current_bits(c,x19,x21,native_caller,VS32(8));
    { uint64_t ea = x21 + 0x68ull; uint64_t v = LD8(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x6bull; uint64_t v = LD8(ea); c->x[27] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x69ull; uint64_t v = LD8(ea); c->x[26] = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aacccull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (((x0 >> 0) & 1) == 0) { goto L_70001aad10; }
    c->x[1] = (uint32_t)(0u | 0x100ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aace4ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001aad8c; }
    { uint64_t ea = x19 + 0x74ull; c->v[10] = LD32(ea); }
    c->x[30] = 0x70001aacf0ull; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(10), VSF32(0));
    if (fc_nz(&F, CC_PL)) { goto L_70001ab458; }
    c->x[28] = (uint32_t)(0u | 0u);
    c->x[25] = (uint32_t)(0u | 0x10ull);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
    goto L_70001aad9c;
L_70001aad10:;
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aad1cull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001aad38; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x800ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aad34ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) == 0) { goto L_70001ab46c; }
L_70001aad38:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(8), VSF32(0));
    if (fc_nz(&F, CC_HI)) { goto L_70001aad4c; }
    { uint64_t ea = x19 + 0x68ull; c->v[8] = LD32(ea); }
L_70001aad4c:;
    c->x[28] = (uint32_t)(0u | 0x1ull);
    c->x[25] = (uint32_t)(0u | 0x6ull);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001aad9c; }
L_70001aad5c:;
    if (((c->x[25] >> 0) & 1) != 0) { goto L_70001aad6c; }
    if (((c->x[25] >> 1) & 1) != 0) { goto L_70001aadb8; }
    c->x[23] = (uint64_t)(x19 + 0x53ull);
    goto L_70001aadd4;
L_70001aad6c:;
    c->x[23] = (uint64_t)(0ull | x19);
    { uint64_t ea = c->x[23] + 83; ST8(ea, 0u); c->x[23] = ea; }
    { uint64_t ea = c->x[23] + 13; ST32(ea, 0u); }
    if ((uint32_t)c->x[27] != 0) { goto L_70001aadd4; }
    F.nz = cmp_s(c, VSF32(9), 0);
    if (fc_nz(&F, CC_NE)) { goto L_70001aadd4; }
    { uint64_t ea = x21 + 0x58ull; ST8(ea, 0u); }
    goto L_70001aadd4;
L_70001aad8c:;
    c->x[28] = (uint32_t)(0u | 0u);
    c->x[25] = (uint32_t)(0x21ull);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
L_70001aad9c:;
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aae8c; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x58ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aae94; }
    goto L_70001aae74;
L_70001aadb8:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x58ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x2bull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x53ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[23] = (uint64_t)(x19 + 0x53ull);
    { uint64_t ea = x19 + 0x60ull; ST32(ea, (uint32_t)x8); }
L_70001aadd4:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001aade8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x0 >> 0) & 1) == 0) { goto L_70001aae04; }
    x9 = (uint32_t)((uint32_t)x8 - (uint32_t)c->x[27]);
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    x9 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x9 + 0xaf8ull; c->v[1] = LD32(ea); }
    goto L_70001aae20;
L_70001aae04:;
    x9 = (uint32_t)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)c->x[27])));
    FP_SETS(0, fromint_s(c, (uint32_t)x9, 32, 0, 0));
    if (fc_sub32(&F, CC_CS)) { goto L_70001aae18; }
    c->v[1] = 0x3f000000ull;
    goto L_70001aae20;
L_70001aae18:;
    x9 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0x198ull; c->v[1] = LD32(ea); }
L_70001aae20:;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x9 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    c->v[0] = VS32(0) & ~0x80000000u;
    c->v[2] = 0x3f800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(2));
    { uint64_t ea = x19 + 0x60ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 0, 9);
    x9 = (uint32_t)((uint32_t)c->x[27] + (uint32_t)x9);
    c->x[27] = (uint32_t)((fc_nz(&F, CC_MI)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x198ull; c->v[3] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(0), VSF32(9));
    c->v[4] = 0x3f000000ull;
    c->v[3] = fc_nz(&F, CC_LT) ? VS32(4) : VS32(3);
    fp_op_s(c, FOP_MUL, 1, 1, 3);
    c->v[3] = VS32(1) & ~0x80000000u;
    F.nz = cmp_s(c, VSF32(3), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_70001aae88; }
    VW(vu64, 1, 9, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aae94; }
L_70001aae74:;
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001ab020; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x28ull; ST8(ea, (uint32_t)x8); }
    goto L_70001ab040;
L_70001aae88:;
    fp_op_s(c, FOP_ADD, 9, 9, 1);
L_70001aae8c:;
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001aae74; }
L_70001aae94:;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001aae9cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700008bdb0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    c->x[23] = (uint64_t)(0ull | x0);
    if (x0 == 0) { goto L_70001aaed4; }
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[23]);
    c->pc = x8; c->x[30] = 0x70001aaeb4ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (x0 == 0) { goto L_70001aaed0; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x658ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70001aaec0:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70001aaed4; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70001aaec0; }
L_70001aaed0:;
    c->x[23] = (uint64_t)(0ull | 0ull);
L_70001aaed4:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 64; ST64(ea, x8); ST64(ea + 8, 0ull); }
    { uint64_t ea = c->x[22] + 0x358ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001aaf84; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[22] + 0x350ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    c->x[1] = (uint64_t)(sp_ + 0x20ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    c->x[30] = 0x70001aaf08ull; c->x[0] = x0; c->x[8] = x8; f_700008b170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = sp_ + 0x30ull; c->v[0] = LD128(ea); }
    c->v[1] = 0u;
    x8 = (uint64_t)(0x7000cc9000ull);
    ((sa32 *)&c->v[0])[3] = ((sa32 *)&c->v[1])[0];
    { uint64_t ea = x8 + 0xc30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    x8 = (uint32_t)(0u | 0x3f800000ull);
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint64_t)(sp_ + 0x40ull);
    x0 = (uint64_t)(0ull | c->x[23]);
    c->x[3] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x10ull; ST128(ea, c->v[0]); }
    { uint64_t ea = sp_ + 0x1cull; ST32(ea, (uint32_t)x8); }
    c->x[30] = 0x70001aaf44ull; c->x[0] = x0; c->x[8] = x8; f_700007ff60(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = sp_ + 0x48ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x69cull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8 + 0xeccull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = x8 + 0x6a0ull; c->v[1] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = sp_ + 0x48ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x4cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8 + 0xbbcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, VS32(0)); }
L_70001aaf84:;
    { uint64_t ea = sp_ + 0x48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x21 + 0x38ull; ST64(ea, x8); }
    if (((c->x[25] >> 2) & 1) != 0) { goto L_70001aafd0; }
    if (((c->x[25] >> 3) & 1) == 0) { goto L_70001aafe0; }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x28ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x41200000ull);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, (uint32_t)x8); }
    if (((c->x[25] >> 4) & 1) == 0) { goto L_70001aafe4; }
L_70001aafa8:;
    F.nz = cmp_s(c, VSF32(8), 0);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, 0u); }
    if (fc_nz(&F, CC_NE)) { goto L_70001aafe8; }
    { uint64_t ea = x21 + 0x28ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xffffeeffull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    { uint64_t ea = x19 + 0x18ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)c->x[28] != 0) { goto L_70001aafec; }
    goto L_70001ab430;
L_70001aafd0:;
    F.nz = cmp_s(c, VSF32(8), 0);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, 0u); }
    if (fc_nz(&F, CC_NE)) { goto L_70001aafe0; }
    { uint64_t ea = x21 + 0x28ull; ST8(ea, 0u); }
L_70001aafe0:;
    if (((c->x[25] >> 4) & 1) != 0) { goto L_70001aafa8; }
L_70001aafe4:;
    if (((c->x[25] >> 5) & 1) != 0) { goto L_70001ab3e4; }
L_70001aafe8:;
    if ((uint32_t)c->x[28] == 0) { goto L_70001ab430; }
L_70001aafec:;
    { uint64_t ea = x19 + 0x68ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 0, 8);
L_70001aaff4:;
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[2] = LD32(ea); }
L_70001aaffc:;
    native_current=VS32(8);native_target=VS32(0);native_gain=VS32(2);native_have=1;
    fp_op_s(c, FOP_MUL, 1, 1, 2);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x89cull; c->v[3] = LD32(ea); }
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    c->v[2] = VS32(1) & ~0x80000000u;
    fp_op_s(c, FOP_ADD, 1, 8, 1);
    F.nz = cmp_s(c, VSF32(2), VSF32(3));
    c->v[8] = fc_nz(&F, CC_MI) ? VS32(0) : VS32(1);
    if ((uint32_t)x8 == 0) { goto L_70001ab038; }
L_70001ab020:;
    { uint64_t ea = sp_ + 0x5cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[24] = (uint32_t)(((uint32_t)c->x[24] & 0xffff0000ull) | ((((uint32_t)c->x[24] & 0xffff00ffull) | (ROR32((uint32_t)c->x[26], 24) & 0xff00ull)) & 0xffffull));
    c->x[24] = (uint32_t)(((uint32_t)c->x[24] & 0xff000000ull) | ((((uint32_t)c->x[24] & 0xff00ffffull) | (ROR32((uint32_t)x8, 16) & 0xff0000ull)) & 0xffffffull));
    c->x[24] = (uint32_t)(((uint32_t)c->x[24] & 0x0ull) | ((((uint32_t)c->x[24] & 0xffffffull) | (ROR32((uint32_t)c->x[27], 8) & 0xff000000ull)) & 0xffffffffull));
    { uint64_t ea = x21 + 0x68ull; ST32(ea, (uint32_t)c->x[24]); }
    { uint64_t ea = x21 + 0x70ull; ST32(ea, VS32(9)); }
L_70001ab038:;
    { uint64_t ea = x21 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70001ab044; }
L_70001ab040:;
    { uint64_t ea = x21 + 0x40ull; ST32(ea, VS32(8)); }
    if(native_have){catherine_native_boss_feedback_note(c,x19,x21,native_caller,native_current,native_target,native_gain,VS32(8));qa_boss_feedback_note(c,x19,x21,native_caller,native_current,native_target,native_gain,VS32(8));}
L_70001ab044:;
    { uint64_t ea = x19 + 0x6cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    if (fc_sub32(&F, CC_LE)) { goto L_70001ab114; }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x6cull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_70001ab11c; }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u) && !catherine_timing_tick())
        goto L_70001ab11c;
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x98ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab07cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001ab11c; }
    { uint64_t ea = x19 + 0x98ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0xffffffffffff8889ull);
    x9 = (uint64_t)((x9 & 0xffffffff0000ffffull) | 0x88880000ull);
    x9 = (uint64_t)(0ull + x8 * x9);
    x9 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    c->x[10] = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x9 >> 31) & 1)) & 0xe0000000ull) | (ROR32((uint32_t)x9, 3) & 0x1fffffffull));
    x9 = (uint32_t)((uint32_t)c->x[10] + ((uint32_t)x9 >> 31));
    x9 = (uint32_t)((uint32_t)x9 - ((uint32_t)x9 << 4));
    (void)(fadd32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_add32(&F, CC_NE)) { goto L_70001ab0c8; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    c->v[1] = 0u;
    c->v[2] = 0x3f000000ull;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab0c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_7000118790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_70001ab0c8:;
    x9 = (uint32_t)(0x8889ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x88880000ull);
    x9 = (uint64_t)(0ull + (uint64_t)((int64_t)(int32_t)(uint32_t)x8 * (int64_t)(int32_t)(uint32_t)x9));
    x9 = (uint64_t)(ROR64(x9, 32) & 0xffffffffull);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    c->x[10] = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x9 >> 31) & 1)) & 0xe0000000ull) | (ROR32((uint32_t)x9, 3) & 0x1fffffffull));
    x9 = (uint32_t)((uint32_t)c->x[10] + ((uint32_t)x9 >> 31));
    x9 = (uint32_t)((uint32_t)x9 - ((uint32_t)x9 << 4));
    x8 = (uint32_t)((uint32_t)x8 + (uint32_t)x9);
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab11c; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[2] = LD32(ea); }
    c->v[1] = 0u;
    x0 = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab110ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_7000118790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    goto L_70001ab11c;
L_70001ab114:;
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x98ull; ST32(ea, (uint32_t)x8); }
L_70001ab11c:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x400ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab130ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001ab3b8; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc88ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x5c0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001ab3b8; }
    c->x[24] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x164ull; uint64_t v = LD32(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x168ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[24] + 0xc90ull; uint64_t v = LD64(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_70001ab19c; }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x8 = (uint64_t)(sp_ + 0x20ull);
    c->x[1] = (uint64_t)(x8 + 0x8ull);
    c->x[2] = (uint64_t)(x8 + 0xcull);
    c->x[3] = (uint64_t)(x8 + 0x10ull);
    c->x[30] = 0x70001ab19cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_70001b50a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
L_70001ab19c:;
    { uint64_t ea = x19 + 0x7cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x8, 0x9ull));
    if (fc_add32(&F, CC_LT)) { goto L_70001ab3b8; }
    c->x[25] = (uint32_t)(0u - (uint32_t)x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[12] = LD32(ea); }
    c->v[12]=qa_boss_color_gain(c,native_color_owner,native_caller,VS32(12));
    c->v[9] = 0x40a00000ull;
    c->v[10] = 0xbe000000ull;
    c->v[11] = 0x3f800000ull;
    c->v[8] = 0u;
    c->x[26] = (uint32_t)((uint32_t)c->x[20] - 0x3ull);
    c->x[27] = (uint32_t)(0x8260ull);
    c->x[27] = (uint32_t)((c->x[27] & 0xffffffff0000ffffull) | 0x70000ull);
L_70001ab1d0:;
    { uint64_t ea = sp_ + 0x2cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x19 = (uint32_t)((uint32_t)c->x[23] - (uint32_t)c->x[25]);
    (void)(fsub32(&F, (uint32_t)x19, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LT)) { goto L_70001ab3ac; }
    c->x[28] = (uint32_t)(0u | 0u);
L_70001ab1e4:;
    c->x[20] = (uint32_t)((uint32_t)c->x[26] + (uint32_t)c->x[28]);
    (void)(fsub32(&F, (uint32_t)c->x[25], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70001ab2a8; }
    x21 = (uint32_t)(0u | 0u);
L_70001ab1f4:;
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[27]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[4] = (uint64_t)(sp_ + 0x40ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST8(ea, 0u); }
    c->x[30] = 0x70001ab214ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; f_70001b4f50(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) == 0) { goto L_70001ab298; }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    if (x8 == 0) { goto L_70001ab298; }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001ab298; }
    native_color_model=x0;native_color_block=x8;
    c->x[30] = 0x70001ab234ull; c->x[0] = x0; c->x[8] = x8; f_7000089120(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 8; u128 a = LD32(ea), b = LD32(ea + 4); c->v[0] = a; c->v[1] = b; }
    fp_op_s(c, FOP_SUB, 3, 11, 0);
    fp_op_s(c, FOP_MUL, 3, 3, 12);
    fp_op_s(c, FOP_ADD, 0, 3, 0);
    { uint64_t ea = x0 + 0x10ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x0 + 0x14ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_SUB, 0, 8, 1);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = sp_ + 0xcull; ST32(ea, VS32(0)); }
    fp_op_s(c, FOP_SUB, 0, 8, 2);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 0, 2);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xecull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | 0x20000000ull);
    { uint64_t ea = x8 + 0xecull; ST32(ea, (uint32_t)x9); }
    native_color_dirty=(uint32_t)x9;
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab298ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700015cc70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    qa_boss_color_sink(c,native_color_block,native_color_model,sp_+8,0x70001ab298ULL,native_color_dirty);
L_70001ab298:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x21, 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab1f4; }
    goto L_70001ab3a0;
L_70001ab2a8:;
    x21 = (uint32_t)(0u | 0u);
L_70001ab2ac:;
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + c->x[27]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[4] = (uint64_t)(sp_ + 0x40ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x21);
    c->x[2] = (uint32_t)(0u | (uint32_t)x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)c->x[20]);
    { uint64_t ea = sp_ + 0x40ull; ST8(ea, 0u); }
    c->x[30] = 0x70001ab2ccull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; f_70001b4f50(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) == 0) { goto L_70001ab394; }
    { uint64_t ea = x0 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    if (x8 == 0) { goto L_70001ab394; }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_70001ab394; }
    native_color_model=x0;native_color_block=x8;
    c->x[30] = 0x70001ab2ecull; c->x[0] = x0; c->x[8] = x8; f_7000089120(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 16; uint64_t a = LD32(ea), b = LD32(ea + 4); x9 = (uint64_t)(a); c->x[10] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 16; ST32(ea, (uint32_t)x9); ST32(ea + 4, (uint32_t)c->x[10]); }
    c->x[30] = 0x70001ab300ull; c->x[8] = x8; c->x[9] = x9; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 9);
    { uint64_t ea = sp_ + 0x8ull; c->v[1] = LD32(ea); }
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x8 = (uint32_t)((uint32_t)x21 + (uint32_t)x8);
    x9 = (uint32_t)((uint32_t)x8 + 0x7ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    x9 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    x9 = (uint32_t)((uint32_t)x9 & 0xfffffff8ull);
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)x9);
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 0, 0));
    fp_op_s(c, FOP_SUB, 2, 11, 1);
    fp_op_s(c, FOP_MUL, 2, 2, 12);
    fp_op_s(c, FOP_ADD, 1, 1, 2);
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 0xcull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 0, 10);
    fp_op_s(c, FOP_ADD, 0, 3, 11);
    fp_op_s(c, FOP_SUB, 2, 0, 1);
    fp_op_s(c, FOP_MUL, 3, 2, 12);
    fp_op_s(c, FOP_ADD, 1, 1, 3);
    { uint64_t ea = sp_ + 0xcull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 0x10ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 0, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, VS32(0)); }
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xecull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | 0x20000000ull);
    { uint64_t ea = x8 + 0xecull; ST32(ea, (uint32_t)x9); }
    native_color_dirty=(uint32_t)x9;
    { uint64_t ea = c->x[22] + 0x18ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[1] = (uint64_t)(sp_ + 0x0ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70001ab394ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; f_700015cc70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    qa_boss_color_sink(c,native_color_block,native_color_model,sp_+8,0x70001ab394ULL,native_color_dirty);
L_70001ab394:;
    x21 = (uint32_t)((uint32_t)x21 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x21, 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab2ac; }
L_70001ab3a0:;
    c->x[28] = (uint32_t)((uint32_t)c->x[28] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[28], 0x10ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70001ab1e4; }
L_70001ab3ac:;
    (void)(fsub32(&F, (uint32_t)c->x[25], 0x9ull));
    c->x[25] = (uint32_t)((uint32_t)c->x[25] + 0x1ull);
    if (fc_sub32(&F, CC_LT)) { goto L_70001ab1d0; }
L_70001ab3b8:;
    { uint64_t ea = sp_ + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x50ull; c->v[12] = LD64(ea); }
    { uint64_t ea = sp_ + 96; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xe0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[21] = x21; c->sp = sp_; return;
L_70001ab3e4:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x100ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab3f8ull; c->x[0] = x0; c->x[8] = x8; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    if (((x0 >> 0) & 1) != 0) { goto L_70001ab41c; }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x100ull);
    { uint64_t ea = x19 + 0x18ull; ST32(ea, (uint32_t)x8); }
    c->x[30] = 0x70001ab40cull; c->x[8] = x8; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x0 + 0x6cull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x74ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x74ull; ST32(ea, VS32(0)); }
L_70001ab41c:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x21 + 0x28ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x41a00000ull);
    { uint64_t ea = x19 + 0x68ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)c->x[28] != 0) { goto L_70001aafec; }
L_70001ab430:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1000ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    c->pc = x8; c->x[30] = 0x70001ab444ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    { uint64_t ea = x19 + 0x68ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 0, 8);
    if (((x0 >> 0) & 1) == 0) { goto L_70001ab48c; }
    c->v[2] = 0x3f000000ull;
    goto L_70001aaffc;
L_70001ab458:;
    c->x[25] = (uint32_t)(0u | 0u);
    c->x[28] = (uint32_t)(0u | 0u);
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
    goto L_70001aad9c;
L_70001ab46c:;
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x2ull));
    x8 = (uint32_t)(0u | 0x6ull);
    x9 = (uint32_t)(0x9ull);
    c->x[28] = (uint32_t)(0u | 0u);
    c->x[25] = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    { uint64_t ea = x21 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_70001aad5c; }
    goto L_70001aad9c;
L_70001ab48c:;
    F.nz = cmp_s(c, VSF32(0), VSF32(8));
    if (fc_nz(&F, CC_GE)) { goto L_70001aaff4; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x198ull; c->v[2] = LD32(ea); }
    goto L_70001aaffc;
}
void f_700008c0a0(Cpu *c) {
    FN_ENTER(0x700008c0a0ull);
    Flags F = {0};
    uint32_t native_distortion_app_step=0; int native_distortion_reset=0, native_distortion_present=0; float native_distortion_values[3];
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x90ull);
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 80; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[22]); ST64(ea + 8, x21); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x80ull);
    { uint64_t ea = x0 + 0x40ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x0 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    F.nz = cmp_s(c, VSF32(0), 0);
    x19 = (uint64_t)(0ull | x0);
    if (fc_nz(&F, CC_GT)) F.nz = nz_sub32((uint32_t)x8, 0x0ull); else F.nz = 0x40000000ull;
    if (fc_nz(&F, CC_NE)) { goto L_700008c2d4; }
    c->x[20] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[20] + 0xf10ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700008c30c; }
    { uint64_t ea = x19 + 0x58ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700008c30c; }
    x8 = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = x8 + 0x2dcull; c->v[1] = LD32(ea); }
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
    { uint64_t ea = x19 + 0x70ull; c->v[8] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    if (fc_nz(&F, CC_EQ)) { goto L_700008c124; }
    native_distortion_reset=1;
    x8 = (uint64_t)(0x7000d02000ull);
    x8 = (uint64_t)(x8 + 0x2dcull);
    c->x[9] = (uint64_t)(0x70009f5000ull);
    c->x[10] = (uint32_t)(0u | 0x3f000000ull);
    { uint64_t ea = x8 + 0x8ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[9] + 0xc38ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, VS32(0)); }
L_700008c124:;
    x30 = 0x700008c128ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x1ull));
    x8 = (uint32_t)(0u | 0x70ull);
    c->x[9] = (uint32_t)(0x68ull);
    x8 = (uint64_t)((fc_logic32(&F, CC_EQ)) ? c->x[9] : (uint64_t)(x8));
    { uint64_t ea = x0 + x8; c->v[0] = LD32(ea); }
    native_distortion_app_step=VS32(0);
    F.nz = cmp_s(c, VSF32(0), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700008c1fc; }
    x8 = (uint64_t)(0x7000d02000ull);
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
    c->v[9] = 0x3f800000ull;
    /* Retain effect setup/output per-render; phase and random retargets use authored time. */
    if (!(!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) || catherine_timing_tick())) { goto L_700008c1fc; }
    { uint64_t ea = x8 + 0x2e4ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    F.nz = cmp_s(c, VSF32(1), VSF32(9));
    { uint64_t ea = x8 + 0x2e4ull; ST32(ea, VS32(1)); }
    if (fc_nz(&F, CC_LE)) { goto L_700008c1a8; }
    x21 = (uint64_t)(0x7000d02000ull);
    x21 = (uint64_t)(x21 + 0x2e4ull);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700008c178ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[10] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 10);
    { uint64_t ea = x21 + 0x4ull; ST32(ea, VS32(0)); }
    x30 = 0x700008c194ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 10);
    { uint64_t ea = x21 + 0x8ull; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + 0x7cull; c->v[0] = LD32(ea); }
L_700008c1a8:;
    x8 = (uint64_t)(0x70009f5000ull);
    { uint64_t ea = x8 + 0xc38ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    F.nz = cmp_s(c, VSF32(0), VSF32(9));
    { uint64_t ea = x8 + 0xc38ull; ST32(ea, VS32(0)); }
    if (fc_nz(&F, CC_LE)) { goto L_700008c1fc; }
    x21 = (uint64_t)(0x70009f5000ull);
    x21 = (uint64_t)(x21 + 0xc38ull);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700008c1d0ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[9] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    { uint64_t ea = x21 + 0x4ull; ST32(ea, VS32(0)); }
    x30 = 0x700008c1ecull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 9);
    { uint64_t ea = x21 + 0x8ull; ST32(ea, VS32(0)); }
L_700008c1fc:;
    native_distortion_present=catherine_native_distortion_values(c,x19,native_distortion_app_step,native_distortion_reset,native_distortion_values);
    x21 = (uint64_t)(0x7000d02000ull);
    x21 = (uint64_t)(x21 + 0x2e0ull);
    c->x[22] = (uint64_t)(0x70009f5000ull);
    c->x[22] = (uint64_t)(c->x[22] + 0xc38ull);
    { uint64_t ea = x21 + 0; u128 a = LD32(ea), b = LD32(ea + 4); if(native_distortion_present)b=catherine_distortion_bits(native_distortion_values[1]); c->v[0] = a; c->v[1] = b; }
    { uint64_t ea = x19 + 116; u128 a = LD32(ea), b = LD32(ea + 4); c->v[2] = a; c->v[3] = b; }
    fp_op_s(c, FOP_MUL, 9, 1, 3);
    { uint64_t ea = c->x[22] + 0x0ull; c->v[1] = LD32(ea); if(native_distortion_present)c->v[1]=catherine_distortion_bits(native_distortion_values[2]); }
    fp_op_s(c, FOP_MUL, 10, 3, 1);
    fp_op_s(c, FOP_DIV, 1, 9, 3);
    c->v[4] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 1, 1, 4);
    fp_op_s(c, FOP_DIV, 3, 10, 3);
    fp_op_s(c, FOP_ADD, 3, 3, 4);
    fp_op_s(c, FOP_ADD, 1, 1, 1);
    fp_op_s(c, FOP_MUL, 1, 1, 1);
    c->v[4] = 0x3f800000ull;
    /* Output the retained UV phase on intermediate renders. */
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) || catherine_timing_tick()) fp_op_s(c, FOP_ADD, 0, 2, 0);
    { uint64_t ea = x21 + 0x0ull; ST32(ea, VS32(0)); }
    /* Re-read the post-authored phase base; presentation changes only v0. */
    if (native_distortion_present && catherine_native_distortion_values(c,x19,native_distortion_app_step,native_distortion_reset,native_distortion_values))
        c->v[0]=catherine_distortion_bits(native_distortion_values[0]);
    fp_op_s(c, FOP_SUB, 11, 4, 1);
    fp_op_s(c, FOP_ADD, 1, 3, 3);
    fp_op_s(c, FOP_MUL, 6, 1, 1);
    { uint64_t ea = x19 + 0x6bull; c->v[1] = LD8(ea); }
    fp_op_s(c, FOP_SUB, 12, 4, 6);
    FP_SETS(13, fromint_s(c, VS32(1), 32, 1, 0));
    x30 = 0x700008c264ull; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; f_70005c8010(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    fp_op_s(c, FOP_MUL, 0, 8, 0);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x21 + 8; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[11] = (uint64_t)(a); c->x[12] = (uint64_t)(b); }
    { uint64_t ea = x19 + 0x68ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x69ull; uint64_t v = LD8(ea); c->x[9] = (uint64_t)(v); }
    fp_op_s(c, FOP_ADD, 0, 0, 13);
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_MIN, 1, 0, 1);
    c->v[0] = 0u;
    { uint64_t ea = x19 + 0x6aull; uint64_t v = LD8(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = sp_ + 8; ST32(ea, (uint32_t)c->x[11]); ST32(ea + 4, (uint32_t)c->x[12]); }
    c->x[12] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 0; ST32(ea, VS32(9)); ST32(ea + 4, VS32(11)); }
    { uint64_t ea = c->x[22] + 4; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[13] = (uint64_t)(a); c->x[14] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 16; ST32(ea, VS32(10)); ST32(ea + 4, VS32(12)); }
    { uint64_t ea = sp_ + 24; ST32(ea, (uint32_t)c->x[13]); ST32(ea + 4, (uint32_t)c->x[14]); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(0) : VS32(1);
    x8 = (uint32_t)(((uint32_t)x8 & 0xffff0000ull) | ((((uint32_t)x8 & 0xffff00ffull) | (ROR32((uint32_t)c->x[9], 24) & 0xff00ull)) & 0xffffull));
    c->x[11] = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 0));
    x8 = (uint32_t)(((uint32_t)x8 & 0xff000000ull) | ((((uint32_t)x8 & 0xff00ffffull) | (ROR32((uint32_t)c->x[10], 16) & 0xff0000ull)) & 0xffffffull));
    x8 = (uint32_t)(((uint32_t)x8 & 0x0ull) | ((((uint32_t)x8 & 0xffffffull) | (ROR32((uint32_t)c->x[11], 8) & 0xff000000ull)) & 0xffffffffull));
    { uint64_t ea = sp_ + 32; ST32(ea, (uint32_t)c->x[12]); ST32(ea + 4, (uint32_t)x8); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x28ull; ST64(ea, x8); }
    catherine_native_distortion_observe(x19,native_distortion_app_step,native_distortion_present,sp_);
    x30 = 0x700008c2d0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002d3990(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700008c374;
L_700008c2d4:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x3cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x4ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x3f800000ull);
    x8 = (uint64_t)((x8 & 0xffff0000ffffffffull) | 0x100000000ull);
    { uint64_t ea = sp_ + 12; ST64(ea, x8); }
    x8 = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, qa_boss_feedback_shader_operand(c,x19,catherine_native_task_filter_shader_bits_qa(c,x19,VS32(0)))); }
    { uint64_t ea = sp_ + 0x18ull; ST8(ea, 0u); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)x8); }
    qa_boss_feedback_packet(c,x19,sp_);
    x30 = 0x700008c308ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002d3170(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    goto L_700008c374;
L_700008c30c:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x498ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[9] = (uint32_t)(0x6480ull);
    { uint64_t ea = x8 + c->x[9]; c->v[0] = LD32(ea); }
    c->x[9] = (uint32_t)(0x6484ull);
    { uint64_t ea = x8 + c->x[9]; c->v[1] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    { uint64_t ea = x19 + 0x98ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    if ((uint32_t)x8 == 0) { goto L_700008c344; }
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x19 + 0x9cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_700008c368;
L_700008c344:;
    { uint64_t ea = x19 + 0xb0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700008c374; }
    { uint64_t ea = x19 + 0xb8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700008c35c; }
    if ((uint32_t)x8 != 0) { goto L_700008c374; }
L_700008c35c:;
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = x19 + 0xb4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_700008c368:;
    x0 = (uint64_t)(sp_ + 0x0ull);
    { uint64_t ea = sp_ + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700008c374ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_70002d3830(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700008c374:;
    { uint64_t ea = sp_ + 80; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 64; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); x21 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x90ull);
    c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c394ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c398ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700008c39cull);
}