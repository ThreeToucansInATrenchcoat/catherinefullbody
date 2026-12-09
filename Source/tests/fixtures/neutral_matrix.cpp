struct Shot{Cpu c;unsigned char b[sizeof boss],co[sizeof component],st[sizeof stack_mem];std::vector<uint64_t> calls;};
static Shot shot(bool candidate,uint32_t p,uint32_t y,uint64_t fpcr,unsigned flags,unsigned vtgood){
 setup(value(p),value(y));if(!vtgood)ST64((uintptr_t)boss,0x7000ac0000ull);ST32((uintptr_t)boss+0x10,flags);catherine_timing_publish(bits(dt));Cpu c=cpu();c.fpcr=fpcr;
 if(candidate)f_candidate(&c);else f_original(&c);
 Shot r{};r.c=c;memcpy(r.b,boss,sizeof boss);memcpy(r.co,component,sizeof component);memcpy(r.st,stack_mem,sizeof stack_mem);r.calls=ledger;return r;
}
static unsigned cases,exact,active_exact,unknown_exact,ledger_exact,paused,curves,finite_native_rejected;
static void compare(uint32_t p,uint32_t y,uint64_t fpcr,unsigned flags,unsigned good){
 Shot a=shot(false,p,y,fpcr,flags,good),b=shot(true,p,y,fpcr,flags,good);++cases;
 assert(a.calls==b.calls);++ledger_exact;
 bool native=catherine_native_camera_active()&&!(flags&32u)&&good;
 bool domainp=std::isfinite(value(p))&&fabs(value(p))<7500,domainy=std::isfinite(value(y))&&fabs(value(y))<15.7079;bool domain=domainp||domainy;
 bool must_exact=!native||fpcr||dt==0||dt==1.f/30||!domain||(axis_x&&axis_y);
 if(must_exact){
  if(memcmp(&a.c,&b.c,sizeof(Cpu))||memcmp(a.b,b.b,sizeof boss)||memcmp(a.co,b.co,sizeof component)||memcmp(a.st,b.st,sizeof stack_mem)){
   fprintf(stderr,"EXACT FAIL case%u p%08x y%08x fpcr%llx h%u n%u l%u dt%.9g axes%d/%d flags%x good%u\n",cases,p,y,(unsigned long long)fpcr,high,native_on,legacy,dt,axis_x,axis_y,flags,good);abort();
  }++exact;if(axis_x&&axis_y)++active_exact;if(!native||fpcr||!domain)++unknown_exact;
 }
 // Source lifecycle fields, service invocation order, SP and callee-preserved integer registers are unchanged even when presentation evolves.
 assert(!memcmp(a.b,b.b,0x340));assert(a.c.sp==b.c.sp);for(unsigned i=19;i<=29;++i)assert(a.c.x[i]==b.c.x[i]);
 if(axis_x||!domainy)assert(!memcmp(a.b+0x3b0,b.b+0x3b0,4));if(axis_y||!domainp)assert(!memcmp(a.b+0x344,b.b+0x344,4));
}
static void trajectory(unsigned rate,float p,float y,unsigned schedule){
 high=rate>30;native_on=1;legacy=0;tick=1;axis_x=axis_y=0;setup(p,y);double elapsed=0;unsigned firstzero=0;const double expected=.2;
 for(unsigned frame=0;frame<rate;frame++){
  const float uneven[]={.003f,.007f,.013f,.019f};dt=schedule?uneven[frame%4]:1.f/rate;elapsed+=dt;catherine_timing_publish(bits(dt));Cpu c=cpu();f_candidate(&c);
  assert(LD32((uintptr_t)boss+0x10)==0x150);assert(LD32((uintptr_t)boss+0x1a4)==10);
  if(!LD32((uintptr_t)boss+0x344)&&!LD32((uintptr_t)boss+0x3b0)){firstzero=frame+1;break;}
  // Positive-dt pause resumes from this current scalar; no time is caught up.
  if(frame==2&&rate>30){uint32_t a=LD32((uintptr_t)boss+0x344),b=LD32((uintptr_t)boss+0x3b0);float saved=dt;dt=0;for(unsigned j=0;j<7;++j){catherine_timing_publish(bits(dt));Cpu c=cpu();f_candidate(&c);assert(LD32((uintptr_t)boss+0x344)==a&&LD32((uintptr_t)boss+0x3b0)==b);++paused;}dt=saved;}
 }
 assert(firstzero);double error=elapsed-expected;/* Endpoint limits are reported, not hidden by an authored-tick assertion. */if(fabs(error)>(double)dt)++finite_native_rejected;
 printf("curve,%u,%u,%08x,%08x,%u,%.12g,%.12g,%s\n",rate,schedule,bits(p),bits(y),firstzero,elapsed,error,fabs(error)<=(double)dt?"within-ACTUAL-native-interval":"AUTHOR-TICK-ONLY");++curves;
}
int main(){load_constants();
 const uint32_t ps[]={0,0x80000000u,1,0x80000001u,0x007fffffu,0x00800000u,0x3a83126fu,0xba83126fu,0x3f800000u,0xbf800000u,0x4411c1abu,0xc43b8000u,0x44228000u,0x461c4000u,0x7f800000u,0xff800000u,0x7fc01234u,0x7f801234u};
 const uint64_t modes[]={0,1ull<<22,2ull<<22,3ull<<22,1ull<<24,1ull<<25,(1ull<<24)|(1ull<<25)};
 const float deltas[]={0.f,-0.f,-.01f,NAN,.101f,1.f/30,1.f/60,1.f/240,.001f};
 for(auto p:ps)for(auto fpcr:modes)for(float delta:deltas)for(unsigned variant=0;variant<8;++variant)for(unsigned axes=0;axes<3;++axes){
  high=variant!=0;native_on=variant!=1;legacy=variant==2;layout=2;tick=variant!=3;dt=delta;axis_x=axes==0?0:124;axis_y=axes==0?0:(axes==1?-125:0);unsigned flags=variant==4?0x170:0x150;unsigned good=variant!=5;
  uint32_t y=std::isfinite(value(p))&&fabs(value(p))>2?bits(value(p)/750):p;compare(p,y,fpcr,flags,good);
 }
 for(unsigned rate:{30u,60u,120u,240u,1000u})for(unsigned schedule:{0u,1u})for(unsigned sign:{0u,1u})if(rate>30||!schedule)trajectory(rate,583.0260620117188f,sign?-1.5606812238693237f:.9335728287696838f,schedule);
 // An ordinary active-input interruption updates the current source scalar; neutral resumes without an owner pose/history cache.
 high=1;native_on=1;legacy=0;dt=1.f/60;setup(583,-1);axis_x=axis_y=0;for(unsigned i=0;i<4;++i){catherine_timing_publish(bits(dt));Cpu c=cpu();f_candidate(&c);}axis_x=124;axis_y=-125;for(unsigned i=0;i<3;++i){catherine_timing_publish(bits(dt));Cpu c=cpu();f_candidate(&c);}axis_x=axis_y=0;for(unsigned i=0;i<30;++i){catherine_timing_publish(bits(dt));Cpu c=cpu();f_candidate(&c);}assert(!LD32((uintptr_t)boss+0x344)&&!LD32((uintptr_t)boss+0x3b0));
 high=1;native_on=1;legacy=0;dt=1.f/60;axis_x=axis_y=0;setup(583.0260620117188f,-1.5606812238693237f);unsigned old_zero=0;for(unsigned i=0;i<240;++i){Cpu c=cpu();f_original(&c);if(!LD32((uintptr_t)boss+0x344)&&!LD32((uintptr_t)boss+0x3b0)){old_zero=i+1;break;}}assert(old_zero>14);fprintf(stderr,"OLD_GENERIC_NEGATIVE zero_calls=%u seconds=%.9g (fails authored .2s+one-native-interval)\n",old_zero,old_zero/60.);
 fprintf(stderr,"PASS actual-callback cases=%u full-CPU-memory-exact=%u active-exact=%u unknown/fallback-exact=%u call-ledger=%u pause-steps=%u trajectories=%u finite-zero-native-interval-rejections=%u\n",cases,exact,active_exact,unknown_exact,ledger_exact,paused,curves,finite_native_rejected);
}
