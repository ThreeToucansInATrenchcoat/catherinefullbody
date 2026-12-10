struct Snapshot{Cpu cpu;std::vector<unsigned char> memory;std::vector<uint64_t> ledger;unsigned rng;};
static Cpu setup(unsigned rate,unsigned oldmode=0,unsigned native=1){
 for(auto s:spans)memset((void*)(uintptr_t)s.base,0,s.size);memset(globals,0,sizeof globals);memset(native_shake_owners,0,sizeof native_shake_owners);trace.clear();rng_calls=0;native_setting=native;high=0;actual_timing_publish(bits(0));high=rate>30;legacy=oldmode;tick=0;clock_dt=1.f/rate;
 ST64(0x7000cc9090ull,1);ST64(0x7000cc9080ull,2);ST64((uintptr_t)camera,LD64(0x7000cc9d48ull)+16);ST64((uintptr_t)camera+0x118,(uintptr_t)sdk);ST64((uintptr_t)camera+0x198,(uintptr_t)basis);ST64((uintptr_t)camera+0x290,(uintptr_t)sdk);for(unsigned i=0;i<3;++i)ST32((uintptr_t)basis+0x20+i*16+i*4,bits(1));ST32((uintptr_t)camera+0x3ac,bits(1));ST32((uintptr_t)camera+0x2d8,bits(1));ST32((uintptr_t)camera+0x2f4,bits(1));
 ST8((uintptr_t)camera+0x634,1);ST32((uintptr_t)camera+0x640,bits(10));ST16((uintptr_t)camera+0x644,10);ST32((uintptr_t)app+0x64,bits(1.f/30));
 Cpu c{};c.sp=(uintptr_t)stack_+sizeof stack_;return c;
}
static void call(Cpu*c,bool candidate,double time,float dt,unsigned epoch,uint64_t caller=0x70001971ccull){
 clock_dt=dt;actual_timing_publish(bits(dt));tick=actual_timing_tick();frame_clock=(uint64_t)epoch<<32|bits(dt);
 c->sp=(uintptr_t)stack_+sizeof stack_;c->x[0]=(uintptr_t)camera;c->x[1]=1;c->x[2]=1;c->x[3]=0;c->x[30]=caller;c->v[0]=bits((float)time);
 if(candidate)f_shake_native(c);else f_shake(c);
}
static Snapshot shot(const Cpu&c){Snapshot s{};s.cpu=c;s.ledger=trace;s.rng=rng_calls;for(auto r:spans){auto*p=(unsigned char*)(uintptr_t)r.base;s.memory.insert(s.memory.end(),p,p+r.size);}s.memory.insert(s.memory.end(),globals,globals+sizeof globals);return s;}
static void exact(const Snapshot&a,const Snapshot&b){if(memcmp(&a.cpu,&b.cpu,sizeof(Cpu))||a.memory!=b.memory||a.ledger!=b.ledger||a.rng!=b.rng)throw std::runtime_error("fallback changed Source snapshot");}
