void f_7000204890(Cpu *c) {
    FN_ENTER(0x7000204890ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0xe0ull);
    { uint64_t ea = c->sp + 96; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = c->sp + 112; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = c->sp + 128; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = c->sp + 144; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = c->sp + 160; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = c->sp + 176; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 192; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 208; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0xd0ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70002048c8ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70002048ccull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint64_t)(0ull | x19);
    { uint64_t ea = c->x[21] + 28; uint64_t v = LD32(ea); c->x[21] = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x64ull; c->v[0] = LD32(ea); }
    if (catherine_high_refresh_active() && !(LD8(0x7000d06360ull) & 1u))
        c->v[0] = catherine_app_elapsed_step(VS32(0), 0x3d088889u, LD32(0x70031cc1e8ull));
    (void)(fsub32(&F, (uint32_t)x8, 0x16ull));
    c->x[22] = (uint64_t)(0ull | c->x[21]);
    { uint64_t ea = c->x[22] + 16; c->v[1] = LD32(ea); c->x[22] = ea; }
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, VS32(0)); }
    if (fc_sub32(&F, CC_HI)) { goto L_7000205690; }
    x9 = (uint32_t)(0xb8acull);
    c->x[23] = (uint64_t)(c->x[21] + x9);
    x9 = (uint64_t)(0x70007cc000ull);
    x9 = (uint64_t)(x9 + 0xcd4ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    x0 = (uint32_t)(0u | 0u);
    switch (x8) { case 0x7000204910ull: goto L_7000204910; case 0x7000204b88ull: goto L_7000204b88; case 0x7000204ba8ull: goto L_7000204ba8; case 0x7000204c00ull: goto L_7000204c00; case 0x7000204c88ull: goto L_7000204c88; case 0x7000204cd0ull: goto L_7000204cd0; case 0x7000204d50ull: goto L_7000204d50; case 0x7000204dd4ull: goto L_7000204dd4; case 0x7000204e10ull: goto L_7000204e10; case 0x7000204e4cull: goto L_7000204e4c; case 0x7000204e5cull: goto L_7000204e5c; case 0x7000204e88ull: goto L_7000204e88; case 0x7000204e9cull: goto L_7000204e9c; case 0x7000204ee0ull: goto L_7000204ee0; case 0x7000204ef8ull: goto L_7000204ef8; case 0x7000204ff8ull: goto L_7000204ff8; case 0x700020503cull: goto L_700020503c; case 0x70002052f8ull: goto L_70002052f8; case 0x700020558cull: goto L_700020558c; case 0x7000205690ull: goto L_7000205690; case 0x7000205694ull: goto L_7000205694; case 0x70002057a4ull: goto L_70002057a4; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_7000204910:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000204920ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x20 = (uint64_t)(0x7003187000ull);
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 != 0) { goto L_7000204b7c; }
    c->x[1] = (uint32_t)(0x90ull);
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000204938ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70002f26b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[24] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[24] + 0x68ull; uint64_t v = LD64(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    c->x[25] = (uint32_t)(0u | 0x780ull);
    c->x[26] = (uint64_t)(0x7000ad4000ull);
    c->x[26] = (uint64_t)(c->x[26] + 0xd60ull);
    { uint64_t ea = x20 + 0xf70ull; ST64(ea, x0); }
    x0 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204964ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x80ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204984ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x200ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70002049a4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x100ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70002049c4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x600ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70002049e4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x680ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204a04ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x28ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x500ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204a24ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x280ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204a44ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x580ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204a64ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x40ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    x0 = (uint64_t)(x8 + 0x700ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204a84ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204aa0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204abcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x58ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204ad8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x60ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204af4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x68ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[26] + x8 * c->x[25]);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204b10ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x70ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    c->x[25] = (uint64_t)(0x7000ad8000ull);
    c->x[25] = (uint64_t)(c->x[25] + 0xa30ull);
    x0 = (uint64_t)(c->x[25] + (x8 << 6));
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204b34ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x78ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    c->x[25] = (uint64_t)(c->x[25] + 0x200ull);
    x0 = (uint64_t)(c->x[25] + (x8 << 6));
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204b54ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x80ull; ST64(ea, x0); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(c->x[25] + (x8 << 6));
    x0 = (uint64_t)(x8 + 0x20ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000204b74ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002abad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x88ull; ST64(ea, x0); }
L_7000204b7c:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_7000204b88:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000204b98ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000205690; }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_7000204ba8:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    x0 = (uint64_t)(x19 + 0x94ull);
    x30 = 0x7000204bb8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0x6full);
    x30 = 0x7000204bc0ull; c->x[0] = x0; c->x[30] = x30; f_7000276b00(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint32_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000205314; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000205410; }
    if ((uint32_t)x8 != 0) { goto L_7000205448; }
    x8 = (uint32_t)(0x7548ull);
    x0 = (uint64_t)(x19 + x8);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000204be8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000205920(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x9458ull);
    x0 = (uint64_t)(x19 + x8);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000204bf8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000205920(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0x8476ull);
    goto L_7000205568;
