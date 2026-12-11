void f_70002216c0(Cpu *c) {
    FN_ENTER(0x70002216c0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x30 = c->x[30];
    c->sp = (uint64_t)(c->sp - 0xe0ull);
    { uint64_t ea = c->sp + 160; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = c->sp + 176; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = c->sp + 192; ST64(ea, c->x[20]); ST64(ea + 8, x19); }
    { uint64_t ea = c->sp + 208; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(c->sp + 0xd0ull);
    c->x[21] = (uint64_t)(0ull | x0);
    { uint64_t ea = c->x[21] + 8; uint64_t v = LD32(ea); c->x[21] = ea; c->x[23] = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x61ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e10; }
    x8 = (uint64_t)(0x70007cd000ull);
    x8 = (uint64_t)(x8 + 0x338ull);
    x19 = (uint64_t)(0ull | x0);
    { uint64_t ea = x8 + (c->x[23] << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(x9 + x8);
    switch (x8) { case 0x7000221700ull: goto L_7000221700; case 0x7000221798ull: goto L_7000221798; case 0x70002217b4ull: goto L_70002217b4; case 0x70002217d8ull: goto L_70002217d8; case 0x70002217fcull: goto L_70002217fc; case 0x700022181cull: goto L_700022181c; case 0x700022182cull: goto L_700022182c; case 0x7000221938ull: goto L_7000221938; case 0x7000221964ull: goto L_7000221964; case 0x7000221974ull: goto L_7000221974; case 0x7000221998ull: goto L_7000221998; case 0x70002219c0ull: goto L_70002219c0; case 0x70002219d0ull: goto L_70002219d0; case 0x70002219fcull: goto L_70002219fc; case 0x7000221a1cull: goto L_7000221a1c; case 0x7000221a9cull: goto L_7000221a9c; case 0x7000221b38ull: goto L_7000221b38; case 0x7000221bdcull: goto L_7000221bdc; case 0x7000221c4cull: goto L_7000221c4c; case 0x7000221ca4ull: goto L_7000221ca4; case 0x7000221cd0ull: goto L_7000221cd0; case 0x7000221cf4ull: goto L_7000221cf4; case 0x7000221d38ull: goto L_7000221d38; case 0x7000221d7cull: goto L_7000221d7c; case 0x7000221dfcull: goto L_7000221dfc; case 0x7000221e50ull: goto L_7000221e50; case 0x7000221ebcull: goto L_7000221ebc; case 0x7000221f20ull: goto L_7000221f20; case 0x7000221f50ull: goto L_7000221f50; case 0x7000221f74ull: goto L_7000221f74; case 0x7000221fa0ull: goto L_7000221fa0; case 0x7000221fc4ull: goto L_7000221fc4; case 0x7000221fe0ull: goto L_7000221fe0; case 0x7000222008ull: goto L_7000222008; case 0x7000222044ull: goto L_7000222044; case 0x70002220b4ull: goto L_70002220b4; case 0x70002220dcull: goto L_70002220dc; case 0x70002220fcull: goto L_70002220fc; case 0x7000222184ull: goto L_7000222184; case 0x70002221c0ull: goto L_70002221c0; case 0x70002221e4ull: goto L_70002221e4; case 0x7000222220ull: goto L_7000222220; case 0x7000222240ull: goto L_7000222240; case 0x700022226cull: goto L_700022226c; case 0x700022228cull: goto L_700022228c; case 0x70002222d8ull: goto L_70002222d8; case 0x7000222304ull: goto L_7000222304; case 0x70002223d4ull: goto L_70002223d4; case 0x70002223f8ull: goto L_70002223f8; case 0x7000222404ull: goto L_7000222404; case 0x7000222444ull: goto L_7000222444; case 0x700022245cull: goto L_700022245c; case 0x700022247cull: goto L_700022247c; case 0x70002224a0ull: goto L_70002224a0; case 0x70002224c4ull: goto L_70002224c4; case 0x70002224f0ull: goto L_70002224f0; case 0x7000222520ull: goto L_7000222520; case 0x700022254cull: goto L_700022254c; case 0x70002225a4ull: goto L_70002225a4; case 0x70002225f0ull: goto L_70002225f0; case 0x7000222600ull: goto L_7000222600; case 0x7000222620ull: goto L_7000222620; case 0x700022262cull: goto L_700022262c; case 0x7000222644ull: goto L_7000222644; case 0x7000222668ull: goto L_7000222668; case 0x700022268cull: goto L_700022268c; case 0x70002226e0ull: goto L_70002226e0; case 0x7000222718ull: goto L_7000222718; case 0x700022273cull: goto L_700022273c; case 0x7000222760ull: goto L_7000222760; case 0x7000222780ull: goto L_7000222780; case 0x70002227f8ull: goto L_70002227f8; case 0x7000222840ull: goto L_7000222840; case 0x7000222870ull: goto L_7000222870; case 0x70002228a4ull: goto L_70002228a4; case 0x70002228c8ull: goto L_70002228c8; case 0x70002228ecull: goto L_70002228ec; case 0x700022290cull: goto L_700022290c; case 0x7000222930ull: goto L_7000222930; case 0x7000222954ull: goto L_7000222954; case 0x7000222978ull: goto L_7000222978; case 0x7000222998ull: goto L_7000222998; case 0x70002229bcull: goto L_70002229bc; case 0x70002229e0ull: goto L_70002229e0; case 0x7000222a28ull: goto L_7000222a28; case 0x7000222a4cull: goto L_7000222a4c; case 0x7000222a70ull: goto L_7000222a70; case 0x7000222a94ull: goto L_7000222a94; case 0x7000222ab8ull: goto L_7000222ab8; case 0x7000222ad4ull: goto L_7000222ad4; case 0x7000222af4ull: goto L_7000222af4; case 0x7000222b1cull: goto L_7000222b1c; case 0x7000222b2cull: goto L_7000222b2c; case 0x7000222b54ull: goto L_7000222b54; case 0x7000222b68ull: goto L_7000222b68; case 0x7000222bc4ull: goto L_7000222bc4; case 0x7000222be0ull: goto L_7000222be0; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_7000221700:;
    c->x[24] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[24] + 0x5d8ull; uint64_t v = LD64(ea); c->x[24] = (uint64_t)(v); }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x30ull));
    x1 = (uint32_t)((fc_sub32(&F, CC_NE)) ? 0u : (uint32_t)(0u + 1));
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000221720ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232f10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000221744; }
    x0 = (uint32_t)(0xbull);
    x30 = 0x7000221734ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0xcull);
    x30 = 0x700022173cull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0xdull);
    x30 = 0x7000221744ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000221744:;
    c->x[22] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[22] + 0xc40ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    x8 = (uint32_t)((uint32_t)x9 << ((uint32_t)x8 & 31));
    x9 = (uint32_t)(0x218ull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    if (fc_sub32(&F, CC_LS)) F.nz = nz_sub32((uint32_t)x8, 0x0ull); else F.nz = 0x40000000ull;
    if (fc_nz(&F, CC_EQ)) { goto L_7000222c20; }
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x668ull; uint64_t v = LD64(ea); c->x[10] = (uint64_t)(v); }
    { uint64_t ea = c->x[10] + 0x48ull; uint64_t v = LD32(ea); c->x[11] = (uint64_t)(v); }
    c->x[11] = (uint32_t)((uint32_t)c->x[11] & 0xfffffeffull);
    { uint64_t ea = c->x[10] + 0x48ull; ST32(ea, (uint32_t)c->x[11]); }
    x8 = (uint64_t)(x9 + 0x668ull);
    { uint64_t ea = x9 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x48ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] & 0xfffffdffull);
    { uint64_t ea = x9 + 0x48ull; ST32(ea, (uint32_t)c->x[10]); }
    goto L_7000222c28;
