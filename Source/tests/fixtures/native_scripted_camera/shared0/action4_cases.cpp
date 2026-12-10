static void action4_setup(unsigned kind,unsigned rate){common_setup(kind==8?0:2,rate,false);canonical_filter=false;action_finished=0;ST32((uintptr_t)boss+0x19c,4);ST32((uintptr_t)boss+0x190,1);for(unsigned off:{0x4b0u,0x4c0u,0x4d0u,0x4e0u,0x4f0u}){ST64((uintptr_t)boss+off,0x7000931b38ull);ST32((uintptr_t)boss+off+8,0);}ST64(0x7000cc9650ull,2);ST64(0x7000ccac88ull,2);}

static void a4_input_pose(float p){input_pose(p);ST32((uintptr_t)boss+0xf4,(uint32_t)(p*2.f));}
static unsigned a4_entries,a4_parity,a4_authors,a4_fresh,a4_paused;
static void a4_leaf(unsigned kind,unsigned mode){Cpu c=cpu();c.x[1]=mode;(kind==8?f_7000189880:f_700018c190)(&c);}
static void a4_establish(unsigned kind,unsigned rate,unsigned branch,bool original=false){
 action4_setup(kind,rate);canonical_filter=original;a4_leaf(kind,0);
 bool ready=false;for(unsigned i=0;i<2*rate+4;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();a4_leaf(kind,2);if(LD32((uintptr_t)boss+0x1a8)==1&&(LD32((uintptr_t)boss+0x10)&32)){ready=true;break;}}assert(ready);
 if(branch==13){action_finished=1;a4_leaf(kind,2);a4_leaf(kind,2);action_finished=0;assert(LD32((uintptr_t)boss+0x1a8)==13);}
 ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)|2u);
 // Start the controlled consumer schedule at a clock/lifetime boundary, with all Source-produced current parameters intact.
 high=0;catherine_timing_publish(0);high=rate>30;catherine_scripted_boss_camera_reset((uintptr_t)boss);++a4_entries;
}
static FourShot a4_full(unsigned kind,unsigned branch,bool original){a4_establish(kind,30,branch,original);Cpu c{};for(unsigned n=0;n<8;n++){a4_input_pose(float(n));catherine_timing_publish(bits(dt));tick=actual_timing_tick();a4_leaf(kind,2);c=cpu();f_7000196850(&c);}return{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};}
static void a4_cases(){
 for(unsigned kind:{8u,9u})for(unsigned branch:{1u,13u}){
  auto a=a4_full(kind,branch,true),b=a4_full(kind,branch,false);
  assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++a4_parity;
  a4_establish(kind,30,branch,true);std::vector<Author> ref;for(unsigned n=1;n<=12;n++){a4_input_pose(float(n));catherine_timing_publish(bits(dt));tick=actual_timing_tick();a4_leaf(kind,2);Cpu c=cpu();f_7000196850(&c);ref.push_back(author());}
  for(unsigned rate:{60u,120u,240u,0u}){
   a4_establish(kind,rate?rate:60,branch);unsigned n=0,frame=0;Author old=author();uint32_t prior[16];memcpy(prior,sdk_view+0x20,64);
   while(n<12){const float jitter[]={.003f,.007f,.013f,.019f};dt=rate?1.f/rate:jitter[frame%4];catherine_timing_publish(bits(dt));tick=actual_timing_tick();if(tick)++n;a4_input_pose(float(n)+(tick?0.f:catherine_timing_progress()));a4_leaf(kind,2);Cpu c=cpu();f_7000196850(&c);auto now=author();assert(last_admitted);if(tick){if(memcmp(&now,&ref[n-1],sizeof now)){fprintf(stderr,"A4 author kind%u branch%u rate%u n%u\n",kind,branch,rate,n);abort();}++a4_authors;}else{assert(!memcmp(&now,&old,sizeof now));if(n&&catherine_timing_progress()>0&&last_decision.fraction&&memcmp(prior,sdk_view+0x20,64))++a4_fresh;}memcpy(prior,sdk_view+0x20,64);old=now;
    if(frame++==9){for(unsigned k=0;k<3;k++){dt=0;catherine_timing_publish(0);tick=actual_timing_tick();c=cpu();f_7000196850(&c);auto paused=author();assert(!memcmp(&paused,&old,sizeof old)&&!memcmp(prior,sdk_view+0x20,64));++a4_paused;}}
   }
  }
 }
 assert(a4_fresh>30);printf("ACTION4 entries%u fullSource30%u author%u fresh%u dt0%u PASS\n",a4_entries,a4_parity,a4_authors,a4_fresh,a4_paused);
}
static unsigned a4_edges;
static void a4_edge_cases(){
 for(unsigned kind:{8u,9u}){
  a4_establish(kind,60,1);for(unsigned i=0;i<6;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();a4_input_pose(float(i));a4_leaf(kind,2);Cpu c=cpu();f_7000196850(&c);assert(last_admitted);}
  action_finished=1;a4_leaf(kind,2);a4_leaf(kind,2);action_finished=0;assert(LD32((uintptr_t)boss+0x1a8)==13);Cpu c=cpu();f_7000196850(&c);assert(last_admitted&&last_decision.fraction==0);++a4_edges;
  if(kind==8){a4_establish(kind,60,1);for(unsigned i=0;i<5;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();a4_input_pose(2);Cpu c=cpu();f_7000196850(&c);assert(last_admitted);}assert(catherine_timing_progress()>0);a4_leaf(kind,0);a4_leaf(kind,2);c=cpu();f_7000196850(&c);assert(last_admitted&&last_decision.fraction==0);++a4_edges;}
  for(unsigned variant=0;variant<6;variant++){
   a4_establish(kind,60,13);catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();f_7000196850(&c);assert(last_admitted);
   if(variant==0)ST32((uintptr_t)boss+(kind==8?0x540:0x510),kind==8?5:6);
   if(variant==1)ST32((uintptr_t)boss+0x1a8,1); // mismatched first-bank/second-phase
   if(variant==2)ST32((uintptr_t)boss+0x1a8,5);
   if(variant==3)ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)&~32u);
   if(variant==4)ST32((uintptr_t)boss+0x19c,6);
   if(variant==5)ST64((uintptr_t)boss+0x20,0);
   c=cpu();f_7000196850(&c);if(variant<2){uint32_t branch=variant==0?13u:1u,floor=kind==8?5u:6u;assert(last_admitted&&last_decision.target==(0xc000000000000000ull|((uint64_t)kind<<48)|(9ull<<32)|((uint64_t)floor<<24)|(4ull<<8)|branch)&&!last_decision.fraction);}else assert(!last_admitted);++a4_edges;
  }
 }
 printf("ACTION4 transition/fallback edges%u PASS\n",a4_edges);
}
static void a4_late_entries(){
 FILE*out=fopen("late-entry.csv","wb");assert(out);fprintf(out,"kind,rate,offset,episode,frame,tick,phase,branch,global_p,local_p,logical\n");unsigned late_first=0,late_second=0,episodes=0;
 for(unsigned kind:{8u,9u})for(unsigned rate:{60u,120u,240u})for(unsigned offset=0;offset<rate/30;offset++){
  action4_setup(kind,rate);for(unsigned i=0;i<offset;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();}a4_leaf(kind,0);bool first=false,second=false;unsigned accepted=0;
  for(unsigned frame=0;frame<2*rate+40;frame++){
   catherine_timing_publish(bits(dt));tick=actual_timing_tick();a4_input_pose(float(frame%7));a4_leaf(kind,2);Cpu c=cpu();f_7000196850(&c);if(!last_admitted)continue;
   unsigned branch=LD32((uintptr_t)boss+0x1a8),phase=LD32((uintptr_t)boss+(kind==8?0x540:0x510));
   fprintf(out,"%u,%u,%u,%u,%llu,%u,%u,%u,%08x,%08x,%u\n",kind,rate,offset,branch==1?1:2,(unsigned long long)(catherine_announcement_frame_clock()>>32),tick,phase,branch,bits(catherine_timing_progress()),last_decision.fraction,last_decision.logical_update);
   if(!first){assert(branch==1&&last_decision.fraction==0);first=true;if(!tick)++late_first;}
   if(branch==1&&++accepted==5)action_finished=1;
   if(branch==13&&!second){assert(last_decision.fraction==0);second=true;action_finished=0;if(!tick)++late_second;}
   if(second&&branch==13&&++accepted>12){++episodes;break;}
  }
  assert(first&&second);
 }
 fclose(out);assert(episodes==28&&late_first&&late_second);printf("ACTION4 late episodes%u first-held%u transition-held%u actualSource/clock p0 PASS\n",episodes,late_first,late_second);
}
struct DefaultProfile{uint64_t vt;unsigned kind,night,floor,last;void(*producer)(Cpu*);};
static const DefaultProfile default_profiles[]={{0x7000ac2220ull,3,4,2,9,f_700016f890},{0x7000ac23d8ull,1,2,3,8,f_70001725d0},{0x7000ac2588ull,2,3,3,9,f_7000175670},{0x7000ac2738ull,4,6,4,9,f_700017a560},{0x7000ac28e8ull,5,5,3,9,f_700017df00},{0x7000ac2a98ull,6,8,1,9,f_70001816c0},{0x7000ac2c48ull,7,7,5,5,f_7000184fe0},{0x7000ac2e20ull,8,9,5,5,f_7000188c20},{0x7000ac2fd0ull,9,9,6,5,f_700018b920},{0x7000ac34e0ull,13,10,4,8,f_7000190dc0}};
static unsigned default_events;static uint64_t default_task;
static void default_setup(const DefaultProfile&p,unsigned rate){
 common_setup(0,rate,false);default_task=(uintptr_t)stage;ST64(0x7000ccb640ull,(uintptr_t)&default_task);ST32((uintptr_t)stage+8,0);active_profile=0;ST64((uintptr_t)boss,p.vt);ST32((uintptr_t)boss+0x148,p.kind);ST32((uintptr_t)boss+0x19c,2);ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)stage+0x18,p.night);ST32((uintptr_t)stage+0x1c,p.floor);ST32((uintptr_t)boss+0x10,0x152);ST32((uintptr_t)boss+0x14c,0);static const unsigned modes[]={0,1,2,3,5,4,7,6,8,8,1,0,0,9};ST32((uintptr_t)boss+0x1a4,modes[p.kind]);ST32((uintptr_t)boss+0x1a8,0);ST32((uintptr_t)boss+0x320,bits(1));
 for(unsigned off=0;off<0x200;off+=8)ST64(p.vt+off,0x7000000400ull);
 for(unsigned i=1;i<32;i++)common_strategy[i]=0x7000000400ull;
 for(unsigned i=0x80/8;i<64;i++)common_actor_vt[i]=0x7000000400ull;
 memset(action_static,0xff,sizeof action_static); // controlled READY configs with bounded finite profile words supplied below
 for(unsigned off=0;off<sizeof action_static;off+=4)ST32(0x7003184000ull+off,bits(1.f));
 for(unsigned off=0;off<sizeof action_static;off+=8)ST8(0x7003184000ull+off,1);
 ST32((uintptr_t)boss+0x130,bits(1));ST32((uintptr_t)boss+0x134,bits(1));ST32((uintptr_t)boss+0x13c,bits(1));
}
static void default_producer_smoke(){
 unsigned noevents=0,original30=0;
 for(const auto&p:default_profiles){
  for(unsigned control=0;control<4;control++){
   default_setup(p,60);unsigned req=control==1?0:0x80;
   static const unsigned latch[]={0,0x200,0x400,0x200,0x1000,0x800,0x1000,0x100,0x800,0x2000,0,0,0,0x800};
   if(control==2)req|=latch[p.kind];if(control==3)ST32((uintptr_t)actor+0x18c,0x80000000u);
   ST32((uintptr_t)boss+0x14c,req);Cpu c=cpu();p.producer(&c);
   if(control){assert(!(LD32((uintptr_t)boss+0x10)&32));++noevents;}else{assert(LD32((uintptr_t)boss+0x10)&32);assert(LD32((uintptr_t)boss+0x1a8)==0);assert(LD32((uintptr_t)boss+0x320)==bits(1));++default_events;}
  }
  auto run=[&](bool native){default_setup(p,30);ST32((uintptr_t)boss+0x14c,0x80);Cpu c=cpu();p.producer(&c);c=cpu();(native?f_candidate:f_original)(&c);return FourShot{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};};
  auto a=run(false),b=run(true);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++original30;
 }
 const auto&p=default_profiles[5];default_setup(p,60);ST32((uintptr_t)boss+0x14c,0x100);Cpu c=cpu();p.producer(&c);assert(LD32((uintptr_t)boss+0x10)&32);++default_events;
 printf("DEFAULT actual events%u noevent/latch/actorrefusals%u fullCpu/stack/memory/calls/MXCSR30=%u PASS (controlled profile/leaf services)\n",default_events,noevents,original30);
}