L_7000204c00:;
    c->v[1] = 0x40400000ull;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    if (fc_nz(&F, CC_MI)) { goto L_7000205690; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x0 = (uint64_t)(x19 + 0x94ull);
    x30 = 0x7000204c20ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[9] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    x0 = (uint64_t)(x19 + 0x108ull);
    x30 = 0x7000204c34ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    x8 = (uint32_t)(0x1ed0ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000204c44ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x3b58ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[10] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    x30 = 0x7000204c5cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 10) | VREG(vu64, 10));
    x8 = (uint32_t)(0x5918ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000204c6cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x75a4ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x75a8ull);
    x0 = (uint64_t)(x19 + x9);
    if ((uint32_t)x8 == 0) { goto L_7000205538; }
    c->v[0] = 0u;
    goto L_700020553c;
L_7000204c88:;
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x968ull; c->v[0] = LD32(ea); }
    x0 = (uint64_t)(x19 + 0x94ull);
    x30 = 0x7000204c98ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x3b58ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0x714ull; c->v[8] = LD32(ea); }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x7000204cb0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x8 = (uint32_t)(0x5918ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000204cc0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x8ull);
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
    goto L_7000205690;
L_7000204cd0:;
    { uint64_t ea = x19 + 0x22ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) != 0) { goto L_7000204d48; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1c8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    x0 = (uint64_t)(c->sp + 0x30ull);
    { uint64_t ea = c->sp + 48; ST64(ea, x9); ST64(ea + 8, x8); }
    x30 = 0x7000204d04ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x20 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->sp + 0x30ull);
    x30 = 0x7000204d10ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x20 >> 0) & 1) != 0) { goto L_7000204d48; }
    x8 = (uint32_t)(0xb368ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint32_t)(0xb8d4ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb6d0ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000204d34ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000206240(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb3d8ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    x30 = 0x7000204d48ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000204d48:;
    x8 = (uint32_t)(0u | 0x3ull);
    goto L_7000205688;
L_7000204d50:;
    x8 = (uint32_t)(0xb8d8ull);
    x20 = (uint64_t)(x19 + x8);
    { uint64_t ea = c->x[23] + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000204d68; }
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x7000204d68ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_700009de70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000204d68:;
    { uint64_t ea = c->x[23] + 0x18ull; ST64(ea, 0ull); }
    x30 = 0x7000204d70ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_700024f3f0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000205690; }
    x8 = (uint32_t)(0xb8ccull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000204d80ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700021f2c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x10ull);
    c->x[1] = (uint64_t)(0ull | 0ull);
    x30 = 0x7000204d8cull; c->x[0] = x0; c->x[30] = x30; f_700009da30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(c->sp + 0x20ull);
    x0 = (uint64_t)(c->sp + 0x10ull);
    x30 = 0x7000204d98ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000225a10(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000204da8; }
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x7000204da8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009de70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000204da8:;
    { uint64_t ea = c->sp + 0x28ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[23] + 0x18ull; ST64(ea, x8); }
    if (x8 == 0) { goto L_7000204dbc; }
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x7000204dbcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009ddf0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000204dbc:;
    x0 = (uint64_t)(c->sp + 0x20ull);
    x30 = 0x7000204dc4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x10ull);
    x30 = 0x7000204dccull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xbull);
    goto L_7000205688;