L_7000221798:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002217acull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022ab00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1ull);
    goto L_7000222e0c;
L_70002217b4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002217c8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022fb90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x2ull);
    goto L_7000222e0c;
L_70002217d8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002217ecull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022acc0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x70002217f4ull; c->x[30] = x30; f_70001bad20(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x4ull);
    goto L_7000222e0c;
L_70002217fc:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221810ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022b1d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint32_t)(0x5ull);
    goto L_7000222e0c;
L_700022181c:;
    x30 = 0x7000221820ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bad80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x3ull);
    goto L_7000222e0c;
L_700022182c:;
    x0 = (uint32_t)(0u | 0x2ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000221838ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bb150(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222c14; }
    c->x[20] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[20] + 0xc40ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x7ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000221868; }
    x30 = 0x7000221858ull; c->x[8] = x8; c->x[30] = x30; f_70000fe3c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222ff4; }
    x30 = 0x7000221860ull; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222ff4; }
L_7000221868:;
    x30 = 0x700022186cull; c->x[8] = x8; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002218a0; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x6c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70002218a0; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002218a0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001b6a10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70002218a0:;
    x8 = (uint32_t)(0u | 0x8ull);
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x1eull; ST8(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 - 0x3ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x7ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e10; }
    x0 = (uint32_t)(0xbull);
    x30 = 0x70002218c8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0xcull);
    x30 = 0x70002218d0ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0xdull);
    x30 = 0x70002218d8ull; c->x[0] = x0; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002218ecull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700022fc70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e10; }
    x9 = (uint32_t)(0u | 0x1ull);
    x8 = (uint32_t)((uint32_t)x9 << ((uint32_t)x8 & 31));
    x9 = (uint32_t)(0x218ull);
    (void)(flogic32(&F, (uint32_t)((uint32_t)x8 & (uint32_t)x9)));
    if (fc_logic32(&F, CC_EQ)) { goto L_7000222e10; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x48ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] & 0xfffffeffull);
    { uint64_t ea = x9 + 0x48ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 & 0xfffffdffull);
    { uint64_t ea = x8 + 0x48ull; ST32(ea, (uint32_t)x9); }
    x8 = (uint32_t)(0u | 0x6ull);
    goto L_7000222e0c;
L_7000221938:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022194cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022fc90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    c->v[0] = 0u;
    x0 = (uint32_t)(0xffffffffull);
    x30 = 0x700022195cull; c->x[0] = x0; c->x[30] = x30; f_70001ae260(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x7ull);
    goto L_7000222e0c;
L_7000221964:;
    x30 = 0x7000221968ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001ae2e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x8ull);
    goto L_7000222e0c;
L_7000221974:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221988ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022fca0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x9ull);
    goto L_7000222e0c;
L_7000221998:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002219acull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022fd90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222d6c; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002219c8; }
    goto L_7000222e10;
L_70002219c0:;
    x30 = 0x70002219c4ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000054870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
L_70002219c8:;
    x8 = (uint32_t)(0xbull);
    goto L_7000222e0c;
L_70002219d0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002219e4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700022fe90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222d74; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0xcull);
    goto L_7000222e0c;
L_70002219fc:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221a10ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000230270(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000221fb4; }
    goto L_7000222c70;
L_7000221a1c:;
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221a30ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000230350(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x9ull));
    x8 = (uint32_t)((uint32_t)x9 << ((uint32_t)x8 & 31));
    x9 = (uint32_t)(0x218ull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    if (fc_sub32(&F, CC_LS)) F.nz = nz_sub32((uint32_t)x8, 0x0ull); else F.nz = 0x40000000ull;
    if (fc_nz(&F, CC_EQ)) { goto L_7000221fbc; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x48ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] | 0x10ull);
    { uint64_t ea = x9 + 0x48ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x48ull; uint64_t v = LD32(ea); c->x[10] = (uint64_t)(v); }
    c->x[10] = (uint32_t)((uint32_t)c->x[10] | 0x100ull);
    { uint64_t ea = x9 + 0x48ull; ST32(ea, (uint32_t)c->x[10]); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 | 0x200ull);
    { uint64_t ea = x8 + 0x48ull; ST32(ea, (uint32_t)x9); }
    x8 = (uint32_t)(0u | 0x1eull);
    goto L_7000222e0c;
L_7000221a9c:;
    x30 = 0x7000221aa0ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0x240ull);
    x30 = 0x7000221aa8ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000221d30; }
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 24; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); x1 = (uint64_t)(b); }
    x30 = 0x7000221ac4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_7000236d80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 7) & 1) == 0) { goto L_7000221d30; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 24; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); x1 = (uint64_t)(b); }
    x30 = 0x7000221ad8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70002494a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000221ae0ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000221af0ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000221b0c; }
L_7000221b00:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000221b00; }
L_7000221b0c:;
    { uint64_t ea = x19 + 0x8b0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000221b20; }
    x8 = (uint32_t)(0u | 0x6ull);
    { uint64_t ea = x19 + 0x8b0ull; ST32(ea, (uint32_t)x8); }
L_7000221b20:;
    x30 = 0x7000221b24ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0x240ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000221b30ull; c->x[1] = x1; c->x[30] = x30; f_700009a380(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x12ull);
    goto L_7000222e0c;
L_7000221b38:;
    x30 = 0x7000221b3cull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0x241ull);
    x30 = 0x7000221b44ull; c->x[1] = x1; c->x[30] = x30; f_700009a990(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000221bd4; }
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 24; uint64_t a = LD32(ea), b = LD32(ea + 4); x0 = (uint64_t)(a); x1 = (uint64_t)(b); }
    x30 = 0x7000221b60ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_7000236d80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 7) & 1) == 0) { goto L_7000221bd4; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221b7cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000221b84ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000221b94ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000221bb0; }
