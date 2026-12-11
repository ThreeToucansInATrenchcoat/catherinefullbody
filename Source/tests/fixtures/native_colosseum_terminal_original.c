void f_70002309a0(Cpu *c) {
    FN_ENTER(0x70002309a0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x180ull);
    { uint64_t ea = sp_ + 304; ST64(ea, c->x[28]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 320; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 336; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 352; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 368; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x170ull);
    x19 = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70002309c8ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[21] = (uint64_t)(0ull | x0);
    x0 = (uint32_t)(0u | 0x1ull);
    x30 = 0x70002309d4ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[20] = (uint64_t)(0ull | x0);
    x30 = 0x70002309dcull; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230a44; }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002309ecull; c->x[0] = x0; c->x[30] = x30; f_70001af280(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230a44; }
    { uint64_t ea = x19 + 0x664ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000230a44; }
    x0 = (uint32_t)(0u | 0xeull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000230a04ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bb150(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230e94; }
    x0 = (uint64_t)(c->x[29] - 0x48ull);
    { uint64_t ea = c->x[29] - 72; ST64(ea, 0ull); }
    x30 = 0x7000230a14ull; c->x[0] = x0; c->x[30] = x30; f_70001bb1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x624ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 72; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230ee8; }
    { uint64_t ea = x19 + 0x628ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 68; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, (uint32_t)((uint32_t)x9)));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230ee8; }
    x0 = (uint32_t)(0u | 0xeull);
    x30 = 0x7000230a3cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x660ull; uint64_t v = LD32(ea); c->x[22] = (uint64_t)(v); }
    goto L_7000230ef8;
L_7000230a44:;
    x30 = 0x7000230a48ull; c->x[8] = x8; c->x[30] = x30; f_70001af1e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230aa4; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000230a54ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000230a64ull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000230a80; }
L_7000230a74:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000230a74; }
L_7000230a80:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = c->x[22] + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x7000230a90ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700021d390(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230afc; }
    x8 = (uint32_t)(0u | 0x40000000ull);
    { uint64_t ea = x19 + 0x650ull; ST32(ea, (uint32_t)x8); }
    c->x[22] = (uint32_t)(0xaull);
    goto L_7000231764;
L_7000230aa4:;
    x30 = 0x7000230aa8ull; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230afc; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000230ab4ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000230ac4ull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000230ae0; }
L_7000230ad4:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000230ad4; }
L_7000230ae0:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = c->x[22] + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x7000230af0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700021d390(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230afc; }
    c->x[22] = (uint32_t)(0xbull);
    goto L_7000231764;
L_7000230afc:;
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000230b04ull; c->x[0] = x0; c->x[30] = x30; f_7000229a20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[23] = (uint32_t)(0u | (uint32_t)x0);
    if ((uint32_t)x0 == 0) { goto L_7000230cd4; }
    x30 = 0x7000230b10ull; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230bf8; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000230b1cull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000230b2cull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000230b48; }
L_7000230b3c:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000230b3c; }
L_7000230b48:;
    c->x[24] = (uint32_t)(0x8998ull);
    { uint64_t ea = c->x[22] + c->x[24]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000230b54ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700021e4a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + c->x[24]; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[22] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[22] + 0x5d8ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x58ull; ST32(ea, 0u); }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000230b70ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002272b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x49ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 4) & 1) != 0) { goto L_7000230bc8; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8200ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000230bc8; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xb0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0x24ull);
    c->pc = x8; x30 = 0x7000230bc8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000230bc8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000230be4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001b5610(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000230bf8; }
    { uint64_t ea = x0 + 0xecull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffffff1full);
    x8 = (uint32_t)((uint32_t)x8 | 0x80000000ull);
    { uint64_t ea = x0 + 0xecull; ST32(ea, (uint32_t)x8); }