static void default_episode(const DefaultProfile&p,unsigned rate){default_setup(p,rate);ST32((uintptr_t)boss+0x14c,0x80);Cpu c=cpu();p.producer(&c);}
static unsigned default_author,default_held,default_fresh;
static void default_schedules(){
 for(const auto&p:default_profiles){
  default_episode(p,30);std::vector<Author> ref;
  for(unsigned n=0;n<24;n++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_original(&c);ref.push_back(author());c=cpu();p.producer(&c);}
  for(unsigned rate:{30u,60u,120u,240u,0u}){
   default_episode(p,rate?rate:60);unsigned n=0,frames=0;Author old=author();uint32_t matrix[16];memcpy(matrix,sdk_view+0x20,64);
   while(n<24){const float uneven[]={.003f,.007f,.013f,.019f};dt=rate?1.f/rate:uneven[frames%4];ST32((uintptr_t)app+0x68,bits(dt));ST32((uintptr_t)app+0x70,bits(dt));catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);Author now=author();
    if(tick){if(memcmp(&now,&ref[n],sizeof now)){fprintf(stderr,"DEFAULT author mismatch kind%u rate%u step%u\n",p.kind,rate,n);abort();}++n;++default_author;}
    else {assert(last_admitted);assert(!memcmp(&old,&now,sizeof now));++default_held;if(memcmp(matrix,sdk_view+0x20,64))++default_fresh;}
    memcpy(matrix,sdk_view+0x20,64);old=now;c=cpu();p.producer(&c);++frames;assert(frames<1000);
   }
  }
 }
 printf("DEFAULT actualSource filter+latched producer schedules authored%u held%u fresh%u PASS\n",default_author,default_held,default_fresh);
}