L_7000221ba4:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000221ba4; }
L_7000221bb0:;
    { uint64_t ea = x19 + 0x8b0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fadd32(&F, (uint32_t)x8, 0x1ull));
    if (fc_add32(&F, CC_NE)) { goto L_7000221bc4; }
    x8 = (uint32_t)(0xaull);
    { uint64_t ea = x19 + 0x8b0ull; ST32(ea, (uint32_t)x8); }
L_7000221bc4:;
    x30 = 0x7000221bc8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0x241ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000221bd4ull; c->x[1] = x1; c->x[30] = x30; f_700009a380(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000221bd4:;
    x8 = (uint32_t)(0u | 0x10ull);
    goto L_7000222e0c;
L_7000221bdc:;
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x0 + 0x39ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) != 0) { goto L_7000222e10; }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221c04ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221c1cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x11ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xdb8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x41bcull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x4b0000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000222ffc; }
    x0 = (uint32_t)(0x53ull);
    x30 = 0x7000221c48ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000072920(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000221c4c:;
    x30 = 0x7000221c50ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x7000221c58ull; c->x[30] = x30; f_7000072b10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000221f28; }
    if ((uint32_t)x0 != 0) { goto L_7000222e10; }
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221c84ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221c9cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x30ull);
    goto L_7000222e0c;
L_7000221ca4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x39ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 5) & 1) != 0) { goto L_7000222e10; }
    /* The normal modal stores its 0/1 result at config+0x2ff and releases
       the retained task. Direct entry reuses that choice without opening it. */
    if(catherine_dev_loader_skip_puzzle_loading_ui()) {
        const uint64_t holder=LD64(0x7000cc9f60ull);
        const uint64_t config=holder?LD64(holder):0;
        if(config) {
            c->x[20]=LD8(config+0x2ff)!=0;
            x19=c->x[20]?0x15:0x14;
            goto L_70002230a8;
        }
    }
    x8 = (uint32_t)(0x13ull);
    x0 = (uint32_t)(0x31ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x7000221cccull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072920(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000221cd0:;
    x30 = 0x7000221cd4ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x7000221cdcull; c->x[30] = x30; f_7000072b10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_70002230a0; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002230b4; }
    x19 = (uint32_t)(0x15ull);
    c->x[20] = (uint32_t)(0u | 0x1ull);
    goto L_70002230a8;
L_7000221cf4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1a8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    x0 = (uint64_t)(c->sp + 0x40ull);
    { uint64_t ea = c->sp + 64; ST64(ea, x9); ST64(ea + 8, x8); }
    x30 = 0x7000221d20ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->sp + 0x40ull);
    x30 = 0x7000221d2cull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x19 >> 0) & 1) != 0) { goto L_7000222e10; }
L_7000221d30:;
    x8 = (uint32_t)(0x16ull);
    goto L_7000222e0c;
L_7000221d38:;
    c->x[20] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[20] + 0x5d8ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1a8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    x0 = (uint64_t)(c->sp + 0x30ull);
    { uint64_t ea = c->sp + 48; ST64(ea, x9); ST64(ea + 8, x8); }
    x30 = 0x7000221d64ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->sp + 0x30ull);
    x30 = 0x7000221d70ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x19 >> 0) & 1) != 0) { goto L_7000222e10; }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    goto L_7000222c84;
L_7000221d7c:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000221d84ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000221d94ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000221db0; }
L_7000221da4:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000221da4; }
L_7000221db0:;
    c->x[22] = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + c->x[22]; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x44ull; uint64_t v = LD32(ea); c->x[20] = (uint64_t)(v); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xdb8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221dccull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000237bd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + c->x[22]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221dd4ull; c->x[0] = x0; c->x[30] = x30; f_700021e4a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x654ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + c->x[22]; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[3] = (uint32_t)(0xffffffffull);
    x1 = (uint32_t)(0u | (uint32_t)c->x[20]);
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    c->x[2] = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x8 + 1));
    x30 = 0x7000221df0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021e210(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222c78; }
    x8 = (uint32_t)(0x17ull);
    goto L_7000222e0c;
L_7000221dfc:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000221e04ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000221e14ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000221e30; }
L_7000221e24:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000221e24; }
L_7000221e30:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0xaull);
    x30 = 0x7000221e40ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021d390(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x7000221e48ull; c->x[30] = x30; f_700024d760(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x18ull);
    goto L_7000222e0c;
L_7000221e50:;
    x30 = 0x7000221e54ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700024d840(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x7000221e5cull; c->x[30] = x30; f_700024d7d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0x1d9ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    x30 = 0x7000221e6cull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000278010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000221e74ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000221e84ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000221ea0; }
L_7000221e94:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000221e94; }
L_7000221ea0:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x7ull);
    x30 = 0x7000221eb0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021d390(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222dd0; }
    x0 = (uint32_t)(0x1e4ull);
    goto L_7000222dd4;
L_7000221ebc:;
    x30 = 0x7000221ec0ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700024d8c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221ee4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000221eecull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000221fbc; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000221f00ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000221fbc; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_7000221f0c:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000223210; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000221f0c; }
    goto L_7000221fbc;
L_7000221f20:;
    x30 = 0x7000221f24ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
L_7000221f28:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000221f48ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x20ull);
    goto L_7000222e0c;
L_7000221f50:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221f64ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002347a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x1cull);
    goto L_7000222e0c;
L_7000221f74:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221f88ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002348b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000221fbc; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x1dull);
    goto L_7000222e0c;
L_7000221fa0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221fb4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234920(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000221fb4:;
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_7000221fbc:;
    x8 = (uint32_t)(0u | 0x1eull);
    goto L_7000222e0c;
L_7000221fc4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221fd8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000230470(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1full);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_7000221fe0:;
    x30 = 0x7000221fe4ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001ae2e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000221ffcull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000230830(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002221dc; }
    goto L_7000222e10;
L_7000222008:;
    c->x[20] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[20] + 0x5d8ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022201cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002309a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 + 0x2ull);
    (void)(fsub32(&F, (uint32_t)x8, 0xdull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e10; }
    x9 = (uint64_t)(0x70007cd000ull);
    x9 = (uint64_t)(x9 + 0x4f0ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x700022203cull: goto L_700022203c; case 0x7000222498ull: goto L_7000222498; case 0x70002224bcull: goto L_70002224bc; case 0x70002224e8ull: goto L_70002224e8; case 0x7000222b24ull: goto L_7000222b24; case 0x7000222e10ull: goto L_7000222e10; case 0x7000223268ull: goto L_7000223268; case 0x7000223270ull: goto L_7000223270; case 0x70002232fcull: goto L_70002232fc; case 0x7000223304ull: goto L_7000223304; case 0x700022330cull: goto L_700022330c; case 0x7000223314ull: goto L_7000223314; case 0x700022331cull: goto L_700022331c; case 0x700022332cull: goto L_700022332c; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_700022203c:;
    x8 = (uint32_t)(0x26ull);
    goto L_7000222e0c;
L_7000222044:;
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222058ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000231790(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x6ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | (uint32_t)x0);
    x9 = (uint64_t)(0x70007cd000ull);
    x9 = (uint64_t)(x9 + 0x4d4ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x7000222078ull: goto L_7000222078; case 0x70002221dcull: goto L_70002221dc; case 0x7000222b24ull: goto L_7000222b24; case 0x70002231b4ull: goto L_70002231b4; case 0x70002231ccull: goto L_70002231cc; case 0x70002231d4ull: goto L_70002231d4; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_7000222078:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222080ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222454; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000222094ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222454; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70002220a0:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70002233b0; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70002220a0; }
    goto L_7000222454;
L_70002220b4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002220c8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234aa0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222de8; }
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002221d4; }
    goto L_70002229b4;
