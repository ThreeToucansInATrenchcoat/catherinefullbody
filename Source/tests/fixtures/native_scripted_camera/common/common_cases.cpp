static void common_setup(unsigned profile,unsigned rate,bool common){
 four_setup(profile<4?profile:0,rate);use_common_reset=common;use_authored_parent=false;canonical_filter=false;common_backend=true;common_reset_calls=0;common_order.clear();
 unsigned family=profile<2?0:profile<4?1:2;
 const uint64_t vt[]={0x7000ac2e20ull,0x7000ac2fd0ull,0x7000ac34e0ull};
 const uint64_t dispatch[]={0x7000188f20ull,0x700018bc90ull,0x7000191180ull};
 const uint64_t update[]={0x700018b160ull,0x700018d860ull,0x70001937b0ull};
 const uint64_t defaults[]={0x7000188c20ull,0x700018b920ull,0x7000190dc0ull};
 memset(common_vtables,0,sizeof common_vtables);
 for(unsigned i=0;i<3;i++){for(unsigned j=0;j<0x200;j+=8)memcpy(common_vtables[i]+j,&dispatch[i],8);ST64(vt[i]+0x128,dispatch[i]);ST64(vt[i]+0x130,update[i]);ST64(vt[i]+0x160,defaults[i]);for(unsigned off:{0x50u,0x60u,0x88u})ST64(vt[i]+off,0x7000000300ull);ST64(vt[i]+0x78,0x7000000400ull);ST64(vt[i]+0x138,0x7000000400ull);}
 ST64((uintptr_t)boss,vt[family]);ST32((uintptr_t)boss+0x148,profile<2?8:profile<4?9:13);ST32((uintptr_t)boss+0x190,0);ST32((uintptr_t)boss+0x194,1);ST32((uintptr_t)boss+0x19c,profile<4?four_profiles[profile].action:8);ST32((uintptr_t)boss+0x10,0x152);ST32((uintptr_t)boss+0x14c,0);if(profile==4){ST32((uintptr_t)stage+0x18,10);ST32((uintptr_t)stage+0x1c,4);ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x1a4,9);ST32((uintptr_t)boss+0x6b0,1);ST64((uintptr_t)boss+0x6b8,0x12345678ull);}
 ST64((uintptr_t)boss+0x480,(uintptr_t)common_strategy);common_strategy[0]=(uintptr_t)common_strategy;common_strategy[0x58/8]=0x7000000400ull;
 ST32((uintptr_t)app+0x64,bits(1.f/30));ST32((uintptr_t)actor+0x18c,0);common_actor_vt[0]=0x7000000500ull;common_actor_vt[0x60/8]=0x7000000600ull;ST64((uintptr_t)actor,(uintptr_t)common_actor_vt);ST64(0x7000ccad20ull,(uintptr_t)&common_actor_list);ST64(0x7000ccae00ull,(uintptr_t)&common_null);ST64(0x7000ccad18ull,(uintptr_t)&source_unit);ST32((uintptr_t)common_pose+0x10,bits(150));ST32((uintptr_t)common_pose+0x14,bits(150));ST32((uintptr_t)common_pose+0x18,bits(150));ST64((uintptr_t)actor+0x3d8,(uintptr_t)common_actor_sdk);memset(common_actor_sdk,0,sizeof common_actor_sdk);for(unsigned k=0;k<4;k++)ST32((uintptr_t)common_actor_sdk+0x20+k*16+k*4,bits(1));
}

static FourShot common_shot(unsigned profile,bool common,unsigned steps,bool config_on){
 common_setup(profile,30,common);use_authored_parent=!common;canonical_filter=!common;unsigned off=profile<2?0x6c0:profile<4?0x910:0xc80;ST8(0x7003185000ull+off,config_on);
 Cpu c{};
 for(unsigned i=0;i<steps;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();f_7000195df0(&c);}
 return{c,memory_copy(),common_order,action_ledger,__builtin_ia32_stmxcsr()};
}
static unsigned common_full_parity,common_order_checks;

static unsigned modelnull_controls;
static void modelnull(){
 for(unsigned kind:{11u,12u})for(unsigned rate:{30u,60u,120u,240u}){
  auto run=[&](bool native){common_setup(0,rate,false);common_backend=false;ST64((uintptr_t)boss,kind==11?0x7000ac3180ull:0x7000ac3330ull);ST32((uintptr_t)boss+0x148,kind);ST32((uintptr_t)boss+0x1a4,0);ST64((uintptr_t)boss+0x20,0);ST32((uintptr_t)stage+0x18,10);ST32((uintptr_t)stage+0x1c,kind==11?1:2);auto before=matrix_sink_checks;last_admitted=0;Cpu c=cpu();(native?f_candidate:f_original)(&c);assert(!last_admitted&&matrix_sink_checks==before);assert(std::find(ledger.begin(),ledger.end(),4)==ledger.end());return FourShot{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};};
  auto a=run(false),b=run(true);assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.m==b.m&&a.calls==b.calls&&a.mx==b.mx);++modelnull_controls;
 }
}

