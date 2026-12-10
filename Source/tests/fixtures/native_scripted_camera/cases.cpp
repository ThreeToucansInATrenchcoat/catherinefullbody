static unsigned active_profile;
static unsigned char model_mem[0x600],eye_node[0x200],sdk_view[0x200],physics_root[0x78300];static uint64_t physics_pointer=(uintptr_t)physics_root;static float source_unit=150.f;
static void script_setup(float desired_y,float start_y){
 memset(manager,0,sizeof manager);memset(stage,0,sizeof stage);memset(model_mem,0,sizeof model_mem);setup(0,0);axis_x=axis_y=0;ST64(0x7000ccac98ull,(uintptr_t)&source_unit);ST64(0x7000ccac90ull,(uintptr_t)&physics_pointer);ST64((uintptr_t)physics_root+0x78260,(uintptr_t)physics_root);memset(eye_node,0,sizeof eye_node);memset(sdk_view,0,sizeof sdk_view);ST64(0x7000cc9090ull,1);ST64(0x7000cc9080ull,2);
 ST64((uintptr_t)component+0x198,(uintptr_t)eye_node);ST64((uintptr_t)component+0x290,(uintptr_t)sdk_view);ST32((uintptr_t)component+0x3ac,bits(1));ST32((uintptr_t)component+0x2f4,bits(1));
 for(unsigned i=0;i<4;++i)ST32((uintptr_t)eye_node+0x20+i*16+i*4,bits(1));
 ST64((uintptr_t)boss,0x7000ac34e0ull);ST64((uintptr_t)model_mem,0x70009f5a10ull);ST64((uintptr_t)boss+0x20,(uintptr_t)model_mem);ST32((uintptr_t)boss+0x148,13);
 ST64((uintptr_t)manager,0x7000ad96e0ull);ST64((uintptr_t)stage,0x7000ad96e0ull);
 ST32((uintptr_t)stage+0x18,10);ST32((uintptr_t)stage+0x1c,4);
 ST32((uintptr_t)boss+0x10,0x170);ST32((uintptr_t)boss+0x1a4,10);
 ST32((uintptr_t)boss+0x190,1);ST32((uintptr_t)boss+0x194,1);ST32((uintptr_t)boss+0x19c,8);ST32((uintptr_t)boss+0x6b0,1);ST64((uintptr_t)boss+0x6b8,0x12345678ull);
 ST32((uintptr_t)boss+0x310,bits(1200));ST32((uintptr_t)boss+0x314,bits(desired_y));ST32((uintptr_t)boss+0x318,bits(750));ST32((uintptr_t)boss+0x320,bits(.5f));
 ST32((uintptr_t)boss+0x360,bits(100));ST32((uintptr_t)boss+0x364,bits(start_y+300));ST32((uintptr_t)boss+0x368,bits(-1000));
 ST32((uintptr_t)boss+0x380,bits(0));ST32((uintptr_t)boss+0x384,bits(start_y));ST32((uintptr_t)boss+0x388,bits(0));
 if(active_profile){unsigned kind=active_profile<=2?8:9,action=(active_profile&1)?3:5;
 ST64((uintptr_t)boss,kind==8?0x7000ac2e20ull:0x7000ac2fd0ull);ST32((uintptr_t)boss+0x148,kind);ST32((uintptr_t)boss+0x19c,action);
 ST32((uintptr_t)stage+0x18,9);ST32((uintptr_t)stage+0x1c,kind==8?5:6);
 ST32((uintptr_t)boss+(action==3?0x508:kind==8?0x610:0x5e0),kind==8&&action==3?1:2);ST64((uintptr_t)boss+0x6b8,0);ST32((uintptr_t)boss+0x1a4,8);ST32((uintptr_t)boss+0x320,bits(active_profile==1?2.f:1.f));
 }
 catherine_scripted_boss_camera_reset((uintptr_t)boss);
}
struct Author{uint32_t words[7],flags;};
static Author author(){Author a{};memcpy(a.words,boss+0x360,16);memcpy(a.words+4,boss+0x380,12);a.flags=LD32((uintptr_t)boss+0x10);return a;}
static std::vector<Author> reference(float desired,float initial){
 high=0;dt=1.f/30;legacy=0;native_on=1;layout=2;catherine_timing_publish(0);script_setup(desired,initial);std::vector<Author> a;
 for(unsigned i=0;i<10000;++i){catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();f_original(&c);a.push_back(author());if(a.back().flags&0x400)return a;}
 fprintf(stderr,"Source reference failed finite case\n");abort();
}
static unsigned comparisons,curves,paused,source_ticks,held_matrix_fresh;
static void trajectory(unsigned rate,float desired,float initial,bool uneven){
 auto ref=reference(desired,initial);high=0;catherine_timing_publish(0);high=rate>30;native_on=1;legacy=0;layout=2;script_setup(desired,initial);unsigned n=0,frames=0,updates=0;double elapsed=0;
 Author last=author();uint32_t previous_matrix[16];memcpy(previous_matrix,sdk_view+0x20,64);
 for(unsigned i=0;i<20000;++i){
  const float jitter[]={.003f,.007f,.013f,.019f};dt=uneven?jitter[i%4]:1.f/rate;ST32((uintptr_t)app+0x68,bits(dt));ST32((uintptr_t)app+0x70,bits(dt));
  catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();unsigned mx=__builtin_ia32_stmxcsr();f_candidate(&c);(void)mx;
  ++frames;elapsed+=dt;Author a=author();
  if(tick){assert(n<ref.size());if(memcmp(&a,&ref[n],sizeof a)){fprintf(stderr,"author mismatch rate%u uneven%u desired%.9g initial%.9g n%u y%08x ref%08x flags%x/%x\n",rate,uneven,desired,initial,n,a.words[5],ref[n].words[5],a.flags,ref[n].flags);abort();}++n;++source_ticks;}
  else {assert(!memcmp(&a,&last,sizeof a));if(last_admitted&&memcmp(previous_matrix,sdk_view+0x20,64))++held_matrix_fresh;}
  memcpy(previous_matrix,sdk_view+0x20,64);if(last_admitted){assert(!memcmp(sink_eye+4,last_decision.render,16));assert(!memcmp(sink_target,last_decision.render+4,12));}for(unsigned k=0;k<16;++k)assert(isfinite(value(LD32((uintptr_t)sdk_view+0x20+k*4))));
  assert(!memcmp(eye_node+0xa0,component+0x2b0,12));
  if(frames>2 && (sink_target[1]!=last.words[5]))++updates;
  last=a;++comparisons;
  if(i==5&&rate>30){uint32_t eye[8],target[3];memcpy(eye,sink_eye,32);memcpy(target,sink_target,12);Author before=author();float save=dt;dt=0;ST32((uintptr_t)app+0x68,0);ST32((uintptr_t)app+0x70,0);
   for(unsigned j=0;j<9;++j){catherine_timing_publish(0);tick=actual_timing_tick();Cpu c=cpu();f_candidate(&c);Author after=author();assert(!memcmp(&before,&after,sizeof before));assert(!memcmp(eye,sink_eye,32));assert(!memcmp(target,sink_target,12));++paused;}
   dt=save;
  }
  if(a.flags&0x400)break;
 }
 assert(n==ref.size());printf("split,%u,%u,%.9g,%.9g,%u,%u,%.12g,%u\n",rate,uneven,desired,initial,frames,n,elapsed,updates);++curves;
}