L_7000230bf8:;
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x3ecull; ST32(ea, 0u); }
    x30 = 0x7000230c04ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001af280(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230d20; }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000230c1cull; c->x[0] = x0; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (c->x[21] == 0) { goto L_7000230c6c; }
    { uint64_t ea = c->x[21] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x200ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    { uint64_t ea = c->x[21] + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000230c34ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700013ada0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x5f0ull; ST64(ea, 0ull); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = c->x[29] - 168; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[29] - 0xa8ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    { uint64_t ea = c->x[29] - 160; ST64(ea, x8); }
    x30 = 0x7000230c64ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e12e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[29] - 0xa8ull);
    x30 = 0x7000230c6cull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000230c6c:;
    if (c->x[20] == 0) { goto L_7000230cbc; }
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x200ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000230c84ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700013ada0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x5f0ull; ST64(ea, 0ull); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0xb8ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0xb8ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0xc0ull; ST64(ea, x8); }
    x30 = 0x7000230cb4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e12e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0xb8ull);
    x30 = 0x7000230cbcull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000230cbc:;
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000230f14; }
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230f1c; }
    c->x[24] = (uint32_t)(0u | 0x1ull);
    goto L_7000230f20;
L_7000230cd4:;
    c->x[22] = (uint32_t)(0u | 0u);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000230ce0ull; c->x[0] = x0; c->x[30] = x30; f_700022a050(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)c->x[23] != 0) { goto L_70002315f8; }
L_7000230ce4:;
    c->x[24] = (uint32_t)(0u | (uint32_t)x0);
    if ((uint32_t)x0 == 0) { goto L_70002315f8; }
    if (c->x[21] == 0) { goto L_7000231060; }
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | c->x[21]);
    c->pc = x8; x30 = 0x7000230d00ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000231060; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_7000230d0c:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000231014; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000230d0c; }
    goto L_7000231060;
L_7000230d20:;
    c->x[24] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[24] + 0x58ull; uint64_t v = LD64(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x118ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[25] = (uint64_t)(c->x[24] + 0x10ull);
    x0 = (uint64_t)(c->x[29] - 0x58ull);
    { uint64_t ea = c->x[29] - 88; ST64(ea, c->x[25]); ST64(ea + 8, x8); }
    x30 = 0x7000230d3cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->x[29] - 0x58ull);
    x30 = 0x7000230d48ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((c->x[22] >> 0) & 1) == 0) { goto L_7000230d74; }
    { uint64_t ea = x19 + 0x118ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0u;
    x0 = (uint64_t)(c->x[29] - 0x68ull);
    c->x[1] = (uint32_t)(0u | 0x7ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = c->x[29] - 104; ST64(ea, c->x[25]); ST64(ea + 8, x8); }
    x30 = 0x7000230d6cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000218c70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[29] - 0x68ull);
    x30 = 0x7000230d74ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000230d74:;
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000230d88ull; c->x[0] = x0; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000230dbc; }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x7ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230db0; }
    { uint64_t ea = x19 + 0x1cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000230dbc; }
L_7000230db0:;
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000230dbcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000230dbc:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x200000ull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000230dd0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001af240(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230e00; }
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffffbfffull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000230de4ull; c->x[8] = x8; c->x[30] = x30; f_70000fe470(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000230df4; }
    x30 = 0x7000230decull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x2fcull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000231568; }
