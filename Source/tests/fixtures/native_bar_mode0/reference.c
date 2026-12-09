void f_700006c670(Cpu *c) {
    FN_ENTER(0x700006c670ull);
    catherine_qa_bar_begin(c,c->x[0]); /* BAR_QA */
    const uint64_t lounge_slot = LD64(0x7000cca2c8ull);
    // The bar's tutorial and dialogue backdrops have authored integer opacity steps.
    const unsigned backdrop_tick = !lounge_slot || !LD64(lounge_slot) ||
                                   (LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x20ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x7000d00000ull);
    { uint64_t ea = x8 + 0xb98ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700006c6ac; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700006c6e0; }
    if ((uint32_t)x8 != 0) { goto L_700006c7a0; }
    x30 = 0x700006c69cull; c->x[8] = x8; c->x[30] = x30; c->sp = sp_; f_700006c460(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | 0ull);
    sp_ = (uint64_t)(sp_ + 0x20ull);
    catherine_qa_bar_end(c); /* BAR_QA */
    c->x[0] = x0; c->x[30] = x30; c->sp = sp_; return;
L_700006c6ac:;
    x8 = (uint64_t)(0x7000d00000ull);
    x8 = (uint64_t)(x8 + 0xb85ull);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 23; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x9 >> 0) & 1) == 0) { goto L_700006c714; }
    x8 = (uint32_t)((uint32_t)x8 - 0x1eull * backdrop_tick);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)~(uint32_t)((int32_t)(uint32_t)x8 >> 31));
    x9 = (uint64_t)(0x7000d00000ull);
    x9 = (uint64_t)(x9 + 0xb88ull);
    { uint64_t ea = x9 + 0x14ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    if ((uint32_t)x9 != 0) { goto L_700006c7a0; }
    goto L_700006c738;
L_700006c6e0:;
    x8 = (uint64_t)(0x7000d00000ull);
    x8 = (uint64_t)(x8 + 0xb85ull);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 23; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x9 >> 0) & 1) == 0) { goto L_700006c77c; }
    x8 = (uint32_t)((uint32_t)x8 - 0xfull * backdrop_tick);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)~(uint32_t)((int32_t)(uint32_t)x8 >> 31));
    x9 = (uint64_t)(0x7000d00000ull);
    x9 = (uint64_t)(x9 + 0xb88ull);
    { uint64_t ea = x9 + 0x14ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    if ((uint32_t)x9 != 0) { goto L_700006c7a0; }
    goto L_700006c7b0;
L_700006c714:;
    x8 = (uint32_t)((uint32_t)x8 + 0x1eull * backdrop_tick);
    (void)(fsub32(&F, (uint32_t)x8, 0x99ull));
    x9 = (uint32_t)(0x99ull);
    x10 = (uint64_t)(0x7000d00000ull);
    x10 = (uint64_t)(x10 + 0xb88ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x14ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)x9 != 0) { goto L_700006c7a0; }
L_700006c738:;
    x0 = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    x8 = (uint64_t)(0x7000d00000ull);
    { uint64_t ea = x8 + 0xbb0ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    x8 = (uint32_t)(0x3f610000ull);
    x9 = (uint64_t)(0x7000719000ull);
    x10 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0x8a8ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x10 + 0x108ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x8 + 0x1acull; c->v[3] = LD32(ea); }
    c->v[4] = 0u;
    c->v[0] = 0xc1200000ull;
    c->v[7] = 0x3f700000ull;
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    goto L_700006c7f0;
L_700006c77c:;
    x8 = (uint32_t)((uint32_t)x8 + 0x1eull * backdrop_tick);
    (void)(fsub32(&F, (uint32_t)x8, 0x99ull));
    x9 = (uint32_t)(0x99ull);
    x10 = (uint64_t)(0x7000d00000ull);
    x10 = (uint64_t)(x10 + 0xb88ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x14ull; ST32(ea, (uint32_t)x8); }
    if ((uint32_t)x9 == 0) { goto L_700006c7b0; }
