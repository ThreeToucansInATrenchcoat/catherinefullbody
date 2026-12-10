
static uint32_t common_unit[4];static uint64_t single_actor_vt[0x200/8];
struct SingleProfile{unsigned kind,night,floor,action,phase,mode;void(*original)(Cpu*);void(*candidate)(Cpu*);};
static const SingleProfile singles[]={
 {1,2,3,6,0x510,1,single_original_1731c0,single_candidate_1731c0},
 {2,3,3,7,0x518,2,single_original_1763f0,single_candidate_1763f0},
 {6,8,1,6,0x510,7,single_original_182580,single_candidate_182580}};
static void single_setup(unsigned index,unsigned rate){
 default_setup(default_profiles[index==0?1:index==1?2:5],rate);active_profile=0;use_common_reset=true;canonical_filter=false;auto&p=singles[index];
 ST64((uintptr_t)boss,index==0?0x7000ac23d8ull:index==1?0x7000ac2588ull:0x7000ac2a98ull);ST32((uintptr_t)boss+0x148,p.kind);
 ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x194,1);ST32((uintptr_t)boss+0x19c,p.action);ST32((uintptr_t)boss+0x198,2);ST32((uintptr_t)boss+0x1a0,0);
 ST32((uintptr_t)stage+0x18,p.night);ST32((uintptr_t)stage+0x1c,p.floor);ST32((uintptr_t)boss+0x1a4,p.mode);ST32((uintptr_t)boss+0x1a8,0);
 for(unsigned off=0x4b0;off<=0x4f0;off+=0x10){ST64((uintptr_t)boss+off,0x7000931b38ull);ST64((uintptr_t)boss+off+8,0);}
 ST32((uintptr_t)boss+p.phase,1);ST32((uintptr_t)boss+0x10,0x152);ST32((uintptr_t)boss+0x14c,0);ST32((uintptr_t)boss+0xf0,9);ST32((uintptr_t)boss+0xf4,9);ST32((uintptr_t)boss+0xf8,2);
 ST32((uintptr_t)boss+0x160,8);ST32((uintptr_t)boss+0x164,5);ST32((uintptr_t)boss+0x168,2);
 ST32((uintptr_t)boss+(index==1?0x528:0x520),9);ST32((uintptr_t)boss+(index==1?0x52c:0x524),5);ST32((uintptr_t)boss+(index==1?0x530:0x528),2);
 ST64(0x7000ccac98ull,(uintptr_t)common_unit);ST32((uintptr_t)common_unit,bits(150));
 for(unsigned j=0;j<16;j++)ST32(0x7003184000ull+(index==0?0x660:index==1?0x890:0x1050)+4*j,bits(j%4==0?.05f:.1f));
 // Profile vectors are mutable Source configuration, explicit finite controlled values.
 for(unsigned j=0;j<4;j++){ST32(0x7003184000ull+(index==0?0x660:index==1?0x890:0x1050)+j*4,bits(j==3?0.f:150.f*(j+1)));ST32(0x7003184000ull+(index==0?0x660:index==1?0x890:0x1050)+0x20+j*4,bits(j==3?0.f:150.f*(j+4)));}
 memset(single_clip_parent,0,sizeof single_clip_parent);memset(single_clip_controller,0,sizeof single_clip_controller);memset(single_clip_record,0,sizeof single_clip_record);ST64((uintptr_t)model_mem+0x468,(uintptr_t)single_clip_parent);ST64((uintptr_t)single_clip_parent+0x70,(uintptr_t)single_clip_controller);ST16((uintptr_t)single_clip_controller+0x64,1);ST16((uintptr_t)single_clip_controller+0x66,0);ST16((uintptr_t)single_clip_controller+0x24,0);ST64((uintptr_t)single_clip_controller+8,(uintptr_t)single_clip_record);action_clip=100;ST32((uintptr_t)single_clip_record+4,bits(action_clip/30.f));
 memset(single_feedback,0,sizeof single_feedback);ST64((uintptr_t)boss+0x498,(uintptr_t)single_feedback);ST64((uintptr_t)single_feedback+0x10,0x7000931b38ull);ST64(0x7000ccaee0ull,(uintptr_t)common_unit);
 uint64_t actual_vt=LD64((uintptr_t)boss);for(unsigned off:{0x50u,0x60u,0x88u})ST64(actual_vt+off,0x7000000300ull);
 ST64(actual_vt+0x128,index==0?0x70001729a0ull:index==1?0x7000175a20ull:0x7000181d30ull);ST64(actual_vt+0x130,0x7000197220ull);
 ST64(actual_vt+0x138,index==0?0x7000174e80ull:index==1?0x7000179ab0ull:0x7000184180ull);ST64(actual_vt+0x160,index==0?0x70001725d0ull:index==1?0x7000175670ull:0x70001816c0ull);
 ST32((uintptr_t)common_pose+0x10,bits(1350));ST32((uintptr_t)common_pose+0x14,bits(1350));ST32((uintptr_t)common_pose+0x18,bits(300));memcpy(common_actor_sdk+0x50,(unsigned char*)common_pose+0x10,12);
 action_ledger.clear();ledger.clear();
}
static unsigned single_entries;
static Cpu single_enter(unsigned index,unsigned rate,bool candidate){
 single_setup(index,rate);auto&p=singles[index];bool cleared=true;Cpu c{};
 for(unsigned i=0;i<10*rate;i++){
  catherine_timing_publish(bits(dt));tick=actual_timing_tick();c=cpu();c.x[1]=2;(candidate?p.candidate:p.original)(&c);
  unsigned phase=LD32((uintptr_t)boss+p.phase),flags=LD32((uintptr_t)boss+0x10);
  if(!(flags&32))cleared=true;
  if(cleared&&(flags&32)){assert(phase==3);assert(LD32((uintptr_t)boss+0x1a8)==0);++single_entries;return c;}
  action_clip+=dt*30.f;
 }
 fprintf(stderr,"SINGLE entry failed index%u phase%u flags%x clip%f\n",index,LD32((uintptr_t)boss+p.phase),LD32((uintptr_t)boss+0x10),action_clip);abort();
}