L_7000230df4:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffefffffull);
L_7000230dfc:;
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
L_7000230e00:;
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[24] = (uint64_t)(c->x[24] + 0x10ull);
    x0 = (uint64_t)(c->x[29] - 0x78ull);
    { uint64_t ea = c->x[29] - 120; ST64(ea, c->x[24]); ST64(ea + 8, x8); }
    x30 = 0x7000230e14ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e0280(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->x[29] - 0x78ull);
    x30 = 0x7000230e20ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((c->x[22] >> 0) & 1) == 0) { goto L_7000230e3c; }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[29] - 0x88ull);
    { uint64_t ea = c->x[29] - 136; ST64(ea, c->x[24]); ST64(ea + 8, x8); }
    x30 = 0x7000230e34ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e0300(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[29] - 0x88ull);
    x30 = 0x7000230e3cull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000230e3c:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffff7ull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(c->x[29] - 0x98ull);
    { uint64_t ea = c->x[29] - 152; ST64(ea, c->x[24]); ST64(ea + 8, x8); }
    x30 = 0x7000230e58ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001dfb80(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[29] - 0x98ull);
    x30 = 0x7000230e60ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x100ull);
    { uint64_t ea = x19 + 0x38ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000230e70ull; c->x[8] = x8; c->x[30] = x30; f_70001551d0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000230e80ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000248570(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000230e8cull; c->x[0] = x0; c->x[30] = x30; f_700022a050(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)c->x[23] == 0) { goto L_7000230ce4; }
    goto L_70002315f8;
L_7000230e94:;
    x0 = (uint32_t)(0u | 0xeull);
    x30 = 0x7000230e9cull; c->x[0] = x0; c->x[30] = x30; f_70001bb110(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x624ull);
    x30 = 0x7000230ea4ull; c->x[0] = x0; c->x[30] = x30; f_70001bb1e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000230ea8ull; c->x[30] = x30; f_70000fe3e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x658ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x0 - x8);
    x9 = (uint32_t)(0xc380ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x1c90000ull);
    (void)(fsub64(&F, x8, (uint64_t)(x9)));
    if (fc_sub64(&F, CC_CC)) { goto L_700023174c; }
    x0 = (uint32_t)(0x4eull);
    x30 = 0x7000230ec8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ba170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000230eccull; c->x[30] = x30; f_7000221570(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0xeull);
    x30 = 0x7000230ed4ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x664ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x660ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x658ull; ST64(ea, 0ull); }
    x30 = 0x7000230ee4ull; c->x[30] = x30; f_70001bb1c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_700023174c;
L_7000230ee8:;
    x0 = (uint32_t)(0x4eull);
    x30 = 0x7000230ef0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001ba170(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000230ef4ull; c->x[30] = x30; f_7000221570(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | 0u);
L_7000230ef8:;
    x0 = (uint32_t)(0u | 0xeull);
    x30 = 0x7000230f00ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x664ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x660ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x658ull; ST64(ea, 0ull); }
    x30 = 0x7000230f10ull; c->x[30] = x30; f_70001bb1c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000231764;
L_7000230f14:;
    c->x[24] = (uint32_t)(0u | 0u);
    goto L_7000230f20;
L_7000230f1c:;
    c->x[24] = (uint32_t)(0u | (uint32_t)c->x[23]);
L_7000230f20:;
    x8 = (uint64_t)(x19 + ((uint64_t)(int64_t)(int32_t)c->x[24] << 2));
    { uint64_t ea = x8 + 0x624ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)x9 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[10], 0x2ull));
    { uint64_t ea = x8 + 0x624ull; ST32(ea, (uint32_t)c->x[10]); }
    x8 = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x8 = (uint32_t)(ROR32((uint32_t)x8, 31) & 0xfffffffeull);
    c->x[22] = (uint32_t)((fc_sub32(&F, CC_NE)) ? (uint32_t)x8 : (uint32_t)(0u + 1));
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0xa8ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0xa8ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[22]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[24]);
    { uint64_t ea = sp_ + 0xb0ull; ST64(ea, x8); }
    x30 = 0x7000230f6cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001e0ca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0xa8ull);
    x30 = 0x7000230f74ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x620ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x620ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x62cull; ST32(ea, (uint32_t)c->x[24]); }
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0xc80ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x630ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230fd0; }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000230fa8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000248870(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | 0x4ull);
    x30 = 0x7000230fb0ull; c->x[30] = x30; f_7000154c20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x5dcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[24], (uint32_t)((uint32_t)x0)));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000230fec; }
L_7000230fbc:;
    { uint64_t ea = x19 + 0x620ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x4ull);
    { uint64_t ea = x19 + 0x5dcull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x4ull);
    goto L_7000230ffc;
L_7000230fd0:;
    c->x[1] = (uint32_t)(0u | 0u);
    x30 = 0x7000230fd8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000248870(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0x5ull);
    x30 = 0x7000230fe0ull; c->x[30] = x30; f_7000154c20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x5dcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[24], (uint32_t)((uint32_t)x0)));
    if (fc_sub32(&F, CC_NE)) { goto L_7000230fbc; }