L_7000204dd4:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->sp + 0x0ull; ST64(ea, x8); }
    x8 = (uint32_t)(0xb8e0ull);
    x0 = (uint64_t)(c->sp + 0x0ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x8ull; ST64(ea, x8); }
    x30 = 0x7000204df8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009ec00(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->sp + 0x0ull);
    x30 = 0x7000204e04ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x19 >> 0) & 1) != 0) { goto L_7000205690; }
    x8 = (uint32_t)(0u | 0xcull);
    goto L_7000205688;
L_7000204e10:;
    x8 = (uint32_t)(0xb8d0ull);
    x9 = (uint32_t)(0xb8ccull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + x9; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x0 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    x30 = 0x7000204e2cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ba7d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000204e94; }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc88ull; c->v[0] = LD32(ea); }
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x8c0ull; c->v[1] = LD32(ea); }
    x30 = 0x7000204e44ull; c->x[8] = x8; c->x[30] = x30; f_7000266ec0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xdull);
    goto L_7000205688;
L_7000204e4c:;
    x30 = 0x7000204e50ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ba880(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000205690; }
    x8 = (uint32_t)(0u | 0xeull);
    goto L_7000205688;
L_7000204e5c:;
    x8 = (uint32_t)(0xb8d0ull);
    x9 = (uint32_t)(0xb8ccull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + x9; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x0 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    x30 = 0x7000204e78ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ba7d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    if (((x0 >> 0) & 1) == 0) { goto L_7000205450; }
    x8 = (uint32_t)(0u | 0xfull);
    goto L_700020568c;
L_7000204e88:;
    x30 = 0x7000204e8cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ba880(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000205690; }
    x30 = 0x7000204e94ull; c->x[30] = x30; f_7000267020(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000204e94:;
    x8 = (uint32_t)(0u | 0x10ull);
    goto L_7000205688;
L_7000204e9c:;
    x8 = (uint32_t)(0xb368ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint32_t)(0xb8d4ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb6d0ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000204ebcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000206240(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb3d8ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    x30 = 0x7000204ed0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x11ull);
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
    goto L_7000205690;
L_7000204ee0:;
    x8 = (uint32_t)(0xb3c8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
L_7000204ef0:;
    x8 = (uint32_t)(0x12ull);
    goto L_7000205688;
L_7000204ef8:;
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_7000205684; }
    x8 = (uint32_t)(0xb8caull);
    { uint64_t ea = x19 + x8; uint64_t v = LD16(ea); c->x[23] = (uint64_t)(v); }
    x30 = 0x7000204f0cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000220db0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb870ull);
    x20 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000204f1cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001ee7b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000205460; }
    x30 = 0x7000204f24ull; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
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
    x20 = (uint32_t)(0xb618ull);
    { uint64_t ea = x19 + x20; ST32(ea, VS32(0)); }
    x30 = 0x7000204f7cull; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x7000719000ull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_ADD, 1, 1, 1);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    { uint64_t ea = x8 + 0xffcull; c->v[0] = LD32(ea); }
    x8 = (uint32_t)(0xb61cull);
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(0) : VS32(1);
    { uint64_t ea = x19 + x8; ST32(ea, VS32(0)); }
    x30 = 0x7000204fb4ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint32_t)(0xb620ull);
    fp_op_s(c, FOP_DIV, 0, 0, 8);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 9);
    fp_op_s(c, FOP_MIN, 1, 0, 10);
    fp_op_s(c, FOP_MUL, 2, 1, 11);
    F.nz = cmp_s(c, VSF32(0), VSF32(12));
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(13) : VS32(2);
    x9 = (uint32_t)(0xb378ull);
    { uint64_t ea = x19 + x8; ST32(ea, VS32(0)); }
    { uint64_t ea = x19 + x20; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + x9; ST64(ea, x8); }
    x8 = (uint32_t)(0xb3bcull);
    { uint64_t ea = x19 + x8; ST32(ea, VS32(0)); }
    goto L_7000205028;
