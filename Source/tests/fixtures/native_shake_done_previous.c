void f_shake_plain(Cpu *c) {
    FN_ENTER(0x700007d9a0ull);
    extern int catherine_native_camera_active(void);
    const uint64_t native_shake_owner=c->x[0];
    const unsigned native_shake_scope=c->x[30]==0x70001971ccull &&
        catherine_native_camera_active() && catherine_high_refresh_active() &&
        !(LD8(0x7000d06360ull)&1u) && !(c->fpcr&((3ull<<22)|(1ull<<24)|(1ull<<25)));
    NativeShakeOwner *native_shake_context=0;
    uint32_t native_shake_before[2]={0,0},native_shake_elapsed=0;
    float native_shake_xy[2]={0,0};unsigned native_shake_valid=0;
    if(native_shake_scope && LD64(native_shake_owner)==LD64(0x7000cc9d48ull)+16u &&
       LD8(native_shake_owner+0x634) && (c->x[2]&1u) &&
       (c->x[3] || !(LD32(native_shake_owner+0x3b8)&1u))){
        uint32_t event[5]={LD32(native_shake_owner+0x638),LD32(native_shake_owner+0x640),LD16(native_shake_owner+0x644),LD32(native_shake_owner+0x648),LD32(native_shake_owner+0x64c)};
        float start,duration,attack,decay;memcpy(&start,event,4);memcpy(&duration,event+1,4);memcpy(&attack,event+3,4);memcpy(&decay,event+4,4);
        if(isfinite(start)&&isfinite(duration)&&duration>0.f&&isfinite(attack)&&attack>=0.f&&isfinite(decay)&&decay>=0.f){
            const uint32_t delta=LD32(0x70031cc1e8ull);
            native_shake_context=native_shake_begin(native_shake_owner,LD64(native_shake_owner+0x118),event,catherine_announcement_frame_clock(),delta,1);
        }else native_shake_forget(native_shake_owner);
        if(native_shake_context){native_shake_before[0]=LD32(native_shake_owner+0x650);native_shake_before[1]=LD32(native_shake_owner+0x654);}
    }else native_shake_forget(native_shake_owner);

    const unsigned shake_tick = !catherine_high_refresh_active() ||
        (LD8(0x7000d06360ull) & 1u) || catherine_timing_tick();
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x19 = c->x[19], x20 = c->x[20], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0xd0ull);
    { uint64_t ea = sp_ + 112; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); }
    { uint64_t ea = sp_ + 128; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 144; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 160; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 176; ST64(ea, x20); ST64(ea + 8, x19); }
    { uint64_t ea = sp_ + 192; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0xc0ull);
    { uint64_t ea = x0 + 0x3b8ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    VW(vu64, 1, 8, VREG(vu64, 0) | VREG(vu64, 0));
    x20 = (uint32_t)(0u | (uint32_t)c->x[2]);
    x19 = (uint64_t)(0ull | x0);
    if ((uint32_t)c->x[3] != 0) { goto L_700007d9d8; }
    if (((x8 >> 0) & 1) != 0) { goto L_700007dc94; }
L_700007d9d8:;
    if (((c->x[1] >> 0) & 1) == 0) { goto L_700007d9fc; }
    c->x[9] = (uint32_t)((uint32_t)x8 | 0x20ull);
    { uint64_t ea = x19 + 0x3b8ull; ST32(ea, (uint32_t)c->x[9]); }
    { uint64_t ea = x19 + 0x3c8ull; ST32(ea, (uint32_t)c->x[3]); }
    if (((x8 >> 1) & 1) == 0) { goto L_700007d9fc; }
    { uint64_t ea = x19 + 0x3c0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700007d9fc; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    x30 = 0x700007d9fcull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_700007e6d0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700007d9fc:;
    x0 = (uint64_t)(0ull | x19);
    x30 = 0x700007da04ull; c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; f_700007ff50(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = x19 + 0x634ull; uint64_t v = LD8(ea); x8 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_700007dc94; }
    if (((x20 >> 0) & 1) == 0) { goto L_700007dc94; }
    { uint64_t ea = x19 + 0x63cull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 10, 8, 0);
    native_shake_elapsed=VS32(10);
    x30 = 0x700007da1cull; c->x[8] = x8; c->x[30] = x30; f_700009c1a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    F.nz = cmp_s(c, VSF32(10), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700007dc90; }
    { uint64_t ea = x0 + 0x64ull; c->v[12] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(12), 0);
    if (fc_nz(&F, CC_LE)) { goto L_700007dc90; }
    { uint64_t ea = x19 + 0x638ull; c->v[0] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 1, 8, 0);
    { uint64_t ea = x19 + 0x640ull; c->v[0] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(0));
    if (fc_nz(&F, CC_LE)) { goto L_700007da84; }
    c->v[9] = 0u;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    { uint64_t ea = x19 + 0x634ull; ST8(ea, 0u); }
    { uint64_t ea = x19 + 0x648ull; c->v[2] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(2));
    if (fc_nz(&F, CC_MI)) { goto L_700007da94; }
L_700007da5c:;
    { uint64_t ea = x19 + 0x64cull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_SUB, 3, 0, 2);
    F.nz = cmp_s(c, VSF32(1), VSF32(3));
    if (fc_nz(&F, CC_LE)) { goto L_700007da98; }
    fp_op_s(c, FOP_SUB, 0, 0, 1);
    fp_op_s(c, FOP_DIV, 0, 0, 2);
    c->v[3] = 0u;
    F.nz = cmp_s(c, VSF32(2), 0);
    c->v[9] = fc_nz(&F, CC_LE) ? VS32(3) : VS32(0);
    goto L_700007da98;
L_700007da84:;
    c->v[9] = 0x3f800000ull;
    { uint64_t ea = x19 + 0x648ull; c->v[2] = LD32(ea); }
    F.nz = cmp_s(c, VSF32(1), VSF32(2));
    if (fc_nz(&F, CC_PL)) { goto L_700007da5c; }
L_700007da94:;
    fp_op_s(c, FOP_DIV, 9, 1, 2);
L_700007da98:;
    { uint64_t ea = x19 + 0x644ull; c->v[0] = LD16(ea); }
    FP_SETS(0, fromint_s(c, VS32(0), 32, 1, 0));
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xc50ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 11, 0, 1);
    fp_op_s(c, FOP_ADD, 13, 11, 11);
    if (!shake_tick) goto L_700007db60;
    F.nz = cmp_s(c, VSF32(13), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700007db60; }
    x30 = 0x700007dabcull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[15] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 13, 2);
    fp_op_s(c, FOP_DIV, 0, 0, 15);
    fp_op_s(c, FOP_MUL, 0, 13, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 13, 1);
    fp_op_s(c, FOP_ADD, 14, 1, 0);
    { uint64_t ea = x19 + 0x650ull; c->v[0] = LD32(ea); }
    c->v[1] = VS32(0) & ~0x80000000u;
    F.nz = cmp_s(c, VSF32(1), VSF32(3));
    if (fc_nz(&F, CC_GE)) { goto L_700007db2c; }
    x30 = 0x700007db04ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 15);
    c->v[1] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x650ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 14, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    goto L_700007db3c;