L_70002220dc:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002220f0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234d60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002221dc; }
    goto L_7000222e10;
L_70002220fc:;
    { uint64_t ea = x19 + 0x28ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000222d40; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700022210cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint64_t)(0ull | x0);
    if (x0 == 0) { goto L_7000222144; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    c->pc = x8; x30 = 0x7000222124ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222140; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_7000222130:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000222144; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000222130; }
L_7000222140:;
    x19 = (uint64_t)(0ull | 0ull);
L_7000222144:;
    { uint64_t ea = x19 + 0x18cull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 0) & 1) != 0) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x20ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000222174; }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x48ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 & 0xffffffbfull);
    { uint64_t ea = x8 + 0x48ull; ST32(ea, (uint32_t)x9); }
L_7000222174:;
    { uint64_t ea = x19 + 0x10ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 & 0xfffffdffull);
    { uint64_t ea = x19 + 0x10ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e10;
L_7000222184:;
    x30 = 0x7000222188ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x7000222190ull; c->x[30] = x30; f_7000072b10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000223008; }
L_7000222194:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x70002221b4ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70002221b8ull; c->x[30] = x30; f_70002776b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x20ull);
    goto L_7000222e0c;
L_70002221c0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002221d4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002346b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_70002221d4:;
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_70002221dc:;
    x8 = (uint32_t)(0u | 0x20ull);
    goto L_7000222e0c;
L_70002221e4:;
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002221f8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000231f80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x30 = 0x7000222204ull; c->x[30] = x30; f_70001af250(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70002229b4; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000222218ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700022ce60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x29ull);
    goto L_7000222e0c;
L_7000222220:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222234ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232100(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    goto L_70002229b4;
L_7000222240:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222254ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232200(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222284; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x2aull);
    goto L_7000222e0c;
L_700022226c:;
    x30 = 0x7000222270ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000054870(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222284ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002476c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000222284:;
    x8 = (uint32_t)(0x2bull);
    goto L_7000222e0c;
L_700022228c:;
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002222a0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232450(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 - 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e10; }
    x9 = (uint64_t)(0x70007cd000ull);
    x9 = (uint64_t)(x9 + 0x4c0ull);
    { uint64_t ea = x9 + (x8 << 2); uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + x9);
    switch (x8) { case 0x70002222c0ull: goto L_70002222c0; case 0x7000223164ull: goto L_7000223164; case 0x700022316cull: goto L_700022316c; case 0x7000223174ull: goto L_7000223174; case 0x70002231c4ull: goto L_70002231c4; default: break; }
    c->nzcv = fnz_sub32(&F); c->x[8] = x8; c->x[9] = x9; c->pc = x8; __attribute__((musttail)) return rt_dispatch(c);
L_70002222c0:;
    x30 = 0x70002222c4ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001af1a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_70002222d0; }
    x30 = 0x70002222ccull; c->x[30] = x30; f_70001af1e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70002233f0; }
L_70002222d0:;
    x8 = (uint32_t)(0x2eull);
    goto L_7000222e0c;
L_70002222d8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002222ecull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002327e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222454; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x48ull);
    goto L_7000222e0c;
L_7000222304:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222318ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232980(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x20ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700022232cull; c->x[8] = x8; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce5cull);
    { uint64_t ea = x0 + x8; uint64_t v = LD8(ea); x19 = (uint64_t)(v); }
    x30 = 0x7000222338ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce60ull);
    x9 = (uint32_t)(0x9b58ull);
    x8 = (uint64_t)(x0 + x8);
    x9 = (uint64_t)(x0 + x9);
    (void)(fsub32(&F, (uint32_t)x19, 0x0ull));
    x8 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222390; }
    x30 = 0x7000222360ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce5cull);
    { uint64_t ea = x0 + x8; uint64_t v = LD8(ea); x19 = (uint64_t)(v); }
    x30 = 0x700022236cull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce60ull);
    x9 = (uint32_t)(0x9b58ull);
    x8 = (uint64_t)(x0 + x8);
    x9 = (uint64_t)(x0 + x9);
    (void)(fsub32(&F, (uint32_t)x19, 0x0ull));
    x8 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_7000222390:;
    x30 = 0x7000222394ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700024d670(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222fe8; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70002223a0ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222e10; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x70002223b4ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_70002223c0:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700022322c; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_70002223c0; }
    goto L_7000222e10;
L_70002223d4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002223e8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232b60(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_7000222e10; }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x0); }
    goto L_7000222e10;
L_70002223f8:;
    x30 = 0x70002223fcull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001ae2e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) != 0) { goto L_7000222e10; }
    goto L_7000222454;
L_7000222404:;
    x30 = 0x7000222408ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700022243c; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x6c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700022243c; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x8260ull);
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x70000ull);
    { uint64_t ea = x8 + x9; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022243cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001b6a10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_700022243c:;
    x8 = (uint32_t)(0x33ull);
    goto L_7000222e0c;
L_7000222444:;
    x0 = (uint32_t)(0u | 0x2ull);
    x1 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000222450ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001bb150(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222c14; }
L_7000222454:;
    x8 = (uint32_t)(0x2full);
    goto L_7000222e0c;
L_700022245c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222470ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235210(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    goto L_7000222498;
L_700022247c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222490ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235290(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_7000222498:;
    x8 = (uint32_t)(0x37ull);
    goto L_7000222e0c;
L_70002224a0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002224b4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235310(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_70002224bc:;
    x8 = (uint32_t)(0x39ull);
    goto L_7000222e0c;
L_70002224c4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002224d8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002353a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70002224e8; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_70002224e8:;
    x8 = (uint32_t)(0u | 0x38ull);
    goto L_7000222e0c;
L_70002224f0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222504ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235420(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x32ull);
    x0 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700022251cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001bb130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000222520:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222534ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002354d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 - 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_CS)) { goto L_7000222ca0; }
    x8 = (uint32_t)(0x3aull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222cac;
L_700022254c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222560ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002355c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x488ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x8 = (uint64_t)(0x700071a000ull);
    c->x[2] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[2] + 0x948ull; uint64_t v = LD64(ea); c->x[2] = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    { uint64_t ea = x8 + 0x89cull; c->v[0] = LD32(ea); }
    x30 = 0x700022258cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700008c7d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222710; }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x19); }
    goto L_7000222b24;
