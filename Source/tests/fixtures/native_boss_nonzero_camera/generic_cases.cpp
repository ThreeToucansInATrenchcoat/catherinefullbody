static unsigned char nz_profile_data[3*24];
static unsigned char nz_clip_parent[0x80],nz_clip_controller[0x70],nz_clip_record[0x40];
static void nz_bind_clip(){memset(nz_clip_parent,0,sizeof nz_clip_parent);memset(nz_clip_controller,0,sizeof nz_clip_controller);memset(nz_clip_record,0,sizeof nz_clip_record);nz_clip_elapsed_bits=(uint32_t*)(nz_clip_record+4);ST64((uintptr_t)model_mem+0x468,(uintptr_t)nz_clip_parent);ST64((uintptr_t)nz_clip_parent+0x70,(uintptr_t)nz_clip_controller);ST16((uintptr_t)nz_clip_controller+0x64,1);ST16((uintptr_t)nz_clip_controller+0x66,0);ST16((uintptr_t)nz_clip_controller+0x24,0);ST64((uintptr_t)nz_clip_controller+8,(uintptr_t)nz_clip_record);}
struct NZProfile{unsigned kind,night,floor,action,mode;uint64_t vt,dispatch;void(*body)(Cpu*);};
static const NZProfile nz_profiles[]={
 {3,4,2,7,3,0x7000ac2220ull,0x700016fc60ull,f_7000170500},
 {3,4,2,9,3,0x7000ac2220ull,0x700016fc60ull,f_7000171520},
 {1,2,3,8,1,0x7000ac23d8ull,0x70001729a0ull,f_70001740b0},
 {2,3,3,9,2,0x7000ac2588ull,0x7000175a20ull,f_7000177260},
 {4,6,4,6,5,0x7000ac2738ull,0x700017aac0ull,f_700017b340},
 {4,6,4,8,5,0x7000ac2738ull,0x700017aac0ull,f_700017c310},
 {5,5,3,6,4,0x7000ac28e8ull,0x700017e3b0ull,f_700017ec70},
 {5,5,3,8,4,0x7000ac28e8ull,0x700017e3b0ull,f_700017fc70},
 {5,5,3,9,4,0x7000ac28e8ull,0x700017e3b0ull,f_7000180230},
 {6,8,1,8,7,0x7000ac2a98ull,0x7000181d30ull,f_7000183410},
 {6,8,1,9,7,0x7000ac2a98ull,0x7000181d30ull,f_7000183a40},
 {7,7,5,3,6,0x7000ac2c48ull,0x7000185660ull,f_70001856e0}
};
static void nz_setup(unsigned index,unsigned rate){auto&p=nz_profiles[index];nz_allocation_cursor=0;memset(nz_allocations,0,sizeof nz_allocations);common_setup(0,rate,false);canonical_filter=false;nz_active_producer=0;nz_stores.clear();nz_stores.reserve(1000);memset(nz_profile_data,0,sizeof nz_profile_data);ST64((uintptr_t)boss+0x490,(uintptr_t)nz_profile_data);ST64((uintptr_t)boss+0x590,(uintptr_t)nz_profile_data);ST64((uintptr_t)boss,p.vt);ST32((uintptr_t)boss+0x148,p.kind);ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x194,1);ST32((uintptr_t)boss+0x19c,p.action);ST32((uintptr_t)boss+0x1a4,p.mode);ST32((uintptr_t)boss+0x1a8,0);ST32((uintptr_t)stage+0x18,p.night);ST32((uintptr_t)stage+0x1c,p.floor);
 for(unsigned off=0;off<0x200;off+=8)ST64(p.vt+off,0x7000000300ull);ST64(p.vt+0x128,p.dispatch);ST64(p.vt+0x130,p.kind==7?0x7000187700ull:0x7000197220ull);ST64(p.vt+0x138,0x7000000400ull);ST64(p.vt+0x48,0x7000000400ull);
 for(unsigned off=0x4b0;off<=0x4f0;off+=0x10){ST64((uintptr_t)boss+off,0x7000931b38ull);ST32((uintptr_t)boss+off+8,0);}
 if(index==11){ST64((uintptr_t)boss+0x508,0x7000ac2df8ull);ST64((uintptr_t)boss+0x510,0x7000931be8ull);ST32((uintptr_t)boss+0x518,15);ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)&~2u);ST32((uintptr_t)boss+0xf0,6);ST64(p.vt+0x48,0x7000000400ull);}
 ST64(0x7000cc9650ull,2);ST64(0x7000ccac88ull,2);ST32((uintptr_t)boss+0xf0,9);ST32((uintptr_t)boss+0xf4,index==11?14u:12u);ST32((uintptr_t)boss+0xf8,2);ST32((uintptr_t)boss+0x160,8);ST32((uintptr_t)boss+0x164,5);ST32((uintptr_t)boss+0x168,2);
 if(index==1)ST32((uintptr_t)boss+0x570,1);if(index==2)ST32((uintptr_t)boss+0x54c,1);if(index==3)ST32((uintptr_t)boss+0x554,1);if(index==8)ST32((uintptr_t)boss+0x560,1);
 memset(nz_clip_parent,0,sizeof nz_clip_parent);memset(nz_clip_controller,0,sizeof nz_clip_controller);memset(nz_clip_record,0,sizeof nz_clip_record);nz_clip_elapsed_bits=(uint32_t*)(nz_clip_record+4);ST64((uintptr_t)model_mem+0x468,(uintptr_t)nz_clip_parent);ST64((uintptr_t)nz_clip_parent+0x70,(uintptr_t)nz_clip_controller);ST16((uintptr_t)nz_clip_controller+0x64,1);ST16((uintptr_t)nz_clip_controller+0x66,0);ST16((uintptr_t)nz_clip_controller+0x24,0);ST64((uintptr_t)nz_clip_controller+8,(uintptr_t)nz_clip_record);
}
static void nz_producer(unsigned index,unsigned mode){auto&p=nz_profiles[index];nz_active_producer=index+1;Cpu c=cpu();c.x[1]=mode;p.body(&c);nz_active_producer=0;}
static void nz_frame(unsigned i){action_finished=value(*nz_clip_elapsed_bits)>=3.f;nz_producer(i,2);if(i==11){Cpu k=cpu();k.x[1]=2;k.x[30]=0x70001962c8ull;f_7000187700(&k);}*nz_clip_elapsed_bits=bits(value(*nz_clip_elapsed_bits)+dt);}
static void nz_legacy_carry(){
 for(unsigned profile=0;profile<4;profile++){common_setup(profile,30,false);ST32((uintptr_t)boss+0x10,0x172);unsigned branch=profile==0?1u:0u;ST32((uintptr_t)boss+0x1a8,branch);Cpu c=cpu();c.x[1]=3;four_profiles[profile].candidate(&c);assert((LD32((uintptr_t)boss+0x10)&32)&&LD32((uintptr_t)boss+0x1a8)==branch);printf("LEGACY mode3 profile%u carry branch%u flags%x\n",profile,branch,LD32((uintptr_t)boss+0x10));}
 for(unsigned kind:{8u,9u})for(unsigned branch:{1u,13u}){action4_setup(kind,30);ST32((uintptr_t)boss+0x10,0x172);ST32((uintptr_t)boss+0x1a8,branch);ST32((uintptr_t)boss+(kind==8?0x540:0x510),branch==1?(kind==8?1:2):(kind==8?4:5));Cpu c=cpu();c.x[1]=3;(kind==8?f_7000189880:f_700018c190)(&c);assert((LD32((uintptr_t)boss+0x10)&32)&&LD32((uintptr_t)boss+0x1a8)==branch);printf("LEGACY action4kind%u carry branch%u flags%x\n",kind,branch,LD32((uintptr_t)boss+0x10));}
}
static void nz_restore(const std::vector<unsigned char>&v){size_t at=0;for(auto span:{std::make_pair(action_environment,sizeof action_environment),std::make_pair(action_static,sizeof action_static),std::make_pair(boss,sizeof boss),std::make_pair(actor,sizeof actor),std::make_pair(component,sizeof component),std::make_pair(config,sizeof config),std::make_pair(point,sizeof point),std::make_pair(app,sizeof app),std::make_pair(stack_mem,sizeof stack_mem),std::make_pair(globals,sizeof globals),std::make_pair(manager,sizeof manager),std::make_pair(stage,sizeof stage),std::make_pair(model_mem,sizeof model_mem),std::make_pair(eye_node,sizeof eye_node),std::make_pair(sdk_view,sizeof sdk_view)}){memcpy(span.first,v.data()+at,span.second);at+=span.second;}assert(at==v.size());}
static unsigned nz_oracle_checks,nz_fresh,nz_pause_checks,nz_admitted;
static void nz_view_check(unsigned index){
 auto before=author();auto bytes=memory_copy();Cpu reference=cpu();f_original(&reference);auto expected=author();auto expected_bytes=memory_copy();nz_restore(bytes);
 uint32_t prior[16];memcpy(prior,sdk_view+0x20,64);Cpu c=cpu();last_admitted=0;f_7000196850(&c);auto actual=author();
 if(!high){assert(!last_admitted&&!memcmp(&reference,&c,sizeof c)&&memory_copy()==expected_bytes);++nz_oracle_checks;return;}unsigned flags=LD32((uintptr_t)boss+0x10),branch=LD32((uintptr_t)boss+0x1a8);
 if((flags&32)&&(branch==1||branch==13)){
  if(!last_admitted){fprintf(stderr,"NZ refuse index%u mode%u branch%u flags%x dt%f\n",index,LD32((uintptr_t)boss+0x1a4),branch,flags,dt);abort();}++nz_admitted;auto &np=nz_profiles[index];uint64_t expected_key=0xc000000000000000ull|((uint64_t)np.kind<<48)|((uint64_t)np.night<<32)|((uint64_t)np.floor<<24)|((uint64_t)np.action<<8)|branch;assert(last_decision.target==expected_key);
  auto want=last_decision.logical_update?expected:before;if(memcmp(&want,&actual,sizeof actual)){fprintf(stderr,"NZ ordered Source mismatch index%u tick%u branch%u\n",index,tick,branch);abort();}++nz_oracle_checks;
  if(!tick&&last_decision.fraction&&memcmp(prior,sdk_view+0x20,64))++nz_fresh;
 }
}
static void nz_ordered(){
 for(unsigned rate:{30u,60u,120u,240u,0u})for(unsigned i=0;i<12;i++){
  nz_setup(i,rate?rate:60);nz_producer(i,0);std::vector<unsigned>lines;unsigned need=(i==1||i==3||i==5||i==8||i==9)?2:1,after=0;bool born=false;
  for(unsigned frame=0;frame<20*(rate?rate:100);frame++){
   const float jitter[]={.003f,.007f,.013f,.019f};dt=rate?1.f/rate:jitter[frame%4];catherine_timing_publish(bits(dt));tick=actual_timing_tick();nz_frame(i);
   for(auto&w:nz_stores)if(std::find(lines.begin(),lines.end(),w.line)==lines.end())lines.push_back(w.line);
   unsigned branch=LD32((uintptr_t)boss+0x1a8);if((LD32((uintptr_t)boss+0x10)&32)&&(branch==1||branch==13))born=true;
   if(born){input_pose(float(frame%19)+catherine_timing_progress());if(i==11)ST32((uintptr_t)boss+0xf0,6);nz_view_check(i);if(lines.size()>=need&&++after>20)break;}
  }
  if(lines.size()!=need){fprintf(stderr,"NZ missing sites index%u rate%u have%zu need%u\n",i,rate,lines.size(),need);abort();}
 }
 assert(nz_oracle_checks>500&&nz_fresh>100);printf("NZ ordered Source%u admitted%u freshSDK%u PASS\n",nz_oracle_checks,nz_admitted,nz_fresh);
}
static void nz_pause_and_edges(){
 unsigned pauses=0,edges=0;
 for(unsigned i=0;i<12;i++){
  nz_setup(i,60);nz_producer(i,0);bool born=false;
  for(unsigned n=0;n<1200;n++){dt=1.f/60;catherine_timing_publish(bits(dt));tick=actual_timing_tick();nz_frame(i);if((LD32((uintptr_t)boss+0x10)&32)&&LD32((uintptr_t)boss+0x1a8)){input_pose(float(n%7));nz_view_check(i);if(last_admitted&&last_decision.fraction){born=true;break;}}}assert(born);
  uint32_t matrix[16];memcpy(matrix,sdk_view+0x20,64);auto old=author();
  for(unsigned n=0;n<4;n++){dt=0;catherine_timing_publish(0);tick=actual_timing_tick();nz_frame(i);nz_view_check(i);auto now=author();assert(!memcmp(&old,&now,sizeof old)&&!memcmp(matrix,sdk_view+0x20,64));++pauses;}
  dt=1.f/60;catherine_timing_publish(bits(dt));tick=actual_timing_tick();nz_view_check(i);++edges;
  ST32((uintptr_t)boss+0x320,bits(.75f));catherine_timing_publish(bits(dt));tick=actual_timing_tick();nz_view_check(i);assert(last_decision.fraction==0);++edges;
  // Actual action cleanup carries branch into actual common exit->idle.
  ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)|8u);ST32((uintptr_t)boss+0x1a0,2);Cpu leave=cpu();f_7000196010(&leave);assert(LD32((uintptr_t)boss+0x19c)==2);if(LD32((uintptr_t)boss+0x10)&32){assert(LD32((uintptr_t)boss+0x190)==0&&!last_admitted);catherine_timing_publish(bits(dt));tick=actual_timing_tick();use_common_reset=true;leave=cpu();f_7000196010(&leave);use_common_reset=false;assert(LD32((uintptr_t)boss+0x190)==1&&last_admitted&&(last_decision.target&0xc000000000000000ull)==0xc000000000000000ull);++edges;}
 }
 printf("NZ dt0 actualproducer%u resume/gain/carry%u PASS\n",pauses,edges);
}
static void nz_establish_first(unsigned index){nz_setup(index,60);nz_producer(index,0);for(unsigned n=0;n<1200;n++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();nz_frame(index);if((LD32((uintptr_t)boss+0x10)&32)&&LD32((uintptr_t)boss+0x1a8)){Cpu c=cpu();f_7000196850(&c);assert(last_admitted);return;}}abort();}
static void nz_fallbacks(){unsigned checked=0;for(unsigned variant=0;variant<16;variant++){
 nz_establish_first(0);uint64_t fpcr=0;
 if(variant==0)native_on=0;if(variant==1)legacy=1;if(variant==2)fpcr=1ull<<22;
 if(variant==3)ST32((uintptr_t)boss+0x148,99);if(variant==4)ST32((uintptr_t)stage+0x1c,3);if(variant==5)ST32((uintptr_t)boss+0x19c,1);if(variant==6)ST32((uintptr_t)boss+0x19c,10);if(variant==7)ST32((uintptr_t)boss+0x1a8,5);
 if(variant==8)ST64((uintptr_t)boss+0x20,0);if(variant==9)ST64((uintptr_t)model_mem,0x1111);if(variant==10)ST64((uintptr_t)stage,0x1111);if(variant==11)ST64((uintptr_t)manager,0x1111);if(variant==12)ST32((uintptr_t)boss+0x190,0);if(variant==13)ST32((uintptr_t)boss+0x194,0);
 if(variant==14){clock_override=true;fake_clock=bits(dt);}if(variant==15){clock_override=true;fake_clock=(1ull<<32)|bits(-.01f);dt=-.01f;}
 auto before=memory_copy();Cpu a=cpu();a.fpcr=fpcr;f_original(&a);auto expected=memory_copy();nz_restore(before);Cpu b=cpu();b.fpcr=fpcr;last_admitted=0;f_7000196850(&b);if(last_admitted||memcmp(&a,&b,sizeof a)||memory_copy()!=expected){fprintf(stderr,"NZ fallback mismatch%u admission%u\n",variant,last_admitted);abort();}clock_override=false;++checked;
 }printf("NZ fullSourcefallback%u PASS\n",checked);}
