struct ActionCall{Cpu state;uint64_t pc,lr,sp,x[8],v[4];};static std::vector<ActionCall> action_ledger;
static void action_record(Cpu*c,uint64_t id){ActionCall a{};a.state=*c;a.pc=id;a.lr=c->x[30];a.sp=c->sp;for(unsigned i=0;i<8;++i)a.x[i]=c->x[i];for(unsigned i=0;i<4;++i)a.v[i]=(uint64_t)c->v[i];action_ledger.push_back(a);++action_calls_count;}
static void action_virtual(Cpu*c){action_record(c,c->pc);c->x[0]=0;}
static bool allow_null_target;
void f_70001bfb30(Cpu*c){ledger.push_back(100);c->x[0]=1;}
void f_70001965b0(Cpu *c) {
    FN_ENTER(0x70001965b0ull);
    uint64_t x0 = c->x[0], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    { uint64_t ea = sp_ - 16; ST64(ea, x29); ST64(ea + 8, x30); sp_ = ea; }
    x29 = (uint64_t)(sp_ + 0x0ull);
    VW(vu64, 1, 4, VREG(vu64, 0) | VREG(vu64, 0));
    c->v[2] = 0u;
    c->v[3] = 0x3f800000ull;
    VW(vu64, 1, 0, VREG(vu64, 1) | VREG(vu64, 1));
    VW(vu64, 1, 1, VREG(vu64, 4) | VREG(vu64, 4));
    x30 = 0x70001965d0ull; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_70001bfb30(c); x0 = c->x[0]; x30 = c->x[30];
    x0 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[0] = x0; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x70001965dcull);
}
void f_7000158030(Cpu*c){if(action_backend){action_record(c,0x7000158030ull);c->x[0]=0;return;}ledger.push_back(0x8030ull);fputs("UNEXECUTED_ACTION8_SERVICE f_7000158030\n",stderr);abort();}
void f_7000197280(Cpu*c){ledger.push_back(0x7280ull);}
void f_7000197550(Cpu*c){if(action_backend){action_record(c,0x7000197550ull);c->x[0]=0;return;}ledger.push_back(0x7550ull);fputs("UNEXECUTED_ACTION8_SERVICE f_7000197550\n",stderr);abort();}
void f_7000198270(Cpu*c){if(action_backend){action_record(c,0x7000198270ull);c->x[0]=0;return;}ledger.push_back(0x8270ull);fputs("UNEXECUTED_ACTION8_SERVICE f_7000198270\n",stderr);abort();}
void f_70001983b0(Cpu*c){if(action_backend){action_record(c,0x70001983b0ull);c->x[0]=0;return;}ledger.push_back(0x83b0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_70001983b0\n",stderr);abort();}
void f_70001986f0(Cpu*c){if(action_backend){action_record(c,0x70001986f0ull);c->x[0]=0;return;}ledger.push_back(0x86f0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_70001986f0\n",stderr);abort();}
void f_7000198ee0(Cpu*c){if(action_backend){action_record(c,0x7000198ee0ull);c->x[0]=0;return;}ledger.push_back(0x8ee0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_7000198ee0\n",stderr);abort();}
void f_700019a4f0(Cpu*c){if(action_backend)action_record(c,0x700019a4f0ull);ledger.push_back(0xa4f0ull);}
void f_700019a790(Cpu*c){if(action_backend){action_record(c,0x700019a790ull);c->x[0]=0;return;}ledger.push_back(0xa790ull);fputs("UNEXECUTED_ACTION8_SERVICE f_700019a790\n",stderr);abort();}
void f_700019beb0(Cpu *c) {
    FN_ENTER(0x700019beb0ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9];
    x8 = (uint64_t)(x0 + 0x100ull);
    x9 = (uint64_t)(x0 + 0xe8ull);
    (void)(fsub32(&F, (uint32_t)x1, 0x1ull));
    x0 = (uint64_t)((fc_sub32(&F, CC_EQ)) ? x8 : (uint64_t)(x9));
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; return;
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x700019bec4ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x700019bec8ull);
    c->x[0] = x0; c->x[8] = x8; c->x[9] = x9; rt_udf(c, 0x700019beccull);
}
void f_700019bef0(Cpu*c){if(action_backend){action_record(c,0x700019bef0ull);c->x[0]=0;return;}ledger.push_back(0xbef0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_700019bef0\n",stderr);abort();}
void f_700019e070(Cpu*c){if(action_backend){action_record(c,0x700019e070ull);c->x[0]=0;return;}ledger.push_back(0xe070ull);fputs("UNEXECUTED_ACTION8_SERVICE f_700019e070\n",stderr);abort();}
void f_70001b5610(Cpu*c){if(action_backend){action_record(c,0x70001b5610ull);c->x[0]=0;return;}ledger.push_back(0x70001b5610ull);if(allow_null_target){c->x[0]=0;return;}fputs("UNEXECUTED_ACTION8_SERVICE f_70001b5610\n",stderr);abort();}
void f_70001bfc90(Cpu*c){if(action_backend){action_record(c,0x70001bfc90ull);FP_SETS(0,action_clip);return;}ledger.push_back(0xfc90ull);fputs("UNEXECUTED_ACTION8_SERVICE f_70001bfc90\n",stderr);abort();}
void f_70001bfcc0(Cpu*c){if(action_backend){action_record(c,0x70001bfcc0ull);c->x[0]=0;return;}ledger.push_back(0xfcc0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_70001bfcc0\n",stderr);abort();}
void f_7000276b00(Cpu*c){if(action_backend){action_record(c,0x7000276b00ull);c->x[0]=0;return;}ledger.push_back(0x6b00ull);fputs("UNEXECUTED_ACTION8_SERVICE f_7000276b00\n",stderr);abort();}
void f_7000276b60(Cpu*c){if(action_backend){action_record(c,0x7000276b60ull);c->x[0]=0;return;}ledger.push_back(0x6b60ull);fputs("UNEXECUTED_ACTION8_SERVICE f_7000276b60\n",stderr);abort();}
void f_70005c83b0(Cpu*c){if(action_backend){action_record(c,0x70005c83b0ull);c->x[0]=1;return;}ledger.push_back(0x83b0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_70005c83b0\n",stderr);abort();}
void f_70005c83c0(Cpu*c){if(action_backend){action_record(c,0x70005c83c0ull);ST8(c->x[0],1);c->x[0]=0;return;}ledger.push_back(0x83c0ull);fputs("UNEXECUTED_ACTION8_SERVICE f_70005c83c0\n",stderr);abort();}
void f_7000061620(Cpu*c){if(action_backend){action_record(c,0x7000061620ull);c->x[0]=(uintptr_t)(action_environment+0xc0);return;}if(action_backend){action_record(c,0x7000061620ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000061620\n",stderr);abort();}
void f_7000063b70(Cpu*c){if(action_backend){action_record(c,0x7000063b70ull);ST8(c->x[0]+0x31,(uint8_t)c->x[1]);return;}if(action_backend){action_record(c,0x7000063b70ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000063b70\n",stderr);abort();}
void f_700008a870(Cpu*c){if(action_backend){action_record(c,0x700008a870ull);c->x[0]=0;return;}fputs("UNEXECUTED_700008a870\n",stderr);abort();}
void f_700008aa10(Cpu*c){if(action_backend){action_record(c,0x700008aa10ull);c->x[0]=0;return;}fputs("UNEXECUTED_700008aa10\n",stderr);abort();}
void f_7000138860(Cpu*c){if(action_backend){action_record(c,0x7000138860ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000138860\n",stderr);abort();}
void f_70001634a0(Cpu*c){if(action_backend){action_record(c,0x70001634a0ull);c->x[0]=0;return;}fputs("UNEXECUTED_70001634a0\n",stderr);abort();}
void f_7000195d40(Cpu*c){if(action_backend){action_record(c,0x7000195d40ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000195d40\n",stderr);abort();}
void f_7000196690(Cpu*c){if(action_backend){action_record(c,0x7000196690ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000196690\n",stderr);abort();}
void f_7000197350(Cpu*c){if(action_backend){action_record(c,0x7000197350ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000197350\n",stderr);abort();}
void f_7000197660(Cpu*c){if(action_backend){action_record(c,0x7000197660ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000197660\n",stderr);abort();}
void f_7000197d80(Cpu*c){if(action_backend){action_record(c,0x7000197d80ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000197d80\n",stderr);abort();}
void f_70001997a0(Cpu*c){if(action_backend){action_record(c,0x70001997a0ull);c->x[0]=0;return;}fputs("UNEXECUTED_70001997a0\n",stderr);abort();}
void f_70001998f0(Cpu*c){if(action_backend){action_record(c,0x70001998f0ull);c->x[0]=0;return;}fputs("UNEXECUTED_70001998f0\n",stderr);abort();}
void f_700019be70(Cpu *c) {
    FN_ENTER(0x700019be70ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x29 = c->x[29], x30 = c->x[30], sp_ = c->sp;
    (void)(fsub32(&F, (uint32_t)x1, 0x1ull));
    if (fc_sub32(&F, CC_NE)) { goto L_700019be84; }
    { uint64_t ea = x0 + 0xe0ull; uint64_t v = LD64(ea); x0 = (uint64_t)(v); }
    if (x0 == 0) { goto L_700019be84; }
    c->x[0] = x0; return;
L_700019be84:;
    { uint64_t ea = sp_ - 16; ST64(ea, x29); ST64(ea + 8, x30); sp_ = ea; }
    x29 = (uint64_t)(sp_ + 0x0ull);
    x0 = (uint32_t)(0u | 0u);
    x30 = 0x700019be94ull; c->x[0] = x0; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; f_7000154c30(c); x0 = c->x[0]; x1 = c->x[1]; x30 = c->x[30];
    { uint64_t ea = sp_; uint64_t a = LD64(ea), b = LD64(ea + 8); sp_ = ea + 16; x29 = (uint64_t)(a); x30 = (uint64_t)(b); }
    c->x[29] = x29; c->x[30] = x30; c->sp = sp_; return;
    c->x[0] = x0; c->x[29] = x29; c->x[30] = x30; c->sp = sp_; rt_udf(c, 0x700019be9cull);
}
void f_700019cd40(Cpu*c){if(action_backend){action_record(c,0x700019cd40ull);c->x[0]=0;return;}fputs("UNEXECUTED_700019cd40\n",stderr);abort();}
void f_700019cdb0(Cpu*c){if(action_backend){action_record(c,0x700019cdb0ull);c->x[0]=0;return;}fputs("UNEXECUTED_700019cdb0\n",stderr);abort();}
void f_700019ce20(Cpu*c){if(action_backend){action_record(c,0x700019ce20ull);c->x[0]=0;return;}fputs("UNEXECUTED_700019ce20\n",stderr);abort();}
void f_700019d010(Cpu*c){if(action_backend){action_record(c,0x700019d010ull);c->x[0]=0;return;}fputs("UNEXECUTED_700019d010\n",stderr);abort();}
void f_70003058c0(Cpu*c){if(action_backend){action_record(c,0x70003058c0ull);c->x[0]=0;return;}fputs("UNEXECUTED_70003058c0\n",stderr);abort();}
void f_7000306c80(Cpu*c){if(action_backend){action_record(c,0x7000306c80ull);ST32(c->x[0],0);return;}if(action_backend){action_record(c,0x7000306c80ull);c->x[0]=0;return;}fputs("UNEXECUTED_7000306c80\n",stderr);abort();}