static void default_class13_gap(){
 const auto&p=default_profiles[9];default_setup(p,60);ST32((uintptr_t)boss+0x19c,8);ST32((uintptr_t)boss+0x6b0,5);ST64((uintptr_t)boss+0x6b8,0x12345678ull);ST8(0x7003185000ull+0xc80,1);action_finished=0;
 Cpu c=cpu();c.x[1]=2;f_action8_candidate(&c);assert(LD32((uintptr_t)boss+0x6b0)==5);
 ST32((uintptr_t)boss+0x14c,0x80);c=cpu();p.producer(&c);assert(LD32((uintptr_t)boss+0x10)&32);
 c=cpu();c.x[1]=2;f_action8_candidate(&c);assert(LD32((uintptr_t)boss+0x6b0)==5&&(LD32((uintptr_t)boss+0x10)&32));
 last_admitted=0;c=cpu();f_candidate(&c);assert(last_admitted);
 
 action_finished=1;c=cpu();c.x[1]=2;f_action8_candidate(&c);assert(LD32((uintptr_t)boss+0x1a0)==2&&(LD32((uintptr_t)boss+0x10)&8));
 
 ST64(p.vt+0x128,0x7000191180ull);use_common_reset=true;c=cpu();f_7000196010(&c);assert(LD32((uintptr_t)boss+0x19c)==2&&LD32((uintptr_t)boss+0x190)==0);
 
 c=cpu();f_7000196010(&c);assert(LD32((uintptr_t)boss+0x19c)==2&&LD32((uintptr_t)boss+0x190)==1&&last_admitted&&!last_decision.fraction);
 puts("DEFAULT Class13 phase5 separate admission +actual clipend queues idle2 +actual196010 retirement/mode0 rearm PASS");
}