L_700006c7a0:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | 0ull);
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[30] = x30; c->sp = sp_; return;
L_700006c7b0:;
    x0 = (uint32_t)((uint32_t)x8 | 0xffffff00ull);
    x8 = (uint64_t)(0x7000d00000ull);
    { uint64_t ea = x8 + 0xbb0ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    x8 = (uint32_t)(0x3f610000ull);
    x9 = (uint64_t)(0x7000719000ull);
    x10 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = sp_ + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x9 + 0x8a8ull; c->v[1] = LD32(ea); }
    { uint64_t ea = x10 + 0x108ull; c->v[2] = LD32(ea); }
    { uint64_t ea = x8 + 0x1acull; c->v[3] = LD32(ea); }
    c->v[4] = 0u;
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->v[0] = 0xc1200000ull;
    c->v[7] = 0x3f800000ull;
L_700006c7f0:;
    VW(vu64, 1, 5, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 6, VREG(vu64, 4) | VREG(vu64, 4));
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700006c800ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[30] = x30; c->sp = sp_; f_700007b490(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    x0 = (uint64_t)(0ull | 0ull);
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[0] = x0; c->x[30] = x30; c->sp = sp_; return;
}

void f_700006c460(Cpu *c) {
    FN_ENTER(0x700006c460ull);
    const uint64_t lounge_slot = LD64(0x7000cca2c8ull);
    // The bar's tutorial and dialogue backdrops have authored integer opacity steps.
    const unsigned backdrop_tick = !lounge_slot || !LD64(lounge_slot) ||
                                   (LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 64; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x19); }
    { uint64_t ea = sp_ + 48; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint64_t)(0x7000d00000ull);
    x8 = (uint64_t)(x8 + 0xb80ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0xb28ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1cull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    c->x[12] = (uint32_t)((uint32_t)x10 + 0xfull * backdrop_tick);
    x10 = (uint32_t)((uint32_t)x10 - 0x5ull * backdrop_tick);
    c->x[11] = (uint32_t)(0x99ull);
    (void)(fsub32(&F, (uint32_t)c->x[12], 0x99ull));
    x10 = (uint32_t)((uint32_t)x10 & (uint32_t)~(uint32_t)((int32_t)(uint32_t)x10 >> 31));
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    c->x[11] = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)c->x[12] : (uint32_t)((uint32_t)c->x[11]));
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    x8 = (uint64_t)(0x7000d00000ull);
    x8 = (uint64_t)(x8 + 0xb84ull);
    x19 = (uint32_t)((fc_sub32(&F, CC_NE)) ? (uint32_t)x10 : (uint32_t)((uint32_t)c->x[11]));
    { uint64_t ea = x8 + 0x18ull; ST32(ea, (uint32_t)x19); }
    catherine_qa_bar_scalar(c,(uint32_t)x19,backdrop_tick); /* BAR_QA */
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x9 | (uint32_t)x8);
    if ((uint32_t)x8 == 0) { goto L_700006c560; }
L_700006c4c8:;
    x9 = (uint64_t)(0x700071a000ull);
    x10 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x10 + 0xbd8ull; c->v[9] = LD32(ea); }
    { uint64_t ea = x9 + 0x4e0ull; c->v[8] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    c->v[10] = 0xc1200000ull;
    c->v[11] = 0u;
    { uint64_t ea = x8 + 0xb1cull; c->v[1] = LD32(ea); }
    c->x[0] = (uint32_t)(0u | 0u);
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 4, VREG(vu64, 11) | VREG(vu64, 11));
    c->x[4] = (uint32_t)(0u | 0x4ull);
    c->x[5] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)x19);
    c->x[2] = (uint32_t)(0u | (uint32_t)x19);
    c->x[3] = (uint32_t)(0u | 0u);
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[6] = (uint32_t)(0u | 0u);
    x30 = 0x700006c518ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700007c070(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0xcccull; c->v[1] = LD32(ea); }
    VW(vu64, 1, 2, VREG(vu64, 8) | VREG(vu64, 8));
    VW(vu64, 1, 3, VREG(vu64, 9) | VREG(vu64, 9));
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    c->x[0] = (uint32_t)(0u | (uint32_t)x19);
    c->x[3] = (uint32_t)(0u | (uint32_t)x19);
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[4] = (uint32_t)(0u | 0x4ull);
    c->x[5] = (uint32_t)(0u | 0x1ull);
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    VW(vu64, 1, 4, VREG(vu64, 11) | VREG(vu64, 11));
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[6] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; __attribute__((musttail)) return f_700007c070(c);
L_700006c560:;
    x8 = (uint64_t)(0x70009f5000ull);
    { uint64_t ea = x8 + 0x1e0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006c578; }
    x30 = 0x700006c570ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_700009bed0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = c->x[0] + 0x300ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700006c58c; }
