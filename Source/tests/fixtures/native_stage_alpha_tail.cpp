static unsigned cases,cpu_bad,mem_bad,ledger_bad,rgb_bad,descriptor_bad,off_read_bad,init_cases,controls,control_bad,changed_vertices,zero_regressions,zero_holds;
static uint64_t caller=0x70002219c4ull;static FILE*tracefile;
static void compare_memory(const Memory&a,const Memory&b){
 const unsigned char*x=(const unsigned char*)&a,*y=(const unsigned char*)&b;
 for(size_t i=0;i<sizeof a;++i)if(x[i]!=y[i]){bool allowed=false;for(unsigned k=0;k<4;++k)allowed|=i==offsetof(Memory,out)+16*k+12||i==offsetof(Memory,submitted)+16*k+12;if(!allowed){++mem_bad;break;}}
 for(unsigned k=0;k<4;++k){uint32_t av,bv;memcpy(&av,a.submitted+16*k+12,4);memcpy(&bv,b.submitted+16*k+12,4);rgb_bad+=(av&0xffffff00u)!=(bv&0xffffff00u);changed_vertices+=av!=bv;}
 descriptor_bad+=memcmp(a.packet,b.packet,64)||memcmp(a.desc,b.desc,88)||memcmp(a.indices,b.indices,12);
}
static void flush_traces(){for(auto&r:traces)assert(fwrite(&r,sizeof r,1,tracefile)==1);traces.clear();flush_native_decisions();}
static void edits(unsigned kind){for(unsigned k=0;k<4;++k){if(kind==1)put(m.vertices[k],52,LD32((uintptr_t)m.vertices[k]+52)+1);if(kind==2)put(m.vertices[k],40,.5f);}}
static void frame_pair(unsigned fp=0,unsigned edit=0){
 Memory start=m;Cpu a=initial(caller,fp);rt_fpcr_sync(&a);const unsigned host=_mm_getcsr();ledger.clear();unsigned reads=accesses;update_old(&a);edits(edit);draw(&a,false);unsigned original_reads=accesses-reads;Memory expected=m;auto calls=ledger;unsigned expected_host=_mm_getcsr();
 m=start;Cpu b=initial(caller,fp);_mm_setcsr(host);rt_fpcr_sync(&b);ledger.clear();reads=accesses;update_new(&b);edits(edit);draw(&b,true);unsigned new_reads=accesses-reads;
 ++cases;cpu_bad+=memcmp(&a,&b,sizeof a)!=0;ledger_bad+=ledger!=calls;helper_host_bad+=expected_host!=_mm_getcsr();compare_memory(expected,m);
 const char*qa=getenv("CATHERINE_QA_STAGE_ALPHA");if((!qa||!strcmp(qa,"0"))&&(!high||!presentation))off_read_bad+=new_reads!=original_reads;
 flush_traces();
}
static void init_pair(){Memory start=m;Cpu a=initial(0x700022197cull,0);ledger.clear();init_old(&a);Memory want=m;auto calls=ledger;
 m=start;Cpu b=initial(0x700022197cull,0);ledger.clear();init_new(&b);++init_cases;cpu_bad+=memcmp(&a,&b,sizeof a)!=0;mem_bad+=memcmp(&m,&want,sizeof m)!=0;ledger_bad+=ledger!=calls;}
