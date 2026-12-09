static unsigned policy_reads,clock_reads;static bool bar_policy=true;extern "C" int harness_bar_policy(){++policy_reads;return bar_policy;}
extern "C" uint64_t harness_bar_clock(){++clock_reads;return catherine_announcement_frame_clock();}
static const char*edge="";static unsigned edge_controls;static FILE*math_wire;
extern "C" void harness_set_epoch(unsigned);
void fixture_native_bar_tag(uint64_t batch,uint64_t quad,uint64_t caller,const uint32_t*words){if(!strcmp(edge,"wrong-batch"))catherine_native_bar_alloc(batch+8,quad);if(!strcmp(edge,"wrong-words")){uint32_t bad[4];memcpy(bad,words,16);++bad[caller==0x700006c518ull?1:0];catherine_native_bar_tag(batch,quad,caller,bad);}else catherine_native_bar_tag(batch,quad,caller,words);}
static unsigned total,changed,corner_checks,off_exact,held_pairs,full_sequences;
static float ff(float x){volatile float v=x;return v;}
static unsigned low_oracle(unsigned a,unsigned enable,float p,bool variable){
 if(!variable)return 0;
 float n=ff(float(a)+ff(p*(enable==1?15.f:-5.f)));if(n<0)n=0;if(n>153)n=153;
 float v=ff(n/255.f);v=ff(v*1.f);v=ff(v*255.f);return(unsigned)v;
}
static void run_frame(Cpu*c,bool fresh){
 if(fresh&&(!strcmp(edge,"nested")||!strcmp(edge,"flood")))for(unsigned i=0;i<(!strcmp(edge,"flood")?40u:1u);i++)catherine_native_bar_begin(c,(uintptr_t)m.bar_ref);
 if(fresh)bar_06c670_new(c);else bar_06c670_old(c);
 if(fresh){unsigned a=accesses,b=clock_reads,d=policy_reads,csr=_mm_getcsr();Cpu before=*c;assert(catherine_native_bar_bits(c,1,2,99,3,0,0,0xaabbccdd)==0xaabbccdd);assert(a==accesses&&b==clock_reads&&d==policy_reads&&csr==_mm_getcsr()&&!memcmp(c,&before,sizeof before));}
 if(!strcmp(edge,"retire")){if(fresh)bar_06c810_new(c);else bar_06c810_old(c);}
 if(!strcmp(edge,"reuse")&&fresh){catherine_native_bar_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);catherine_native_bar_alloc((uintptr_t)m.batch,(uintptr_t)m.extra_quads[0]);}
 if(!strcmp(edge,"custom-indices")){static uint16_t idx[6]={0,1,2,2,3,0};put(m.quad,0x18,(uintptr_t)idx);put(m.extra_quads[0],0x18,(uintptr_t)idx);}
 if(!strcmp(edge,"factor-half"))put(m.batch,0x50,.5f);
 if(!strcmp(edge,"factor-next"))put(m.batch,0x50,0x3f800001u);
 if(!strcmp(edge,"alpha-change")){put(m.vertices[2],0x34,.75f);put(m.extra_vertices[0][3],0x34,.75f);}
 if(!strcmp(edge,"job-change"))put(m.bar_job,0x150,0ull);
 if(!strcmp(edge,"mode-change"))put(m.d,0xb98,9u);
 if(m.primitive_cursor){c->x[0]=(uintptr_t)m.batch;c->x[1]=3;c->x[30]=0x700007d39cull;if(fresh)bar_084720_new(c);else bar_084720_old(c);}
}
static unsigned compare_frame(unsigned pre,unsigned enable,unsigned gate,unsigned mode,unsigned pipeline,unsigned fp,unsigned legacy,bool admit,unsigned frame){
 setup(pre,enable,gate,mode,pipeline);m.legacy=legacy;uint64_t handle=(uintptr_t)m.bar_ref;
 if(!strcmp(edge,"tiny-handle"))handle=0x51000000;
 if(!strcmp(edge,"tiny-job"))put(m.bar_ref,8,0x52000000ull);
 if(!strcmp(edge,"tiny-root"))m.lounge_holder=0x53000000ull;
 if(!strcmp(edge,"root-unpublished"))m.lounge_holder=0;
 if(!strcmp(edge,"actor-type"))put(m.lounge,0x80,0ull);
 Memory before=m;Cpu a=initial(0x700009e1a0ull,fp);a.x[0]=handle;rt_fpcr_sync(&a);ledger.clear();memory_trace.clear();write_trace.clear();run_frame(&a,false);Memory expected=m;auto calls=ledger;auto trace=memory_trace;auto writes=write_trace;unsigned csr=_mm_getcsr();unsigned post=LD32((uintptr_t)m.d+0xb9c);
 m=before;Cpu b=initial(0x700009e1a0ull,fp);b.x[0]=handle;rt_fpcr_sync(&b);ledger.clear();memory_trace.clear();write_trace.clear();run_frame(&b,true);++total;assert(write_trace==writes);
 if(memcmp(&a,&b,sizeof a)||calls!=ledger||csr!=_mm_getcsr()){fprintf(stderr,"CPU/ledger/MXCSR frame%u\n",frame);abort();}
 unsigned actually_changed=0;
 if(admit&&mode==0&&pipeline==0&&m.primitive_cursor==2){
  const unsigned host=_mm_getcsr();_mm_setcsr(0x1f80);
  const float p=catherine_timing_progress();
  for(unsigned role=0;role<2;role++)for(unsigned k=0;k<4;k++){
   bool variable=role==0?(k==1||k==2):(k==0||k==3);unsigned i=role*4+k;
   unsigned want=low_oracle(post,enable,p,variable);
   // p0 must retain the actual Source pack, not manufacture another endpoint.
   if(!p)want=expected.submitted[16*i+12];
   if(want!=expected.submitted[16*i+12])++actually_changed;
   uint32_t record[8]={post,enable,bits(p),unsigned(variable),fp,expected.submitted[16*i+12],m.submitted[16*i+12],want};assert(fwrite(record,sizeof record,1,math_wire)==1);
   expected.submitted[16*i+12]=(unsigned char)want;
   size_t offset=(uintptr_t)m.vbase-(uintptr_t)&m+16*i+12;assert(offset<sizeof m);
   ((unsigned char*)&expected)[offset]=(unsigned char)want;
   ++corner_checks;
  }
  _mm_setcsr(host);
 }
 if(memcmp(&m,&expected,sizeof m)){
  for(unsigned i=0;i<sizeof m;i++)if(((unsigned char*)&m)[i]!=((unsigned char*)&expected)[i]){fprintf(stderr,"memory frame%u +%u actual%u expected%u post%u p%g admit%d\n",frame,i,((unsigned char*)&m)[i],((unsigned char*)&expected)[i],post,catherine_timing_progress(),admit);break;}abort();
 }
 changed+=actually_changed;
 if(!bar_policy||!high){assert(memory_trace==trace);++off_exact;}
 return post;
}
int main(){
 math_wire=fopen("math.bin","wb");assert(math_wire);
 // Empty/unmatched fast return before guest, clock or policy. Poisoned arguments
 // are deliberately tiny; preserved Cpu and host environment are mandatory.
 catherine_native_bar_retire();Cpu tiny=initial(0,0);auto before_cpu=tiny;unsigned before_access=accesses,csr=_mm_getcsr(),before_clock=clock_reads,before_policy=policy_reads;assert(catherine_native_bar_bits(&tiny,1,2,99,3,0xffffffff,0,0x12345678)==0x12345678);assert(accesses==before_access&&!memcmp(&tiny,&before_cpu,sizeof tiny)&&csr==_mm_getcsr()&&before_clock==clock_reads&&before_policy==policy_reads);
 for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned fp:{0u,0x400000u,0x800000u,0xc00000u,0x1000000u,0x2000000u})for(unsigned policy:{0u,1u})for(unsigned pipeline:{0u,1u})for(unsigned pattern:{0u,1u,2u}){
  if(getenv("BAR_FAST")&&(fps!=60||fp||!policy||pipeline||pattern!=2))continue;
  catherine_native_bar_retire();high=fps>30;bar_policy=policy;catherine_timing_publish(bits(.2f));unsigned age=0,last_enable=1;bool armed=false;
  for(unsigned frame=0;frame<180;frame++){
   unsigned enable=frame<70?1:0;float dt=1.f/fps;
   if(pattern==1)dt*=frame%3==0?.55f:frame%3==1?1.35f:1.1f;
   if(pattern==2&&frame>=45&&frame<50)dt=0;
   if(pattern==2&&frame==100)dt=.2f;
   catherine_timing_publish(bits(dt));unsigned tick=catherine_timing_tick();
   if(enable!=last_enable)armed=false;
   if(!high||!policy||(fp&0xc00000u)||dt<0||dt>.1f)armed=false;
   else if(tick&&dt>0)armed=true;
   bool admit=armed&&high&&policy&&!(fp&0xc00000u)&&dt<=.1f;
   age=compare_frame(age,enable,1,0,pipeline,fp,0,admit,frame);
   last_enable=enable;
  }
 }
 // Unknown modes and legacy remain wholly original, including all guest stack.
 for(unsigned mode:{0u,1u,2u,9u})for(unsigned legacy:{0u,1u})for(unsigned gate:{0u,1u,2u,3u,4u}){
  catherine_native_bar_retire();high=true;bar_policy=true;catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));compare_frame(60,1,gate,mode,0,0,legacy,mode==0&&!legacy,999);
 }
 for(const char*name:{"retire","reuse","wrong-batch","wrong-words","custom-indices","factor-half","factor-next","alpha-change","job-change","mode-change","nested","flood","tiny-handle","tiny-job","tiny-root","root-unpublished","actor-type"}){
  catherine_native_bar_retire();high=true;bar_policy=true;edge="";catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned a=compare_frame(0,1,1,0,0,0,0,true,1000);
  edge=name;catherine_timing_publish(bits(.007f));a=compare_frame(a,1,1,0,0,0,0,false,1001);++edge_controls;edge="";
  catherine_timing_publish(bits(.001f));compare_frame(a,1,1,0,0,0,0,!strcmp(name,"reuse"),1002);++edge_controls;
  catherine_timing_publish(bits(.04f));compare_frame(a,1,1,0,0,0,0,true,1003);++edge_controls;
 }
 // The observed real held reversal at153 remains original until next tick.
 catherine_native_bar_retire();high=true;bar_policy=true;catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned age=compare_frame(150,1,1,0,0,0,0,true,2000);assert(age==153);
 catherine_timing_publish(bits(.007f));assert(!catherine_timing_tick());age=compare_frame(age,0,1,0,0,0,0,false,2001);
 catherine_timing_publish(bits(.03f));assert(catherine_timing_tick());age=compare_frame(age,0,1,0,0,0,0,true,2002);edge_controls+=3;
 // Actual publisher epoch-gap/rewind, and external Source scalar movement.
 for(unsigned kind=0;kind<3;kind++){
  catherine_native_bar_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));age=compare_frame(0,1,1,0,0,0,0,true,2100);
  unsigned epoch=catherine_announcement_frame_clock()>>32;
  if(kind<2)harness_set_epoch(kind==0?epoch+3:epoch-10);
  catherine_timing_publish(bits(.007f));assert(!catherine_timing_tick());compare_frame(kind==2?88:age,1,1,0,0,0,0,false,2101);++edge_controls;
 }
 for(unsigned dt:{0u,0x7fc00000u,0x7f800000u,0xba83126fu,0x3d99999au}){
  catherine_native_bar_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));age=compare_frame(0,1,1,0,0,0,0,true,2200);
  catherine_timing_publish(dt);compare_frame(age,1,1,0,0,0,0,dt==0||dt==0x3d99999au,2201);++edge_controls;
 }
 for(unsigned fps:{30u,60u,120u,240u,1000u}){
  catherine_native_bar_retire();high=fps>30;bar_policy=true;catherine_timing_publish(bits(.2f));unsigned age=0,author_ticks=0,last_enable=1;bool armed=false;std::vector<unsigned>seq={0};
  for(unsigned frame=0;author_ticks<64;frame++){
   assert(frame<3000);catherine_timing_publish(bits(1.f/fps));unsigned tick=catherine_timing_tick();author_ticks+=tick;
   unsigned enable=author_ticks<=24;if(enable!=last_enable)armed=false;if(high&&tick)armed=true;
   age=compare_frame(age,enable,1,0,0,0,0,high&&armed,3000+frame);if(age!=seq.back())seq.push_back(age);last_enable=enable;
  }
  std::vector<unsigned>want={0};for(unsigned a=15;a<=150;a+=15)want.push_back(a);want.push_back(153);for(int a=148;a>0;a-=5)want.push_back(a);want.push_back(0);assert(seq==want);++full_sequences;
 }
 assert(changed&&corner_checks&&off_exact);
 fclose(math_wire);printf("{\"passed\":true,\"actual_callback_pairs\":%u,\"native_changed_alpha_bytes\":%u,\"independent_corner_oracles\":%u,\"disabled_full_access_trace_pairs\":%u,\"edge_controls\":%u,\"full_43_value_sequences\":%u,\"CPU_guest_stack_RGB_geometry_indices_RNG_call_ledger_MXCSR\":\"exact except final packed alpha bytes\"}\n",total,changed,corner_checks,off_exact,edge_controls,full_sequences);
}