L_700006c578:;
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; sp_ = ea + 64; }
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
L_700006c58c:;
    x8 = (uint64_t)(0x7000d00000ull);
    { uint64_t ea = x8 + 0xb9cull; uint64_t v = LD32(ea); x19 = (uint64_t)(v); }
    goto L_700006c4c8;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700006c598ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700006c59cull);
}

void f_700006c810(Cpu *c) {
    FN_ENTER(0x700006c810ull);
    catherine_qa_bar_retire(); /* BAR_QA */
    uint64_t x0 = c->x[0], x19 = c->x[19], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x19 = (uint64_t)(0x7000d00000ull);
    { uint64_t ea = x19 + 0xbb0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700006c830; }
    x30 = 0x700006c82cull; c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70002f08a0(c); x0 = c->x[0]; x30 = c->x[30];
    { uint64_t ea = x19 + 0xbb0ull; ST64(ea, 0ull); }
L_700006c830:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700006c83cull);
}

void f_700007c070(Cpu *c) {
    FN_ENTER(0x700007c070ull);
    const uint64_t bar_entry_lr=c->x[30]; catherine_qa_bar_creator(bar_entry_lr); const uint32_t bar_words[4]={(uint32_t)c->x[0],(uint32_t)c->x[1],(uint32_t)c->x[2],(uint32_t)c->x[3]}; /* BAR_QA */
    uint64_t x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x22 = c->x[22], x24 = c->x[24], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xd0ull);
    { uint64_t ea = sp_ + 0x60ull; ST64(ea, VS64(12)); }
    { uint64_t ea = sp_ + 112; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 128; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 144; ST64(ea, x24); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 160; ST64(ea, x22); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 176; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0xc0ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x5c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 8, VREG(vu64, 4) | VREG(vu64, 4));
    VW(vu64, 1, 9, VREG(vu64, 3) | VREG(vu64, 3));
    VW(vu64, 1, 10, VREG(vu64, 2) | VREG(vu64, 2));
    VW(vu64, 1, 11, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 12, VREG(vu64, 0) | VREG(vu64, 0));
    x19 = (uint32_t)(0u | (uint32_t)c->x[3]);
    x20 = (uint32_t)(0u | (uint32_t)c->x[2]);
    x22 = (uint32_t)(0u | (uint32_t)c->x[1]);
    x24 = (uint32_t)(0u | (uint32_t)c->x[0]);
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x18ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    { uint64_t ea = sp_ + 0x48ull; ST64(ea, x8); }
    if (((c->x[5] >> 0) & 1) == 0) { goto L_700007c0f0; }
    c->v[0] = 0x3fc00000ull;
    fp_op_s(c, FOP_MUL, 12, 12, 0);
    fp_op_s(c, FOP_MUL, 11, 11, 0);
    if (((c->x[6] >> 0) & 1) != 0) { goto L_700007c0f0; }
    fp_op_s(c, FOP_MUL, 10, 10, 0);
    fp_op_s(c, FOP_MUL, 9, 9, 0);