static void nz_legacy_keys(){unsigned count=0;for(unsigned profile=0;profile<4;profile++){common_setup(profile,60,false);ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x10,0x172);ST32((uintptr_t)boss+0x1a8,profile==0?1:0);for(unsigned k=0;k<4;k++)ST32((uintptr_t)boss+0x1d0+k*4,bits(.1f));catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_7000196850(&c);assert(last_admitted);uint64_t want=0x8000000000000000ull|((uint64_t)(profile<2?8:9)<<32)|(profile%2?5:3);assert(last_decision.target==want);++count;}
 for(unsigned kind:{8u,9u})for(unsigned branch:{1u,13u}){action4_setup(kind,60);ST32((uintptr_t)boss+0x10,0x172);ST32((uintptr_t)boss+0x1a8,branch);ST32((uintptr_t)boss+(kind==8?0x540:0x510),branch==1?(kind==8?1:2):(kind==8?4:5));for(unsigned k=0;k<4;k++)ST32((uintptr_t)boss+0x1d0+k*4,bits(.1f));catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_7000196850(&c);assert(last_admitted&&last_decision.target==(0x8000000000000000ull|((uint64_t)kind<<32)|(4ull<<8)|branch));++count;}
 common_setup(4,60,false);ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x10,0x172);catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_7000196850(&c);assert(last_admitted&&last_decision.target==LD64((uintptr_t)boss+0x6b8));++count;printf("NZ unchangedlegacykeys%u PASS\n",count);}
