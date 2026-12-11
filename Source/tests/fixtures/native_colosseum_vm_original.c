void f_7000272b10(Cpu *c) {
    FN_ENTER(0x7000272b10ull);
    catherine_dev_puzzle_before_vm(c,c->x[0]);
    uint32_t direct_destination = 0;
    uint32_t direct_branch = catherine_dev_optional_vm_branch(c->x[0],&direct_destination);
    unsigned catherine_positive_announcement_credit = 0;
    unsigned catherine_tool_hold_age = 0;
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9], x19 = c->x[19], x20 = c->x[20], sp_ = c->sp;
    { uint64_t ea = sp_ - 32; ST64(ea, x20); ST64(ea + 8, x19); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x10ull);
    x19 = (uint64_t)(0ull | x0);
    x20 = (uint64_t)(0x7000ae7000ull);
    x20 = (uint64_t)(x20 + 0x648ull);
    goto L_7000272b30;
L_7000272b2c:;
    { uint64_t ea = x19 + 0x214ull; ST32(ea, 0u); }
L_7000272b30:;
    if (direct_branch!=UINT32_MAX && LD32(x19+0x18)==direct_branch) {
        ST32(x19+0x18,direct_destination);
        direct_branch=UINT32_MAX;
    }
    catherine_tool_hold_age = 0;
    { uint64_t ea = x19 + 0x18ull; uint64_t v = (uint64_t)(int64_t)(int32_t)LD32(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x1f0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(0ull | x19);
    x9 = (uint64_t)(ROR64(x9, 62) & 0xfffffffffffffffcull);
    { uint64_t ea = x8 + x9; uint64_t v = (uint64_t)(int64_t)(int16_t)LD16(ea); x8 = (uint64_t)(v); }
    if (x8 == 8) {
        const uint32_t announcement_credits=catherine_announcement_credits(x19);
        catherine_positive_announcement_credit = announcement_credits != UINT32_MAX && announcement_credits > 0;
        if (announcement_credits==0) { x9=LD32(x19+0x210ull); goto catherine_prison_wait_pending; }
        if (announcement_credits!=UINT32_MAX && announcement_credits>1)
            ST32(x19+0x214ull,LD32(x19+0x214ull)+announcement_credits-1);
    }
    if (x8 == 8 && !(LD8(0x7000d06360ull)&1u) && (catherine_hold_death_boundary_wait(x19) || catherine_hold_special_death_boundary_wait(x19))) {
        x9 = LD32(x19 + 0x210ull);
        /* Before first COMM, preserve both pending counters and native argument decoding. */
        if (LD32(x19 + 0x214ull) == 0) goto catherine_death_wait_first_pending;
        goto catherine_prison_wait_pending;
    }
    if (x8 == 8 && !(LD8(0x7000d06360ull)&1u) && catherine_hold_story_pending_wait(x19)) {
        x9 = LD32(x19 + 0x210ull);
        goto catherine_prison_wait_pending;
    }
    if (x8 == 8 && !(LD8(0x7000d06360ull)&1u) && (catherine_hold_prison_wait(x19) || catherine_hold_first_lounge_wait(x19) ||
                    catherine_hold_stage_two_wait(x19) || catherine_hold_rin_tutorial_wait(x19))) {
        x9 = LD32(x19 + 0x210ull);
        goto catherine_prison_wait_pending;
    }

    /* Common WAIT has no input/resource poll: after native first argument
       setup, sample both its progress and expiry on authored ticks. Other
       COMM handlers remain per render. Positive announcement credits win. */
    if (!catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() && LD32(x19+0x214ull) != 0 &&
        LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull)) == 0x00090008u) {
        /* Preserve COMM's active-VM publication when interleaving scripts. */
        ST64(0x7003195c88ull,x19);
        x9 = LD32(x19+0x210ull);
        goto catherine_prison_wait_pending;
    }
    /* TOOL event age and its six pure yield phases are authored frame clocks.
       Other phases retain per-render resource/root polling and completion. */
    if (x8==8 && !catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() &&
        LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x30000008u) {
        const uint32_t pending=LD32(x19+0x214ull);
        if (pending!=0) {
            const uint32_t phase=LD8(0x7000d000c8ull);
            catherine_tool_hold_age=1;
            if (pending<=2 || (phase>=2 && phase<=4) || (phase>=6 && phase<=8)) {
                ST64(0x7003195c88ull,x19);
                x9=LD32(x19+0x210ull);
                goto catherine_prison_wait_pending;
            }
        }
    }
    /* Scene requests launch once at age2; after the authored11-tick prelude, readiness stays per render. */
    if (x8==8 && !catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() && (uint32_t)(LD32(x19+0x214ull)-1u)<11u &&
        (LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x20000008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x00120008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x00130008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x003f0008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x00150008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x00170008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x00180008u ||
         LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x003e0008u)) {
        ST64(0x7003195c88ull,x19);
        x9=LD32(x19+0x210ull);
        goto catherine_prison_wait_pending;
    }
    /* Sleep initializes at age2 and first checks completion at age3. */
    if (x8==8 && !catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() && (uint32_t)(LD32(x19+0x214ull)-1u)<3u &&
        LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x30010008u) {
        ST64(0x7003195c88ull,x19);
        x9=LD32(x19+0x210ull);
        goto catherine_prison_wait_pending;
    }
    /* Event prefetch has a two-tick authored prelude, then completes immediately. */
    if (x8==8 && !catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() && (uint32_t)(LD32(x19+0x214ull)-1u)<2u &&
        LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x30020008u) {
        ST64(0x7003195c88ull,x19);
        x9=LD32(x19+0x210ull);
        goto catherine_prison_wait_pending;
    }
    /* Event selector: pace startup/show and post-result separation, never the result poll. */
    if (x8==8 && !catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() &&
        LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x004f0008u &&
        ((uint32_t)(LD32(x19+0x214ull)-1u)<2u ||
         ((int32_t)LD32(x19+0x214ull)>2 &&
          (LD32(0x7000d00b54ull)==0u || (uint32_t)(LD32(0x7000d00b54ull)-2u)<3u)))) {
        ST64(0x7003195c88ull,x19);
        x9=LD32(x19+0x210ull);
        goto catherine_prison_wait_pending;
    }
    /* Retry selector startup only; later app observation must run every render. */
    if (x8==8 && !catherine_positive_announcement_credit &&
        catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) &&
        !catherine_timing_tick() && (uint32_t)(LD32(x19+0x214ull)-1u)<2u &&
        LD32(LD64(x19+0x1f0ull)+4ull*LD32(x19+0x18ull))==0x00430008u) {
        ST64(0x7003195c88ull,x19);
        x9=LD32(x19+0x210ull);
        goto catherine_prison_wait_pending;
    }
    { uint64_t ea = x20 + (x8 << 3); uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->pc = x8; c->x[30] = 0x7000272b4cull; c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; rt_dispatch(c); x0 = c->x[0]; x8 = c->x[8]; x9 = c->x[9];
    (void)(fsub32(&F, (uint32_t)x0, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000272b2c; }
    (void)(fsub32(&F, (uint32_t)x0, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_7000272b74; }
    if ((uint32_t)x0 != 0) { goto L_7000272b30; }
    { uint64_t ea = x19 + 0x214ull; ST32(ea, 0u); }
    x0 = (uint32_t)(0u | 0x2ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 32; x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->x[0] = x0; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; return;
L_7000272b74:;
    { uint64_t ea = x19 + 0x214ull; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x19 + 0x210ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    if (catherine_tool_hold_age) goto catherine_prison_wait_pending;
    x8 = (uint32_t)((uint32_t)x8 + 0x1ull);
    { uint64_t ea = x19 + 0x214ull; ST32(ea, (uint32_t)x8); }
catherine_prison_wait_pending:;
    x8 = (uint32_t)((uint32_t)x9 + 0x1ull);
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x19 + 0x210ull; ST32(ea, (uint32_t)x8); }
catherine_death_wait_first_pending:;
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 32; x20 = (uint64_t)(a); x19 = (uint64_t)(b); }
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; c->x[19] = x19; c->x[20] = x20; c->sp = sp_; rt_udf(c, 0x7000272b9cull);
}

void f_70002729b0(Cpu *c) {
    FN_ENTER(0x70002729b0ull);
    Flags F = {0};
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
    x30 = 0x70002729e0ull; c->x[0] = x0; c->x[8] = x8; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700009eeb0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x30 = 0x70002729e4ull; c->x[30] = x30; f_7000272b10(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x19 = (uint32_t)(0u | (uint32_t)x0);
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x70002729f0ull; c->x[0] = x0; c->x[19] = x19; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    c->x[9] = (uint32_t)((uint32_t)x19 | 0x2ull);
    { uint64_t ea = sp_ + 32; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x10ull; uint64_t v = LD64(ea); x19 = (uint64_t)(v); }
    x8 = (uint64_t)(0xffffffffffffffffull);
    (void)(fsub32(&F, (uint32_t)c->x[9], 0x2ull));
    x0 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x8 : (uint64_t)(0ull));
    sp_ = (uint64_t)(sp_ + 0x30ull);
    c->x[0] = x0; c->x[8] = x8; c->x[19] = x19; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
}

void f_7000272a10(Cpu *c) {
    FN_ENTER(0x7000272a10ull);
    uint64_t x0 = c->x[0], x8 = c->x[8], x20 = c->x[20], x21 = c->x[21], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x50ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x21); }
    { uint64_t ea = sp_ + 48; ST64(ea, x20); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[29]); ST64(ea + 8, x30); }
    c->x[29] = (uint64_t)(sp_ + 0x40ull);
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x8 + 0x58ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x21 = (uint64_t)(x8 + 0x10ull);
    { uint64_t ea = x0 + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[19] = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x10ull);
    { uint64_t ea = sp_ + 16; ST64(ea, x21); ST64(ea + 8, x8); }
    x30 = 0x7000272a44ull; c->x[0] = x0; c->x[8] = x8; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; f_700009eeb0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x20 = (uint64_t)(0ull | x0);
    x0 = (uint64_t)(sp_ + 0x10ull);
    x30 = 0x7000272a50ull; c->x[0] = x0; c->x[20] = x20; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    if (x20 == 0) { goto L_7000272a5c; }
    x0 = (uint64_t)(0ull | x20);
    x30 = 0x7000272a5cull; c->x[0] = x0; c->x[30] = x30; f_7000272400(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
L_7000272a5c:;
    { uint64_t ea = c->x[19] + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x0 = (uint64_t)(sp_ + 0x0ull);
    c->x[1] = (uint64_t)(0ull | 0ull);
    { uint64_t ea = sp_ + 0; ST64(ea, x21); ST64(ea + 8, x8); }
    x30 = 0x7000272a70ull; c->x[0] = x0; c->x[8] = x8; c->x[30] = x30; f_700009ee50(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    x0 = (uint64_t)(sp_ + 0x0ull);
    x30 = 0x7000272a78ull; c->x[0] = x0; c->x[30] = x30; f_700009dad0(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); x30 = (uint64_t)(b); }
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); x21 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 48; uint64_t a = LD64(ea), b = LD64(ea + 8); x20 = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x50ull);
    c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[8] = x8; c->x[20] = x20; c->x[21] = x21; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x7000272a8cull);
}