static unsigned single_pauses,single_fresh;
static std::vector<Author> single_episode(unsigned index,unsigned rate,float fraction,bool continuous=false){
 single_setup(index,rate);auto&p=singles[index];
 unsigned align=0;
 while((fraction==0.f?!actual_timing_tick():(actual_timing_tick()||fabs(catherine_timing_progress()-fraction)>.00001f))){catherine_timing_publish(bits(dt));tick=actual_timing_tick();assert(++align<20);}
 // Source clip-frame responses progress from just below the real camera threshold, never a fixed high response.
 action_clip=(index==0?87.f:index==1?89.f:85.f)-1.5f;
 bool born=false,ended=false;float bornP=0,bornClip=0;unsigned frames=0,updates=0,scoped=0,held=0;Author last{};std::vector<Author> authors;
 for(unsigned n=0;n<6*rate;n++){
  tick=actual_timing_tick();ST32((uintptr_t)single_clip_record+4,bits(action_clip/30.f));Cpu c=cpu();c.x[1]=2;p.candidate(&c);bool enabled=LD32((uintptr_t)boss+0x10)&32;
  if(enabled&&!born){born=true;bornP=catherine_timing_progress();bornClip=action_clip;assert(LD32((uintptr_t)boss+p.phase)==3);}
  unsigned char prior_matrix[64];memcpy(prior_matrix,sdk_view+0x20,64);
  if(enabled||born||continuous){c=cpu();f_candidate(&c);}
  if(enabled&&rate>30&&!tick&&last_admitted&&last_decision.fraction&&memcmp(prior_matrix,sdk_view+0x20,64))++single_fresh;
  if(enabled){assert(rate==30||last_admitted);if(rate==30||last_decision.logical_update){++updates;authors.push_back(author());}else++held;++scoped;last=author();}
  if(born&&!enabled){ended=true;assert(!last_admitted);break;}
  if(enabled&&rate>30&&n==11){
   auto saved=author();unsigned char matrix[64];memcpy(matrix,sdk_view+0x20,64);float saved_dt=dt;dt=0;
   for(unsigned pause=0;pause<3;pause++){catherine_timing_publish(0);tick=actual_timing_tick();Cpu q=cpu();q.x[1]=2;p.candidate(&q);q=cpu();f_candidate(&q);auto now=author();assert(!memcmp(&saved,&now,sizeof now)&&!memcmp(matrix,sdk_view+0x20,64));++single_pauses;}
   dt=saved_dt;
  }

  action_clip+=dt*30.f;catherine_timing_publish(bits(dt));++frames;
 }
 assert(born&&ended&&updates>0);if(rate>30)assert(fabs(bornP-fraction)<.00001f);
 printf("EPISODE index%u rate%u birthP%.9f birthClip%.6f clearClip%.6f frames%u scoped%u logical%u held%u lastWord0=%08x\n",index,rate,bornP,bornClip,action_clip,frames,scoped,updates,held,last.words[0]);fflush(stdout);return authors;
}