static unsigned default_lifecycle,default_parameter,default_pause;
static void default_edges(){
 for(const auto&p:default_profiles){
  default_episode(p,120);for(unsigned i=0;i<8;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);assert(last_admitted);}
  for(unsigned k=0;k<3;k++){ST32((uintptr_t)boss+0x310,bits(300.f+150.f*k));catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);assert(last_admitted);if(!tick){assert(last_decision.fraction);++default_parameter;}}
  Author held=author();uint32_t matrix[16];memcpy(matrix,sdk_view+0x20,64);
  for(unsigned k=0;k<3;k++){dt=0;ST32((uintptr_t)app+0x68,0);ST32((uintptr_t)app+0x70,0);catherine_timing_publish(0);tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);auto paused=author();assert(last_admitted&&!memcmp(&held,&paused,sizeof held)&&!memcmp(matrix,sdk_view+0x20,64));++default_pause;}
  dt=1.f/120;ST32((uintptr_t)app+0x68,bits(dt));ST32((uintptr_t)app+0x70,bits(dt));
  catherine_scripted_boss_camera_reset((uintptr_t)boss);catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);assert(last_admitted&&!last_decision.fraction);++default_lifecycle;
  ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)&~32u);catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();f_candidate(&c);assert(!last_admitted);ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)|32u);catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();f_candidate(&c);assert(last_admitted&&!last_decision.fraction);++default_lifecycle;
 }
 printf("DEFAULT current-input/no-rearm%u pause%u reset/flagclear lifecycle%u PASS\n",default_parameter,default_pause,default_lifecycle);
}

