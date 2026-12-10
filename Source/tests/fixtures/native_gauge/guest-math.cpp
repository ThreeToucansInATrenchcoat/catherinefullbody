void f_70005c8020(Cpu*);
void f_70054efd38(Cpu*);
void f_700553ff00(Cpu*);
void f_70054f8de8(Cpu*);
void f_700553fef0(Cpu*);
void f_70054f74e0(Cpu*);
void f_700553ff10(Cpu*);
void f_70054f7e08(Cpu*);
void f_7005540140(Cpu*);
void f_70054f82d0(Cpu*);
void f_7005530770(Cpu*);
void f_70054f6098(Cpu*);
void f_70055226c0(Cpu*);
void f_700550a370(Cpu*);
void f_70005c8010(Cpu*);
void f_70054f6928(Cpu*);
void rt_dispatch(Cpu*c){switch(c->pc){case 0x70054efd38ull:return f_70054efd38(c);case 0x70054f6098ull:return f_70054f6098(c);case 0x70054f6928ull:return f_70054f6928(c);case 0x70054f74e0ull:return f_70054f74e0(c);case 0x70054f7e08ull:return f_70054f7e08(c);case 0x70054f82d0ull:return f_70054f82d0(c);case 0x70054f8de8ull:return f_70054f8de8(c);case 0x700550a370ull:return f_700550a370(c);default:throw std::runtime_error("unknown mathdispatch");}}
void f_70005c8020(Cpu *c) {
    FN_ENTER(0x70005c8020ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7000cc8000ull);
    { uint64_t ea = x16 + 0xa0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0xa0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_70054efd38(Cpu *c) {
    FN_ENTER(0x70054efd38ull);
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    sp_ = (uint64_t)(sp_ - 0x20ull);
    { uint64_t ea = sp_ + 16; ST64(ea, x29); ST64(ea + 8, x30); }
    x29 = (uint64_t)(sp_ + 0x10ull);
    x8 = (uint32_t)(VS32(0));
    x10 = (uint32_t)(0xfdaull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x3f490000ull);
    x9 = (uint32_t)((uint32_t)x8 & 0x7fffffffull);
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054efd88; }
    x8 = (uint32_t)(ROR32((uint32_t)x9, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x8, 0x72ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70054efdd4; }
    x8 = (uint64_t)(0x70059f5000ull);
    { uint64_t ea = x8 + 0x500ull; c->v[1] = LD32(ea); }
    fp_op_s(c, FOP_ADD, 1, 0, 1);
    c->v[0] = 0x3f800000ull;
    { uint64_t ea = sp_ + 0x4ull; ST32(ea, VS32(1)); }
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efd88:;
    x10 = (uint32_t)(0x53d1ull);
    x8 = (uint32_t)(ROR32((uint32_t)x8, 31) & 0x1ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x407b0000ull);
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054efde8; }
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x10 = (uint32_t)(0xcbe4ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40160000ull);
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_CC)) { goto L_70054efe2c; }
    x9 = (uint64_t)(0x70059f2000ull);
    x9 = (uint64_t)(x9 + 0x2b0ull);
    { uint64_t ea = x9 + ((uint64_t)(uint32_t)x8 << 3); c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 1, 0);