L_70002225a4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002225b8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002356e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000222e10; }
    c->v[0] = 0x3f800000ull;
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint32_t)(0xffffffffull);
    x30 = 0x70002225ccull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_70001ae260(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222710; }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x19, 0x7ull));
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x19); }
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222b24; }
    x8 = (uint32_t)(0x5cull);
    goto L_7000222e0c;
L_70002225f0:;
    x0 = (uint32_t)(0x5aull);
    x30 = 0x70002225f8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072920(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x3dull);
    goto L_7000222e0c;
L_7000222600:;
    x30 = 0x7000222604ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x30 = 0x700022260cull; c->x[30] = x30; f_7000072b10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_700022263c; }
    if ((uint32_t)x0 != 0) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x3eull);
    goto L_7000222e0c;
L_7000222620:;
    x30 = 0x7000222624ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70000fe540(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x3full);
    goto L_7000222e0c;
L_700022262c:;
    x30 = 0x7000222630ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70000fe550(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 | 0x2ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_700022263c:;
    x8 = (uint32_t)(0u | 0x40ull);
    goto L_7000222e0c;
L_7000222644:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222658ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232e10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002226c8; }
    x8 = (uint32_t)(0x41ull);
    goto L_7000222e0c;
L_7000222668:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022267cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000232e40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x42ull);
    goto L_7000222e0c;
L_700022268c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1a8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    x0 = (uint64_t)(c->sp + 0x8ull);
    { uint64_t ea = c->sp + 8; ST64(ea, x9); ST64(ea + 8, x8); }
    x30 = 0x70002226b8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->sp + 0x8ull);
    x30 = 0x70002226c4ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x19 >> 0) & 1) != 0) { goto L_7000222e10; }
L_70002226c8:;
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_7000222b24; }
L_70002226d8:;
    x8 = (uint32_t)(0x43ull);
    goto L_7000222e0c;
L_70002226e0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002226f4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235980(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000222e10; }
    c->v[0] = 0x3f800000ull;
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint32_t)(0xffffffffull);
    x30 = 0x7000222708ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_70001ae260(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222dbc; }
L_7000222710:;
    x8 = (uint32_t)(0x31ull);
    goto L_7000222e0c;
L_7000222718:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022272cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000233ba0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x45ull);
    goto L_7000222e0c;
L_700022273c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222750ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000233d00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x46ull);
    goto L_7000222e0c;
L_7000222760:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222774ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000233e40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    goto L_7000222b24;
L_7000222780:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222794ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000233ee0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222d7c; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    x8 = (uint32_t)((uint32_t)x9 << ((uint32_t)x8 & 31));
    x9 = (uint32_t)(0x650ull);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)x9);
    if (fc_sub32(&F, CC_LS)) F.nz = nz_sub32((uint32_t)x8, 0x0ull); else F.nz = 0x40000000ull;
    if (fc_nz(&F, CC_EQ)) { goto L_7000222c0c; }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x7ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222c0c; }
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222c0c; }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0u | 0x60ull);
    goto L_7000222e0c;
L_70002227f8:;
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022280cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002340e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x644ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    if (((x8 >> 31) & 1) != 0) { goto L_7000223040; }
    x8 = (uint32_t)(0x2dull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[0] = LD32(ea); }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700022283cull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70001adf80(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000222840:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222854ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002343d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222df0; }
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222df8; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222c0c; }
    goto L_7000222e10;
L_7000222870:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222884ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235020(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fadd32(&F, (uint32_t)x0, 0x1ull));
    if (fc_add32(&F, CC_EQ)) { goto L_70002228e4; }
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222e08; }
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x4bull);
    goto L_7000222e0c;
L_70002228a4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002228b8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235080(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x4cull);
    goto L_7000222e0c;
L_70002228c8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002228dcull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_70002228e4:;
    x8 = (uint32_t)(0x4dull);
    goto L_7000222e0c;
L_70002228ec:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222900ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235170(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222e08; }
    goto L_7000222e10;
L_700022290c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222920ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234fd0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x4full);
    goto L_7000222e0c;
L_7000222930:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222944ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234fe0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x21ull);
    goto L_7000222e0c;
L_7000222954:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222968ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234960(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x51ull);
    goto L_7000222e0c;
L_7000222978:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x700022298cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002349d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222b24; }
    goto L_7000222e10;
L_7000222998:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002229acull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234a50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_70002229b4:;
    x8 = (uint32_t)(0x29ull);
    goto L_7000222e0c;
L_70002229bc:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002229d0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000235f40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x54ull);
    goto L_7000222e0c;
L_70002229e0:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002229f4ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000236060(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222a00ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_70002ea390(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000222a08ull; c->x[1] = x1; c->x[30] = x30; f_70002ecce0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222a18ull; c->x[0] = x0; c->x[30] = x30; f_70002ea390(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000222a20ull; c->x[1] = x1; c->x[30] = x30; f_70002ecce0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x55ull);
    goto L_7000222e0c;
L_7000222a28:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222a3cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000236080(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x56ull);
    goto L_7000222e0c;
L_7000222a4c:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222a60ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000236140(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x57ull);
    goto L_7000222e0c;
L_7000222a70:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222a84ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002361c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    x8 = (uint32_t)(0x5aull);
    goto L_7000222e0c;
L_7000222a94:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222aa8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000231ce0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222d84; }
    if ((uint32_t)x0 == 0) { goto L_70002221dc; }
    goto L_7000222e10;
L_7000222ab8:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222accull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000231e30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 != 0) { goto L_7000222e10; }
    goto L_70002221dc;
L_7000222ad4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222ae8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70002361f0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222c0c; }
    goto L_7000222e10;
L_7000222af4:;
    x30 = 0x7000222af8ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222b10ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000234530(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    goto L_7000222b4c;
L_7000222b1c:;
    x30 = 0x7000222b20ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
L_7000222b24:;
    x8 = (uint32_t)(0x47ull);
    goto L_7000222e0c;
L_7000222b2c:;
    x30 = 0x7000222b30ull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222b48ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000234660(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if ((uint32_t)x0 == 0) { goto L_7000222e10; }
L_7000222b4c:;
    x0 = (uint64_t)(0xffffffffffffffffull);
    goto L_7000222e14;
L_7000222b54:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x1eull; ST8(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x5full);
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e10;
L_7000222b68:;
    x30 = 0x7000222b6cull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000072a70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x19 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x19 + 0x5d8ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = x0 + 96; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->pc = x8; x30 = 0x7000222b90ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222bac; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0u);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000222bacull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000222bac:;
    x30 = 0x7000222bb0ull; c->x[30] = x30; f_70001bad00(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e2c; }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x5ull);
    goto L_7000222e74;