L_7000204ff8:;
    x8 = (uint32_t)(0xb7a0ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0xb8caull);
    { uint64_t ea = x19 + x8; uint64_t v = LD16(ea); c->x[23] = (uint64_t)(v); }
    x30 = 0x7000205014ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000220db0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb89cull);
    x20 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000205024ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001ee7b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000205824; }
L_7000205028:;
    x0 = (uint32_t)(0xbbaull);
L_700020502c:;
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000205038ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000278010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000205690;
L_700020503c:;
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) == 0) { goto L_7000205690; }
    x20 = (uint64_t)(0x7003187000ull);
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    if (x9 == 0) { goto L_70002052e0; }
    x30 = 0x7000205054ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); c->x[1] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205068ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST64(ea, 0ull); }
    x30 = 0x7000205074ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x8ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700020508cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x8ull; ST64(ea, 0ull); }
    x30 = 0x7000205098ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002050b0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x10ull; ST64(ea, 0ull); }
    x30 = 0x70002050bcull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x18ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002050d4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; ST64(ea, 0ull); }
    x30 = 0x70002050e0ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x20ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002050f8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; ST64(ea, 0ull); }
    x30 = 0x7000205104ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x28ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700020511cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x28ull; ST64(ea, 0ull); }
    x30 = 0x7000205128ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x30ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205140ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; ST64(ea, 0ull); }
    x30 = 0x700020514cull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x38ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205164ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; ST64(ea, 0ull); }
    x30 = 0x7000205170ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x40ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205188ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x40ull; ST64(ea, 0ull); }
    x30 = 0x7000205194ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x48ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002051acull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; ST64(ea, 0ull); }
    x30 = 0x70002051b8ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x50ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002051d0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; ST64(ea, 0ull); }
    x30 = 0x70002051dcull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x58ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002051f4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x58ull; ST64(ea, 0ull); }
    x30 = 0x7000205200ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x60ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205218ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x60ull; ST64(ea, 0ull); }
    x30 = 0x7000205224ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x68ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x700020523cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x68ull; ST64(ea, 0ull); }
    x30 = 0x7000205248ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x70ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205260ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x70ull; ST64(ea, 0ull); }
    x30 = 0x700020526cull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x78ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000205284ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x78ull; ST64(ea, 0ull); }
    x30 = 0x7000205290ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x80ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002052a8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x80ull; ST64(ea, 0ull); }
    x30 = 0x70002052b4ull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x40ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint64_t)(x8 + 0x88ull);
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002052ccull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x88ull; ST64(ea, 0ull); }
    x30 = 0x70002052d8ull; c->x[0] = x0; c->x[30] = x30; f_70002f26c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x20 + 0xf70ull; ST64(ea, 0ull); }
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_70002052e0:;
    x8 = (uint32_t)((uint32_t)x8 & 0x3fffffffull);
    x9 = (uint32_t)(0x15ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + 28; ST32(ea, (uint32_t)x9); ST32(ea + 4, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    goto L_7000205694;
L_70002052f8:;
    { uint64_t ea = x19 + 0x20ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) == 0) { goto L_7000205690; }
    x8 = (uint32_t)(0u | 0x4ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x40400000ull);
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000205690;
L_7000205314:;
    x8 = (uint32_t)(0x3af8ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000205320ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000205ea0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x58b8ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x700020532cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000206130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb870ull);
    x20 = (uint64_t)(x19 + x8);
    c->x[1] = (uint32_t)(0u | 0x40ull);
    c->x[2] = (uint32_t)(0u | 0x10ull);
    c->x[3] = (uint32_t)(0u | 0u);
    x0 = (uint64_t)(0ull | x20);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700020534cull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001ee760(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(0ull | x20);
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000205358ull; c->x[0] = x0; c->x[30] = x30; f_70001ee790(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb8d4ull);
    { uint64_t ea = x19 + x8; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000783000ull);
    x9 = (uint64_t)(x9 + 0x2a0ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb880ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x9 = (uint32_t)(0xb888ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000205380ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000220db0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint32_t)((uint32_t)x0 & 0xffffull);
    x8 = (uint32_t)(0u | 0u);
    (void)(fsub32(&F, (uint32_t)x9, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000205398; }
    x8 = (uint32_t)(0xb8caull);
    { uint64_t ea = x19 + x8; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint32_t)(v); }
L_7000205398:;
    x9 = (uint32_t)(0xb874ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xb89cull);
    x0 = (uint64_t)(x19 + x8);
    c->x[1] = (uint32_t)(0u | 0x40ull);
    c->x[2] = (uint32_t)(0u | 0x10ull);
    c->x[3] = (uint32_t)(0u | 0u);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x70002053bcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ee760(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70002053c0ull; c->x[30] = x30; f_7000220db0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint32_t)((uint32_t)x0 & 0xffffull);
    x8 = (uint32_t)(0u | 0u);
    (void)(fsub32(&F, (uint32_t)x9, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002053d4; }
    { uint64_t ea = c->x[23] + 0x2ull; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint32_t)(v); }
L_70002053d4:;
    x9 = (uint32_t)(0xb8a0ull);
    c->x[10] = (uint32_t)(0xb8acull);
    x0 = (uint32_t)(0x1d0ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    x9 = (uint32_t)(0xb8b4ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + c->x[10]; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000205400ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000278010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x2ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700020555c; }
    x0 = (uint32_t)(0x847aull);
    goto L_7000205568;
L_7000205410:;
    x0 = (uint64_t)(x19 + 0xa8ull);
    x30 = 0x7000205418ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000205b30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x1e70ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000205424ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000205dc0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0x1cfull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000205434ull; c->x[0] = x0; c->x[30] = x30; f_7000278010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb8caull);
    { uint64_t ea = x19 + x8; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000205564; }
    x0 = (uint32_t)(0x8478ull);
    goto L_7000205568;
L_7000205448:;
    x8 = (uint32_t)((uint32_t)x8 & 0xffffull);
    goto L_7000205574;
L_7000205450:;
    x8 = (uint32_t)(0u | 0x10ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700020545cull; c->x[8] = x8; c->x[30] = x30; f_7000267020(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000205690;
L_7000205460:;
    x8 = (uint32_t)((uint32_t)x20 & 0xffffull);
    x9 = (uint64_t)(0x7000cc9000ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    { uint64_t ea = x9 + 0x70ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? 0u : (uint32_t)((uint32_t)c->x[23]));
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 15) & 1)) & 0xffffffffffff0000ull) | (x8 & 0xffffull));
    x8 = (uint64_t)(x8 & 0xffffffffull);
    c->x[10] = (uint32_t)(0x44ull);
    x8 = (uint64_t)(x9 + x8 * c->x[10]);
    { uint64_t ea = x8 + 0x5ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) == 0) { goto L_7000205690; }
    x9 = (uint64_t)(0xaaab00000000ull);
    x8 = (uint32_t)(0xb608ull);
    x0 = (uint32_t)(0xbb8ull);
    x9 = (uint64_t)((x9 & 0xffffffffffffull) | 0x3eaa000000000000ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = x19 + x8; ST64(ea, x9); }
    x30 = 0x70002054acull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000278010(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb8d4ull);
    { uint64_t ea = x19 + x8; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000ad4000ull);
    x9 = (uint64_t)(x9 + 0xc80ull);
    c->x[10] = (uint32_t)(0xb87cull);
    { uint64_t ea = x9 + (x8 << 3); uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb878ull);
    { uint64_t ea = x19 + c->x[10]; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x19 + x9; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)c->x[10] + (uint32_t)x9);
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((x9 >> 31) & 1)) & 0xfffffff000000000ull) | (ROR64(x9, 60) & 0xffffffff0ull));
    { uint64_t ea = x8 + x9; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x9 = (uint32_t)(v); }
    (void)(fsub32(&F, (uint32_t)x9, 0x8ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70002058e0; }
    x8 = (uint32_t)(0u | 0x1ull);
    x9 = (uint32_t)((uint32_t)x8 << ((uint32_t)x9 & 31));
    c->x[10] = (uint32_t)(0x10aull);
    (void)(flogic32(&F, (uint32_t)((uint32_t)x9 & (uint32_t)c->x[10])));
    if (fc_logic32(&F, CC_EQ)) { goto L_70002058e0; }
    x9 = (uint32_t)(0xb8a4ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xb7a0ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x954ull; c->v[0] = LD32(ea); }
    x30 = 0x7000205514ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb3d8ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    x30 = 0x7000205528ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f15d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x13ull);
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
    goto L_7000205690;