static void moving_defaults(){
 for(unsigned profile=0;profile<4;profile++)for(unsigned rate:{30u,60u,120u})for(bool moving:{false,true}){
  // Obtain the original real producer entry before beginning the common/default chain.
  Cpu entry=four_entry_sequence(profile,rate,true);(void)entry;
  // Reinstall only the exact Source VT slots and transport bindings. Then reenter using actual producer.
  common_setup(profile,rate,false);
  const auto&p=four_profiles[profile];ST32((uintptr_t)boss+0x190,1);
  Cpu c=cpu();c.x[1]=0;p.candidate(&c);action_clip=profile==0?0.f:profile==1?30.f:profile==2?40.f:10.f;
  for(unsigned i=0;i<2*rate+4;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();c.x[1]=2;p.candidate(&c);if(LD32((uintptr_t)boss+p.phase_offset)>=p.entry_phase&&(LD32((uintptr_t)boss+0x10)&32))break;}
  assert(LD32((uintptr_t)boss+0x10)&32);ST8(0x7003185000ull+(profile<2?0x6c0:0x910),1);ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)|2u);
  for(unsigned i=0;i<12;i++){
   float x=moving?150.f*(2+i):300.f;ST32((uintptr_t)common_pose+0x10,bits(x));ST32((uintptr_t)common_pose+0x14,bits(1500));ST32((uintptr_t)common_pose+0x18,bits(750));memcpy(common_actor_sdk+0x50,(unsigned char*)common_pose+0x10,12);
   catherine_timing_publish(bits(dt));tick=actual_timing_tick();MovingRow row{};row.frame=catherine_announcement_frame_clock();row.profile=profile;row.moving=moving;row.rate=rate;row.tick=tick;memcpy(row.physical,(unsigned char*)common_pose+0x10,12);active_moving=&row;
   c=cpu();f_7000195df0(&c);active_moving=nullptr;memcpy(row.after,boss+0x310,16);moving_rows.push_back(row);
  }
 }
 FILE*out=fopen("moving-vectors.bin","wb");assert(out);assert(fwrite(moving_rows.data(),sizeof(MovingRow),moving_rows.size(),out)==moving_rows.size());fclose(out);printf("MOVING %zu Source19bda0/138b60/138650 -> postcamera160 records (%zuB stride), no direct310 writes in test\n",moving_rows.size(),sizeof(MovingRow));
}