static void clip_getter_controls(){
 single_setup(0,30);unsigned n=0;
 for(auto pair:std::vector<std::pair<float,float>>{{0,0},{.49f,0},{.5f,1},{86.49f,86},{86.5f,87},{86.51f,87},{129.49f,129},{129.5f,130}}){ST32((uintptr_t)single_clip_record+4,bits(pair.first/30.f));Cpu c=cpu();c.x[1]=0;f_70001bfc90(&c);assert(value((uint32_t)c.v[0])==pair.second);++n;}
 ST16((uintptr_t)single_clip_controller+0x64,0);Cpu c=cpu();c.x[1]=0;f_70001bfc90(&c);assert(value((uint32_t)c.v[0])==0);++n;
 ST64((uintptr_t)boss+0x20,0);c=cpu();c.x[1]=0;f_70001bfc90(&c);assert(value((uint32_t)c.v[0])==0);++n;
 printf("CLIPGETTER %u actual5functions half-away/disabled/ModelNULL controls\n",n);
}
static uint32_t ordered_float(uint32_t x){return(x&0x80000000u)?~x:x^0x80000000u;}
static void continuous_contexts(){
 for(unsigned i=0;i<3;i++){
  auto ref=single_episode(i,30,0.f,true);
  for(unsigned rate:{60u,120u,240u})for(float p:(rate==60?std::vector<float>{.5f}:rate==120?std::vector<float>{.25f,.5f,.75f}:std::vector<float>{.125f,.5f,.875f})){
   auto got=single_episode(i,rate,p,true);assert(got.size()==ref.size());uint32_t maxulp=0;double maxabs=0;unsigned different=0;
   for(unsigned j=0;j<ref.size();j++)for(unsigned k=0;k<7;k++){auto a=ordered_float(ref[j].words[k]),b=ordered_float(got[j].words[k]);maxulp=std::max(maxulp,a>b?a-b:b-a);maxabs=std::max(maxabs,fabs(double(value(ref[j].words[k]))-double(value(got[j].words[k]))));different+=ref[j].words[k]!=got[j].words[k];}
   printf("CONTINUOUS index%u rate%u p%.2f differingWords%u maxULP%u maxAbs%.17g\n",i,rate,p,different,maxulp,maxabs);
  }
 }
}
struct SingleShot{Cpu c;std::vector<unsigned char> memory;std::vector<uint64_t> calls;std::vector<ActionCall> services;unsigned mx;};
static SingleShot single_shot(unsigned index,unsigned mode,bool candidate,unsigned rate=30,unsigned native=1,unsigned old=0){
 single_setup(index,rate);native_on=native;legacy=old;auto&p=singles[index];Cpu c=cpu();c.x[1]=mode;(candidate?p.candidate:p.original)(&c);
 return{c,memory_copy(),ledger,action_ledger,__builtin_ia32_stmxcsr()};
}
static void full_source_parity(){
 unsigned checks=0;for(unsigned i=0;i<3;i++)for(unsigned mode:{0u,2u,3u})for(unsigned variation=0;variation<3;variation++){
  unsigned rate=variation?60:30,native=variation==1?0:1,old=variation==2?1:0;
  auto a=single_shot(i,mode,false,rate,native,old),b=single_shot(i,mode,true,rate,native,old);
  assert(!memcmp(&a.c,&b.c,sizeof(Cpu))&&a.memory==b.memory&&a.calls==b.calls&&a.mx==b.mx);assert(a.services.size()==b.services.size()&&!memcmp(a.services.data(),b.services.data(),a.services.size()*sizeof(ActionCall)));++checks;
 }
 printf("SOURCEPARITY %u fullCpu/allguest/stack/serviceCpu/order/MXCSR\n",checks);
}
static void scope_controls(){
 unsigned checks=0;for(unsigned i=0;i<3;i++)for(unsigned variant=0;variant<15;variant++){
  single_setup(i,60);auto&p=singles[i];Cpu c=cpu();c.x[1]=2;p.candidate(&c);assert(LD32((uintptr_t)boss+p.phase)==3);uint32_t eye[4]={bits(100),bits(200),bits(300),0},target[3]={bits(400),bits(500),bits(600)};
  switch(variant){case 0:break;case 1:ST32((uintptr_t)boss+p.phase,1);break;case 2:ST32((uintptr_t)boss+p.phase,4);break;case 3:ST32((uintptr_t)boss+0x1a8,1);break;case 4:ST32((uintptr_t)boss+0x1a4,8);break;case 5:ST32((uintptr_t)boss+0x19c,2);break;case 6:ST32((uintptr_t)boss+0x148,99);break;case 7:ST32((uintptr_t)stage+0x18,9);break;case 8:ST32((uintptr_t)stage+0x1c,9);break;case 9:ST8((uintptr_t)stage+0x28,1);break;case 10:ST32((uintptr_t)stage+0x494,1);break;case 11:legacy=1;break;case 12:c.fpcr=1ull<<22;break;case 13:native_on=0;break;case 14:ST32((uintptr_t)stage+0x1c,2);break;}
  CatherineScriptedCameraFrame f{};unsigned flags=LD32((uintptr_t)boss+0x10);unsigned admitted=catherine_scripted_boss_camera_begin(&c,(uintptr_t)boss,flags,catherine_boss_camera_generation(),eye,target,bits(2),&f);assert(admitted==(variant==0||variant==1||variant==2||variant==3||variant==4||variant==5||(i==2&&variant==14)));++checks;
  if(admitted){uint64_t expected=0xc000000000000000ull|((uint64_t)p.kind<<48)|((uint64_t)p.night<<32)|((uint64_t)LD32((uintptr_t)stage+0x1c)<<24)|((uint64_t)LD32((uintptr_t)boss+0x19c)<<8)|LD32((uintptr_t)boss+0x1a8);assert(f.target==expected);}
  if(!admitted){
   c.x[0]=(uintptr_t)boss;auto before=memory_copy();auto saved_c=c;ledger.clear();action_ledger.clear();f_original(&c);auto expected=memory_copy();auto calls=ledger;auto services=action_ledger;auto expected_c=c;auto mx=__builtin_ia32_stmxcsr();
   // Restore the same original Source-owned bytes for the candidate, not rendered output in production.
   size_t at=0;for(auto span:{std::make_pair(action_environment,sizeof action_environment),std::make_pair(action_static,sizeof action_static),std::make_pair(boss,sizeof boss),std::make_pair(actor,sizeof actor),std::make_pair(component,sizeof component),std::make_pair(config,sizeof config),std::make_pair(point,sizeof point),std::make_pair(app,sizeof app),std::make_pair(stack_mem,sizeof stack_mem),std::make_pair(globals,sizeof globals),std::make_pair(manager,sizeof manager),std::make_pair(stage,sizeof stage),std::make_pair(model_mem,sizeof model_mem),std::make_pair(eye_node,sizeof eye_node),std::make_pair(sdk_view,sizeof sdk_view),std::make_pair(single_clip_parent,sizeof single_clip_parent),std::make_pair(single_clip_controller,sizeof single_clip_controller),std::make_pair(single_clip_record,sizeof single_clip_record),std::make_pair(single_feedback,sizeof single_feedback)}){memcpy(span.first,before.data()+at,span.second);at+=span.second;}
   c=saved_c;ledger.clear();action_ledger.clear();f_candidate(&c);assert(!memcmp(&expected_c,&c,sizeof(Cpu))&&memory_copy()==expected&&ledger==calls&&__builtin_ia32_stmxcsr()==mx);assert(services.size()==action_ledger.size()&&!memcmp(services.data(),action_ledger.data(),services.size()*sizeof(ActionCall)));
  }
 }
 printf("SCOPES %u generic0 controls; legacy/type/stage/actionbound/branch/FPCR fallback retained\n",checks);
}