L_7000222bc4:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222bd8ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234730(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x61ull);
    goto L_7000222e0c;
L_7000222be0:;
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x1eull; ST8(ea, (uint32_t)x8); }
    x30 = 0x7000222becull; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001b9970(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint32_t)(0u | (uint32_t)x0);
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222c04ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_7000234750(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222cd0; }
L_7000222c0c:;
    x8 = (uint32_t)(0x5dull);
    goto L_7000222e0c;
L_7000222c14:;
    x0 = (uint32_t)(0u | 0x2ull);
    x30 = 0x7000222c1cull; c->x[0] = x0; c->x[30] = x30; f_70001bb110(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000222c20:;
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x8 = (uint64_t)(x8 + 0x668ull);
L_7000222c28:;
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xf8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x10ull);
    c->x[2] = (uint32_t)(0xffffffffull);
    x0 = (uint64_t)(c->sp + 0x18ull);
    x1 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = c->sp + 24; ST64(ea, x9); ST64(ea + 8, x8); }
    x30 = 0x7000222c50ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_70001deee0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x18ull);
    x30 = 0x7000222c58ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222ce4; }
    (void)(fsub32(&F, (uint32_t)x19, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222cec; }
    (void)(fsub32(&F, (uint32_t)x19, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222ed0; }
L_7000222c70:;
    x8 = (uint32_t)(0xdull);
    goto L_7000222e0c;
L_7000222c78:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_7000222c84:;
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000222c98ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1eull);
    goto L_7000222e0c;
L_7000222ca0:;
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x3aull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_7000222cac:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222cc8; }
    (void)(fsub32(&F, (uint32_t)x8, 0x6ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_7000222cc8:;
    x8 = (uint32_t)(0x3bull);
    goto L_7000222e0c;
L_7000222cd0:;
    x30 = 0x7000222cd4ull; c->x[30] = x30; f_70000fe3c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x19, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222c0c; }
    if (((x0 >> 0) & 1) != 0) { goto L_7000222e10; }
    goto L_7000222c0c;
L_7000222ce4:;
    x8 = (uint32_t)(0u | 0x1eull);
    goto L_7000222ecc;
L_7000222cec:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222cf4ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000222d04ull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000222d20; }
L_7000222d14:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_7000222d14; }
L_7000222d20:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = c->x[20] + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x7ull);
    (void)(fsub32(&F, (uint32_t)c->x[23], 0x30ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222eac; }
    x30 = 0x7000222d38ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021d280(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x16ull);
    goto L_7000222ecc;
L_7000222d40:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x5d8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000222d54ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; f_7000234ec0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    { uint64_t ea = x19 + 0x28ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x28ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e10;
L_7000222d6c:;
    x8 = (uint32_t)(0xaull);
    goto L_7000222e0c;
L_7000222d74:;
    x8 = (uint32_t)(0x1bull);
    goto L_7000222e0c;
L_7000222d7c:;
    x8 = (uint32_t)(0x53ull);
    goto L_7000222e0c;
L_7000222d84:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222d8cull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70002221dc; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x7000222d9cull; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_70002221dc; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_7000222da8:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70002221dc; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000222da8; }
    goto L_70002221dc;
L_7000222dbc:;
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x19); }
    x8 = (uint32_t)(0x5cull);
    goto L_7000222e0c;
L_7000222dd0:;
    x0 = (uint32_t)(0x1e5ull);
L_7000222dd4:;
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000222de0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000278010(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x19ull);
    goto L_7000222e0c;
L_7000222de8:;
    x8 = (uint32_t)(0x23ull);
    goto L_7000222e0c;
L_7000222df0:;
    x8 = (uint32_t)(0x4aull);
    goto L_7000222e0c;
L_7000222df8:;
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x9); }
L_7000222e08:;
    x8 = (uint32_t)(0x5bull);
L_7000222e0c:;
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_7000222e10:;
    x0 = (uint64_t)(0ull | 0ull);
L_7000222e14:;
    { uint64_t ea = c->sp + 208; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); x19 = (uint64_t)(b); }
    { uint64_t ea = c->sp + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = c->sp + 160; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    c->sp = (uint64_t)(c->sp + 0xe0ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; return;
L_7000222e2c:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0xffffffffffffffffull);
    (void)(fsub32(&F, (uint32_t)x8, 0xaull));
    if (fc_sub32(&F, CC_HI)) { goto L_7000222e14; }
    x9 = (uint32_t)(0u | 0x1ull);
    x8 = (uint32_t)((uint32_t)x9 << ((uint32_t)x8 & 31));
    x9 = (uint32_t)(0x650ull);
    (void)(flogic32(&F, (uint32_t)((uint32_t)x8 & (uint32_t)x9)));
    if (fc_logic32(&F, CC_EQ)) { goto L_7000223250; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0x6c0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x38ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_7000223394; }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x2ull);
L_7000222e74:;
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x8 + 0x18ull; ST32(ea, 0u); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x488ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[2] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    { uint64_t ea = c->x[2] + 0x948ull; uint64_t v = LD64(ea); c->x[2] = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    x1 = (uint32_t)(0u | 0u);
    x30 = 0x7000222e9cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700008c7d0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x47ull);
    x0 = (uint64_t)(0ull | 0ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e14;
L_7000222eac:;
    x30 = 0x7000222eb0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021db20(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[24] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000222ec8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0xeull);
L_7000222ecc:;
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_7000222ed0:;
    x8 = (uint32_t)((uint32_t)x19 | 0x2ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
    { uint64_t ea = c->x[22] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0xbull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222e10; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222ef0ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x20ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    c->v[0] = 0x3f800000ull;
    c->v[1] = 0u;
    VW(vu64, 1, 2, VREG(vu64, 0) | VREG(vu64, 0));
    VW(vu64, 1, 3, VREG(vu64, 1) | VREG(vu64, 1));
    c->x[20] = (uint64_t)(x19 + 0x688ull);
    x1 = (uint32_t)(0x64ull);
    c->x[2] = (uint32_t)(0u | 0x2ull);
    x0 = (uint64_t)(0ull | c->x[20]);
    x30 = 0x7000222f18ull; c->x[0] = x0; c->x[1] = x1; c->x[19] = x19; c->x[30] = x30; f_7000089340(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x3f800000ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint64_t)(0ull | c->x[20]);
    { uint64_t ea = x19 + 0x6a0ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x6a8ull; ST32(ea, 0u); }
    x30 = 0x7000222f34ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_70000880b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(x19 + 0x7c8ull);
    x30 = 0x7000222f3cull; c->x[0] = x0; c->x[30] = x30; f_7000086800(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000222f40ull; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce5cull);
    { uint64_t ea = x0 + x8; uint64_t v = LD8(ea); x19 = (uint64_t)(v); }
    x30 = 0x7000222f4cull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce60ull);
    x9 = (uint32_t)(0x9b58ull);
    x8 = (uint64_t)(x0 + x8);
    x9 = (uint64_t)(x0 + x9);
    (void)(fsub32(&F, (uint32_t)x19, 0x0ull));
    x8 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x3ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000222fa4; }
    x30 = 0x7000222f74ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce5cull);
    { uint64_t ea = x0 + x8; uint64_t v = LD8(ea); x19 = (uint64_t)(v); }
    x30 = 0x7000222f80ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0xce60ull);
    x9 = (uint32_t)(0x9b58ull);
    x8 = (uint64_t)(x0 + x8);
    x9 = (uint64_t)(x0 + x9);
    (void)(fsub32(&F, (uint32_t)x19, 0x0ull));
    x8 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x9 : (uint64_t)(x8));
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD16(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000222e10; }
L_7000222fa4:;
    x30 = 0x7000222fa8ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700024d670(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222fe8; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222fb4ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222e10; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000222fc8ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_7000222fd4:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_700022322c; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_7000222fd4; }
    goto L_7000222e10;