L_7000205538:;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
L_700020553c:;
    x30 = 0x7000205540ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x94b4ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x94b8ull);
    x0 = (uint64_t)(x19 + x9);
    if ((uint32_t)x8 == 0) { goto L_70002056bc; }
    c->v[0] = 0u;
    goto L_70002056c0;
L_700020555c:;
    x0 = (uint32_t)(0x8479ull);
    goto L_7000205568;
L_7000205564:;
    x0 = (uint32_t)(0x8477ull);
L_7000205568:;
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000205570ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002770d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[23] + 0x0ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
L_7000205574:;
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    x8 = (uint32_t)(0u | 0x3ull);
    x9 = (uint32_t)(0u | 0x6ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_700020558c:;
    { uint64_t ea = x19 + 0x94ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    { uint64_t ea = x19 + 0x108ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x1ed0ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x3b58ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x5918ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x75a8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x94b8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0xb3c8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_EQ)) { goto L_700020560c; }
    { uint64_t ea = x19 + 0x22ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) == 0) { goto L_7000205690; }
L_700020560c:;
    x8 = (uint32_t)(0xb8c8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002058e0; }
    { uint64_t ea = x19 + 0x22ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) != 0) { goto L_70002058fc; }
    x20 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x20 + 0x5d8ull; uint64_t v = LD64(ea); x20 = (uint64_t)(v); }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1c8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[23] = (uint64_t)(x9 + 0x10ull);
    x0 = (uint64_t)(c->sp + 0x50ull);
    { uint64_t ea = c->sp + 80; ST64(ea, c->x[23]); ST64(ea + 8, x8); }
    x30 = 0x7000205650ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[20] = x20; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->sp + 0x50ull);
    x30 = 0x700020565cull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x19 >> 0) & 1) == 0) { goto L_7000204ef0; }
    { uint64_t ea = x20 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1c8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0x32ull);
    x0 = (uint64_t)(c->sp + 0x40ull);
    { uint64_t ea = c->sp + 64; ST64(ea, c->x[23]); ST64(ea + 8, x8); }
    x30 = 0x700020567cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001babf0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x7000205684ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000205684:;
    x8 = (uint32_t)(0x16ull);