L_70054efdc0:;
    x30 = 0x70054efdc4ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    c->v[0] = VS32(0) ^ 0x80000000u;
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efdd4:;
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x30 = 0x70054efddcull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efde8:;
    x10 = (uint32_t)(0x31d5ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40e20000ull);
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_HI)) { goto L_70054efe4c; }
    x10 = (uint32_t)(0xede0ull);
    x10 = (uint32_t)((x10 & 0xffffffff0000ffffull) | 0x40af0000ull);
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x10)));
    if (fc_sub32(&F, CC_CC)) { goto L_70054efe68; }
    x9 = (uint64_t)(0x70059f2000ull);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    x9 = (uint64_t)(x9 + 0x2a0ull);
    { uint64_t ea = x9 + ((uint64_t)(uint32_t)x8 << 3); c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 1, 0);
    x30 = 0x70054efe20ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efe2c:;
    if ((uint32_t)x8 == 0) { goto L_70054efec0; }
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x4f8ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    x30 = 0x70054efe40ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efe4c:;
    x8 = (uint32_t)(ROR32((uint32_t)x9, 23) & 0x1ffull);
    (void)(fsub32(&F, (uint32_t)x8, 0xffull));
    if (fc_sub32(&F, CC_CC)) { goto L_70054efe8c; }
    fp_op_s(c, FOP_SUB, 0, 0, 0);
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efe68:;
    if ((uint32_t)x8 == 0) { goto L_70054efedc; }
    x8 = (uint64_t)(0x7005a13000ull);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    { uint64_t ea = x8 + 0x348ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_SUB, 0, 1, 0);
    x30 = 0x70054efe80ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efe8c:;
    c->x[0] = (uint64_t)(sp_ + 0x8ull);
    x30 = 0x70054efe94ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff10(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    x8 = (uint32_t)((uint32_t)c->x[0] & 0x3ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054efefc; }
    (void)(fsub32(&F, (uint32_t)x8, 0x1ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054eff04; }
    if ((uint32_t)x8 != 0) { goto L_70054eff1c; }
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    x30 = 0x70054efeb4ull; c->x[8] = x8; c->x[30] = x30; f_700553fef0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efec0:;
    x8 = (uint64_t)(0x7005a13000ull);
    { uint64_t ea = x8 + 0x4f8ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_SUB, 0, 1, 0);
    x30 = 0x70054efed0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efedc:;
    x8 = (uint64_t)(0x7005a13000ull);
    FP_SETD(0, simd_s2d(c, VSF32(0)));
    { uint64_t ea = x8 + 0x348ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    x30 = 0x70054efef0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054efefc:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    goto L_70054efdc0;
L_70054eff04:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    c->v[0] = VS64(0) ^ 0x8000000000000000ull;
    x30 = 0x70054eff10ull; c->x[8] = x8; c->x[30] = x30; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
    { uint64_t ea = sp_ + 16; uint64_t a = LD64(ea), b = LD64(ea + 8); x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    sp_ = (uint64_t)(sp_ + 0x20ull);
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
L_70054eff1c:;
    { uint64_t ea = sp_ + 0x8ull; c->v[0] = LD64(ea); }
    x30 = 0x70054eff24ull; c->x[8] = x8; c->x[30] = x30; f_700553ff00(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x30 = c->x[30];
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

void f_700553fef0(Cpu *c) {
    FN_ENTER(0x700553fef0ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0x9b0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x9b0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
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

void f_7005540140(Cpu *c) {
    FN_ENTER(0x7005540140ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c38000ull);
    { uint64_t ea = x16 + 0xad8ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0xad8ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_70054f82d0(Cpu *c) {
    FN_ENTER(0x70054f82d0ull);
    Flags F = {0};
    uint64_t x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11], x13 = c->x[13], sp_ = c->sp;
    { uint64_t ea = sp_ - 160; ST64(ea, VS64(15)); ST64(ea + 8, VS64(14)); sp_ = ea; }
    { uint64_t ea = sp_ + 16; ST64(ea, VS64(13)); ST64(ea + 8, VS64(12)); }
    { uint64_t ea = sp_ + 32; ST64(ea, VS64(11)); ST64(ea + 8, VS64(10)); }
    { uint64_t ea = sp_ + 48; ST64(ea, VS64(9)); ST64(ea + 8, VS64(8)); }
    { uint64_t ea = sp_ + 64; ST64(ea, c->x[28]); ST64(ea + 8, c->x[27]); }
    { uint64_t ea = sp_ + 80; ST64(ea, c->x[26]); ST64(ea + 8, c->x[25]); }
    { uint64_t ea = sp_ + 96; ST64(ea, c->x[24]); ST64(ea + 8, c->x[23]); }
    { uint64_t ea = sp_ + 112; ST64(ea, c->x[22]); ST64(ea + 8, c->x[21]); }
    { uint64_t ea = sp_ + 128; ST64(ea, c->x[20]); ST64(ea + 8, c->x[19]); }
    { uint64_t ea = sp_ + 144; ST64(ea, c->x[29]); ST64(ea + 8, c->x[30]); }
    c->x[29] = (uint64_t)(sp_ + 0x90ull);
    sp_ = (uint64_t)(sp_ - 0x290ull);
    x9 = (uint32_t)(0xaaabull);
    { uint64_t ea = sp_ + 0x8ull; ST64(ea, c->x[1]); }
    x8 = (uint32_t)((uint32_t)c->x[2] - 0x3ull);
    { uint64_t ea = sp_ + 0x14ull; ST32(ea, (uint32_t)c->x[4]); }
    x9 = (uint32_t)((x9 & 0xffffffff0000ffffull) | 0x2aaa0000ull);
    c->x[22] = (uint32_t)(0u | (uint32_t)c->x[3]);
    x8 = (uint64_t)(0ull + (uint64_t)((int64_t)(int32_t)(uint32_t)x8 * (int64_t)(int32_t)(uint32_t)x9));
    c->x[23] = (uint64_t)(0ull | c->x[0]);
    x9 = (uint64_t)(ROR64(x8, 63) & 0x1ull);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 63) & 1)) & 0xffffffffc0000000ull) | (ROR64(x8, 34) & 0x3fffffffull));
    x8 = (uint32_t)((uint32_t)x8 + (uint32_t)x9);
    x9 = (uint64_t)(0x70059f2000ull);
    x9 = (uint64_t)(x9 + 0xfd0ull);
    c->x[28] = (uint32_t)((uint32_t)x8 & (uint32_t)~(uint32_t)((int32_t)(uint32_t)x8 >> 31));
    x8 = (uint32_t)(0xffffffe8ull);
    { uint64_t ea = x9 + ((uint64_t)(int64_t)(int32_t)c->x[4] << 2); uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x8 = (uint32_t)(0u + (uint32_t)c->x[28] * (uint32_t)x8);
    x10 = (uint32_t)((uint32_t)x9 + (uint32_t)c->x[3]);
    { uint64_t ea = sp_ + 0x50ull; ST64(ea, x9); }
    { uint64_t ea = sp_ + 0; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)c->x[2]); }
    x8 = (uint32_t)((uint32_t)c->x[2] + (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x10, 0x1ull));
    if (fc_sub32(&F, CC_MI)) { goto L_70054f842c; }
    x9 = (uint32_t)((uint32_t)c->x[28] + 0x1ull);
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)c->x[22]);
    c->x[12] = (uint64_t)(((uint64_t)(-(int64_t)((x9 >> 31) & 1)) & 0xffffffff00000000ull) | (x9 & 0xffffffffull));
    (void)(fsub32(&F, (uint32_t)x10, 0x1ull));
    if (fc_sub32(&F, CC_HI)) { goto L_70054f837c; }
    x11 = (uint64_t)(0ull | 0ull);
    x9 = (uint64_t)(0ull | c->x[12]);
    goto L_70054f83f0;
L_70054f837c:;
    x13 = (uint64_t)(0x7005acc000ull);
    c->v[0] = 0ull;
    x13 = (uint64_t)(x13 + 0xe20ull);
    x11 = (uint64_t)(x10 & 0xfffffffeull);
    x13 = (uint64_t)(x13 + (c->x[12] << 2));
    c->x[14] = (uint64_t)(sp_ + 0x198ull);
    x9 = (uint64_t)(x11 + c->x[12]);
    x13 = (uint64_t)(x13 + 0x4ull);
    c->x[14] = (uint64_t)(c->x[14] + 0x8ull);
    c->x[15] = (uint64_t)(0ull | x11);
L_70054f83a4:;
    c->x[16] = (uint64_t)(c->x[12] + 0x1ull);
    if (((c->x[12] >> 63) & 1) != 0) { goto L_70054f83b0; }
    { uint64_t ea = x13 - 4; uint64_t v = LD32(ea); c->x[17] = (uint64_t)(v); }
L_70054f83b0:;
    if (((c->x[16] >> 63) & 1) != 0) { goto L_70054f83b8; }
    { uint64_t ea = x13 + 0x0ull; uint64_t v = LD32(ea); c->x[18] = (uint64_t)(v); }
L_70054f83b8:;
    FP_SETD(1, fromint_d(c, (uint32_t)c->x[17], 32, 0, 0));
    (void)(fsub64(&F, c->x[12], 0x0ull));
    FP_SETD(2, fromint_d(c, (uint32_t)c->x[18], 32, 0, 0));
    c->x[12] = (uint64_t)(c->x[12] + 0x2ull);
    x13 = (uint64_t)(x13 + 0x8ull);
    c->v[1] = fc_sub64(&F, CC_LT) ? VS64(0) : VS64(1);
    (void)(fsub64(&F, c->x[16], 0x0ull));
    c->v[2] = fc_sub64(&F, CC_LT) ? VS64(0) : VS64(2);
    c->x[15] = (uint64_t)(fsub64(&F, c->x[15], 0x2ull));
    { uint64_t ea = c->x[14] - 8; ST64(ea, VS64(1)); ST64(ea + 8, VS64(2)); }
    c->x[14] = (uint64_t)(c->x[14] + 0x10ull);
    if (fc_sub64(&F, CC_NE)) { goto L_70054f83a4; }
    (void)(fsub64(&F, x11, (uint64_t)(x10)));
    if (fc_sub64(&F, CC_EQ)) { goto L_70054f842c; }
L_70054f83f0:;
    c->v[0] = 0ull;
    c->x[12] = (uint64_t)(sp_ + 0x198ull);
    c->x[12] = (uint64_t)(c->x[12] + (x11 << 3));
    x10 = (uint64_t)(x10 - x11);
    x11 = (uint64_t)(0x7005acc000ull);
    x11 = (uint64_t)(x11 + 0xe20ull);
L_70054f8408:;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    if (((x9 >> 63) & 1) != 0) { goto L_70054f841c; }
    { uint64_t ea = x11 + (x9 << 2); c->v[1] = LD32(ea); }
    sl_gen(c, LOP_SHLLI, 2, 2, 1, 3, 0, 0, 1, 2, 0, -1, 0, 0, -1, 0x0ull);
    FP_SETD(1, fromint_d(c, VS64(1), 64, 0, 0));
L_70054f841c:;
    x9 = (uint64_t)(x9 + 0x1ull);
    x10 = (uint64_t)(fsub64(&F, x10, 0x1ull));
    { uint64_t ea = c->x[12]; ST64(ea, VS64(1)); c->x[12] = c->x[12] + 8; }
    if (fc_sub64(&F, CC_NE)) { goto L_70054f8408; }
L_70054f842c:;
    c->x[19] = (uint32_t)((uint32_t)x8 - 0x18ull);
    { uint64_t ea = sp_ + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)c->x[22], 0x0ull));
    c->x[25] = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    if (fc_sub32(&F, CC_LE)) { goto L_70054f849c; }
    c->v[0] = 0ull;
    x9 = (uint64_t)(0ull | 0ull);
    x8 = (uint32_t)(0u | (uint32_t)c->x[22]);
    x10 = (uint64_t)(0xffffffffffffffffull);
    x11 = (uint64_t)(sp_ + 0x198ull);
    c->x[12] = (uint64_t)(sp_ + 0x58ull);
L_70054f8458:;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    x13 = (uint64_t)(0ull | c->x[23]);
    c->x[14] = (uint64_t)(0ull | x8);
L_70054f8464:;
    c->x[15] = (uint32_t)((uint32_t)x10 + (uint32_t)c->x[14]);
    { uint64_t ea = x13; c->v[2] = LD64(ea); x13 = x13 + 8; }
    c->x[14] = (uint64_t)(fsub64(&F, c->x[14], 0x1ull));
    { uint64_t ea = x11 + ((uint64_t)(int64_t)(int32_t)c->x[15] << 3); c->v[3] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 2, 2, 3);
    fp_op_d(c, FOP_ADD, 1, 1, 2);
    if (fc_sub64(&F, CC_NE)) { goto L_70054f8464; }
    x13 = (uint64_t)(x9 + 0x1ull);
    { uint64_t ea = c->x[12] + (x9 << 3); ST64(ea, VS64(1)); }
    (void)(fsub64(&F, x9, (uint64_t)(c->x[25])));
    x10 = (uint64_t)(x10 + 0x1ull);
    x9 = (uint64_t)(0ull | x13);
    if (fc_sub64(&F, CC_LT)) { goto L_70054f8458; }
    goto L_70054f84b8;
L_70054f849c:;
    { uint64_t ea = sp_ + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[0] = (uint64_t)(sp_ + 0x58ull);
    c->x[1] = (uint32_t)(0u | 0u);
    x8 = (uint32_t)((uint32_t)x8 & (uint32_t)~(uint32_t)((int32_t)(uint32_t)x8 >> 31));
    x8 = (uint64_t)(ROR64(x8, 61) & 0xfffffffffffffff8ull);
    c->x[2] = (uint64_t)(x8 + 0x8ull);
    c->x[30] = 0x70054f84b8ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; c->sp = sp_; f_70055226c0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11]; x13 = c->x[13];