L_7000222fe8:;
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000222ff0ull; c->x[0] = x0; c->x[30] = x30; f_700024d6e0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000222ff4:;
    x30 = 0x7000222ff8ull; c->x[30] = x30; f_7000221570(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000222ffc:;
    x0 = (uint32_t)(0x52ull);
    x30 = 0x7000223004ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000072920(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000223008:;
    x30 = 0x700022300cull; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222194; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000223020ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222194; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_700022302c:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000223414; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_700022302c; }
    goto L_7000222194;
L_7000223040:;
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd10ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_700022305c; }
    { uint64_t ea = x8 + 0x10ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 & 0xfffffffdull);
    { uint64_t ea = x8 + 0x10ull; ST32(ea, (uint32_t)x9); }
L_700022305c:;
    x8 = (uint32_t)(0u | 0x20ull);
    x0 = (uint32_t)(0u | 0u);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700022306cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222e10; }
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x7000223080ull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (x0 == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
L_700022308c:;
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000223428; }
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 != 0) { goto L_700022308c; }
    goto L_7000222e10;
L_70002230a0:;
    c->x[20] = (uint32_t)(0u | 0u);
    x19 = (uint32_t)(0x14ull);
L_70002230a8:;
    x30 = 0x70002230acull; c->x[19] = x19; c->x[30] = x30; f_700009bed0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x2ffull; ST8(ea, (uint32_t)c->x[20]); }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x19); }
L_70002230b4:;
    c->x[21] = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = c->x[21] + 0x5d8ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x58ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x1a8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[20] = (uint64_t)(x9 + 0x10ull);
    x0 = (uint64_t)(c->x[29] - 0x60ull);
    { uint64_t ea = c->x[29] - 96; ST64(ea, c->x[20]); ST64(ea + 8, x8); }
    x30 = 0x70002230e0ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_700009eb90(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(c->x[29] - 0x60ull);
    x30 = 0x70002230ecull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x19 >> 0) & 1) != 0) { goto L_7000222e10; }
    x0 = (uint64_t)(c->sp + 0x50ull);
    x1 = (uint64_t)(0ull | 0ull);
    x30 = 0x70002230fcull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_700009da30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(c->sp + 0x60ull);
    x0 = (uint64_t)(c->sp + 0x50ull);
    x30 = 0x7000223108ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000225a10(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[21] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->sp + 0x68ull; uint64_t v = LD64(ea); c->x[22] = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); c->x[21] = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 80; ST64(ea, c->x[20]); ST64(ea + 8, c->x[22]); }
    x19 = (uint64_t)(c->x[21] + 0x1a0ull);
    { uint64_t ea = c->x[29] - 64; ST64(ea, c->x[20]); ST64(ea + 8, c->x[22]); }
    { uint64_t ea = c->x[21] + 0x1a8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    if (x8 == 0) { goto L_7000223130; }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000223130ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009de70(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000223130:;
    { uint64_t ea = c->x[21] + 0x1a8ull; ST64(ea, c->x[22]); }
    if (c->x[22] == 0) { goto L_7000223140; }
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x7000223140ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009ddf0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
L_7000223140:;
    x0 = (uint64_t)(c->x[29] - 0x40ull);
    x30 = 0x7000223148ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->x[29] - 0x50ull);
    x30 = 0x7000223150ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x60ull);
    x30 = 0x7000223158ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint64_t)(c->sp + 0x50ull);
    x30 = 0x7000223160ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000223164:;
    x8 = (uint32_t)(0x50ull);
    goto L_7000222e0c;
L_700022316c:;
    x8 = (uint32_t)(0x44ull);
    goto L_7000222e0c;
L_7000223174:;
    x30 = 0x7000223178ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001af250(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222b24; }
    c->x[20] = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = c->x[20] + 0xc40ull; uint64_t v = LD64(ea); c->x[20] = (uint64_t)(v); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_7000223458; }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x8ull);
    { uint64_t ea = x0 + 96; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x30ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002231a8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000223454; }
    x8 = (uint32_t)(0x43ull);
    goto L_70002234d4;
L_70002231b4:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 != 0) { goto L_7000222b24; }
L_70002231c4:;
    x8 = (uint32_t)(0x49ull);
    goto L_7000222e0c;
L_70002231cc:;
    x8 = (uint32_t)(0x4eull);
    goto L_7000222e0c;
L_70002231d4:;
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0xc48ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x0ull));
    x8 = (uint32_t)(0x47ull);
    x9 = (uint32_t)(0x49ull);
    x8 = (uint32_t)((fc_sub32(&F, CC_EQ)) ? (uint32_t)x9 : (uint32_t)((uint32_t)x8));
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x1ull);
    c->x[2] = (uint32_t)(0u | 0x1ull);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x700022320cull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000223210:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000221fbc; }
    x1 = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000223224ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021e6b0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0u | 0x1eull);
    goto L_7000222e0c;
L_700022322c:;
    x0 = (uint32_t)(0u | 0x1ull);
    c->x[20] = (uint32_t)(0u | 0x1ull);
    x30 = 0x7000223238ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700024cc50(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint64_t)(0ull | 0x200000002ull);
    { uint64_t ea = x8 + 0x4cull; ST8(ea, (uint32_t)c->x[20]); }
    { uint64_t ea = x8 + 84; ST64(ea, x9); }
    goto L_7000222e10;