L_700007db2c:;
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_SUB, 1, 0, 14);
    fp_op_s(c, FOP_ADD, 0, 0, 14);
    c->v[0] = fc_nz(&F, CC_HI) ? VS32(1) : VS32(0);
L_700007db3c:;
    c->v[1] = VS32(13) ^ 0x80000000u;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    { uint64_t ea = x19 + 0x650ull; ST32(ea, VS32(0)); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(1) : VS32(0);
    F.nz = fc_nz(&F, CC_PL) ? cmp_s(c, VSF32(0), VSF32(13)) : 0x0ull;
    if (fc_nz(&F, CC_LE)) { goto L_700007db60; }
    F.nz = cmp_s(c, VSF32(0), VSF32(13));
    c->v[0] = fc_nz(&F, CC_GT) ? VS32(13) : VS32(0);
    { uint64_t ea = x19 + 0x650ull; ST32(ea, VS32(0)); }
L_700007db60:;
    fp_op_s(c, FOP_DIV, 10, 10, 12);
    if (!shake_tick) goto L_700007dc14;
    F.nz = cmp_s(c, VSF32(11), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_700007dc14; }
    x30 = 0x700007db70ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    x8 = (uint64_t)(0x700071a000ull);
    { uint64_t ea = x8 + 0x590ull; c->v[13] = LD32(ea); }
    x8 = (uint64_t)(0x7000719000ull);
    { uint64_t ea = x8 + 0xba8ull; c->v[2] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 3, 11, 2);
    fp_op_s(c, FOP_DIV, 0, 0, 13);
    fp_op_s(c, FOP_MUL, 0, 11, 0);
    c->v[1] = 0x3f000000ull;
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    fp_op_s(c, FOP_MUL, 1, 11, 1);
    fp_op_s(c, FOP_ADD, 12, 1, 0);
    { uint64_t ea = x19 + 0x654ull; c->v[0] = LD32(ea); }
    c->v[1] = VS32(0) & ~0x80000000u;
    F.nz = cmp_s(c, VSF32(1), VSF32(3));
    if (fc_nz(&F, CC_GE)) { goto L_700007dbe0; }
    x30 = 0x700007dbb8ull; c->x[8] = x8; c->x[30] = x30; f_70002f38a0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)x0 & 0xffffffull);
    FP_SETS(0, fromint_s(c, (uint32_t)x8, 32, 1, 0));
    fp_op_s(c, FOP_DIV, 0, 0, 13);
    c->v[1] = 0xbf000000ull;
    fp_op_s(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x19 + 0x654ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 12, 0);
    fp_op_s(c, FOP_ADD, 0, 0, 0);
    fp_op_s(c, FOP_ADD, 0, 1, 0);
    goto L_700007dbf0;