static void nz_legacy_idle_carry(){unsigned checked=0;for(unsigned profile=0;profile<4;profile++){common_setup(profile,60,false);nz_bind_clip();ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x10,0x17a);ST32((uintptr_t)boss+0x1a0,2);ST32((uintptr_t)boss+0x1a8,profile==0?1:0);for(unsigned k=0;k<4;k++)ST32((uintptr_t)boss+0x1d0+k*4,bits(.1f));Cpu c=cpu();f_7000196010(&c);assert(LD32((uintptr_t)boss+0x19c)==2&&LD32((uintptr_t)boss+0x190)==0);catherine_timing_publish(bits(dt));tick=actual_timing_tick();use_common_reset=true;c=cpu();f_7000196010(&c);use_common_reset=false;assert(LD32((uintptr_t)boss+0x190)==1&&last_admitted&&(last_decision.target&0xc000000000000000ull)==0xc000000000000000ull);++checked;}printf("LEGACY actualcommon idlecarry%u PASS\n",checked);}
int main(){setvbuf(stdout,nullptr,_IONBF,0);load_constants();nz_legacy_idle_carry();nz_legacy_keys();nz_fallbacks();nz_ordered();nz_pause_and_edges();nz_legacy_carry();for(unsigned i=0;i<12;i++){nz_setup(i,30);auto&p=nz_profiles[i];printf("NZ index%u kind%u action%u mode0\n",i,p.kind,p.action);nz_producer(i,0);std::vector<unsigned>lines;unsigned need=(i==1||i==3||i==5||i==8||i==9)?2:1;for(unsigned n=0;n<450;n++){catherine_timing_publish(bits(dt));tick=actual_timing_tick();nz_frame(i);for(auto&w:nz_stores)if(std::find(lines.begin(),lines.end(),w.line)==lines.end())lines.push_back(w.line);if(lines.size()>=need)break;}printf(" sites%zu needed%u branch%u flags%x\n",lines.size(),need,LD32((uintptr_t)boss+0x1a8),LD32((uintptr_t)boss+0x10));ST32((uintptr_t)boss+0x10,LD32((uintptr_t)boss+0x10)|8u);ST32((uintptr_t)boss+0x1a0,2);Cpu leave=cpu();f_7000196010(&leave);printf(" mode3/idle%u carry branch%u flags%x\n",LD32((uintptr_t)boss+0x19c),LD32((uintptr_t)boss+0x1a8),LD32((uintptr_t)boss+0x10));}assert(nz_actual_parent_dispatches>0&&nz_authored_parent_dispatches==0);printf("PARENT actualdefault%u authored%u PASS\n",nz_actual_parent_dispatches,nz_authored_parent_dispatches);return 0;}