L_7000223250:;
    (void)(flogic32(&F, (uint32_t)x8 & 0x180ull));
    if (fc_logic32(&F, CC_EQ)) { goto L_7000222e14; }
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0u | 0x2ull);
    goto L_70002233a0;
L_7000223268:;
    x8 = (uint32_t)(0x27ull);
    goto L_7000222e0c;
L_7000223270:;
    x8 = (uint32_t)(0x28ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x644ull);
    c->x[10] = (uint32_t)(0xffffffffull);
    { uint64_t ea = x9 + 0x0ull; ST64(ea, c->x[10]); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x7000223294ull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000232a40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_70002232d8; }
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70002232a0ull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x5f8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x0 + 0x5f8ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x9 = (uint64_t)(x9 + 0x644ull);
    { uint64_t ea = x9 + 0x0ull; ST64(ea, 0ull); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x8ull);
    { uint64_t ea = x0 + 96; uint64_t v = LD64(ea); x0 = ea; x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; x30 = 0x70002232d0ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x2cull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
L_70002232d8:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002232e4ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_7000232a40(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000222e10; }
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xc80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x30 = 0x70002232f8ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_70002476c0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_70002232fc:;
    x8 = (uint32_t)(0x52ull);
    goto L_7000222e0c;
L_7000223304:;
    x8 = (uint32_t)(0x34ull);
    goto L_7000222e0c;
L_700022330c:;
    x8 = (uint32_t)(0x36ull);
    goto L_7000222e0c;
L_7000223314:;
    x8 = (uint32_t)(0x35ull);
    goto L_7000222e0c;
L_700022331c:;
    x8 = (uint32_t)(0x24ull);
    { uint64_t ea = x19 + 0x28ull; ST32(ea, 0u); }
    { uint64_t ea = x19 + 0x8ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e10;
L_700022332c:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x668ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    c->x[2] = (uint32_t)(0u | 0x1ull);
    x1 = (uint32_t)(0u | 0u);
    c->x[3] = (uint32_t)(0u | 0u);
    x30 = 0x7000223344ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_7000228460(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700022334cull; c->x[0] = x0; c->x[30] = x30; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = x0 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x19 = (uint64_t)(0ull | x0);
    c->pc = x8; x30 = 0x700022335cull; c->x[8] = x8; c->x[19] = x19; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x8 + 0xd20ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_EQ)) { goto L_7000223378; }
L_700022336c:;
    { uint64_t ea = x0 + 0x10ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    (void)(fsub64(&F, x0, (uint64_t)(x8)));
    if (fc_sub64(&F, CC_NE)) { goto L_700022336c; }
L_7000223378:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    x1 = (uint32_t)(0u | 0x7ull);
    x30 = 0x7000223388ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021d390(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    if (((x0 >> 0) & 1) == 0) { goto L_7000223444; }
    x0 = (uint32_t)(0x54ull);
    goto L_7000223448;
L_7000223394:;
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x5ull);
L_70002233a0:;
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x8 + 0x18ull; ST32(ea, 0u); }
    x0 = (uint64_t)(0xffffffffffffffffull);
    goto L_7000222e14;
L_70002233b0:;
    x8 = (uint32_t)(0x8998ull);
    c->x[20] = (uint64_t)(x19 + x8);
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000222454; }
    x1 = (uint32_t)(0xbull);
    x30 = 0x70002233c8ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; f_700021db20(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x1 = (uint64_t)(c->x[29] - 0x40ull);
    c->x[2] = (uint64_t)(c->x[29] - 0x50ull);
    c->x[3] = (uint64_t)(c->sp + 0x2cull);
    x0 = (uint64_t)(0ull | x19);
    c->x[4] = (uint32_t)(0u | 0u);
    x30 = 0x70002233e0ull; c->x[0] = x0; c->x[1] = x1; c->x[30] = x30; f_7000138650(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = c->x[29] - 80; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x44ull; ST32(ea, (uint32_t)x9); }
    goto L_7000222454;
L_70002233f0:;
    x8 = (uint64_t)(0x7000ccb000ull);
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0xc40ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, 0u); }
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700022263c; }
    goto L_70002226d8;
L_7000223414:;
    x8 = (uint32_t)(0x8998ull);
    { uint64_t ea = x19 + x8; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_7000222194; }
    x30 = 0x7000223424ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700021e4a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222194;
L_7000223428:;
    { uint64_t ea = x19 + 0x0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x130ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[0] = 0u;
    x0 = (uint64_t)(0ull | x19);
    x1 = (uint32_t)(0u | 0u);
    c->pc = x8; x30 = 0x7000223440ull; c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[30] = x30; rt_dispatch(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    goto L_7000222e10;
L_7000223444:;
    x0 = (uint32_t)(0x4dull);
L_7000223448:;
    x30 = 0x700022344cull; c->x[0] = x0; c->x[30] = x30; f_7000072920(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint32_t)(0x1aull);
    goto L_7000222e0c;
L_7000223454:;
    { uint64_t ea = c->x[20] + 0x0ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
L_7000223458:;
    x9 = (uint64_t)(0x7000cca000ull);
    { uint64_t ea = x9 + 0x6c0ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x38ull; uint64_t v = LD8(ea); x9 = (uint64_t)(v); }
    if ((uint32_t)x9 == 0) { goto L_700022349c; }
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002234d0; }
    x8 = (uint32_t)(0u | 0x3cull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x30 = 0x700022347cull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001b95a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x7000223480ull; c->x[30] = x30; f_70000fc130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x7000223488ull; c->x[0] = x0; c->x[30] = x30; f_70001b9810(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x8 + 0x648ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)(0x5ull);
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x9); }
    goto L_7000222e10;
L_700022349c:;
    (void)(fsub32(&F, (uint32_t)x8, 0x4ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70002234d0; }
    x30 = 0x70002234a8ull; c->x[8] = x8; c->x[9] = x9; c->x[30] = x30; f_70001b95a0(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x30 = 0x70002234acull; c->x[30] = x30; f_70000fc130(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x70002234b4ull; c->x[0] = x0; c->x[30] = x30; f_70001b9810(c); x0 = c->x[0]; x1 = c->x[1]; x8 = c->x[8]; x9 = c->x[9]; x30 = c->x[30];
    x9 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x9 + 0x648ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0x47ull);
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0x5ull);
    { uint64_t ea = x9 + 0x0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e10;
L_70002234d0:;
    x8 = (uint32_t)(0u | 0x40ull);
L_70002234d4:;
    x9 = (uint64_t)(0x7000ccb000ull);
    { uint64_t ea = x9 + 0x648ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = c->x[21] + 0x0ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = x9 + 0x0ull; ST32(ea, (uint32_t)x8); }
    goto L_7000222e10;
    c->x[0] = x0; c->x[1] = x1; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[30] = x30; rt_udf(c, 0x70002234ecull);
}