static void coupled(unsigned rate,bool candidate){
 high=0;catherine_timing_publish(0);high=rate>30;native_on=1;legacy=0;layout=2;dt=1.f/rate;script_setup(1500,0);
 ST32((uintptr_t)boss+0x6f0,bits(5));ST32((uintptr_t)boss+0x6f4,bits(3));
 unsigned ticks=0,transition=0;
 for(unsigned i=0;i<10000;++i){catherine_timing_publish(bits(dt));tick=actual_timing_tick();ticks+=tick;
  Cpu c=cpu();c.x[1]=2;if(candidate)f_action8_candidate(&c);else f_action8_original(&c);
  if(LD32((uintptr_t)boss+0x6b0)==3){transition=i+1;break;}
  c=cpu();if(candidate)f_candidate(&c);else f_original(&c);
 }
 assert(transition);printf("coupled,%s,%u,%u,%u,%.12g\n",candidate?"split":"current",rate,transition,ticks,(double)transition/rate);
 if(candidate)assert(ticks==144);
}

struct FullShot{Cpu cpu;std::vector<unsigned char> bytes;std::vector<uint64_t> calls;unsigned mx;};
static std::vector<unsigned char> memory_copy(){std::vector<unsigned char> v;
 for(auto span:{std::make_pair(action_environment,sizeof action_environment),std::make_pair(action_static,sizeof action_static),std::make_pair(boss,sizeof boss),std::make_pair(actor,sizeof actor),std::make_pair(component,sizeof component),std::make_pair(config,sizeof config),std::make_pair(point,sizeof point),std::make_pair(app,sizeof app),std::make_pair(stack_mem,sizeof stack_mem),std::make_pair(globals,sizeof globals),std::make_pair(manager,sizeof manager),std::make_pair(stage,sizeof stage),std::make_pair(model_mem,sizeof model_mem),std::make_pair(eye_node,sizeof eye_node),std::make_pair(sdk_view,sizeof sdk_view)})v.insert(v.end(),span.first,span.first+span.second);return v;}