L_700007dbe0:;
    F.nz = cmp_s(c, VSF32(0), 0);
    fp_op_s(c, FOP_SUB, 1, 0, 12);
    fp_op_s(c, FOP_ADD, 0, 0, 12);
    c->v[0] = fc_nz(&F, CC_HI) ? VS32(1) : VS32(0);
L_700007dbf0:;
    c->v[1] = VS32(11) ^ 0x80000000u;
    F.nz = cmp_s(c, VSF32(0), VSF32(1));
    { uint64_t ea = x19 + 0x654ull; ST32(ea, VS32(0)); }
    c->v[0] = fc_nz(&F, CC_MI) ? VS32(1) : VS32(0);
    F.nz = fc_nz(&F, CC_PL) ? cmp_s(c, VSF32(0), VSF32(11)) : 0x0ull;
    if (fc_nz(&F, CC_LE)) { goto L_700007dc14; }
    F.nz = cmp_s(c, VSF32(0), VSF32(11));
    c->v[0] = fc_nz(&F, CC_GT) ? VS32(11) : VS32(0);
    { uint64_t ea = x19 + 0x654ull; ST32(ea, VS32(0)); }
L_700007dc14:;
    if(native_shake_context){
        if(!LD8(x19+0x634))native_shake_forget(x19);
        else{
            const uint32_t after[2]={LD32(x19+0x650),LD32(x19+0x654)};
            native_shake_valid=native_shake_publish(native_shake_context,native_shake_before,after,native_shake_elapsed,shake_tick,native_shake_xy);
            if(native_shake_valid)c->v[10]=0x3f800000u;
        }
    }

    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x90ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    fp_op_s(c, FOP_MUL, 0, 10, 9);
    c->x[1] = (uint64_t)(sp_ + 0x30ull);
    x8 = (uint64_t)(x8 + 0x10ull);
    x0 = (uint64_t)(0ull | x19);
    { uint64_t ea = sp_ + 0x0ull; ST128(ea, c->v[0]); }
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x8); }
    x30 = 0x700007dc38ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700007fb60(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = sp_ + 0x40ull; c->v[0] = LD32(ea); }
    { uint64_t ea = x8 + 0x80ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x50ull; c->v[2] = LD32(ea); }
    x8 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = sp_ + 0x10ull; ST64(ea, x8); }
    { uint64_t ea = x19 + 0x650ull; float flow=native_shake_xy[0];uint32_t raw;memcpy(&raw,&flow,4);c->v[1] = native_shake_valid?raw:LD32(ea); }
    fp_op_s(c, FOP_MUL, 0, 0, 1);
    { uint64_t ea = sp_ + 0x20ull; ST32(ea, VS32(0)); }
    { uint64_t ea = sp_ + 0x60ull; c->v[3] = LD32(ea); }
    fp_op_s(c, FOP_MUL, 5, 2, 1);
    fp_op_s(c, FOP_MUL, 1, 3, 1);
    { uint64_t ea = x19 + 0x654ull; float flow=native_shake_xy[1];uint32_t raw;memcpy(&raw,&flow,4);c->v[0] = native_shake_valid?raw:LD32(ea); }
    fp_op_s(c, FOP_ADD, 0, 5, 0);
    { uint64_t ea = sp_ + 36; ST32(ea, VS32(0)); ST32(ea + 4, VS32(1)); }
    { uint64_t ea = sp_ + 0x20ull; c->v[0] = LD128(ea); }
    { uint64_t ea = sp_ + 0x0ull; c->v[1] = LD128(ea); }
    x0 = (uint64_t)(x19 + 0x110ull);
    SV_FOP_S(FOP_MUL, 1, 0, VREG(vf32, 0), vsplat_s(VREG(vf32, 1), 0, 1), (vf32){});
    c->x[1] = (uint64_t)(sp_ + 0x10ull);
    { uint64_t ea = sp_ + 0x20ull; ST128(ea, c->v[0]); }
    x30 = 0x700007dc90ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700008ace0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_700007dc90:;
    { uint64_t ea = x19 + 0x63cull; ST32(ea, VS32(8)); }
L_700007dc94:;
    { uint64_t ea = sp_ + 160; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 144; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 128; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_ + 112; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; }
    { uint64_t ea = sp_ + 192; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 176; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0xd0ull);
    c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007dcb4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007dcb8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[20] = x20; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700007dcbcull);
}