L_7000230fec:;
    { uint64_t ea = x19 + 0x620ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x1ull);
    { uint64_t ea = x19 + 0x5dcull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x1ull);
L_7000230ffc:;
    x9 = (uint64_t)(x19 + (x9 << 2));
    { uint64_t ea = x9 + 0x630ull; ST32(ea, (uint32_t)x8); }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700023100cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700022a050(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)c->x[23] == 0) { goto L_7000230ce4; }
    goto L_70002315f8;
L_7000231014:;
    c->x[1] = (uint64_t)(c->x[29] - 0x48ull);
    c->x[2] = (uint64_t)(sp_ + 0xa4ull);
    c->x[3] = (uint64_t)(sp_ + 0xa0ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x700023102cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000138650(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x190ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) == 0) { goto L_7000231040; }
    { uint64_t ea = sp_ + 0xa4ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x2ull);
    { uint64_t ea = sp_ + 0xa4ull; ST32(ea, (uint32_t)x8); }
L_7000231040:;
    x8 = (uint32_t)(0x8998ull);
    x8 = (uint64_t)(c->x[21] + x8);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    if (x9 == 0) { goto L_7000231060; }
    { uint64_t ea = sp_ + 0xa4ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x44ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x58ull; ST32(ea, 0u); }
L_7000231060:;
    x30 = 0x7000231064ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000249dd0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000231098; }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700023107cull; c->x[0] = x0; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000231080ull; c->x[30] = x30; f_7000249ca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x3ecull; ST32(ea, 0u); }
    x30 = 0x7000231088ull; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_70002310a8; }
L_700023108c:;
    x30 = 0x7000231090ull; c->x[30] = x30; f_70001af1e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70002310c4; }
    goto L_7000231104;
L_7000231098:;
    x30 = 0x700023109cull; c->x[30] = x30; f_7000249ca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x3ecull; ST32(ea, 0u); }
    x30 = 0x70002310a4ull; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_700023108c; }
L_70002310a8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002310bcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002272b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70002310c0ull; c->x[30] = x30; f_70001af1e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000231104; }
L_70002310c4:;
    x30 = 0x70002310c8ull; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x30ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x3ull);
    x30 = 0x70002310d4ull; c->x[0] = x0; c->x[30] = x30; f_700008b6a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[23] = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70002310e4ull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xa60ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000231100; }
L_70002310f4:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_70002310f4; }
L_7000231100:;
    { uint64_t ea = c->x[23] + 0x28ull; ST8(ea, 0u); }
L_7000231104:;
    { uint64_t ea = x19 + 0x494ull; ST32(ea, 0u); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 & 0xffff7fffull);
    { uint64_t ea = x8 + 0x38ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x700023112cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001af280(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000231238; }
    { uint64_t ea = x19 + 0x48cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x8 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    { uint64_t ea = x19 + 0x48cull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LT)) { goto L_70002315f8; }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000231158ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (c->x[21] == 0) { goto L_70002311a8; }
    { uint64_t ea = c->x[21] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x200ull);
    x0 = (uint64_t)(0ull | c->x[21]);
    { uint64_t ea = c->x[21] + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000231170ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700013ada0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x5f0ull; ST64(ea, 0ull); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x40ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x48ull; ST64(ea, x8); }
    x30 = 0x70002311a0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e12e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x40ull);
    x30 = 0x70002311a8ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70002311a8:;
    if (c->x[20] == 0) { goto L_70002311f8; }
    { uint64_t ea = c->x[20] + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x200ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = c->x[20] + 0x10ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x70002311c0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700013ada0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x5f0ull; ST64(ea, 0ull); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x30ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0x1ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 0x38ull; ST64(ea, x8); }
    x30 = 0x70002311f0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e12e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x30ull);
    x30 = 0x70002311f8ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70002311f8:;
    (void)(fsub32(&F, (uint32_t)c->x[24], 0x2ull));
    c->x[23] = (uint32_t)((fc_sub32(&F, CC_EQ)) ? 0u : (uint32_t)((uint32_t)c->x[24]));
    x8 = (uint32_t)(0xffffffffull);
    { uint64_t ea = x19 + 0x630ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x62cull; ST32(ea, (uint32_t)c->x[23]); }
    if (c->x[21] == 0) { goto L_7000231218; }
    { uint64_t ea = c->x[21] + 0x190ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) != 0) { goto L_7000231460; }
