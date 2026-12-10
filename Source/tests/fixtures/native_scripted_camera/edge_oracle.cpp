static unsigned lifecycle_checks,oracle_rows;
static void lifecycle_edges(){
 high=0;catherine_timing_publish(0);high=1;native_on=1;legacy=0;layout=2;dt=1.f/60;script_setup(1500,0);
 for(unsigned i=0;i<2;++i){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);}
 assert(tick);Author a=author();uint32_t mat[16];memcpy(mat,sdk_view+0x20,64);Cpu c=cpu();f_candidate(&c);Author b=author();assert(!memcmp(&a,&b,sizeof a));assert(!memcmp(mat,sdk_view+0x20,64));++lifecycle_checks;
 // Actual mode0 NULL lookup is a bounded backend. The host reset must execute.
 allow_null_target=true;c=cpu();c.x[1]=0;f_action8_candidate(&c);allow_null_target=false;
 assert(LD32((uintptr_t)boss+0x6b0)==0&&LD64((uintptr_t)boss+0x6b8)==0);
 // Same-address/same-epoch synthetic new episode; setup() cannot mask the hook.
 ST32((uintptr_t)boss+0x10,0x170);ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x194,1);ST32((uintptr_t)boss+0x19c,8);ST32((uintptr_t)boss+0x1a0,0);ST32((uintptr_t)boss+0x6b0,1);ST64((uintptr_t)boss+0x6b8,0x12345678ull);
 ST32((uintptr_t)boss+0x384,0);c=cpu();f_candidate(&c);assert(value(LD32((uintptr_t)boss+0x384))==75.f);++lifecycle_checks;
 // Lifetime invalidation after begin cannot restore any old fields.
 CatherineScriptedCameraFrame f{};uint32_t eye[4]={bits(1200),bits(1500),bits(750),0},target[3]={bits(1200),bits(1500),bits(750)};c=cpu();
 assert(catherine_scripted_boss_camera_begin(&c,(uintptr_t)boss,0x170,catherine_boss_camera_generation(),eye,target,bits(.5f),&f));f.base[0]=bits(.05f);f.base[1]=f.base[2]=f.base[3]=bits(.1f);
 auto before=memory_copy();catherine_boss_camera_presentation_invalidate();assert(!catherine_scripted_boss_camera_finish(&c,&f));assert(memory_copy()==before);++lifecycle_checks;
 // A new publication after begin likewise refuses the old clock cut.
 f={};assert(catherine_scripted_boss_camera_begin(&c,(uintptr_t)boss,0x170,catherine_boss_camera_generation(),eye,target,bits(.5f),&f));f.base[0]=bits(.05f);f.base[1]=f.base[2]=f.base[3]=bits(.1f);before=memory_copy();catherine_timing_publish(bits(dt));tick=actual_timing_tick();assert(!catherine_scripted_boss_camera_finish(&c,&f));assert(memory_copy()==before);++lifecycle_checks;
}
static void oracle_vectors(){
 FILE*file=fopen("oracle-vectors.bin","wb");assert(file);
 for(active_profile=0;active_profile<=4;++active_profile)for(float desired_y:{1.f,10.f,1500.f,30000.f,1000000.f})for(float relative:{1.f,.5f,.001f}){
  high=0;catherine_timing_publish(0);high=1;native_on=1;legacy=0;layout=2;dt=0;script_setup(desired_y,desired_y*(1.f-relative));catherine_timing_publish(0);tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);assert(last_admitted);CatherineScriptedCameraFrame f=last_decision;Author current=author();c=cpu();f_original(&c);Author next=author();
  for(float fraction:{0.f,.125f,.25f,.375f,.5f,.625f,.75f,.875f}){uint32_t result[7];scripted_fixture_evaluate(&c,current.words,f.desired,f.base,f.multiplier,fraction,result);
   for(unsigned i=0;i<7;++i){unsigned role=i<4?0:(i==4?1:(i==5?2:3));uint32_t row[7]={current.words[i],next.words[i],f.base[role],f.multiplier,bits(fraction),result[i],i};assert(fwrite(row,4,7,file)==7);++oracle_rows;}
  }
 }
 fclose(file);active_profile=0;
}

static unsigned tiny_checks;
static void tiny_edges(){
 for(unsigned kind=0;kind<4;++kind){
  high=0;catherine_timing_publish(0);high=1;native_on=1;legacy=0;dt=1.f/60;script_setup(1500,0);catherine_timing_publish(bits(dt));tick=actual_timing_tick();
  alignas(16) uint64_t tiny=0x7000000000ull;scripted_tiny=(uintptr_t)&tiny;
  uint64_t owner=(uintptr_t)boss;
  if(kind==0)owner=(uintptr_t)&tiny;
  if(kind==1)manager_pointer=(uintptr_t)&tiny;
  if(kind==2)ST64((uintptr_t)manager+0x668,(uintptr_t)&tiny);
  if(kind==3)ST64((uintptr_t)boss+0x20,(uintptr_t)&tiny);
  uint32_t eye[4]={bits(1200),bits(1500),bits(750),0},target[3]={bits(1200),bits(1500),bits(750)};Cpu c=cpu();CatherineScriptedCameraFrame f{};
  assert(!catherine_scripted_boss_camera_begin(&c,owner,0x170,catherine_boss_camera_generation(),eye,target,bits(.5f),&f));
  scripted_tiny=0;manager_pointer=(uintptr_t)manager;++tiny_checks;
 }
}
