struct FourProfile{unsigned kind,action,phase_offset,entry_phase;void(*original)(Cpu*);void(*candidate)(Cpu*);};
static const FourProfile four_profiles[]={
 {8,3,0x508,1,f_original_188fa0,f_candidate_188fa0},
 {8,5,0x610,2,f_original_18a880,f_candidate_18a880},
 {9,3,0x508,2,f_original_18bd10,f_candidate_18bd10},
 {9,5,0x5e0,2,f_original_18d1d0,f_candidate_18d1d0}};
static uint32_t action_config[4]={0,0,1,0};static uint64_t action_vtable[16];static unsigned four_entry_checks,four_reset_checks;
static void four_setup(unsigned index,unsigned rate){
 active_profile=index+1;high=0;catherine_timing_publish(0);high=rate>30;native_on=1;legacy=0;dt=1.f/rate;layout=2;script_setup(1500,0);action_backend=true;action_clip=0;memset(action_static,0,sizeof action_static);memset(action_environment,0,sizeof action_environment);ST64(0x7000ccaf50ull,(uintptr_t)action_environment);ST64(0x7000ccaf58ull,(uintptr_t)(action_environment+0x40));ST64(0x7000cc9a70ull,(uintptr_t)(action_environment+0x80));for(unsigned i=0;i<3;++i)ST32((uintptr_t)action_environment+8+4*i,bits(1.f));action_ledger.clear();
 for(auto&x:action_vtable)x=0x7000000200ull;
 ST64((uintptr_t)boss+0x628,(uintptr_t)action_config);ST32((uintptr_t)boss+0x620,0);
 ST64((uintptr_t)boss+0x4b0,(uintptr_t)action_vtable);ST64((uintptr_t)boss+0x4d0,(uintptr_t)action_vtable);
 ST32((uintptr_t)boss+0x320,bits(index==0?2.f:1.f));
 ST32((uintptr_t)app+0x68,bits(1.f/30));ST32((uintptr_t)app+0x70,bits(1.f/30));
 catherine_timing_publish(bits(dt));tick=actual_timing_tick();
}
struct FourShot{Cpu c;std::vector<unsigned char>m;std::vector<uint64_t>calls;std::vector<ActionCall>backends;unsigned mx;};
static FourShot four_mode0(unsigned index,bool candidate){
 four_setup(index,30);const auto&p=four_profiles[index];Cpu c=cpu();c.x[1]=0;(candidate?p.candidate:p.original)(&c);
 return{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};
}

static Cpu four_entry_sequence(unsigned index,unsigned rate,bool candidate){
 four_setup(index,rate);const auto&p=four_profiles[index];ST32((uintptr_t)boss+0x10,0x150);Cpu c=cpu();c.x[1]=0;(candidate?p.candidate:p.original)(&c);assert(LD32((uintptr_t)boss+p.phase_offset)==0);
 action_clip=index==0?0.f:index==1?30.f:index==2?40.f:10.f;bool entered=false;
 for(unsigned i=0;i<2*rate+4;++i){catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();c.x[1]=2;(candidate?p.candidate:p.original)(&c);
  if(LD32((uintptr_t)boss+p.phase_offset)>=p.entry_phase&&(LD32((uintptr_t)boss+0x10)&32)){entered=true;break;}}
 if(!entered)fprintf(stderr,"entry failed index%u rate%u phase%u\n",index,rate,LD32((uintptr_t)boss+p.phase_offset));assert(entered);if(!(LD32((uintptr_t)boss+0x10)&32))fprintf(stderr,"no camera flag index%u rate%u phase%u flags%x\n",index,rate,LD32((uintptr_t)boss+p.phase_offset),LD32((uintptr_t)boss+0x10));assert(LD32((uintptr_t)boss+0x10)&32);assert(value(LD32((uintptr_t)boss+0x320))==(index==0?2.f:1.f));return c;
}
static unsigned four_full_entry,four_authored,four_fresh;
static FourShot four_entry_shot(unsigned index,bool candidate){Cpu c=four_entry_sequence(index,30,candidate);c=cpu();(candidate?f_candidate:f_original)(&c);return{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};}
static void four_entries(){
 for(unsigned index=0;index<4;++index){
  auto a=four_mode0(index,false),b=four_mode0(index,true);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++four_entry_checks;
  a=four_entry_shot(index,false);b=four_entry_shot(index,true);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++four_full_entry;
  std::vector<Author> reference;four_entry_sequence(index,30,false);
  for(unsigned i=0;i<1000;++i){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_original(&c);reference.push_back(author());if(reference.back().flags&0x400)break;}assert(reference.back().flags&0x400);
  for(unsigned rate:{30u,60u,120u,240u,0u}){
   four_entry_sequence(index,rate?rate:60u,true);++four_entry_checks;unsigned n=0;Author prior=author();uint32_t matrix[16];memcpy(matrix,sdk_view+0x20,64);
   for(unsigned i=0;i<10000;++i){if(!rate){const float steps[]={.003f,.007f,.013f,.019f};dt=steps[i%4];}catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);if(rate!=30)assert(last_admitted);Author a=author();
    if(tick){assert(n<reference.size());assert(!memcmp(&a,&reference[n],sizeof a));++n;++four_authored;}
    else{assert(!memcmp(&a,&prior,sizeof a));if(memcmp(matrix,sdk_view+0x20,64))++four_fresh;}
    prior=a;memcpy(matrix,sdk_view+0x20,64);
    if(i==5&&rate!=30){float saved_dt=dt;dt=0;for(unsigned hold=0;hold<9;++hold){catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();f_candidate(&c);Author now=author();assert(!memcmp(&now,&prior,sizeof now));assert(!memcmp(matrix,sdk_view+0x20,64));}dt=saved_dt;}
    if(a.flags&0x400)break;
   }assert(n==reference.size());
  }
  // Actual mode0 retirement, then same-address/same-epoch/same-profile reentry.
  four_setup(index,60);const auto&p=four_profiles[index];for(unsigned i=0;i<3;++i){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);if(tick)break;}assert(tick&&last_admitted);
  Cpu c=cpu();c.x[1]=0;p.candidate(&c);ST32((uintptr_t)boss+p.phase_offset,p.entry_phase);ST32((uintptr_t)boss+0x10,0x170);c=cpu();f_candidate(&c);assert(last_admitted&&last_decision.logical_update);++four_reset_checks;
 }
 printf("FOUR mode0%u fullEntry%u entries%u authorComparisons%u heldFresh%u actualMode0Retire%u\n",4u,four_full_entry,four_entry_checks,four_authored,four_fresh,four_reset_checks);
 action_backend=false;active_profile=0;
}