L_7000231218:;
    x8 = (uint32_t)(0u | 0x1ull);
    if (c->x[20] == 0) { goto L_700023146c; }
L_7000231220:;
    { uint64_t ea = c->x[20] + 0x190ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    if (((x9 >> 0) & 1) == 0) { goto L_700023146c; }
    { uint64_t ea = x19 + 0x630ull; ST32(ea, (uint32_t)x8); }
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002314d0; }
    goto L_7000231474;
L_7000231238:;
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x0 + 96; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x8ull);
    c->pc = x8; x30 = 0x700023124cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000231260ull; c->x[0] = x0; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x8ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000231290; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000231290ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001b68a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000231290:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70002312d8; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x90ull; ST64(ea, x8); }
    c->x[22] = (uint64_t)(0ull | x19);
    x0 = (uint64_t)(sp_ + 0x90ull);
    { uint64_t ea = c->x[22] + 248; uint64_t v = LD64(ea); c->x[22] = ea; x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 0x98ull; ST64(ea, x8); }
    x30 = 0x70002312ccull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e0110(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x90ull);
    x30 = 0x70002312d4ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_70002312dc;
L_70002312d8:;
    c->x[22] = (uint64_t)(x19 + 0xf8ull);
L_70002312dc:;
    c->x[23] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[23] + 0x58ull; uint64_t v = LD64(ea); c->x[23] = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[25] = (uint64_t)(c->x[23] + 0x10ull);
    c->x[2] = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(sp_ + 0x80ull);
    c->x[1] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[25]); ST64(ea + 8, x8); }
    x30 = 0x7000231300ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001deee0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x80ull);
    x30 = 0x7000231308ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x70ull);
    c->x[1] = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[25]); ST64(ea + 8, x8); }
    x30 = 0x700023131cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001dfd70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x70ull);
    x30 = 0x7000231324ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000231328ull; c->x[30] = x30; f_70001af250(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70002313b4; }
    { uint64_t ea = x19 + 0x118ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x60ull);
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[25]); ST64(ea + 8, x8); }
    x30 = 0x700023133cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(sp_ + 0x60ull);
    x30 = 0x7000231348ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((c->x[22] >> 0) & 1) == 0) { goto L_700023137c; }
    x8 = (uint64_t)(c->x[23] + 0x10ull);
    { uint64_t ea = sp_ + 0x50ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x118ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0u;
    x0 = (uint64_t)(sp_ + 0x50ull);
    c->x[1] = (uint32_t)(0u | 0x7ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = sp_ + 0x58ull; ST64(ea, x8); }
    x30 = 0x7000231374ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000218c70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x50ull);
    x30 = 0x700023137cull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700023137c:;
    if (c->x[21] == 0) { goto L_7000231398; }
    c->x[1] = (uint32_t)(0u | 0x1full);
    x0 = (uint64_t)(0ull | c->x[21]);
    x30 = 0x700023138cull; c->x[0] = x0; c->x[30] = x30; f_70001338b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffe7ffffull);
    { uint64_t ea = c->x[21] + 0x18cull; ST32(ea, (uint32_t)x8); }
L_7000231398:;
    if (c->x[20] == 0) { goto L_70002313b4; }
    c->x[1] = (uint32_t)(0u | 0x1full);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x70002313a8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001338b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x18cull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xffe7ffffull);
    { uint64_t ea = c->x[20] + 0x18cull; ST32(ea, (uint32_t)x8); }