L_7000205688:;
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, 0u); }
L_700020568c:;
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_7000205690:;
    x0 = (uint32_t)(0u | 0x1ull);
L_7000205694:;
    { uint64_t ea = c->sp + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = c->sp + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = c->sp + 96; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = c->sp + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = c->sp + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = c->sp + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0xe0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; return;
L_70002056bc:;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
L_70002056c0:;
    x30 = 0x70002056c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb3b4ull);
    x20 = (uint32_t)(0xaaabull);
    x20 = (uint32_t)((x20 & 0xffffffff0000ffffull) | 0x3eaa0000ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + x8; ST32(ea, (uint32_t)x20); }
    x8 = (uint32_t)(0xb3c8ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x70002056e4ull; c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb420ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb45cull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xb434ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + x8; ST32(ea, (uint32_t)x20); }
    x8 = (uint32_t)(0xb448ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x700020570cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb4a8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb4e4ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xb4bcull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + x8; ST32(ea, (uint32_t)x20); }
    x8 = (uint32_t)(0xb4d0ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000205734ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb530ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb56cull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xb544ull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + x8; ST32(ea, (uint32_t)x20); }
    x8 = (uint32_t)(0xb558ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x700020575cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb5b8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0xb5f4ull);
    { uint64_t ea = x19 + x9; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0xb5ccull);
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    { uint64_t ea = x19 + x8; ST32(ea, (uint32_t)x20); }
    x8 = (uint32_t)(0xb5e0ull);
    x0 = (uint64_t)(x19 + x8);
    x30 = 0x7000205784ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb7a0ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    x30 = 0x7000205798ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x5ull);
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
L_70002057a4:;
    { uint64_t ea = x19 + 0x94ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    { uint64_t ea = x19 + 0x108ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x1ed0ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x3b58ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x5918ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x75a8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x94b8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0xb3c8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)x8 & 0x3ull));
    if (fc_logic32(&F, CC_NE)) { goto L_7000205690; }
    x8 = (uint32_t)(0x14ull);
    goto L_7000205688;
