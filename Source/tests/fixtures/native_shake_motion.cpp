int main(int argc,char**argv){try{
 if(argc!=1)return 2;
 spans={{(uintptr_t)camera,sizeof camera},{(uintptr_t)app,sizeof app},{(uintptr_t)stack_,sizeof stack_},{(uintptr_t)basis,sizeof basis},{(uintptr_t)sdk,sizeof sdk}};
 std::vector<std::pair<uint32_t,uint32_t>> reference;unsigned reference_rng=0;
 for(unsigned rate:{30,60,120,240,1000}){
  memset(camera,0,sizeof camera);memset(app,0,sizeof app);memset(stack_,0,sizeof stack_);memset(sdk,0,sizeof sdk);memset(basis,0,sizeof basis);memset(globals,0,sizeof globals);memset(native_shake_owners,0,sizeof native_shake_owners);high=0;actual_timing_publish(bits(0));high=rate>30;legacy=0;tick=0;rng_calls=0;
  ST64(0x7000cc9090ull,1);ST64(0x7000cc9080ull,2);ST64((uintptr_t)camera+0x118,(uintptr_t)sdk);ST64((uintptr_t)camera+0x198,(uintptr_t)basis);ST64((uintptr_t)camera+0x290,(uintptr_t)sdk);for(unsigned i=0;i<3;++i)ST32((uintptr_t)basis+0x20+i*16+i*4,bits(1));ST32((uintptr_t)camera+0x3ac,bits(1));ST32((uintptr_t)camera+0x2d8,bits(1));ST32((uintptr_t)camera+0x2f4,bits(1));
  ST8((uintptr_t)camera+0x634,1);ST32((uintptr_t)camera+0x640,bits(10));ST16((uintptr_t)camera+0x644,10);ST32((uintptr_t)app+0x64,bits(1.f/30));
  NativeShakeFlow&native_flow=native_shake_owners[0].motion;ST64((uintptr_t)camera,LD64(0x7000cc9d48ull)+16);
  Cpu c{};double time=0,max_queued=0;unsigned events=0,fresh=0;uint32_t prev[3]={};
  for(unsigned frame=0;frame<rate*4;++frame){
   native_dt=1.f/rate;double old=time;time+=native_dt;clock_dt=native_dt;actual_timing_publish(bits(clock_dt));frame_clock=actual_frame_clock();tick=actual_timing_tick();
   c.sp=(uintptr_t)stack_+sizeof stack_;c.x[0]=(uintptr_t)camera;c.x[2]=1;c.x[1]=1;c.x[3]=0;c.x[30]=0x70001971ccull;c.v[0]=bits((float)time);f_shake_native(&c);
   if(c.sp!=(uintptr_t)stack_+sizeof stack_)throw std::runtime_error("stack");
   double queued=0;for(unsigned k=0;k<native_flow.count;++k)queued+=native_flow.queue[k].remaining;max_queued=fmax(max_queued,queued);
   for(unsigned a=0;a<3;++a)if(!std::isfinite(val(LD32((uintptr_t)camera+0x130+a*4))))throw std::runtime_error("nonfinite");
   fresh+=memcmp(prev,camera+0x130,12)!=0;memcpy(prev,camera+0x130,12);if(memcmp(camera+0x130,sdk+0xa0,12))throw std::runtime_error("SDK/cache mismatch");
   if(tick){if(rate>30&&!events&&(LD32((uintptr_t)sdk+0xa0)||LD32((uintptr_t)sdk+0xa4)))throw std::runtime_error("new impulse backcredited");auto xy=std::make_pair(LD32((uintptr_t)camera+0x650),LD32((uintptr_t)camera+0x654));if(rate==30)reference.push_back(xy);else if(events>=reference.size()||reference[events]!=xy)throw std::runtime_error("authored noise mismatch");++events;}
  }
  double drain_start=time;
  if(rate>30){tick=0;for(unsigned n=0;n<rate/20+1&&native_flow.count;++n){time+=native_dt;clock_dt=native_dt;frame_clock=((frame_clock>>32)+1)<<32|bits(native_dt);c.sp=(uintptr_t)stack_+sizeof stack_;c.x[0]=(uintptr_t)camera;c.x[2]=1;c.x[1]=1;c.x[3]=0;c.x[30]=0x70001971ccull;c.v[0]=bits((float)time);f_shake_native(&c);}if(native_flow.count)throw std::runtime_error("undrained native queue");for(unsigned a=0;a<2;++a){if(bits((float)native_flow.current[a])!=LD32((uintptr_t)camera+0x650+a*4))throw std::runtime_error("native endpoint mismatch");if(LD32((uintptr_t)sdk+0xa0+a*4)!=LD32((uintptr_t)camera+0x650+a*4))throw std::runtime_error("native strength mismatch at actual SDK sink");}if(rng_calls!=reference_rng)throw std::runtime_error("RNG call count mismatch");}
  else reference_rng=rng_calls;
  printf("rate=%u events=%u fresh=%u rng=%u max_queued_s=%.9g drain_s=%.9g logical=%.9g,%.9g native=%.9g,%.9g\n",rate,events,fresh,rng_calls,max_queued,time-drain_start,val(LD32((uintptr_t)camera+0x650)),val(LD32((uintptr_t)camera+0x654)),native_flow.current[0],native_flow.current[1]);
 }
 return 0;
 }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 1;}}