L_700007c0f0:;
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[4]);
    c->x[1] = (uint64_t)(0ull | 0ull);
    c->x[30] = 0x700007c0fcull; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->x[24] = x24; c->sp = sp_; f_700007b270(c); x8 = c->x[8];
    c->x[1] = (uint32_t)(0u | 0x4ull);
    c->x[21] = (uint64_t)(0ull | c->x[0]);
    c->x[30] = 0x700007c108ull; f_7000083fb0(c); x8 = c->x[8];
    x8 = (uint32_t)(ROR32((uint32_t)x24, 24) & 0xffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x24, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[2] = LD32(ea); }
    x8 = (uint32_t)(ROR32((uint32_t)x24, 8) & 0xffull);
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x24 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x22, 24) & 0xffull);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    c->x[23] = (uint64_t)(0ull | c->x[0]);
    c->x[2] = (uint64_t)(sp_ + 0x0ull);
    c->x[0] = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint64_t)(0ull | c->x[23]);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = sp_ + 8; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x22, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x22, 8) & 0xffull);
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 4, 4, 2);
    { uint64_t ea = sp_ + 16; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x22 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x20, 24) & 0xffull);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = sp_ + 32; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x20, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x20, 8) & 0xffull);
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 4, 4, 2);
    { uint64_t ea = sp_ + 40; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x20 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x19, 24) & 0xffull);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = sp_ + 56; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x19, 16) & 0xffull);
    FP_SETS(1, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(ROR32((uint32_t)x19, 8) & 0xffull);
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 4, 4, 2);
    { uint64_t ea = sp_ + 64; ST32(ea, VS32(3)); ST32(ea + 4, VS32(4)); }
    FP_SETS(3, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)((uint32_t)x19 & 0xffull);
    FP_SETS(4, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    fp_op_s(c, FOP_DIV, 1, 1, 2);
    { uint64_t ea = sp_ + 80; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    fp_op_s(c, FOP_DIV, 3, 3, 2);
    fp_op_s(c, FOP_DIV, 0, 4, 2);
    { uint64_t ea = sp_ + 88; ST32(ea, VS32(3)); ST32(ea + 4, VS32(0)); }
    c->x[30] = 0x700007c204ull; c->x[8] = x8; f_7000084490(c); x8 = c->x[8];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x270ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xea4ull; c->v[3] = LD32(ea); }
    fp_op_s(c, FOP_DIV, 0, 12, 2);
    VW(vu64, 1, 4, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[0] = (uint64_t)(0ull | c->x[21]);
    c->x[1] = (uint64_t)(0ull | c->x[23]);
    fp_op_s(c, FOP_DIV, 1, 11, 3);
    fp_op_s(c, FOP_DIV, 2, 10, 2);
    fp_op_s(c, FOP_DIV, 3, 9, 3);
    c->x[30] = 0x700007c234ull; c->x[8] = x8; f_7000084350(c); x8 = c->x[8];
    catherine_qa_bar_tag(c->x[21],c->x[23],bar_entry_lr,bar_words); /* BAR_QA */
    { uint64_t ea = sp_ + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 0x60ull; c->v[12] = LD64(ea); }
    { uint64_t ea = sp_ + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); x22 = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); x24 = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xd0ull);
    c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->x[24] = x24; c->sp = sp_; return;
    c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->x[24] = x24; c->sp = sp_; rt_udf(c, 0x700007c258ull);
    c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[22] = x22; c->x[24] = x24; c->sp = sp_; rt_udf(c, 0x700007c25cull);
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
    catherine_native_load_icon_alloc(x19,x20);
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
    const uint64_t native_load_icon_caller=c->x[30];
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
    catherine_native_load_icon_tag(c->x[20],c->x[21],native_load_icon_caller);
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

void f_7000084490(Cpu *c) {
    FN_ENTER(0x7000084490ull);
    Flags F = {0};
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x12 = c->x[12];
    { uint64_t ea = x1 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70000844cc; }
    x8 = (uint64_t)(0ull | 0ull);
    x10 = (uint64_t)(x1 + 0x8ull);
    x9 = (uint64_t)(c->x[2] + 0x8ull);
L_70000844a8:;
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x10 + 0x18ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x1ull);
    { uint64_t ea = x9; uint64_t a = LD64(ea), b = LD64(ea + 8); x9 = ea + 24; x12 = (uint64_t)(a); c->x[13] = (uint64_t)(b); }
    { uint64_t ea = x11 + 40; ST64(ea, x12); ST64(ea + 8, c->x[13]); }
    { uint64_t ea = x1 + 0x10ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x11 = (uint64_t)(v); }
    x10 = (uint64_t)(x10 + 0x30ull);
    (void)(fsub64(&F, x8, (uint64_t)(x11)));
    if (fc_sub64(&F, CC_LT)) { goto L_70000844a8; }
L_70000844cc:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[12] = x12; return;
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

void f_70005c8010(Cpu *c) {
    FN_ENTER(0x70005c8010ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7000cc8000ull);
    { uint64_t ea = x16 + 0x98ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x98ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}