static FullShot fallback_shot(bool candidate,unsigned variant,unsigned control_layout,unsigned axes){
 high=0;catherine_timing_publish(0);native_on=1;legacy=0;layout=control_layout;clock_override=false;dt=1.f/60;script_setup(1500,0);high=1;uint64_t fpcr=0;
 switch(variant){
 case 0:high=0;dt=1.f/30;break;case 1:native_on=0;break;case 2:legacy=1;break;case 3:ST64((uintptr_t)boss,0x7000ac0000ull);break;
 case 4:ST64((uintptr_t)stage,0x7000ad0000ull);break;case 5:ST32((uintptr_t)stage+0x18,11);break;case 6:ST8((uintptr_t)stage+0x28,1);break;case 7:ST32((uintptr_t)stage+0x494,1);break;
 case 8:ST32((uintptr_t)boss+0x19c,7);break;case 9:ST32((uintptr_t)boss+0x190,0);break;case 10:ST64((uintptr_t)model_mem,0x7000000000ull);break;case 11:ST64((uintptr_t)boss+0x20,0);break;
 case 12:clock_override=true;fake_clock=bits(dt);break;case 13:clock_override=true;fake_clock=(123ull<<32)|bits(1.f/120);break;case 14:dt=-.001f;break;case 15:dt=NAN;break;case 16:dt=.101f;break;
 case 17:fpcr=1ull<<22;break;case 18:fpcr=1ull<<24;break;case 19:fpcr=1ull<<25;break;case 20:ST32((uintptr_t)boss+0x10,0x150);break;case 21:ST32((uintptr_t)stage+0x1c,3);break;case 22:ST32((uintptr_t)boss+0x6b0,5);break;
 }
 axis_x=axes?124:0;axis_y=axes?-125:0;ST32((uintptr_t)app+0x68,bits(dt));ST32((uintptr_t)app+0x70,bits(dt));catherine_timing_publish(bits(dt));tick=actual_timing_tick();Cpu c=cpu();c.fpcr=fpcr;scripted_guest_accesses=0;
 if(candidate)f_candidate(&c);else f_original(&c);
 if(candidate&&(variant==0||variant==1||variant==20))assert(scripted_guest_accesses==0);
 FullShot out{c,memory_copy(),ledger,__builtin_ia32_stmxcsr()};clock_override=false;return out;
}
static unsigned full_exact_checks,pure_evaluation_checks;
static void full_fallbacks(){
 for(unsigned variant=0;variant<23;++variant)for(unsigned control_layout:{0u,1u,2u,3u,4u})for(unsigned axes:{0u,1u}){
  auto a=fallback_shot(false,variant,control_layout,axes),b=fallback_shot(true,variant,control_layout,axes);
  if(variant==8||variant==22){uint32_t action=variant==8?7u:8u;assert(last_admitted&&last_decision.target==(0xc000000000000000ull|(13ull<<48)|(10ull<<32)|(4ull<<24)|((uint64_t)action<<8)));continue;}
  if(memcmp(&a.cpu,&b.cpu,sizeof(Cpu))||a.bytes!=b.bytes||a.calls!=b.calls||a.mx!=b.mx){fprintf(stderr,"fallback mismatch variant%u layout%u axes%u cpu%d memory%d calls%d mx%d\n",variant,control_layout,axes,memcmp(&a.cpu,&b.cpu,sizeof(Cpu)),a.bytes!=b.bytes,a.calls!=b.calls,a.mx!=b.mx);abort();}++full_exact_checks;
 }
}
static void pure_evaluator(){
 uint32_t current[7]={bits(100),bits(300),bits(-1000),0,0,0,0},desired[7]={bits(1200),bits(1500),bits(750),0,bits(1200),bits(1500),bits(750)},base[4]={bits(.05f),bits(.1f),bits(.1f),bits(.1f)};
 Cpu c=cpu();c.fpsr=0x0800009f;c.fpcr=0;Cpu saved=c;uint32_t reference[7]={};unsigned original_mx=__builtin_ia32_stmxcsr();
 for(unsigned round=0;round<4;++round)for(unsigned denorm:{0u,0x40u,0x8000u,0x8040u})for(float fraction:{0.f,.125f,.5f,.875f}){
  unsigned host=0x1f80u|(round<<13)|denorm|0x21u;__builtin_ia32_ldmxcsr(host);uint32_t out[7];scripted_guest_accesses=0;scripted_fixture_evaluate(&c,current,desired,base,bits(.5f),fraction,out);
  assert(!memcmp(&c,&saved,sizeof c));assert(__builtin_ia32_stmxcsr()==host);assert(scripted_guest_accesses==0);if(fraction==0)assert(!memcmp(out,current,28));
  __builtin_ia32_ldmxcsr(0x1f80u);scripted_fixture_evaluate(&c,current,desired,base,bits(.5f),fraction,reference);assert(!memcmp(out,reference,28));++pure_evaluation_checks;
 }
 __builtin_ia32_ldmxcsr(original_mx);
}
#include "edge_oracle.cpp"
extern "C" unsigned scripted_fixture_cold_owner(void);
#include "four_cases.cpp"
int main(){load_constants();four_entries();four_clear_and_scope();four_finish_edges();high=1;native_on=1;assert(!scripted_fixture_cold_owner());
 for(float desired:{1.f,1.0001f,2.f,10.f,100.f,1500.f,18000.f,30000.f,100000.f,1000000.f})for(float relative:{1.f,.5f,.001f})for(unsigned rate:{30u,60u,120u,240u})trajectory(rate,desired,desired*(1.f-relative),false);
 for(unsigned rate:{60u,120u,240u})trajectory(rate,30000.f,0,true);
 for(unsigned rate:{30u,60u,120u,240u})for(bool candidate:{false,true})coupled(rate,candidate);
 full_fallbacks();pure_evaluator();lifecycle_edges();oracle_vectors();tiny_edges();
 for(active_profile=1;active_profile<=4;++active_profile)for(unsigned rate:{30u,60u,120u,240u})trajectory(rate,1500,0,false);active_profile=0;assert(held_matrix_fresh>10000);assert(disabled_hook_reads==0&&qa_native_actor_count.load()==0&&qa_native_class9_calls.load()==0&&qa_native_boss_event_count.load()==0&&native_environment_updates.load()==0);
 printf("PASS curves%u comparisons%u ticks%u pause%u privateCpu%u matrixSinks%u heldFresh%u fullExact%u pureEval%u lifecycle%u oracleRows%u\n",curves,comparisons,source_ticks,paused,private_cpu_checks,matrix_sink_checks,held_matrix_fresh,full_exact_checks,pure_evaluation_checks,lifecycle_checks,oracle_rows);
}