static unsigned default_guard_count;
static void default_guards(){
 for(const auto&p:default_profiles)for(unsigned control=0;control<7;control++){
  auto run=[&](bool candidate){default_episode(p,60);
   if(control==0)ST32((uintptr_t)boss+0x148,99);
   if(control==1)ST32((uintptr_t)stage+0x18,300);
   if(control==2)ST32((uintptr_t)stage+0x1c,99);
   if(control==3)ST32((uintptr_t)boss+0x19c,1);
   if(control==4)ST32((uintptr_t)boss+0x19c,p.last+1);
   if(control==5)ST32((uintptr_t)boss+0x1a8,2);
   if(control==6)native_on=0;
   last_admitted=0;Cpu c=cpu();(candidate?f_candidate:f_original)(&c);assert(!last_admitted);return FourShot{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};};
  auto a=run(false),b=run(true);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);++default_guard_count;
 }
 printf("DEFAULT finite kind/night/floor/action/branch/nativeoff fullSource fallback%u PASS\n",default_guard_count);
}

static unsigned default_mode0_composition;
static void default_common_resets(){
 for(const auto&p:default_profiles){
  default_episode(p,120);for(unsigned k=0;k<7;k++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);}assert(last_admitted&&last_decision.fraction);
  ST32((uintptr_t)boss+0x190,0);use_common_reset=true;Cpu c=cpu();f_7000196010(&c);assert(LD32((uintptr_t)boss+0x190)==1&&last_admitted&&!last_decision.fraction);++default_mode0_composition;
 }
 printf("DEFAULT actual196010 pre-mode0 purehost reset composition%u PASS (bounded child dispatch, no asset-init claim)\n",default_mode0_composition);
}

static void default_goal_phase_fences(){
 const auto&p=default_profiles[9];unsigned checks=0;
 for(unsigned phase:{0u,1u,2u,6u}){default_episode(p,60);ST32((uintptr_t)boss+0x19c,8);ST32((uintptr_t)boss+0x6b0,phase);ST64((uintptr_t)boss+0x6b8,0);last_admitted=0;Cpu c=cpu();f_candidate(&c);assert(!last_admitted);++checks;}
 printf("DEFAULT Class13 non5/Goalphase1NULL fences%u PASS; originalGoal1/3/4 key unchanged\n",checks);
}

