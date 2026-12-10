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
int main(int argc,char**argv){if(argc>1){prior_common_main();return 0;}setvbuf(stdout,nullptr,_IONBF,0);load_constants();a4_cases();a4_edge_cases();a4_late_entries();return 0;}