L_70002313b4:;
    x30 = 0x70002313b8ull; c->x[8] = x8; c->x[30] = x30; f_70001af1e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70002313f0; }
    x30 = 0x70002313c0ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce5aull);
    { uint64_t ea = x0 + x8; uint64_t v = LD16(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    { uint64_t ea = x0 + x8; ST16(ea, (uint32_t)x9); }
    x0 = (uint32_t)(0u | 0u);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x70002313e0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700027d140(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)c->x[24], 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000231410; }
    x0 = (uint32_t)(0x271full);
    goto L_7000231414;
L_70002313f0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xdb8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x504ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x4f0000ull);
    c->x[22] = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x8 + x9; ST8(ea, 0u); }
    goto L_70002315f8;
L_7000231410:;
    x0 = (uint32_t)(0x271eull);
L_7000231414:;
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000231420ull; c->x[0] = x0; c->x[30] = x30; f_7000276940(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x81e8ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x800ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x20000ull);
    { uint64_t ea = x8 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(flogic32(&F, (uint32_t)((uint32_t)x8 & (uint32_t)x9)));
    x8 = (uint32_t)(0u | 0x2ull);
    c->x[22] = (uint32_t)((fc_logic32(&F, CC_EQ)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x8 + 1));
    goto L_70002315f8;
L_7000231460:;
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x19 + 0x630ull; ST32(ea, 0u); }
    if (c->x[20] != 0) { goto L_7000231220; }
L_700023146c:;
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002314d0; }
L_7000231474:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x20ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    { uint64_t ea = sp_ + 32; ST64(ea, c->x[20]); ST64(ea + 8, x8); }
    x30 = 0x7000231498ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001e0ca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x20ull);
    x30 = 0x70002314a0ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x630ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    { uint64_t ea = x19 + 0x488ull; ST32(ea, 0u); }
    if (fc_sub32(&F, CC_GT)) { goto L_7000231560; }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x10ull);
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[20]); ST64(ea + 8, x8); }
    x30 = 0x70002314c0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001e0f70(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x10ull);
    x30 = 0x70002314c8ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->x[22] = (uint32_t)(0u | 0x6ull);
    goto L_70002315d4;
L_70002314d0:;
    x8 = (uint64_t)(x19 + ((uint64_t)(int64_t)(int32_t)c->x[23] << 2));
    { uint64_t ea = x8 + 0x624ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)x9 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[10], 0x2ull));
    { uint64_t ea = x8 + 0x624ull; ST32(ea, (uint32_t)c->x[10]); }
    x8 = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    (void)(fsub32(&F, (uint32_t)x9, 0x0ull));
    x8 = (uint32_t)(ROR32((uint32_t)x8, 31) & 0xfffffffeull);
    c->x[20] = (uint32_t)((fc_sub32(&F, CC_NE)) ? (uint32_t)x8 : (uint32_t)(0u + 1));
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x0ull);
    c->x[1] = (uint32_t)(0u | (uint32_t)c->x[20]);
    c->x[2] = (uint32_t)(0u | (uint32_t)c->x[23]);
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, x8); }
    x30 = 0x700023151cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001e0ca0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x7000231524ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x620ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[20], 0x2ull));
    x9 = (uint32_t)(0u | 0x8ull);
    c->x[22] = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x9 + 1));
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x0ull));
    x0 = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x620ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000231548ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000231558; }
    { uint64_t ea = x0 + 0x190ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 1) & 1) != 0) { goto L_7000231574; }
    if (((x8 >> 2) & 1) != 0) { goto L_7000231584; }
L_7000231558:;
    x8 = (uint32_t)(0u | 0u);
    goto L_7000231594;
L_7000231560:;
    c->x[22] = (uint32_t)(0u | 0x7ull);
    goto L_70002315d4;
L_7000231568:;
    { uint64_t ea = x19 + 0x38ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x100000ull);
    goto L_7000230dfc;