L_70054f84b8:;
    x8 = (uint32_t)(0u | 0x18ull);
    c->v[12] = 0x3fc0000000000000ull;
    x8 = (uint32_t)((uint32_t)x8 - (uint32_t)c->x[19]);
    c->v[13] = 0xc020000000000000ull;
    x9 = (uint32_t)(0x17ull);
    c->v[8] = 0x3ff0000000000000ull;
    c->v[14] = 0ull;
    { uint64_t ea = sp_ + 0x50ull; uint64_t v = LD64(ea); x11 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x2cull; ST32(ea, (uint32_t)x8); }
    x8 = (uint32_t)((uint32_t)x9 - (uint32_t)c->x[19]);
    c->v[15] = 0x3fe0000000000000ull;
    { uint64_t ea = sp_ + 0x4cull; ST32(ea, (uint32_t)c->x[19]); }
    c->x[19] = (uint32_t)(0u | (uint32_t)c->x[22]);
    { uint64_t ea = sp_ + 0x38ull; ST64(ea, c->x[28]); }
    { uint64_t ea = sp_ + 0x28ull; ST32(ea, (uint32_t)x8); }
    x8 = (uint64_t)(c->x[29] - 0xe8ull);
    x9 = (uint64_t)(x8 - 0x10ull);
    x8 = (uint64_t)(x8 + (c->x[25] << 2));
    x8 = (uint64_t)(x8 - 0x4ull);
    { uint64_t ea = sp_ + 0x18ull; ST64(ea, x9); }
    x9 = (uint64_t)(0x7005acc000ull);
    x9 = (uint64_t)(x9 + 0xe20ull);
    { uint64_t ea = sp_ + 0x40ull; ST64(ea, x8); }
    x8 = (uint64_t)(x9 + ((uint64_t)(uint32_t)c->x[28] << 2));
    x9 = (uint64_t)(0x7005a13000ull);
    c->x[24] = (uint64_t)(sp_ + 0x58ull);
    { uint64_t ea = sp_ + 0x20ull; ST64(ea, x8); }
    x8 = (uint64_t)(0x7005a12000ull);
    { uint64_t ea = x9 + 0x738ull; c->v[11] = LD64(ea); }
    c->x[20] = (uint64_t)(sp_ + 0x198ull);
    { uint64_t ea = x8 + 0xa50ull; c->v[10] = LD64(ea); }
    goto L_70054f853c;
L_70054f8538:;
    x11 = (uint32_t)(0u | (uint32_t)c->x[27]);
L_70054f853c:;
    { uint64_t ea = c->x[24] + ((uint64_t)(int64_t)(int32_t)x11 << 3); c->v[0] = LD64(ea); }
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((x11 >> 31) & 1)) & 0xffffffff00000000ull) | (x11 & 0xffffffffull));
    (void)(fsub32(&F, (uint32_t)x11, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f859c; }
    { uint64_t ea = sp_ + 0x4cull; uint64_t v = LD32(ea); c->x[26] = (uint64_t)(v); }
    c->x[27] = (uint64_t)(0ull | x11);
    c->x[21] = (uint64_t)(0ull | x8);
    x9 = (uint64_t)(x8 - 0x1ull);
    x8 = (uint64_t)(c->x[29] - 0xe8ull);
L_70054f8560:;
    fp_op_d(c, FOP_MUL, 1, 0, 10);
    x11 = (uint64_t)(x9 - 0x1ull);
    c->x[12] = (uint64_t)(x9 + 0x1ull);
    (void)(fsub64(&F, c->x[12], 0x1ull));
    x10 = (uint32_t)(toint_d(c, VSF64(1), 3, 0, 32, 0));
    FP_SETD(1, fromint_d(c, (uint32_t)x10, 32, 0, 0));
    fp_op_d(c, FOP_MUL, 2, 1, 11);
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    x10 = (uint32_t)(toint_d(c, VSF64(0), 3, 0, 32, 0));
    { uint64_t ea = c->x[24] + (x9 << 3); c->v[0] = LD64(ea); }
    x9 = (uint64_t)(0ull | x11);
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    { uint64_t ea = x8; ST32(ea, (uint32_t)x10); x8 = x8 + 4; }
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8560; }
    goto L_70054f85a8;
L_70054f859c:;
    { uint64_t ea = sp_ + 0x4cull; uint64_t v = LD32(ea); c->x[26] = (uint64_t)(v); }
    c->x[21] = (uint64_t)(0ull | x8);
    c->x[27] = (uint64_t)(0ull | x11);
