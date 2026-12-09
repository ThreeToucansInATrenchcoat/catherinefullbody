static unsigned edgechecks;
static void call(bool publish=true,uint64_t fpcr=0){if(publish)catherine_timing_publish(bits(dt));Cpu c=cpu();c.fpcr=fpcr;f_candidate(&c);++edgechecks;}
static uint32_t pitch(){return LD32((uintptr_t)boss+0x344);}static uint32_t yaw(){return LD32((uintptr_t)boss+0x3b0);}
static CatherineCameraNeutralEvent* event(unsigned axis){for(auto &x:catherine_camera_neutral_events)if(x.valid&&x.owner==(uintptr_t)boss&&x.axis==axis&&x.generation==catherine_boss_camera_generation())return &x;return 0;}
static void initial(){high=1;native_on=1;legacy=0;layout=2;tick=1;dt=1.f/60;axis_x=axis_y=0;setup(-583.0260620117188f,-1.5606812238693237f);}
int main(){load_constants();
 initial();call();uint32_t p=pitch(),y=yaw();assert(p==0x42354a54u&&y==0x3e1ec8deu);assert(event(0)&&event(0)->reserve>0);double remaining=event(0)->reserve;call(false);assert(pitch()==p&&yaw()==y&&event(0)->reserve==remaining);call();assert(pitch()==p&&yaw()==y&&event(0)->reserve==0);call();assert(value(pitch())<value(p)&&value(yaw())<value(y));
 initial();call();p=pitch();y=yaw();remaining=event(0)->reserve;dt=0;for(unsigned i=0;i<7;++i){call();assert(pitch()==p&&yaw()==y&&event(0)->reserve==remaining);}dt=1.f/60;call();assert(pitch()==p&&yaw()==y&&event(0)->reserve==0);
 initial();call();p=pitch();y=yaw();remaining=event(0)->reserve;for(unsigned i=0;i<7;++i)catherine_timing_publish(bits(dt));call();assert(value(pitch())<value(p)&&value(yaw())<value(y)&&event(0)->reserve==0); // stale reserve discarded; only current interval advances
 initial();call();axis_x=124;axis_y=-125;call(false);assert(!event(0)&&!event(1));axis_x=axis_y=0;call(false);assert(event(0)&&event(1));
 initial();call();p=pitch();y=yaw();dt=1.f/30;call();assert(!event(0)&&!event(1));high=0;setup(value(p),value(y));Cpu c=cpu();f_original(&c);assert(pitch()!=p&&yaw()!=y); // actual30 path remains actualsource
 initial();call();catherine_boss_camera_presentation_invalidate();ST32((uintptr_t)boss+0x344,bits(-583.0260620117188f));ST32((uintptr_t)boss+0x3b0,bits(-1.5606812238693237f));call();assert(pitch()==0x42354a54u&&yaw()==0x3e1ec8deu&&event(0)->reserve>0);
 initial();call();ST64((uintptr_t)boss+0x20,0x12345678);call();assert(event(0)&&event(0)->model==0x12345678&&event(0)->reserve==0);
 initial();call();ST32((uintptr_t)boss+0x19c,3);call();assert(event(0)&&event(0)->phase==3&&event(0)->reserve==0);
 initial();call();call(true,1ull<<24);assert(!event(0)&&!event(1));
 initial();call();clock_override=true;fake_clock=(actual_frame_clock()&0xffffffff00000000ull)|bits(.001f);call(false);clock_override=false;assert(!event(0)&&!event(1));
 initial();call();clock_override=true;fake_clock=(1ull<<32)|bits(dt);call(false);clock_override=false;assert(event(0)&&event(0)->reserve==0);

 // Publisher skips epoch0 on wrap. This is adjacent producer activity, not an omitted-frame gap.
 initial();clock_override=true;fake_clock=(0xffffffffull<<32)|bits(dt);call(false);p=pitch();y=yaw();assert(event(0)->reserve>0);fake_clock=(1ull<<32)|bits(dt);call(false);assert(pitch()==p&&yaw()==y&&event(0)->reserve==0);clock_override=false;
 // A zero-dt producer call after a real gap holds but keeps the pending interruption for the resumed positive interval.
 initial();call();p=pitch();y=yaw();remaining=event(0)->reserve;for(unsigned i=0;i<4;++i)catherine_timing_publish(bits(dt));dt=0;call();assert(pitch()==p&&yaw()==y&&event(0)->reserve==remaining&&event(0)->interrupted);dt=1.f/60;call();assert(value(pitch())<value(p)&&value(yaw())<value(y)&&event(0)->reserve==0);
 // Actual Source first-fold upper bound, including finite underflow, on both channels and dt30-adjacent floats.
 for(unsigned axis:{0u,1u})for(float seed:{-750.f,-583.0260620117188f,-1.5606812238693237f,-.9335728287696838f,-1e-30f}){
  if((axis==0&&fabsf(seed)<2)||(axis==1&&fabsf(seed)>2))continue;uint64_t off=axis?0x3b0:0x344;float a=axis?0:seed,b=axis?seed:0;high=0;dt=1.f/30;axis_x=axis_y=0;setup(a,b);Cpu c=cpu();f_original(&c);uint32_t fold=LD32((uintptr_t)boss+off);
  for(float h:{0.f,1.f/1000,1.f/240,1.f/120,1.f/60,nextafterf(1.f/30,0.f),1.f/30,nextafterf(1.f/30,INFINITY),.04f,.1f}){high=1;dt=h;setup(a,b);call();uint32_t v=LD32((uintptr_t)boss+off);if(h==0)assert(v==bits(seed));else if(h<=1.f/30)assert(v==fold);else assert(value(v)<=value(fold));}
 }
 // Independent actual authored callcounts/finitezero, single channel so another axis cannot mask early completion.
 for(unsigned axis:{0u,1u})for(float seed:{-583.0260620117188f,-1.5606812238693237f,-.9335728287696838f,-1e-30f}){
  if((axis==0&&fabsf(seed)<2)||(axis==1&&fabsf(seed)>2))continue;uint64_t off=axis?0x3b0:0x344;float a=axis?0:seed,b=axis?seed:0;high=0;dt=1.f/30;axis_x=axis_y=0;setup(a,b);unsigned authored=0;uint32_t firstfold=0;
  for(unsigned i=0;i<64;++i){Cpu c=cpu();f_original(&c);uint32_t v=LD32((uintptr_t)boss+off);if(!i)firstfold=v;if(!v){authored=i+1;break;}}assert(authored);
  for(unsigned rate:{30u,60u,120u,240u,1000u}){high=rate>30;native_on=1;legacy=0;dt=1.f/rate;setup(a,b);unsigned ended=0;uint32_t first=0;for(unsigned i=0;i<rate;++i){call();uint32_t v=LD32((uintptr_t)boss+off);if(!i)first=v;if(!v){ended=i+1;break;}}assert(ended&&value(first)<=value(firstfold));double error=ended/(double)rate-authored/30.;printf("event,%u,%u,%08x,%08x,%08x,%u,%u,%.12g,%.12g\n",axis,rate,bits(seed),firstfold,first,authored,ended,ended/(double)rate,error);assert(fabs(error)<=1./30);}
 }
 fprintf(stderr,"PASS event-clock edges=%u sameframe/zero-dt/gap/activeinterrupt/generation/model/phase/FZ/clockmismatch/rewind; firstfoldbounded; sourcefinitezero limits reported without epsilon\n",edgechecks);
}
