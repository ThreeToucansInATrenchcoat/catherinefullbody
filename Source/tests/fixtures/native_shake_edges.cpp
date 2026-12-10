int main(int argc,char**argv){try{
 if(argc!=1)return 2;
 spans={{(uintptr_t)camera,sizeof camera},{(uintptr_t)app,sizeof app},{(uintptr_t)stack_,sizeof stack_},{(uintptr_t)basis,sizeof basis},{(uintptr_t)sdk,sizeof sdk}};
 unsigned exacts=0,lifecycle=0,pauses=0,expires=0;
 for(unsigned rate:{30,60,120,240,1000})for(unsigned mode:{0,1,2,3,4,5,6,7}){
  //30, legacy, disabled, foreigncaller and unsupported FPCR retain exact Source.
  if(rate>30&&mode==0)continue;Snapshot a;
  for(unsigned variant=0;variant<2;++variant){Cpu c=setup(rate,mode==1,mode!=2);if(mode==4)c.fpcr=1ull<<22;if(mode==5)ST64((uintptr_t)camera,0xdead);if(mode==6)ST32((uintptr_t)camera+0x3b8,1);if(mode==7)ST8((uintptr_t)camera+0x634,0);double t=0;
   for(unsigned frame=1;frame<=rate;++frame){t+=1.f/rate;call(&c,variant,t,1.f/rate,frame,mode==3?0x1234:0x70001971ccull);}
   auto b=shot(c);if(!variant)a=b;else{exact(a,b);++exacts;}
  }
 }
 for(unsigned rate:{60,120,240,1000}){
  Cpu c=setup(rate);ST32((uintptr_t)camera+0x640,bits(.5f));double t=0;unsigned epoch=0;for(unsigned n=0;n<rate/2;++n){t+=1.f/rate;call(&c,true,t,1.f/rate,++epoch);}
  NativeShakeFlow motion=native_shake_owners[0].motion;unsigned char offset[12];memcpy(offset,sdk+0xa0,12);unsigned before_rng=rng_calls;
  for(unsigned n=0;n<100;++n){call(&c,true,t,0,++epoch);if(memcmp(&motion,&native_shake_owners[0].motion,sizeof motion)||memcmp(offset,sdk+0xa0,12)||rng_calls!=before_rng)throw std::runtime_error("paused native motion changed");}
  ++pauses;t+=1.f/rate;call(&c,true,t,1.f/rate,++epoch);
  if(LD8((uintptr_t)camera+0x634)||native_shake_owners[0].valid||LD32((uintptr_t)sdk+0xa0)||LD32((uintptr_t)sdk+0xa4)||LD32((uintptr_t)sdk+0xa8))throw std::runtime_error("expiry retained visual area");++expires;
 }
 using Fn=void(*)(Cpu*);Fn oldfn[]={f_old_700007d620,f_old_700007d790,f_old_700007d7b0,f_old_700007d7f0,f_old_700007d830,f_old_700007e450};Fn newfn[]={f_new_700007d620,f_new_700007d790,f_new_700007d7b0,f_new_700007d7f0,f_new_700007d830,f_new_700007e450};
 for(unsigned which=0;which<6;++which){Snapshot a;
  for(unsigned variant=0;variant<2;++variant){Cpu c=setup(60);native_shake_owners[0].valid=1;native_shake_owners[0].owner=(uintptr_t)camera;native_shake_owners[0].motion.valid=1;native_shake_owners[0].motion.count=1;c.x[0]=(uintptr_t)camera;c.x[1]=10;c.v[0]=bits(.5f);c.v[1]=bits(.1f);c.v[2]=bits(.1f);ST32((uintptr_t)app+0x6c,bits(2));(variant?newfn[which]:oldfn[which])(&c);auto b=shot(c);if(!variant)a=b;else{exact(a,b);if(native_shake_owners[0].valid)throw std::runtime_error("lifecycle retained owner");++lifecycle;}}
 }
 printf("PASS exact_fallback=%u paused=%u expiry=%u lifecycle=%u\n",exacts,pauses,expires,lifecycle);return 0;
 }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 1;}}