static void tiny_controls(){
 single_setup(0,60);auto&p=singles[0];Cpu c=cpu();c.x[1]=2;p.candidate(&c);uint32_t eye[4]={bits(100),bits(200),bits(300),0},target[3]={bits(400),bits(500),bits(600)};CatherineScriptedCameraFrame f{};uint64_t tiny=0;
 auto begin=[&](uint64_t owner){return catherine_scripted_boss_camera_begin(&c,owner,0x170,catherine_boss_camera_generation(),eye,target,bits(2),&f);};
 tiny=0x7000ac0000ull;scripted_tiny=(uintptr_t)&tiny;assert(!begin((uintptr_t)&tiny));scripted_tiny=0;
 auto oldmodel=LD64((uintptr_t)boss+0x20);ST64((uintptr_t)boss+0x20,(uintptr_t)&tiny);scripted_tiny=(uintptr_t)&tiny;assert(!begin((uintptr_t)boss));scripted_tiny=0;ST64((uintptr_t)boss+0x20,oldmodel);
 auto oldstage=LD64((uintptr_t)manager+0x668);ST64((uintptr_t)manager+0x668,(uintptr_t)&tiny);scripted_tiny=(uintptr_t)&tiny;assert(!begin((uintptr_t)boss));scripted_tiny=0;ST64((uintptr_t)manager+0x668,oldstage);
 auto oldworld=manager_pointer;manager_pointer=(uintptr_t)&tiny;scripted_tiny=(uintptr_t)&tiny;assert(!begin((uintptr_t)boss));scripted_tiny=0;manager_pointer=oldworld;
 printf("TINY 4 wrongVT/Model/stage/world type-before-depth tripwires\n");
}