L_7000231574:;
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x710ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    goto L_7000231594;
L_7000231584:;
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x710ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + ((uint32_t)x8 << 1));
L_7000231594:;
    { uint64_t ea = x19 + 0x488ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700023159cull; c->x[8] = x8; c->x[30] = x30; f_7000154c20(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x5dcull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[23], (uint32_t)((uint32_t)x0)));
    if (fc_sub32(&F, CC_NE)) { goto L_70002315bc; }
    { uint64_t ea = x19 + 0x620ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x2ull);
    { uint64_t ea = x19 + 0x5dcull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    goto L_70002315cc;
L_70002315bc:;
    { uint64_t ea = x19 + 0x620ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 | 0x4ull);
    { uint64_t ea = x19 + 0x5dcull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x4ull);
L_70002315cc:;
    x9 = (uint64_t)(x19 + (x9 << 2));
    { uint64_t ea = x9 + 0x630ull; ST32(ea, (uint32_t)x8); }
L_70002315d4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | 0x1ull);
    { uint64_t ea = x8 + 0x30ull; ST32(ea, (uint32_t)x9); }
L_70002315f8:;
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = x0 + 96; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[1] = (uint32_t)(0u | 0x4ull);
    c->pc = x8; x30 = 0x700023160cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000231634; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000231620ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002476c0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    c->v[0] = 0x40000000ull;
    c->x[22] = (uint32_t)(0xffffffffull);
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    x30 = 0x7000231630ull; c->x[0] = x0; c->x[30] = x30; f_70001ae260(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000231638;
L_7000231634:;
    if ((uint32_t)c->x[22] == 0) { goto L_7000231754; }
L_7000231638:;
    x0 = (uint32_t)(0u | 0x3ull);
    x30 = 0x7000231640ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x4ull);
    x30 = 0x7000231648ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x2ull);
    x30 = 0x7000231650ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x8ull);
    x30 = 0x7000231658ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0x5ull);
    x30 = 0x7000231660ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)c->x[22], 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000231680; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x510ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000231684; }
    x30 = 0x700023167cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700021f5a0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000231684;
L_7000231680:;
    if (fc_sub32(&F, CC_LT)) { goto L_700023170c; }
L_7000231684:;
    c->x[20] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[20] + 0x5d8ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x28ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023170c; }
    x30 = 0x70002316a4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023170c; }
    c->x[21] = (uint32_t)((uint32_t)c->x[22] - 0x4ull);
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x5ull));
    if (fc_sub32(&F, CC_HI)) { goto L_700023170c; }
    x30 = 0x70002316bcull; c->x[30] = x30; f_7000220db0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023170c; }
    x30 = 0x70002316ccull; c->x[8] = x8; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700023170c; }
    x8 = (uint64_t)(0x70007cd000ull);
    x8 = (uint64_t)(x8 + 0x9c0ull);
    { uint64_t ea = x8 + ((uint64_t)(int64_t)(int32_t)c->x[21] << 2); uint64_t v = LD32(ea); c->x[2] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 152; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); c->x[1] = (uint64_t)(b); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x6c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD8(ea); c->x[3] = (uint64_t)(v); }
    x30 = 0x70002316fcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700024a0b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000231704ull; c->x[0] = x0; c->x[30] = x30; f_700024c4b0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700023170cull; c->x[0] = x0; c->x[30] = x30; f_700024c110(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700023170c:;
    c->x[20] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000231714ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000231764; }
L_700023171c:;
    { uint64_t ea = x19 + 0x18ull; uint64_t v = LD32(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000231724ull; c->x[0] = x0; c->x[30] = x30; f_70001af280(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)c->x[20] & (uint32_t)x0);
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000231764; }
    { uint64_t ea = x19 + 0x664ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_7000231764; }
    x30 = 0x700023173cull; c->x[8] = x8; c->x[30] = x30; f_70000fe3e0(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x660ull; ST32(ea, (uint32_t)c->x[22]); }
    { uint64_t ea = x19 + 0x658ull; ST64(ea, x0); }
    { uint64_t ea = x19 + 0x664ull; ST8(ea, (uint32_t)x8); }
L_700023174c:;
    c->x[22] = (uint32_t)(0u | 0u);
    goto L_7000231764;
L_7000231754:;
    c->x[20] = (uint32_t)(0u | 0u);
    x30 = 0x700023175cull; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700023171c; }
L_7000231764:;
    x0 = (uint32_t)(0u | (uint32_t)c->x[22]);
    { uint64_t ea = sp_ + 368; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 352; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 336; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 320; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 304; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x180ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000231784ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000231788ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700023178cull);
}
