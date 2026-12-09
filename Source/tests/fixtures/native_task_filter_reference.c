/* Frozen accepted pre-task-filter logical references, source-owned code. */
void f_init_original(Cpu *c) {
    FN_ENTER(0x7000054750ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x900ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, 0u); }
    x30 = 0x700005476cull; c->x[8] = x8; c->x[30] = x30; c->sp = sp_; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000054778ull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70000547b0; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x28ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x700005478cull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x908ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x0 & 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x9 + 0x0ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x70000547b0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70000547b0:;
    x30 = 0x70000547b4ull; c->x[30] = x30; f_7000061620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70000547cc; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x910ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST8(ea, (uint32_t)x9); }
    { uint64_t ea = x0 + 0x30ull; ST8(ea, 0u); }
L_70000547cc:;
    x30 = 0x70000547d0ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x2ull);
    x30 = 0x70000547dcull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054814; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x28ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70000547f0ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x918ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x0 & 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x9 + 0x0ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x7000054814ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000054814:;
    x30 = 0x7000054818ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x7000054824ull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054864; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x920ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x58ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[10] + 0x928ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST8(ea, (uint32_t)x9); }
    { uint64_t ea = x0 + 0x98ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x930ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x0ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0xb0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0x58ull; ST8(ea, 0u); }
    { uint64_t ea = x0 + 0x98ull; ST8(ea, 0u); }
    { uint64_t ea = x0 + 0xb0ull; ST8(ea, 0u); }
L_7000054864:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; x19 = (uint64_t)(v); }
    c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
}

void f_update_original(Cpu *c) {
    FN_ENTER(0x7000054870ull);
    const int campaign_fade_hold=((c->x[30]==0x70000d5ed0ull || c->x[30]==0x70002219c4ull || c->x[30]==0x7000222270ull || c->x[30]==0x7000056764ull || c->x[30]==0x70000f66b4ull) && catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick());
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, c->x[19]); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    c->x[19] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[19] + 0x900ull; uint64_t v = LD64(ea); c->x[19] = (uint64_t)(v); }
    { uint64_t ea = c->x[19] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (!campaign_fade_hold) x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = c->x[19] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000054894ull; c->x[8] = x8; c->x[30] = x30; c->sp = sp_; f_700009d780(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0xdull));
    if (fc_sub32(&F, CC_NE)) { goto L_70000548b0; }
    x30 = 0x70000548a0ull; c->x[30] = x30; f_70000f6320(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70000548b0; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x950ull; c->v[0] = LD32(ea); }
    goto L_70000548b4;
L_70000548b0:;
    c->v[0] = 0x41a00000ull;
L_70000548b4:;
    { uint64_t ea = c->x[19] + 0x0ull; c->v[1] = LD32(ea); }
    FP_SETS(1, fromint_s(c, VS32(1), 32, 0, 0));
    fp_op_s(c, FOP_DIV, 0, 1, 0);
    c->v[1] = 0x3f800000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_PL)) { goto L_70000549d0; }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x190ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    x8 = (uint32_t)(toint_s(c, VSF32(0), 3, 0, 32, 1));
    c->v[0] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    x0 = (uint32_t)((uint32_t)x8 & 0xffull);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x270ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xea4ull; c->v[3] = LD32(ea); }
    x1 = (uint32_t)(0u | 0x3ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700005490cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700007bf50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000054910ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x700005491cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054930; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x7000054930ull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000054930:;
    x30 = 0x7000054934ull; c->x[30] = x30; f_7000061620(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_700005493c; }
    { uint64_t ea = x0 + 0x30ull; ST8(ea, 0u); }
L_700005493c:;
    x30 = 0x7000054940ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x30 = 0x700005494cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054960; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x7000054960ull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000054960:;
    x30 = 0x7000054964ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x3ull);
    x30 = 0x7000054970ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70000549c4; }
    x8 = (uint64_t)(0ull | x0);
    x9 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x8 + 0x28ull; ST8(ea, (uint32_t)x9); }
    { uint64_t ea = x8 + 0x58ull; ST8(ea, 0u); }
    { uint64_t ea = x8 + 0x98ull; ST8(ea, 0u); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xb0ull; ST8(ea, 0u); }
    { uint64_t ea = x9 + 0x938ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x940ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x0ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    x9 = (uint64_t)((x9 & 0x0ull) | (((x9 & 0xffffffffull) | (ROR64(c->x[10], 32) & 0xffffffff00000000ull)) & 0xffffffffffffffffull));
    { uint64_t ea = x8 + 0x38ull; ST64(ea, x9); }
    { uint64_t ea = c->x[19] + 0x0ull; c->v[0] = LD32(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 0, 0));
    c->v[1] = 0x41f00000ull;
    fp_op_s(c, FOP_DIV, 0, 0, 1);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + 0x40ull; ST32(ea, VS32(0)); }
L_70000549c4:;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; c->x[19] = (uint64_t)(v); }
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; c->sp = sp_; return;
L_70000549d0:;
    x30 = 0x70000549d4ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x3ull);
    x30 = 0x70000549e0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054a1c; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x920ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x28ull; ST8(ea, 0u); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x58ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x928ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x98ull; ST8(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x930ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0xb0ull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = x0 + 0x38ull; ST64(ea, 0ull); }
L_7000054a1c:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x488ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint64_t)(0x7000cc9000ull);
    c->v[0] = 0u;
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = c->x[2] + 0x948ull; uint64_t v = LD64(ea); c->x[2] = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000054a3cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700008c7d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000054a40ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000054a4cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054a68; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x908ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000054a68ull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000054a68:;
    x30 = 0x7000054a6cull; c->x[30] = x30; f_7000061620(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054a80; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x910ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x30ull; ST8(ea, (uint32_t)x8); }
L_7000054a80:;
    x30 = 0x7000054a84ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x2ull);
    x30 = 0x7000054a90ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000054aac; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x918ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x1 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000054aacull; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000054aac:;
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t v = LD64(ea); sp_ = sp_ + 32; c->x[19] = (uint64_t)(v); }
    c->x[0] = x0; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000054abcull);
}

void f_draw_original(Cpu *c) {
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
    { uint64_t ea = sp_ + 0x8ull; ST32(ea, catherine_native_undo_filter_shader_bits(c,x19,VS32(0))); }
    { uint64_t ea = sp_ + 0x18ull; ST8(ea, 0u); }
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)x8); }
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