static void phase5_setup(unsigned rate){const auto&p=default_profiles[9];default_setup(p,rate);ST32((uintptr_t)boss+0x19c,8);ST32((uintptr_t)boss+0x6b0,5);ST64((uintptr_t)boss+0x6b8,0);ST32((uintptr_t)boss+0x14c,0x80);action_finished=0;Cpu c=cpu();p.producer(&c);}
static void default_phase5_schedules(){
 phase5_setup(30);std::vector<Author>ref;for(unsigned n=0;n<24;n++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();c.x[1]=2;f_action8_original(&c);c=cpu();f_original(&c);ref.push_back(author());}
 unsigned authors=0,held=0;
 for(unsigned rate:{30u,60u,120u,240u,0u}){phase5_setup(rate?rate:60);unsigned n=0,frames=0;Author old=author();while(n<24){float jitter[]={.003f,.007f,.013f,.019f};dt=rate?1.f/rate:jitter[frames%4];ST32((uintptr_t)app+0x68,bits(dt));ST32((uintptr_t)app+0x70,bits(dt));catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();c.x[1]=2;f_action8_candidate(&c);assert(LD32((uintptr_t)boss+0x6b0)==5&&LD32((uintptr_t)boss+0x1a0)==0);c=cpu();f_candidate(&c);assert(!high||last_admitted);auto now=author();if(tick){assert(!memcmp(&now,&ref[n],sizeof now));++n;++authors;}else{assert(!memcmp(&now,&old,sizeof now));++held;}old=now;++frames;assert(frames<1000);}}
 printf("DEFAULT Class13 actualphase5 update/no400join schedules authored%u held%u PASS\n",authors,held);
}
static void default_common_offparity(){
 unsigned count=0;for(const auto&p:default_profiles)for(bool inactive:{false,true}){
  auto run=[&](bool common){default_episode(p,inactive?60:30);native_on=inactive?0:1;use_authored_parent=!common;canonical_filter=!common;ST32((uintptr_t)boss+0x190,0);use_common_reset=common;Cpu c=cpu();f_7000196010(&c);return FourShot{c,memory_copy(),common_order,action_ledger,__builtin_ia32_stmxcsr()};};
  auto a=run(false),b=run(true);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++count;
 }
 printf("DEFAULT actual196010 purehost reset Source30/nativeoff fullCpu/stack/memory/ledger/MXCSR %u PASS\n",count);
}

static void default_floor_retire(){
 const auto&p=default_profiles[5];default_episode(p,120);for(unsigned k=0;k<7;k++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);}assert(last_admitted&&last_decision.fraction);auto key=last_decision.target;
 ST32((uintptr_t)stage+0x1c,2);Cpu c=cpu();f_candidate(&c);assert(last_admitted&&last_decision.target!=key&&!last_decision.fraction);
 printf("DEFAULT in-place sameowner/model/stage/params floor8/1->8/2 retires generic lifetime PASS\n");
}

static void legacy_branch0_priority(){
 unsigned keys=0,continuity=0,retargets=0;
 for(unsigned index:{1u,2u,3u})for(unsigned rate:{60u,120u,240u}){
  const auto&p=four_profiles[index];four_entry_sequence(index,rate,true);assert(LD32((uintptr_t)boss+0x1a8)==0);
  uint64_t expected=0x8000000000000000ull|((uint64_t)p.kind<<32)|p.action;bool warm=false;
  for(unsigned n=0;n<20;n++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);assert(last_admitted&&last_decision.target==expected);++keys;if(last_decision.fraction){++continuity;warm=true;break;}}
  assert(warm);uint32_t desired=last_decision.desired[0];ST32((uintptr_t)boss+0x310,LD32((uintptr_t)boss+0x310)==bits(600.f)?bits(750.f):bits(600.f));
  Cpu c=cpu();f_candidate(&c);assert(last_admitted&&last_decision.target==expected&&last_decision.desired[0]!=desired&&!last_decision.fraction);++retargets;
 }
 printf("LEGACY3 actualSource branch0 keys%u continuity%u Sourceparameter-retarget-p0%u PASS\n",keys,continuity,retargets);
}

int main(int argc,char**argv){if(argc>1){prior_common_main();return 0;}setvbuf(stdout,nullptr,_IONBF,0);load_constants();default_producer_smoke();default_schedules();default_edges();default_guards();default_common_resets();default_class13_gap();default_goal_phase_fences();default_phase5_schedules();default_common_offparity();default_floor_retire();legacy_branch0_priority();a4_cases();a4_edge_cases();a4_late_entries();return 0;}