static void clean_render(){put(m.batch,0x40,0u);put(m.batch,0x44,0u);m.alloc=0;m.submits=0;memset(m.out,0,sizeof m.out);memset(m.submitted,0,64);memset(m.packet,0,64);memset(m.desc,0,88);memset(m.indices,0,12);}
static void publish(float dt){catherine_timing_publish(bits(dt));}
static void base(unsigned age=3,float opacity=1.f,int pipeline=0){reset(age,opacity,pipeline);presentation=true;root_kind=3;special=false;frame_override=progress_override=false;scope_setup=true;caller=0x70002219c4ull;memset(tiny_full,0,sizeof tiny_full);}
static uint32_t raw_decode(uint32_t arg){Cpu scratch={};Cpu*c=&scratch;rt_fpcr_sync(c);FP_SETS(0,fromint_s(c,arg,32,1,0));c->v[1]=0x437f0000u;fp_op_s(c,FOP_DIV,0,0,1);return VS32(0);}
static uint32_t direct(CatherineNativeAlphaDecision*d=nullptr,uint32_t raw=0,uint32_t word=38){Cpu c=initial(0x70000849d4ull,0);return catherine_native_stage_alpha_bits(&c,(uintptr_t)m.batch,(uintptr_t)m.quad,0,(uintptr_t)m.vertices[0],word,raw?raw:raw_decode(38),bits(1),d);}
static void prime(unsigned argument=38){high=true;base();progress_override=true;progress_value=bits(.5f);publish(.016f);Cpu c=initial(caller,0);catherine_native_stage_alpha_reset();catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,argument,1);catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);catherine_native_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)m.quad,0x700005490cull);catherine_native_stage_alpha_end();}
static void control(bool yes,const char*name){++controls;if(!yes){++control_bad;fprintf(stderr,"CONTROL %s failed\n",name);}}
static void micro_controls(){
 CatherineNativeAlphaDecision d={};prime();uint32_t good=direct(&d);control(d.qualified&&d.applied&&good!=38,"qualified-current-noQA");control(direct()==good,"same-frame-dedup-pure");
 prime();catherine_native_stage_alpha_reset();control(direct()==38,"reset-ABA");
 prime();catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);control(direct()==38,"unrelated-allocation-reuse");
 prime();publish(.016f);control(direct()==38,"producer-stopped-epoch-gap");
 prime();++m.counter;control(direct()==38,"counter-replacement");
 prime();put(m.task,8,11u);control(direct()==38,"phase-exit");
 prime();m.stage[0x28]=1;control(direct()==38,"byte-mode");
 prime();m.stage[0x29]=255;control(direct()!=38,"mode-adjacent-byte-is-not-mode");
 prime();put(m.stage,0x494,2u);control(direct()==38,"Undo-conflict");
 prime();put(m.links[3],0x30,(uintptr_t)m.list);control(direct()==38,"exact-four-consumer-tail");
 prime();catherine_native_stage_alpha_reset();Cpu c=initial(caller,0);catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,38,1);catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);put(m.links[3],0x30,(uintptr_t)m.list);catherine_native_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)m.quad,0x700005490cull);catherine_native_stage_alpha_end();control(direct()==38,"exact-four-creator-tail");
 prime(39);uint32_t edited_raw=raw_decode(39);control(direct(&d,edited_raw,39)==39&&!d.qualified&&d.reason==12,"authored-argument-source-fence");
 prime();control(direct(&d,raw_decode(38)+1)==38&&!d.qualified&&d.reason==4,"raw-alpha-plus1ulp-quantization-equal");
 prime();put(m.links[2],0x18,(uintptr_t)m.vertices[0]);control(direct()==38,"linked-vertex-rebind");
 prime();presentation=false;control(direct()==38,"native-off-after-tag");
 prime();m.legacy=1;control(direct()==38,"legacy-after-tag");
 prime();progress_value=0;control(direct(&d)==38&&d.qualified&&!d.applied,"p0-explicit-admission");
 prime();progress_value=1;uint32_t same=direct(&d);control(same==38&&d.qualified&&d.applied,"positive-quantization-equal-admission");
 for(uint32_t bad:{0x7fc00000u,0xbf000000u,0x3f800001u}){prime();progress_value=bad;control(direct()==38,"invalid-progress");}
 prime();frame_override=true;frame_value=(0xffffffffull<<32)|bits(.016f);c=initial(caller,0);catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,38,1);catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);catherine_native_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)m.quad,0x700005490cull);catherine_native_stage_alpha_end();control(direct()!=38,"max-epoch-current");frame_value=(1ull<<32)|bits(.016f);control(direct()==38,"frame-wrap-invalidates-old");
 prime();c=initial(caller,0);catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,38,1);catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,38,1);catherine_native_stage_alpha_end();control(direct()==38,"nested-scope-blocked");
 {prime();alignas(16) unsigned char quads[33][0x40];AlphaOwnedQuadArray own(quads,sizeof quads);if(const char*edge=getenv("NATIVE_ALPHA_ARRAY_BOUNDARY"))alpha_memory(!strcmp(edge,"before")?alpha_owned_lo-1:alpha_owned_hi);for(unsigned n=0;n<33;++n)memcpy(quads[n],m.quad,0x40);c=initial(caller,0);catherine_native_stage_alpha_reset();catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,38,1);
 for(unsigned n=0;n<32;++n){catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)quads[n]);catherine_native_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)quads[n],0x700005490cull);}
 Cpu shade=initial(0x70000849d4ull,0);control(catherine_native_stage_alpha_bits(&shade,(uintptr_t)m.batch,(uintptr_t)quads[31],0,(uintptr_t)m.vertices[0],38,raw_decode(38),bits(1),&d)!=38&&d.qualified,"bounded-slot32-valid");
 catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)quads[32]);catherine_native_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)quads[32],0x700005490cull);catherine_native_stage_alpha_end();control(catherine_native_stage_alpha_bits(&shade,(uintptr_t)m.batch,(uintptr_t)quads[31],0,(uintptr_t)m.vertices[0],38,raw_decode(38),bits(1),&d)==38&&!d.qualified,"overflow-fails-closed");
 }
 prime();progress_override=false;control(direct()!=38,"next-frame-after-overflow-reset");control(alpha_owned_lo==0&&alpha_owned_hi==0,"owned-array-scope-restored");
}
static unsigned tiny_checks;
static void tiny_tests(const char*only=nullptr){const char*names[3]={"world","stage","task"};const char*phases[3]={"begin","shade"};for(unsigned k=0;k<3;++k)for(unsigned phase=0;phase<2;++phase){char name[64];snprintf(name,sizeof name,"%s-%s",names[k],phases[phase]);if(only&&strcmp(only,name))continue;
 prime();catherine_native_stage_alpha_reset();memset(tiny_world,0,8);memset(tiny_stage,0,8);memset(tiny_task,0,8);if(k==0)m.worldh=0x51000000;if(k==1)put(m.stage,0x668,(uint64_t)0x52000000);if(k==2)m.taskh=0x53000000;tiny_full[k]=phase!=0;
 Cpu c=initial(caller,0);catherine_native_stage_alpha_begin(&c,caller,(uintptr_t)&m.counter,38,1);catherine_native_stage_alpha_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);catherine_native_stage_alpha_tag((uintptr_t)m.batch,(uintptr_t)m.quad,0x700005490cull);catherine_native_stage_alpha_end();tiny_full[k]=false;control(direct()==38,name);++tiny_checks;}}