static void transition_timelines(){
 for(unsigned i=0;i<3;i++){
  single_setup(i,60);auto&p=singles[i];action_clip=(i==0?87.f:i==1?89.f:85.f)-1.5f;unsigned prior_phase=1,prior_enabled=0,births=0,clears=0;bool state4=false,pending=false;
  for(unsigned n=0;n<600;n++){
   ST32((uintptr_t)single_clip_record+4,bits(action_clip/30.f));Cpu c=cpu();c.x[1]=2;p.candidate(&c);unsigned phase=LD32((uintptr_t)boss+p.phase),enabled=!!(LD32((uintptr_t)boss+0x10)&32),next=LD32((uintptr_t)boss+0x1a0);
   if(phase!=prior_phase||enabled!=prior_enabled||next)printf("TRANSITION index%u frame%u sourceClip%.6f phase%u->%u enabled%u->%u pending%u marker%08x\n",i,n,action_clip,prior_phase,phase,prior_enabled,enabled,next,LD32((uintptr_t)boss+(i==1?0x4e8:0x4d8)));
   births+=!prior_enabled&&enabled;clears+=prior_enabled&&!enabled;state4|=phase==4;pending|=next==2;
   prior_phase=phase;prior_enabled=enabled;if(next)break;
   action_clip+=dt*30.f;catherine_timing_publish(bits(dt));tick=actual_timing_tick();
  }
  assert(births==1&&clears==1&&state4&&pending);
 }
 printf("TRANSITIONS 3 actualstate1 late3 creation->state3 clear->state4 exit/pending2, marker-backed\n");
}