L_70054f85a8:;
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[26]);
    c->x[30] = 0x70054f85b0ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; c->sp = sp_; f_7005530770(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11]; x13 = c->x[13];
    fp_op_d(c, FOP_MUL, 1, 0, 12);
    c->x[16] = (uint64_t)(c->x[29] - 0xe8ull);
    (void)(fsub32(&F, (uint32_t)c->x[26], 0x1ull));
    FP_SETD(1, frint_d(c, VSF64(1), 2));
    fp_op_d(c, FOP_MUL, 2, 1, 13);
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    c->x[14] = (uint32_t)(toint_d(c, VSF64(0), 3, 0, 32, 0));
    FP_SETD(1, fromint_d(c, (uint32_t)c->x[14], 32, 0, 0));
    fp_op_d(c, FOP_SUB, 9, 0, 1);
    if (fc_sub32(&F, CC_LT)) { goto L_70054f866c; }
    x8 = (uint64_t)(c->x[16] + (c->x[21] << 2));
    { uint64_t ea = sp_ + 0x2cull; uint64_t v = LD32(ea); x11 = (uint64_t)(v); }
    c->x[17] = (uint64_t)(0ull | c->x[21]);
    { uint64_t ea = x8 - 4; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    x10 = (uint32_t)((uint32_t)((int32_t)(uint32_t)x9 >> ((uint32_t)x11 & 31)));
    x11 = (uint32_t)((uint32_t)x10 << ((uint32_t)x11 & 31));
    c->x[14] = (uint32_t)((uint32_t)x10 + (uint32_t)c->x[14]);
    { uint64_t ea = sp_ + 0x28ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x9 - (uint32_t)x11);
    c->x[15] = (uint32_t)((uint32_t)((int32_t)(uint32_t)x9 >> ((uint32_t)x10 & 31)));
    { uint64_t ea = x8 - 4; ST32(ea, (uint32_t)x9); }
    x13 = (uint64_t)(0ull | c->x[27]);
    (void)(fsub32(&F, (uint32_t)c->x[15], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f89a0; }
L_70054f8610:;
    (void)(fsub32(&F, (uint32_t)x13, 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8920; }
L_70054f8618:;
    x8 = (uint32_t)(0u | 0u);
    x9 = (uint32_t)(0u | (uint32_t)x13);
    x10 = (uint64_t)(c->x[29] - 0xe8ull);
L_70054f8624:;
    { uint64_t ea = x10 + 0x0ull; uint64_t v = LD32(ea); x11 = (uint64_t)(v); }
    if ((uint32_t)x8 == 0) { goto L_70054f8634; }
    c->x[12] = (uint32_t)(0u | 0xffffffull);
    goto L_70054f8640;
L_70054f8634:;
    if ((uint32_t)x11 == 0) { goto L_70054f8658; }
    x8 = (uint32_t)(0u | 0x1ull);
    c->x[12] = (uint32_t)(0u | 0x1000000ull);
L_70054f8640:;
    x11 = (uint32_t)((uint32_t)c->x[12] - (uint32_t)x11);
    { uint64_t ea = x10 + 0x0ull; ST32(ea, (uint32_t)x11); }
    x10 = (uint64_t)(x10 + 0x4ull);
    x9 = (uint64_t)(fsub64(&F, x9, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70054f8624; }
    goto L_70054f8924;
L_70054f8658:;
    x8 = (uint32_t)(0u | 0u);
    x10 = (uint64_t)(x10 + 0x4ull);
    x9 = (uint64_t)(fsub64(&F, x9, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70054f8624; }
    goto L_70054f8924;
L_70054f866c:;
    c->x[17] = (uint64_t)(0ull | c->x[21]);
    if ((uint32_t)c->x[26] == 0) { goto L_70054f88f8; }
    F.nz = cmp_d(c, VSF64(9), VSF64(15));
    x13 = (uint64_t)(0ull | c->x[27]);
    if (fc_nz(&F, CC_GE)) { goto L_70054f8914; }
    c->x[15] = (uint32_t)(0u | 0u);
    F.nz = cmp_d(c, VSF64(9), 0);
    if (fc_nz(&F, CC_NE)) { goto L_70054f89a8; }
L_70054f868c:;
    { uint64_t ea = sp_ + 0x50ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x13, (uint32_t)((uint32_t)x8)));
    if (fc_sub32(&F, CC_LE)) { goto L_70054f8734; }
    x9 = (uint64_t)(c->x[17] - c->x[25]);
    (void)(fsub64(&F, x9, 0x8ull));
    if (fc_sub64(&F, CC_CS)) { goto L_70054f86b0; }
    x11 = (uint32_t)(0u | 0u);
    x8 = (uint64_t)(0ull | c->x[17]);
    goto L_70054f8714;
L_70054f86b0:;
    c->v[1] = 0x0ull;
    { uint64_t ea = sp_ + 0x18ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x10 = (uint64_t)(x9 & 0xfffffffffffffff8ull);
    c->x[12] = (uint64_t)(0ull | x10);
    x11 = (uint64_t)(x8 + (c->x[17] << 2));
    x8 = (uint64_t)(c->x[17] - x10);
    VW(vu64, 1, 0, VREG(vu64, 1) | VREG(vu64, 1));
L_70054f86cc:;
    { uint64_t ea = x11 - 16; u128 a = LD128(ea), b = LD128(ea + 16); c->v[3] = a; c->v[2] = b; }
    x11 = (uint64_t)(x11 - 0x20ull);
    c->x[12] = (uint64_t)(fsub64(&F, c->x[12], 0x8ull));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 4, 5, 6, 7, 0, 1, 2, 3, 12, 13, 14, 15, 8, 9, 10, 11));
    VW(vu8, 1, 2, SHUF(VREG(vu8, 2), VREG(vu8, 2), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu8, 1, 3, SHUF(VREG(vu8, 3), VREG(vu8, 3), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu64, 1, 0, VREG(vu64, 2) | VREG(vu64, 0));
    VW(vu64, 1, 1, VREG(vu64, 3) | VREG(vu64, 1));
    if (fc_sub64(&F, CC_NE)) { goto L_70054f86cc; }
    VW(vu64, 1, 0, VREG(vu64, 1) | VREG(vu64, 0));
    (void)(fsub64(&F, x9, (uint64_t)(x10)));
    VW(vu8, 1, 1, SHUF(VREG(vu8, 0), VREG(vu8, 0), 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23));
    VW(vu64, 1, 0, VREG(vu64, 0) | VREG(vu64, 1));
    VW(vu32, 1, 1, SHUF(VREG(vu32, 0), VREG(vu32, 0), 1, 1, 1, 1));
    VW(vu64, 1, 0, VREG(vu64, 0) | VREG(vu64, 1));
    x11 = (uint32_t)(VS32(0));
    if (fc_sub64(&F, CC_EQ)) { goto L_70054f8730; }
L_70054f8714:;
    x9 = (uint64_t)(c->x[16] + (x8 << 2));
    x10 = (uint64_t)(x8 - 0x1ull);
    x8 = (uint64_t)(0ull | x10);
    { uint64_t ea = x9 - 4; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    (void)(fsub64(&F, x10, (uint64_t)(c->x[25])));
    x11 = (uint32_t)((uint32_t)x9 | (uint32_t)x11);
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8714; }
L_70054f8730:;
    if ((uint32_t)x11 != 0) { goto L_70054f8a1c; }
L_70054f8734:;
    { uint64_t ea = sp_ + 0x40ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    x9 = (uint32_t)((uint32_t)x13 + 0x1ull);
    c->x[27] = (uint32_t)(0u | (uint32_t)x13);
L_70054f8740:;
    { uint64_t ea = x8; uint64_t v = LD32(ea); x8 = x8 - 4; x10 = (uint64_t)(v); }
    c->x[28] = (uint32_t)(0u | (uint32_t)x9);
    c->x[27] = (uint32_t)((uint32_t)c->x[27] + 0x1ull);
    x9 = (uint32_t)((uint32_t)x9 + 0x1ull);
    if ((uint32_t)x10 == 0) { goto L_70054f8740; }
    x8 = (uint32_t)((uint32_t)x13 + 0x1ull);
    c->x[26] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[27] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[27] & 0xffffffffull));
    c->x[21] = (uint64_t)(((uint64_t)(-(int64_t)((x8 >> 31) & 1)) & 0xffffffff00000000ull) | (x8 & 0xffffffffull));
    (void)(fsub32(&F, (uint32_t)c->x[22], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f87d4; }
    { uint64_t ea = sp_ + 0x38ull; uint64_t v = LD64(ea); c->x[28] = (uint64_t)(v); }
    c->x[12] = (uint64_t)(0x7005acc000ull);
    x8 = (uint32_t)(0u | (uint32_t)x13);
    c->x[12] = (uint64_t)(c->x[12] + 0xe20ull);
L_70054f8778:;
    x9 = (uint64_t)(c->x[21] + c->x[28]);
    x11 = (uint32_t)((uint32_t)x8 + (uint32_t)c->x[22]);
    x10 = (uint64_t)(0ull | c->x[19]);
    { uint64_t ea = c->x[12] + (x9 << 2); c->v[0] = LD32(ea); }
    x9 = (uint64_t)(0ull | c->x[23]);
    sl_gen(c, LOP_SHLLI, 2, 2, 0, 3, 0, 0, 0, 2, 0, -1, 0, 0, -1, 0x0ull);
    FP_SETD(1, fromint_d(c, VS64(0), 64, 0, 0));
    VW(vu64, 1, 0, VREG(vu64, 14) | VREG(vu64, 14));
    { uint64_t ea = c->x[20] + ((uint64_t)(int64_t)(int32_t)x11 << 3); ST64(ea, VS64(1)); }
L_70054f879c:;
    x11 = (uint32_t)((uint32_t)x8 + (uint32_t)x10);
    { uint64_t ea = x9; c->v[1] = LD64(ea); x9 = x9 + 8; }
    x10 = (uint64_t)(fsub64(&F, x10, 0x1ull));
    { uint64_t ea = c->x[20] + ((uint64_t)(int64_t)(int32_t)x11 << 3); c->v[2] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 1, 1, 2);
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    if (fc_sub64(&F, CC_NE)) { goto L_70054f879c; }
    x9 = (uint64_t)(c->x[21] + 0x1ull);
    { uint64_t ea = c->x[24] + (c->x[21] << 3); ST64(ea, VS64(0)); }
    (void)(fsub64(&F, c->x[21], (uint64_t)(c->x[26])));
    x8 = (uint64_t)(x8 + 0x1ull);
    c->x[21] = (uint64_t)(0ull | x9);
    if (fc_sub64(&F, CC_LT)) { goto L_70054f8778; }
    goto L_70054f8538;
L_70054f87d4:;
    (void)(fsub32(&F, (uint32_t)c->x[27], (uint32_t)((uint32_t)c->x[21])));
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, x13); }
    x8 = (uint32_t)(0u | (uint32_t)~(uint32_t)x13);
    x9 = (uint32_t)((fc_sub32(&F, CC_GT)) ? (uint32_t)c->x[27] : (uint32_t)((uint32_t)c->x[21]));
    x8 = (uint32_t)((uint32_t)x9 + (uint32_t)x8);
    c->x[0] = (uint64_t)(c->x[24] + (c->x[21] << 3));
    x8 = (uint64_t)(ROR64(x8, 61) & 0xfffffffffffffff8ull);
    c->x[2] = (uint64_t)(x8 + 0x8ull);
    c->x[1] = (uint32_t)(0u | 0u);
    c->x[30] = 0x70054f87fcull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; f_70055226c0(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11]; x13 = c->x[13];
    (void)(fsub64(&F, c->x[26], (uint64_t)(c->x[21])));
    x8 = (uint64_t)((fc_sub64(&F, CC_GT)) ? c->x[26] : (uint64_t)(c->x[21]));
    x8 = (uint64_t)(x8 + 0x1ull);
    x10 = (uint64_t)(x8 - c->x[21]);
    (void)(fsub64(&F, x10, 0x3ull));
    if (fc_sub64(&F, CC_HI)) { goto L_70054f8850; }
    { uint64_t ea = sp_ + 0x30ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
L_70054f8818:;
    x8 = (uint64_t)(0ull | c->x[21]);
L_70054f881c:;
    { uint64_t ea = sp_ + 0x20ull; uint64_t v = LD64(ea); c->x[12] = (uint64_t)(v); }
L_70054f8820:;
    { uint64_t ea = c->x[12] + (x8 << 2); c->v[0] = LD32(ea); }
    x11 = (uint64_t)(x8 + 0x1ull);
    x10 = (uint32_t)((uint32_t)x9 + (uint32_t)c->x[22]);
    x9 = (uint32_t)(0u | (uint32_t)x8);
    (void)(fsub64(&F, x8, (uint64_t)(c->x[26])));
    sl_gen(c, LOP_SHLLI, 2, 2, 0, 3, 0, 0, 0, 2, 0, -1, 0, 0, -1, 0x0ull);
    x8 = (uint64_t)(0ull | x11);
    FP_SETD(0, fromint_d(c, VS64(0), 64, 0, 0));
    { uint64_t ea = c->x[20] + ((uint64_t)(int64_t)(int32_t)x10 << 3); ST64(ea, VS64(0)); }
    if (fc_sub64(&F, CC_LT)) { goto L_70054f8820; }
    x11 = (uint32_t)(0u | (uint32_t)c->x[27]);
    goto L_70054f853c;
L_70054f8850:;
    { uint64_t ea = sp_ + 0x30ull; uint64_t v = LD64(ea); c->x[12] = (uint64_t)(v); }
    (void)(fsub64(&F, c->x[26], (uint64_t)(c->x[21])));
    x8 = (uint64_t)((fc_sub64(&F, CC_GT)) ? c->x[26] : (uint64_t)(c->x[21]));
    x8 = (uint64_t)(x8 - c->x[21]);
    x11 = (uint32_t)((uint32_t)c->x[12] + (uint32_t)c->x[22]);
    x9 = (uint32_t)((uint32_t)x11 + (uint32_t)x8);
    (void)(fsub32(&F, (uint32_t)x9, (uint32_t)((uint32_t)x11)));
    x9 = (uint64_t)(0ull | c->x[12]);
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8818; }
    x8 = (uint64_t)(ROR64(x8, 32) & 0xffffffffull);
    if (x8 != 0) { goto L_70054f8818; }
    { uint64_t ea = sp_ + 0x38ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->x[15] = (uint64_t)(0x7005acc000ull);
    c->x[15] = (uint64_t)(c->x[15] + 0xe20ull);
    c->x[14] = (uint32_t)(0u | 0x1ull);
    c->x[14] = (uint64_t)(c->x[14] - c->x[21]);
    x13 = (uint64_t)(x8 + c->x[21]);
    c->x[12] = (uint64_t)(x10 & 0xfffffffffffffffcull);
    x13 = (uint64_t)(c->x[15] + (x13 << 2));
    c->x[15] = (uint64_t)(((uint64_t)(-(int64_t)((c->x[28] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[28] & 0xffffffffull));
    (void)(fsub64(&F, c->x[15], (uint64_t)(c->x[21])));
    c->x[15] = (uint64_t)((fc_sub64(&F, CC_GT)) ? c->x[15] : (uint64_t)(c->x[21]));
    c->x[14] = (uint64_t)(c->x[14] + c->x[15]);
    x8 = (uint64_t)(c->x[12] + c->x[21]);
    x9 = (uint32_t)((uint32_t)x9 + (uint32_t)c->x[12]);
    x13 = (uint64_t)(x13 + 0x8ull);
    c->x[14] = (uint64_t)(c->x[14] & 0xfffffffffffffffcull);
L_70054f88bc:;
    { uint64_t ea = x13 - 8; u128 a = LD64(ea), b = LD64(ea + 8); c->v[0] = a; c->v[1] = b; }
    c->x[15] = (uint64_t)(c->x[20] + ((uint64_t)(int64_t)(int32_t)x11 << 3));
    x13 = (uint64_t)(x13 + 0x10ull);
    x11 = (uint32_t)((uint32_t)x11 + 0x4ull);
    sl_gen(c, LOP_SHLLI, 2, 2, 0, 3, 0, 0, 0, 2, 0, -1, 0, 0, -1, 0x0ull);
    c->x[14] = (uint64_t)(fsub64(&F, c->x[14], 0x4ull));
    sl_gen(c, LOP_SHLLI, 2, 2, 1, 3, 0, 0, 1, 2, 0, -1, 0, 0, -1, 0x0ull);
    VW(vf64, 1, 0, vfromint_d(c, VREG(vu64, 0), 0, 0));
    VW(vf64, 1, 1, vfromint_d(c, VREG(vu64, 1), 0, 0));
    { uint64_t ea = c->x[15] + 0; ST128(ea, c->v[0]); ST128(ea + 16, c->v[1]); }
    if (fc_sub64(&F, CC_NE)) { goto L_70054f88bc; }
    x11 = (uint32_t)(0u | (uint32_t)c->x[27]);
    (void)(fsub64(&F, x10, (uint64_t)(c->x[12])));
    if (fc_sub64(&F, CC_EQ)) { goto L_70054f853c; }
    goto L_70054f881c;
L_70054f88f8:;
    x8 = (uint64_t)(c->x[16] + (c->x[17] << 2));
    { uint64_t ea = x8 - 4; uint64_t v = LD32(ea); x8 = (uint64_t)(v); }
    c->x[15] = (uint32_t)(((uint32_t)(-(int32_t)(((uint32_t)x8 >> 31) & 1)) & 0xfffffe00ull) | (ROR32((uint32_t)x8, 23) & 0x1ffull));
    x13 = (uint64_t)(0ull | c->x[27]);
    (void)(fsub32(&F, (uint32_t)c->x[15], 0x1ull));
    if (fc_sub32(&F, CC_GE)) { goto L_70054f8610; }
    goto L_70054f89a0;
L_70054f8914:;
    c->x[15] = (uint32_t)(0u | 0x2ull);
    (void)(fsub32(&F, (uint32_t)x13, 0x1ull));
    if (fc_sub32(&F, CC_GE)) { goto L_70054f8618; }
L_70054f8920:;
    x8 = (uint32_t)(0u | 0u);
L_70054f8924:;
    c->x[14] = (uint32_t)((uint32_t)c->x[14] + 0x1ull);
    (void)(fsub32(&F, (uint32_t)c->x[26], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8960; }
    (void)(fsub32(&F, (uint32_t)c->x[26], 0x2ull));
    if (fc_sub32(&F, CC_EQ)) { goto L_70054f8950; }
    (void)(fsub32(&F, (uint32_t)c->x[26], 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70054f8960; }
    x9 = (uint64_t)(c->x[16] + (c->x[17] << 2));
    { uint64_t ea = x9 - 4; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    x10 = (uint32_t)((uint32_t)x10 & 0x7fffffull);
    goto L_70054f895c;
L_70054f8950:;
    x9 = (uint64_t)(c->x[16] + (c->x[17] << 2));
    { uint64_t ea = x9 - 4; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    x10 = (uint32_t)((uint32_t)x10 & 0x3fffffull);
L_70054f895c:;
    { uint64_t ea = x9 - 4; ST32(ea, (uint32_t)x10); }
L_70054f8960:;
    (void)(fsub32(&F, (uint32_t)c->x[15], 0x2ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70054f89a0; }
    fp_op_d(c, FOP_SUB, 9, 8, 9);
    if ((uint32_t)x8 == 0) { goto L_70054f899c; }
    VW(vu64, 1, 0, VREG(vu64, 8) | VREG(vu64, 8));
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[26]);
    c->x[27] = (uint64_t)(0ull | x13);
    { uint64_t ea = sp_ + 0x30ull; ST64(ea, c->x[17]); }
    c->x[21] = (uint32_t)(0u | (uint32_t)c->x[14]);
    c->x[30] = 0x70054f8988ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; f_7005530770(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11]; x13 = c->x[13];
    fp_op_d(c, FOP_SUB, 9, 9, 0);
    { uint64_t ea = sp_ + 0x30ull; uint64_t v = LD64(ea); c->x[17] = (uint64_t)(v); }
    c->x[16] = (uint64_t)(c->x[29] - 0xe8ull);
    c->x[14] = (uint32_t)(0u | (uint32_t)c->x[21]);
    x13 = (uint64_t)(0ull | c->x[27]);
L_70054f899c:;
    c->x[15] = (uint32_t)(0u | 0x2ull);
L_70054f89a0:;
    F.nz = cmp_d(c, VSF64(9), 0);
    if (fc_nz(&F, CC_EQ)) { goto L_70054f868c; }
L_70054f89a8:;
    VW(vu64, 1, 0, VREG(vu64, 9) | VREG(vu64, 9));
    c->x[0] = (uint32_t)(0u - (uint32_t)c->x[26]);
    c->x[22] = (uint64_t)(0ull | c->x[17]);
    c->x[21] = (uint32_t)(0u | (uint32_t)c->x[15]);
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[14]);
    c->x[19] = (uint64_t)(0ull | x13);
    c->x[30] = 0x70054f89c4ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; f_7005530770(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11]; x13 = c->x[13];
    x8 = (uint64_t)(0x7005a12000ull);
    { uint64_t ea = x8 + 0xd60ull; c->v[1] = LD64(ea); }
    F.nz = cmp_d(c, VSF64(0), VSF64(1));
    if (fc_nz(&F, CC_GE)) { goto L_70054f89e8; }
    x8 = (uint32_t)(toint_d(c, VSF64(0), 3, 0, 32, 0));
    x9 = (uint64_t)(c->x[29] - 0xe8ull);
    x13 = (uint64_t)(0ull | c->x[19]);
    { uint64_t ea = x9 + (c->x[22] << 2); ST32(ea, (uint32_t)x8); }
    goto L_70054f8a40;
L_70054f89e8:;
    fp_op_d(c, FOP_MUL, 1, 0, 10);
    x10 = (uint64_t)(c->x[29] - 0xe8ull);
    { uint64_t ea = sp_ + 0; uint64_t a = LD32(ea), b = LD32(ea + 4); c->x[12] = (uint64_t)(a); x11 = (uint64_t)(b); }
    x13 = (uint64_t)(c->x[22] + 0x1ull);
    c->x[26] = (uint32_t)((uint32_t)c->x[12] + (uint32_t)x11);
    x8 = (uint32_t)(toint_d(c, VSF64(1), 3, 0, 32, 0));
    FP_SETD(1, fromint_d(c, (uint32_t)x8, 32, 0, 0));
    fp_op_d(c, FOP_MUL, 2, 1, 11);
    fp_op_d(c, FOP_ADD, 0, 0, 2);
    x9 = (uint32_t)(toint_d(c, VSF64(0), 3, 0, 32, 0));
    { uint64_t ea = x10 + (c->x[22] << 2); ST32(ea, (uint32_t)x9); }
    { uint64_t ea = x10 + (x13 << 2); ST32(ea, (uint32_t)x8); }
    goto L_70054f8a40;
L_70054f8a1c:;
    x8 = (uint64_t)(c->x[29] - 0xe8ull);
    x8 = (uint64_t)(x8 + (c->x[17] << 2));
    c->x[21] = (uint32_t)(0u | (uint32_t)c->x[15]);
    c->x[20] = (uint32_t)(0u | (uint32_t)c->x[14]);
    x8 = (uint64_t)(x8 - 0x4ull);
L_70054f8a30:;
    { uint64_t ea = x8; uint64_t v = LD32(ea); x8 = x8 - 4; x9 = (uint64_t)(v); }
    c->x[26] = (uint32_t)((uint32_t)c->x[26] - 0x18ull);
    x13 = (uint32_t)((uint32_t)x13 - 0x1ull);
    if ((uint32_t)x9 == 0) { goto L_70054f8a30; }
L_70054f8a40:;
    c->v[0] = 0x3ff0000000000000ull;
    c->x[0] = (uint32_t)(0u | (uint32_t)c->x[26]);
    c->x[19] = (uint64_t)(0ull | x13);
    c->x[30] = 0x70054f8a50ull; c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; f_7005530770(c); x8 = c->x[8]; x9 = c->x[9]; x10 = c->x[10]; x11 = c->x[11]; x13 = c->x[13];
    c->x[16] = (uint64_t)(0ull | c->x[19]);
    if (((c->x[16] >> 31) & 1) != 0) { goto L_70054f8b04; }
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((c->x[16] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[16] & 0xffffffffull));
    x8 = (uint64_t)(c->x[29] - 0xe8ull);
    x10 = (uint64_t)(sp_ + 0x58ull);
    x11 = (uint64_t)(0ull | x9);
L_70054f8a68:;
    { uint64_t ea = x8 + (x11 << 2); c->v[1] = LD32(ea); }
    c->x[12] = (uint64_t)(x11 - 0x1ull);
    (void)(fsub64(&F, x11, 0x0ull));
    sl_gen(c, LOP_SHLLI, 2, 2, 1, 3, 0, 0, 1, 2, 0, -1, 0, 0, -1, 0x0ull);
    FP_SETD(1, fromint_d(c, VS64(1), 64, 0, 0));
    fp_op_d(c, FOP_MUL, 1, 0, 1);
    fp_op_d(c, FOP_MUL, 0, 0, 10);
    { uint64_t ea = x10 + (x11 << 3); ST64(ea, VS64(1)); }
    x11 = (uint64_t)(0ull | c->x[12]);
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8a68; }
    if (((c->x[16] >> 31) & 1) != 0) { goto L_70054f8b04; }
    c->v[0] = 0ull;
    x10 = (uint64_t)(sp_ + 0x58ull);
    x11 = (uint64_t)(0x7005acd000ull);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((c->x[16] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[16] & 0xffffffffull));
    x9 = (uint64_t)(x10 + (x9 << 3));
    x10 = (uint64_t)(sp_ + 0xf8ull);
    c->x[12] = (uint64_t)(0ull | x8);
    x11 = (uint64_t)(x11 + 0x8e8ull);
L_70054f8ab4:;
    VW(vu64, 1, 1, VREG(vu64, 0) | VREG(vu64, 0));
    c->x[14] = (uint64_t)(0ull | 0ull);
    x13 = (uint64_t)(x8 - c->x[12]);
L_70054f8ac0:;
    c->x[15] = (uint64_t)(ROR64(c->x[14], 61) & 0xfffffffffffffff8ull);
    (void)(fsub64(&F, c->x[14], (uint64_t)(c->x[25])));
    { uint64_t ea = x11 + c->x[15]; c->v[2] = LD64(ea); }
    { uint64_t ea = x9 + c->x[15]; c->v[3] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 2, 2, 3);
    fp_op_d(c, FOP_ADD, 1, 1, 2);
    if (fc_sub64(&F, CC_GE)) { goto L_70054f8aec; }
    c->x[15] = (uint64_t)(c->x[14] + 0x1ull);
    (void)(fsub64(&F, c->x[14], (uint64_t)(x13)));
    c->x[14] = (uint64_t)(0ull | c->x[15]);
    if (fc_sub64(&F, CC_CC)) { goto L_70054f8ac0; }
L_70054f8aec:;
    c->x[14] = (uint64_t)(c->x[12] - 0x1ull);
    { uint64_t ea = x10 + (x13 << 3); ST64(ea, VS64(1)); }
    (void)(fsub64(&F, c->x[12], 0x0ull));
    x9 = (uint64_t)(x9 - 0x8ull);
    c->x[12] = (uint64_t)(0ull | c->x[14]);
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8ab4; }
L_70054f8b04:;
    { uint64_t ea = sp_ + 0x14ull; uint64_t v = LD32(ea); x9 = (uint64_t)(v); }
    c->x[12] = (uint32_t)(0u | (uint32_t)c->x[20]);
    x8 = (uint32_t)((uint32_t)x9 - 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x2ull));
    if (fc_sub32(&F, CC_CC)) { goto L_70054f8bfc; }
    if ((uint32_t)x9 == 0) { goto L_70054f8c7c; }
    (void)(fsub32(&F, (uint32_t)x9, 0x3ull));
    if (fc_sub32(&F, CC_NE)) { goto L_70054f8cd0; }
    c->v[0] = 0ull;
    (void)(fsub32(&F, (uint32_t)c->x[16], 0x1ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8bd0; }
    x9 = (uint64_t)(sp_ + 0xf8ull);
    x8 = (uint64_t)(((uint64_t)(-(int64_t)((c->x[16] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[16] & 0xffffffffull));
    x10 = (uint64_t)(0ull | x8);
    { uint64_t ea = x9 + ((uint64_t)(int64_t)(int32_t)c->x[16] << 3); c->v[1] = LD64(ea); }
L_70054f8b40:;
    x11 = (uint64_t)(x9 + (x10 << 3));
    x10 = (uint64_t)(fsub64(&F, x10, 0x1ull));
    { uint64_t ea = x11 - 8; c->v[2] = LD64(ea); }
    fp_op_d(c, FOP_ADD, 3, 2, 1);
    fp_op_d(c, FOP_SUB, 2, 2, 3);
    fp_op_d(c, FOP_ADD, 2, 1, 2);
    VW(vu64, 1, 1, VREG(vu64, 3) | VREG(vu64, 3));
    { uint64_t ea = x11 - 8; ST64(ea, VS64(3)); ST64(ea + 8, VS64(2)); }
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8b40; }
    (void)(fsub32(&F, (uint32_t)c->x[16], 0x2ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8bd0; }
    x9 = (uint64_t)(sp_ + 0xf8ull);
    { uint64_t ea = x9 + (x8 << 3); c->v[1] = LD64(ea); }
L_70054f8b74:;
    x10 = (uint64_t)(x9 + (x8 << 3));
    x11 = (uint64_t)(x8 - 0x1ull);
    (void)(fsub64(&F, x8, 0x2ull));
    { uint64_t ea = x10 - 8; c->v[2] = LD64(ea); }
    x8 = (uint64_t)(0ull | x11);
    fp_op_d(c, FOP_ADD, 3, 2, 1);
    fp_op_d(c, FOP_SUB, 2, 2, 3);
    { uint64_t ea = x10 - 8; ST64(ea, VS64(3)); }
    fp_op_d(c, FOP_ADD, 2, 1, 2);
    VW(vu64, 1, 1, VREG(vu64, 3) | VREG(vu64, 3));
    { uint64_t ea = x10 + 0x0ull; ST64(ea, VS64(2)); }
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8b74; }
    (void)(fsub32(&F, (uint32_t)c->x[16], 0x2ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8bd0; }
    c->v[0] = 0ull;
    x8 = (uint64_t)(sp_ + 0xf8ull);
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((c->x[16] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[16] & 0xffffffffull));
L_70054f8bb8:;
    { uint64_t ea = x8 + (x9 << 3); c->v[1] = LD64(ea); }
    x10 = (uint64_t)(x9 - 0x1ull);
    (void)(fsub64(&F, x9, 0x2ull));
    x9 = (uint64_t)(0ull | x10);
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8bb8; }
L_70054f8bd0:;
    { uint64_t ea = sp_ + 0xf8ull; c->v[1] = LD64(ea); }
    if ((uint32_t)c->x[21] == 0) { goto L_70054f8cbc; }
    { uint64_t ea = sp_ + 0x100ull; c->v[2] = LD64(ea); }
    c->v[1] = VS64(1) ^ 0x8000000000000000ull;
    c->v[0] = VS64(0) ^ 0x8000000000000000ull;
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[2] = VS64(2) ^ 0x8000000000000000ull;
    { uint64_t ea = x8 + 0x0ull; ST64(ea, VS64(1)); }
    { uint64_t ea = x8 + 0x10ull; ST64(ea, VS64(0)); }
    { uint64_t ea = x8 + 0x8ull; ST64(ea, VS64(2)); }
    goto L_70054f8cd0;
L_70054f8bfc:;
    c->v[0] = 0ull;
    if (((c->x[16] >> 31) & 1) != 0) { goto L_70054f8c24; }
    x8 = (uint64_t)(sp_ + 0xf8ull);
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((c->x[16] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[16] & 0xffffffffull));
L_70054f8c0c:;
    { uint64_t ea = x8 + (x9 << 3); c->v[1] = LD64(ea); }
    x10 = (uint64_t)(x9 - 0x1ull);
    (void)(fsub64(&F, x9, 0x0ull));
    x9 = (uint64_t)(0ull | x10);
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8c0c; }
L_70054f8c24:;
    c->v[1] = VS64(0) ^ 0x8000000000000000ull;
    { uint64_t ea = sp_ + 0xf8ull; c->v[2] = LD64(ea); }
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x0ull));
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x10 = (uint64_t)(v); }
    c->v[1] = fc_sub32(&F, CC_EQ) ? VS64(0) : VS64(1);
    (void)(fsub32(&F, (uint32_t)c->x[16], 0x1ull));
    fp_op_d(c, FOP_SUB, 0, 2, 0);
    { uint64_t ea = x10 + 0x0ull; ST64(ea, VS64(1)); }
    if (fc_sub32(&F, CC_LT)) { goto L_70054f8c68; }
    x9 = (uint32_t)((uint32_t)c->x[16] + 0x1ull);
    x8 = (uint64_t)(sp_ + 0xf8ull);
    x8 = (uint64_t)(x8 + 0x8ull);
    x9 = (uint64_t)(x9 - 0x1ull);
L_70054f8c58:;
    { uint64_t ea = x8; c->v[1] = LD64(ea); x8 = x8 + 8; }
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    x9 = (uint64_t)(fsub64(&F, x9, 0x1ull));
    if (fc_sub64(&F, CC_NE)) { goto L_70054f8c58; }
L_70054f8c68:;
    c->v[1] = VS64(0) ^ 0x8000000000000000ull;
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x0ull));
    c->v[0] = fc_sub32(&F, CC_EQ) ? VS64(0) : VS64(1);
    { uint64_t ea = x10 + 0x8ull; ST64(ea, VS64(0)); }
    goto L_70054f8cd0;
L_70054f8c7c:;
    c->v[0] = 0ull;
    if (((c->x[16] >> 31) & 1) != 0) { goto L_70054f8ca4; }
    x8 = (uint64_t)(sp_ + 0xf8ull);
    x9 = (uint64_t)(((uint64_t)(-(int64_t)((c->x[16] >> 31) & 1)) & 0xffffffff00000000ull) | (c->x[16] & 0xffffffffull));
L_70054f8c8c:;
    { uint64_t ea = x8 + (x9 << 3); c->v[1] = LD64(ea); }
    x10 = (uint64_t)(x9 - 0x1ull);
    (void)(fsub64(&F, x9, 0x0ull));
    x9 = (uint64_t)(0ull | x10);
    fp_op_d(c, FOP_ADD, 0, 0, 1);
    if (fc_sub64(&F, CC_GT)) { goto L_70054f8c8c; }
L_70054f8ca4:;
    c->v[1] = VS64(0) ^ 0x8000000000000000ull;
    (void)(fsub32(&F, (uint32_t)c->x[21], 0x0ull));
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    c->v[0] = fc_sub32(&F, CC_EQ) ? VS64(0) : VS64(1);
    { uint64_t ea = x8 + 0x0ull; ST64(ea, VS64(0)); }
    goto L_70054f8cd0;
L_70054f8cbc:;
    { uint64_t ea = sp_ + 0x100ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = sp_ + 0x8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x9 + 0x0ull; ST64(ea, VS64(1)); }
    { uint64_t ea = x9 + 0x8ull; ST64(ea, x8); }
    { uint64_t ea = x9 + 0x10ull; ST64(ea, VS64(0)); }
L_70054f8cd0:;
    c->x[0] = (uint32_t)((uint32_t)c->x[12] & 0x7ull);
    sp_ = (uint64_t)(sp_ + 0x290ull);
    { uint64_t ea = sp_ + 144; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[29] = (uint64_t)(a); c->x[30] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 128; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[20] = (uint64_t)(a); c->x[19] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 112; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[22] = (uint64_t)(a); c->x[21] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 96; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[24] = (uint64_t)(a); c->x[23] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 80; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[26] = (uint64_t)(a); c->x[25] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 64; uint64_t a = LD64(ea), b = LD64(ea + 8); c->x[28] = (uint64_t)(a); c->x[27] = (uint64_t)(b); }
    { uint64_t ea = sp_ + 48; u128 a = LD64(ea), b = LD64(ea + 8); c->v[9] = a; c->v[8] = b; }
    { uint64_t ea = sp_ + 32; u128 a = LD64(ea), b = LD64(ea + 8); c->v[11] = a; c->v[10] = b; }
    { uint64_t ea = sp_ + 16; u128 a = LD64(ea), b = LD64(ea + 8); c->v[13] = a; c->v[12] = b; }
    { uint64_t ea = sp_; u128 a = LD64(ea), b = LD64(ea + 8); c->v[15] = a; c->v[14] = b; sp_ = ea + 160; }
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; c->sp = sp_; return;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; c->x[13] = x13; c->sp = sp_; rt_udf(c, 0x70054f8d04ull);
}

void f_7005530770(Cpu *c) {
    FN_ENTER(0x7005530770ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c30000ull);
    { uint64_t ea = x16 + 0xdf0ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0xdf0ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_70054f6098(Cpu *c) {
    FN_ENTER(0x70054f6098ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x8 = c->x[8], x9 = c->x[9];
    (void)(fsub32(&F, (uint32_t)x0, 0x400ull));
    if (fc_sub32(&F, CC_LT)) { goto L_70054f60cc; }
    x8 = (uint64_t)(0x7005a13000ull);
    (void)(fsub32(&F, (uint32_t)x0, 0x7ffull));
    { uint64_t ea = x8 + 0x648ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 0, 0, 1);
    if (fc_sub32(&F, CC_LT)) { goto L_70054f6100; }
    x8 = (uint32_t)((uint32_t)x0 - 0x7feull);
    fp_op_d(c, FOP_MUL, 0, 0, 1);
    (void)(fsub32(&F, (uint32_t)x8, 0x3ffull));
    x9 = (uint32_t)(0u | 0x3ffull);
    x0 = (uint32_t)((fc_sub32(&F, CC_LT)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    goto L_70054f610c;
L_70054f60cc:;
    (void)(fadd32(&F, (uint32_t)x0, 0x3ffull));
    if (fc_add32(&F, CC_GT)) { goto L_70054f610c; }
    x8 = (uint64_t)(0x7005a12000ull);
    (void)(fadd32(&F, (uint32_t)x0, 0x7c8ull));
    { uint64_t ea = x8 + 0x990ull; c->v[1] = LD64(ea); }
    fp_op_d(c, FOP_MUL, 0, 0, 1);
    if (fc_add32(&F, CC_GT)) { goto L_70054f6108; }
    fp_op_d(c, FOP_MUL, 0, 0, 1);
    x8 = (uint32_t)((uint32_t)x0 + 0x792ull);
    (void)(fadd32(&F, (uint32_t)x8, 0x3feull));
    x9 = (uint32_t)(0xfffffc02ull);
    x0 = (uint32_t)((fc_add32(&F, CC_GT)) ? (uint32_t)x8 : (uint32_t)((uint32_t)x9));
    goto L_70054f610c;
L_70054f6100:;
    x0 = (uint32_t)((uint32_t)x0 - 0x3ffull);
    goto L_70054f610c;
L_70054f6108:;
    x0 = (uint32_t)((uint32_t)x0 + 0x3c9ull);
L_70054f610c:;
    x8 = (uint32_t)((uint32_t)x0 + 0x3ffull);
    x8 = (uint64_t)(ROR64(x8, 12) & 0xfff0000000000000ull);
    c->v[1] = x8;
    fp_op_d(c, FOP_MUL, 0, 0, 1);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; return;
}

void f_70055226c0(Cpu *c) {
    FN_ENTER(0x70055226c0ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7005c29000ull);
    { uint64_t ea = x16 + 0xd98ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0xd98ull);
    c->x[16] = x16; c->x[17] = x17; c->pc = x17; __attribute__((musttail)) return rt_dispatch(c);
}

void f_700550a370(Cpu *c) {
    FN_ENTER(0x700550a370ull);
    Flags F = {0};
    uint64_t x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x12 = c->x[12], x13 = c->x[13];
    if (c->x[2] == 0) { goto L_700550a4a4; }
    x8 = (uint64_t)(c->x[0] + c->x[2]);
    { uint64_t ea = c->x[0] + 0x0ull; ST8(ea, (uint32_t)x1); }
    (void)(fsub64(&F, c->x[2], 0x3ull));
    { uint64_t ea = x8 - 1; ST8(ea, (uint32_t)x1); }
    if (fc_sub64(&F, CC_CC)) { goto L_700550a4a4; }
    (void)(fsub64(&F, c->x[2], 0x7ull));
    { uint64_t ea = c->x[0] + 0x1ull; ST8(ea, (uint32_t)x1); }
    { uint64_t ea = c->x[0] + 0x2ull; ST8(ea, (uint32_t)x1); }
    { uint64_t ea = x8 - 2; ST8(ea, (uint32_t)x1); }
    { uint64_t ea = x8 - 3; ST8(ea, (uint32_t)x1); }
    if (fc_sub64(&F, CC_CC)) { goto L_700550a4a4; }
    (void)(fsub64(&F, c->x[2], 0x9ull));
    { uint64_t ea = c->x[0] + 0x3ull; ST8(ea, (uint32_t)x1); }
    { uint64_t ea = x8 - 4; ST8(ea, (uint32_t)x1); }
    if (fc_sub64(&F, CC_CC)) { goto L_700550a4a4; }
    x8 = (uint32_t)(0u - (uint32_t)c->x[0]);
    x10 = (uint32_t)((uint32_t)x1 & 0xffull);
    x12 = (uint32_t)(0u | 0x1010101ull);
    c->x[11] = (uint64_t)(x8 & 0x3ull);
    x13 = (uint64_t)(c->x[2] - c->x[11]);
    x8 = (uint32_t)(0u + (uint32_t)x10 * (uint32_t)x12);
    x9 = (uint64_t)(c->x[0] + c->x[11]);
    x12 = (uint64_t)(x13 & 0xfffffffffffffffcull);
    x13 = (uint64_t)(x9 + x12);
    (void)(fsub64(&F, x12, 0x9ull));
    { uint64_t ea = x9 + 0x0ull; ST32(ea, (uint32_t)x8); }
    { uint64_t ea = x13 - 4; ST32(ea, (uint32_t)x8); }
    if (fc_sub64(&F, CC_CC)) { goto L_700550a4a4; }
    (void)(fsub64(&F, x12, 0x19ull));
    { uint64_t ea = x9 + 4; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x8); }
    { uint64_t ea = x13 - 12; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x8); }
    if (fc_sub64(&F, CC_CC)) { goto L_700550a4a4; }
    x10 = (uint64_t)(x9 & 0x4ull);
    { uint64_t ea = x9 + 12; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x8); }
    c->x[14] = (uint64_t)(x10 | 0x18ull);
    { uint64_t ea = x9 + 20; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x8); }
    x10 = (uint64_t)(x12 - c->x[14]);
    { uint64_t ea = x13 - 28; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x8); }
    (void)(fsub64(&F, x10, 0x20ull));
    { uint64_t ea = x13 - 20; ST32(ea, (uint32_t)x8); ST32(ea + 4, (uint32_t)x8); }
    if (fc_sub64(&F, CC_CC)) { goto L_700550a4a4; }
    x8 = (uint32_t)(0u | (uint32_t)x8);
    x13 = (uint64_t)(x12 - 0x20ull);
    c->x[16] = (uint64_t)(x13 - c->x[14]);
    x9 = (uint64_t)(x9 + c->x[14]);
    x13 = (uint64_t)(ROR64(c->x[16], 5) & 0x7ffffffffffffffull);
    c->x[15] = (uint64_t)(x13 + 0x1ull);
    x8 = (uint64_t)((x8 & 0x0ull) | (((x8 & 0xffffffffull) | (ROR64(x8, 32) & 0xffffffff00000000ull)) & 0xffffffffffffffffull));
    (void)(fsub64(&F, c->x[15], 0x4ull));
    if (fc_sub64(&F, CC_CC)) { goto L_700550a48c; }
    x13 = (uint64_t)(c->x[15] & 0x3ull);
    VW(vu64, 1, 0, (vu64){} + (uint64_t)x8);
    x10 = (uint64_t)(c->x[16] & 0xffffffffffffffe0ull);
    x12 = (uint64_t)(x12 + (x13 << 5));
    c->x[16] = (uint64_t)(c->x[14] + c->x[11]);
    c->x[11] = (uint64_t)(c->x[15] - x13);
    x12 = (uint64_t)(x12 - 0x20ull);
    c->x[15] = (uint64_t)(c->x[0] + c->x[16]);
    x12 = (uint64_t)(x12 - c->x[14]);
    x9 = (uint64_t)(x9 + (c->x[11] << 5));
    x10 = (uint64_t)(x12 - x10);
    x12 = (uint64_t)(c->x[15] + 0x40ull);
L_700550a46c:;
    { uint64_t ea = x12 - 64; ST128(ea, c->v[0]); ST128(ea + 16, c->v[0]); }
    c->x[11] = (uint64_t)(fsub64(&F, c->x[11], 0x4ull));
    { uint64_t ea = x12 - 32; ST128(ea, c->v[0]); ST128(ea + 16, c->v[0]); }
    { uint64_t ea = x12 + 0; ST128(ea, c->v[0]); ST128(ea + 16, c->v[0]); }
    { uint64_t ea = x12 + 32; ST128(ea, c->v[0]); ST128(ea + 16, c->v[0]); }
    x12 = (uint64_t)(x12 + 0x80ull);
    if (fc_sub64(&F, CC_NE)) { goto L_700550a46c; }
    if (x13 == 0) { goto L_700550a4a4; }
L_700550a48c:;
    { uint64_t ea = x9 + 0; ST64(ea, x8); ST64(ea + 8, x8); }
    x10 = (uint64_t)(x10 - 0x20ull);
    { uint64_t ea = x9 + 16; ST64(ea, x8); ST64(ea + 8, x8); }
    x9 = (uint64_t)(x9 + 0x20ull);
    (void)(fsub64(&F, x10, 0x1full));
    if (fc_sub64(&F, CC_HI)) { goto L_700550a48c; }
L_700550a4a4:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[12] = x12; c->x[13] = x13; return;
}

void f_70005c8010(Cpu *c) {
    FN_ENTER(0x70005c8010ull);
    uint64_t x16 = c->x[16], x17 = c->x[17];
    x16 = (uint64_t)(0x7000cc8000ull);
    { uint64_t ea = x16 + 0x98ull; uint64_t v = LD64(ea); x17 = (uint64_t)(v); }
    x16 = (uint64_t)(x16 + 0x98ull);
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