static void partial_zero_resume(bool enabled){base(0);high=false;publish(0);high=true;presentation=enabled;init_pair();progress_override=false;frame_override=false;
 for(unsigned n=0;n<8;++n){clean_render();publish(.016666667f);frame_pair();}
 clean_render();publish(.01f);frame_pair();uint32_t counter=m.counter,p0=bits(catherine_timing_progress()),before;memcpy(&before,m.submitted+12,4);
 clean_render();publish(0);frame_pair();uint32_t p1=bits(catherine_timing_progress()),held;memcpy(&held,m.submitted+12,4);control(m.counter==counter&&p0==p1,"actual-source-dt0-counter-fraction");
 if(enabled){zero_regressions+=held<before;zero_holds+=held==before;control(EXPECT_ZERO_VALID?held==before:held<before,"partial-zero-policy");}else control(held==before,"native-off-zero-original-hold");
 clean_render();publish(.005f);frame_pair();control(m.counter==counter&&bits(catherine_timing_progress())>p1,"actual-source-resume-current-delta");
}
int main(){if(const char*t=getenv("NATIVE_ALPHA_TRIPWIRE")){tiny_tests(t);return control_bad||tiny_checks!=1;}
 decision_file=fopen("native-alpha-decisions.bin","wb");assert(decision_file);tracefile=fopen("native-cases.bin","wb");assert(tracefile);static_assert(sizeof(Trace)==64);for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned fp:{0u,0x1000000u,0x2000000u,0x3000000u,0x400000u})for(unsigned age=0;age<20;++age)for(float opacity:{1.f,.5f,.01f})for(int pipeline:{0,1}){
  base(age,opacity,pipeline);high=fps!=30;publish(1.f/fps);frame_pair(fp);
 }
 for(uint32_t p:{0u,1u,0x3d000000u,0x3f000000u,0x3f7fffffu,0x3f800000u,0x7fc00000u,0xbf000000u,0x3f800001u})for(unsigned age:{1u,3u,9u,18u,19u}){base(age);high=true;progress_override=true;progress_value=p;publish(.016f);frame_pair();}
 for(unsigned n=0;n<320;++n){base(2+n%16);high=true;publish((1+(n*17)%27)*.001f);frame_pair();}
 for(unsigned option=0;option<12;++option)for(unsigned age:{2u,9u,17u}){base(age,.5f);high=true;scope_setup=false;if(option==0)presentation=false;if(option==1)m.legacy=1;if(option==2)caller=0x7000222270ull;if(option==3){root_kind=13;special=true;}if(option==4)put(m.stage,0x494,2u);if(option==5)put(m.task,8,42u);if(option==6)m.stage[0x28]=1;if(option==7)put(m.stage,0x18,11u);if(option>=8){frame_override=true;frame_value=(123ull<<32)|(option==8?0x7fc00000u:option==9?0xbf000000u:option==10?bits(.10001f):0x80000000u);}publish(.016f);frame_pair();}
 for(unsigned edit:{1u,2u})for(unsigned age:{2u,5u,9u,15u}){base(age,edit==1?.01f:.5f);high=true;progress_override=true;progress_value=bits(.5f);publish(.016f);frame_pair(0,edit);}
 // Selected application dt/hold are not this producer's clock.
 for(unsigned app=0;app<3;++app){base(4);high=true;if(app==0)put(m.app,0x68,0.f);if(app==1)put(m.app,0x70,0.f);if(app==2)m.app[0x11]=4;publish(.016f);frame_pair();}
 partial_zero_resume(true);partial_zero_resume(false);micro_controls();tiny_tests();flush_native_decisions();fclose(decision_file);fclose(tracefile);
 printf("{\"cases\":%u,\"init_cases\":%u,\"CPU\":%u,\"guest_memory_except_alpha\":%u,\"ledger\":%u,\"RGB\":%u,\"descriptor_indices\":%u,\"helper_CPU\":%u,\"host_MXCSR\":%u,\"native_off_extra_reads\":%u,\"changed_vertices\":%u,\"controls\":%u,\"control_failures\":%u,\"tiny8_checks\":%u,\"zero_holds\":%u,\"zero_regressions\":%u}\n",cases,init_cases,cpu_bad,mem_bad,ledger_bad,rgb_bad,descriptor_bad,helper_cpu_bad,helper_host_bad,off_read_bad,changed_vertices,controls,control_bad,tiny_checks,zero_holds,zero_regressions);
 return cpu_bad||mem_bad||ledger_bad||rgb_bad||descriptor_bad||helper_cpu_bad||helper_host_bad||off_read_bad||control_bad?2:0;
}