static void inplace_floor_control(){
 single_setup(2,60);auto&p=singles[2];Cpu c=cpu();c.x[1]=2;p.candidate(&c);c=cpu();f_candidate(&c);assert(last_admitted);uint64_t first=last_decision.target;assert(first==(0xc000000000000000ull|(6ull<<48)|(8ull<<32)|(1ull<<24)|(6ull<<8)));
 // Same Source owner/Model/stage/generation/clock and13parameters, only allowed8/1->8/2 identity changes.
 ST32((uintptr_t)stage+0x1c,2);c=cpu();f_candidate(&c);assert(last_admitted&&last_decision.target!=first&&last_decision.fraction==0);
 printf("FLOOR 1 same-pointer8/1->8/2 hostkey retirement withno new guestreads\n");
}

static void actual_parent_episodes(){
 unsigned retired=0,rearmed=0,held=0;
 for(unsigned i=0;i<3;i++)for(unsigned rate:{30u,60u}){
  single_setup(i,rate);auto&p=singles[i];action_clip=(i==0?87.f:i==1?89.f:85.f)-1.5f;bool born=false,cleared=false,committed=false,mode0=false;uint64_t episodekey=0;unsigned frames=0;
  for(;frames<10*rate;frames++){
   ST32((uintptr_t)single_clip_record+4,bits(action_clip/30.f));Cpu c=cpu();f_7000195df0(&c);
   unsigned phase=LD32((uintptr_t)boss+p.phase),action=LD32((uintptr_t)boss+0x19c),state=LD32((uintptr_t)boss+0x190);
   if(!born&&action==p.action&&(LD32((uintptr_t)boss+0x10)&32)){born=true;assert(rate==30||last_admitted);episodekey=last_decision.target;}
   if(born&&!cleared&&!(LD32((uintptr_t)boss+0x10)&32)){cleared=true;assert(!last_admitted);++retired;}
   if(born&&action==2&&!state){committed=true;++retired;assert(!last_admitted||last_decision.target!=episodekey);}
   if(committed&&state==1){mode0=true;++rearmed;assert(common_reset_calls>0);break;}
   if(born&&last_admitted&&!tick)++held;
   action_clip+=dt*30.f;catherine_timing_publish(bits(dt));tick=actual_timing_tick();
  }
  fprintf(stdout,"PARENT index%u rate%u born%u cleared%u committed%u mode0%u frame%u phase%u action%u state%u\n",i,rate,born,cleared,committed,mode0,frames,LD32((uintptr_t)boss+p.phase),LD32((uintptr_t)boss+0x19c),LD32((uintptr_t)boss+0x190));fflush(stdout);
  assert(born&&cleared&&committed&&mode0);
 }
 printf("PARENT retirement%u actualcommon mode0 rearm%u held%u PASS\n",retired,rearmed,held);
}
int main(){load_constants();actual_parent_episodes();clip_getter_controls();full_source_parity();scope_controls();tiny_controls();inplace_floor_control();transition_timelines();unsigned checked=0;for(unsigned i=0;i<3;i++){auto ref=single_episode(i,30,0.f);auto compare=[&](unsigned rate,float p){auto got=single_episode(i,rate,p);assert(got.size()==ref.size());for(unsigned j=0;j<ref.size();j++){if(memcmp(&ref[j],&got[j],sizeof(Author))){fprintf(stderr,"AUTHOR_DIFF profile%u rate%u p%.2f j%u flags%x/%x\n",i,rate,p,j,ref[j].flags,got[j].flags);for(unsigned k=0;k<7;k++)fprintf(stderr," %u=%08x/%08x",k,ref[j].words[k],got[j].words[k]);fprintf(stderr,"\n");abort();}++checked;}};compare(60,.5f);for(float p:{.25f,.5f,.75f})compare(120,p);for(float p:{.125f,.25f,.5f,.75f,.875f})compare(240,p);}printf("ALL7+FLAGS %u ordered event-author updates Source30 bitexact\n",checked);continuous_contexts();printf("PAUSE %u heldframes Sourceclip/currentlogical/actualSDK bitexact\n",single_pauses);assert(single_fresh>100);printf("FRESH %u actualSDK matrix changes on admitted held nonzero-fraction frames\n",single_fresh);return 0;}