L_7000205824:;
    x8 = (uint32_t)((uint32_t)x20 & 0xffffull);
    x9 = (uint64_t)(0x7000cc9000ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    { uint64_t ea = x9 + 0x70ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? 0u : (uint32_t)((uint32_t)c->x[23]));
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 15) & 1)) & 0xffffffffffff0000ull) | (x8 & 0xffffull));
    x8 = (uint64_t)(x8 & 0xffffffffull);
    c->x[10] = (uint32_t)(0x44ull);
    x8 = (uint64_t)(x9 + x8 * c->x[10]);
    { uint64_t ea = x8 + 0x4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 13) & 1) != 0) { goto L_7000205890; }
    if (((x8 >> 14) & 1) == 0) { goto L_7000205690; }
    x8 = (uint32_t)(0xb7a0ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    x30 = 0x7000205868ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb3d8ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    x30 = 0x700020587cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x12ull);
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    x0 = (uint32_t)(0xbbbull);
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
    goto L_700020502c;
L_7000205890:;
    x8 = (uint32_t)(0xb8a4ull);
    x9 = (uint32_t)(0xb8a8ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + x9; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(fadd32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x8)));
    if (fc_add32(&F, CC_EQ)) { goto L_70002058e8; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002058f4; }
    x8 = (uint32_t)(0xb3d8ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xbe0ull; c->v[0] = LD32(ea); }
    x30 = 0x70002058c4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xb7a0ull);
    x0 = (uint64_t)(x19 + x8);
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    x30 = 0x70002058d8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001f1620(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x12ull);
    goto L_70002058ec;
L_70002058e0:;
    x8 = (uint32_t)(0u | 0x4ull);
    goto L_7000205688;
L_70002058e8:;
    x8 = (uint32_t)(0u | 0x4ull);
L_70002058ec:;
    { uint64_t ea = c->x[22] + 0x0ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_70002058f4:;
    x0 = (uint32_t)(0xbb8ull);
    goto L_700020502c;
L_70002058fc:;
    x8 = (uint32_t)(0xb8ccull);
    { uint64_t ea = x19 + x8; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000205908ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700024d9e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xaull);
    { uint64_t ea = x19 + 0x2cull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x1cull; ST32(ea, (uint32_t)x8); }
    goto L_7000205690;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x7000205918ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; rt_udf(c, 0x700020591cull);
}