static unsigned four_clear_checks,four_scope_checks;
static FourShot four_clear_shot(unsigned index,bool candidate,unsigned rate){
 four_entry_sequence(index,rate,candidate);const auto&p=four_profiles[index];ST32((uintptr_t)boss+p.phase_offset,3);action_clip=100.f;Cpu c=cpu();c.x[1]=2;(candidate?p.candidate:p.original)(&c);
 if(LD32((uintptr_t)boss+0x10)&32){fprintf(stderr,"clipclear failed index%u phase%u flags%x\n",index,LD32((uintptr_t)boss+p.phase_offset),LD32((uintptr_t)boss+0x10));abort();}
 c=cpu();(candidate?f_candidate:f_original)(&c);return{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};
}
static void four_clear_and_scope(){
 for(unsigned index=0;index<4;++index){
  for(unsigned rate:{30u,60u}){auto a=four_clear_shot(index,false,rate),b=four_clear_shot(index,true,rate);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++four_clear_checks;}
  for(unsigned variation=0;variation<12;++variation){
   four_setup(index,60);Cpu c=cpu();uint32_t eye[4]={bits(1200),bits(1500),bits(750),0},target[3]={bits(1200),bits(1500),bits(750)};CatherineScriptedCameraFrame f{};
   switch(variation){case 0:break;
    case 1:ST32((uintptr_t)boss+0x148,7);break;
    case 2:ST32((uintptr_t)stage+0x18,10);break;
    case 3:ST32((uintptr_t)stage+0x1c,index<2?6:5);break;
    case 4:ST32((uintptr_t)boss+0x19c,4);break;
    case 5:ST32((uintptr_t)boss+0x19c,2);break;
    case 6:ST32((uintptr_t)boss+four_profiles[index].phase_offset,0);break;
    case 7:ST32((uintptr_t)boss+four_profiles[index].phase_offset,4);break;
    case 8:ST64((uintptr_t)boss+0x20,0);break;
    case 9:legacy=1;break;
    case 10:native_on=0;break;
    case 11:c.fpcr=1ull<<22;break;
   }
   scripted_forbidden=(uintptr_t)boss+0x6b0;auto before=memory_copy();unsigned ok=catherine_scripted_boss_camera_begin(&c,(uintptr_t)boss,0x170,catherine_boss_camera_generation(),eye,target,bits(1.f),&f);scripted_forbidden=0;const bool generic=variation>=4&&variation<=7;assert(ok==(variation==0||generic));
   if(generic){uint32_t action=LD32((uintptr_t)boss+0x19c),kind=index<2?8u:9u,floor=index<2?5u:6u;assert(f.target==(0xc000000000000000ull|((uint64_t)kind<<48)|(9ull<<32)|((uint64_t)floor<<24)|((uint64_t)action<<8)));}
   else if(ok)assert(f.target==(0x8000000000000000ull|((uint64_t)(index<2?8u:9u)<<32)|four_profiles[index].action));
   assert(memory_copy()==before);++four_scope_checks;
  }
 }
 action_backend=false;active_profile=0;
 printf("FOUR clearFullState%u scopeControls%u noClass13OffsetReadsPASS\n",four_clear_checks,four_scope_checks);
}

static unsigned four_finish_checks;
static void four_finish_edges(){
 for(unsigned index=0;index<4;++index)for(unsigned variation=0;variation<2;++variation){
  four_setup(index,60);Cpu c=cpu();uint32_t eye[4]={bits(1200),bits(1500),bits(750),0},target[3]={bits(1200),bits(1500),bits(750)};CatherineScriptedCameraFrame f{};
  assert(catherine_scripted_boss_camera_begin(&c,(uintptr_t)boss,0x170,catherine_boss_camera_generation(),eye,target,bits(1.f),&f));f.base[0]=bits(.05f);f.base[1]=f.base[2]=f.base[3]=bits(.1f);
  alignas(16) uint64_t tiny=0;
  if(!variation){f.stage=(uintptr_t)&tiny;ST64((uintptr_t)manager+0x668,(uintptr_t)&tiny);scripted_tiny=(uintptr_t)&tiny;}
  else ST64((uintptr_t)manager+0x668,(uintptr_t)manager);
  auto before=memory_copy();assert(!catherine_scripted_boss_camera_finish(&c,&f));assert(memory_copy()==before);scripted_tiny=0;++four_finish_checks;
 }
 active_profile=0;action_backend=false;printf("FOUR finish-stage-type/current-root%u\n",four_finish_checks);
}