static void establish_follow(unsigned rate){
 common_setup(0,rate,false);canonical_filter=false;ST32((uintptr_t)boss+0x190,1);Cpu c=cpu();c.x[1]=0;f_candidate_188fa0(&c);action_clip=0;
 for(unsigned i=0;i<2*rate+4;i++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();c.x[1]=2;f_candidate_188fa0(&c);if(LD32((uintptr_t)boss+0x508)>=1&&(LD32((uintptr_t)boss+0x10)&32))break;}
 assert(LD32((uintptr_t)boss+0x508)==1&&LD32((uintptr_t)boss+0x1a8)==1);ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)|2u);
}
static void input_pose(float phase){float x=300.f+10.f*phase;if(phase>=4.f)x+=600.f;float y=1500.f+(phase>=8.f?-150.f:0.f);ST32((uintptr_t)common_pose+0x10,bits(x));ST32((uintptr_t)common_pose+0x14,bits(y));ST32((uintptr_t)common_pose+0x18,bits(750));memcpy(common_actor_sdk+0x50,(unsigned char*)common_pose+0x10,12);}
static unsigned follow_author_checks,follow_held_fresh,follow_pauses,follow_reseeds,follow_reentry;
static void canonical_follow(){
 establish_follow(30);canonical_filter=true;std::vector<Author>ref;
 for(unsigned n=1;n<=12;n++){dt=1.f/30;catherine_timing_publish(bits(dt));tick=actual_timing_tick();assert(tick);input_pose(float(n));Cpu c=cpu();f_7000195df0(&c);ref.push_back(author());}
 for(unsigned rate:{60u,120u,240u,0u}){
  establish_follow(rate?rate:60);unsigned n=0;uint32_t matrix[16];memcpy(matrix,sdk_view+0x20,64);Author old=author();unsigned frames=0;uint32_t previous_tail[6]={};bool have_tail=false;
  while(n<12){const float jitter[]={.003f,.007f,.013f,.019f};dt=rate?1.f/rate:jitter[frames%4];ST32((uintptr_t)app+0x68,bits(dt));ST32((uintptr_t)app+0x70,bits(dt));catherine_timing_publish(bits(dt));tick=actual_timing_tick();if(tick)++n;float phase=float(n)+(tick?0.f:catherine_timing_progress());input_pose(phase);Cpu c=cpu();f_7000195df0(&c);Author now=author();
   assert(last_admitted);if(tick){if(memcmp(&now,&ref[n-1],sizeof now)){fprintf(stderr,"FOLLOW author mismatch rate%u n%u\n",rate,n);abort();}++follow_author_checks;}else{assert(!memcmp(&now,&old,sizeof now));if(frames>2){uint32_t tail[6];memcpy(tail,last_decision.base,16);tail[4]=last_decision.multiplier;tail[5]=last_decision.mode;if(have_tail&&n>0&&!memcmp(tail,previous_tail,sizeof tail)&&catherine_timing_progress()>0.f){if(!last_decision.fraction){fprintf(stderr,"FOLLOW zero p rate%u frames%u author%u clock%llx globalp%08x flag1a8%u base%08x/%08x/%08x/%08x mult%08x mode%u\n",rate,frames,n,(unsigned long long)catherine_announcement_frame_clock(),bits(catherine_timing_progress()),LD32((uintptr_t)boss+0x1a8),tail[0],tail[1],tail[2],tail[3],tail[4],tail[5]);abort();}if(memcmp(matrix,sdk_view+0x20,64))++follow_held_fresh;}else assert(last_decision.fraction==0);}}
   memcpy(previous_tail,last_decision.base,16);previous_tail[4]=last_decision.multiplier;previous_tail[5]=last_decision.mode;have_tail=true;memcpy(matrix,sdk_view+0x20,64);old=now;++frames;
   if(frames==7){for(unsigned k=0;k<4;k++){dt=0;ST32((uintptr_t)app+0x68,0);ST32((uintptr_t)app+0x70,0);catherine_timing_publish(0);tick=actual_timing_tick();c=cpu();f_7000195df0(&c);auto paused=author();assert(!memcmp(&paused,&now,sizeof now)&&!memcmp(matrix,sdk_view+0x20,64));++follow_pauses;}}
  }
 }
 canonical_filter=false;assert(follow_held_fresh>20);
}
static void follow_edges(){
 for(unsigned variant=0;variant<3;variant++){
  establish_follow(60);for(unsigned i=0;i<4;i++){dt=1.f/60;catherine_timing_publish(bits(dt));tick=actual_timing_tick();input_pose(float(i));Cpu c=cpu();f_7000195df0(&c);}
  if(variant==0)ST32((uintptr_t)boss+0x320,bits(1.f));
  if(variant==1)ST32((uintptr_t)boss+0x1a4,9);
  if(variant==2){ST32((uintptr_t)boss+0x1a8,0);ST32((uintptr_t)boss+0x310,bits(5000));ST32((uintptr_t)boss+0x314,bits(100000));ST32((uintptr_t)boss+0x318,bits(750));}
  catherine_timing_publish(bits(dt));tick=actual_timing_tick();input_pose(19);Cpu c=cpu();f_7000195df0(&c);assert(last_admitted&&last_decision.fraction==0);++follow_reseeds;
 }
 establish_follow(60);for(unsigned i=0;i<4;i++){dt=1.f/60;catherine_timing_publish(bits(dt));tick=actual_timing_tick();input_pose(float(i));Cpu c=cpu();f_7000195df0(&c);}ST32((uintptr_t)boss+0x190,0);Cpu c=cpu();f_7000195df0(&c);assert(common_reset_calls==1&&last_admitted&&last_decision.fraction==0);++follow_reentry;
}
int main(){load_constants();modelnull();moving_defaults();canonical_follow();follow_edges();common_backend=false;action_backend=false;active_profile=0;for(unsigned rate:{30u,60u,120u,240u})for(bool native:{false,true})coupled(rate,native);
 for(unsigned i=0;i<5;i++)for(unsigned count:{1u,3u,12u})for(bool enabled:{false,true}){
  auto a=common_shot(i,false,count,enabled),b=common_shot(i,true,count,enabled);
  if(memcmp(&a.c,&b.c,sizeof(Cpu))||a.m!=b.m||a.calls!=b.calls||a.mx!=b.mx){fprintf(stderr,"COMMON PARITY profile%u steps%u enabled%u\n",i,count,enabled);abort();}
  assert(a.backends.size()==b.backends.size()&&!memcmp(a.backends.data(),b.backends.data(),a.backends.size()*sizeof(ActionCall)));++common_full_parity;
  assert(common_reset_calls==(i==4?0u:1u)&&LD32((uintptr_t)boss+0x190)==1);
  auto camera=std::find(common_order.begin(),common_order.end(),0x196850);auto setup=std::find(common_order.begin(),common_order.end(),i<2?0x7000188c20ull:i<4?0x700018b920ull:0x7000190dc0ull);assert(camera!=common_order.end()&&setup!=common_order.end()&&camera<setup);++common_order_checks;
 }
 printf("COMMON fullSource30 %u fullCpu/guest/stack/serviceCpu/order/MXCSR comparisons; %u camera-before-default observations PASS\n",common_full_parity,common_order_checks);printf("MODELNULL %u actual skip-filter SourceCpu/guest/stack exact controls;0getter/0matrix writes PASS\n",modelnull_controls);printf("FOLLOW author%u heldFresh%u dt0%u tailReseed%u sameEpochReentry%u PASS\n",follow_author_checks,follow_held_fresh,follow_pauses,follow_reseeds,follow_reentry);
}
