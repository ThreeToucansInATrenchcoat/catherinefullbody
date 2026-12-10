static bool forced_off(){return getenv("ALT_FORCE_OFF")!=nullptr;}
static unsigned policy_reads,clock_reads;static bool bar_policy=true;
extern "C" int harness_bar_policy(){++policy_reads;return bar_policy&&!forced_off();}
extern "C" uint64_t harness_bar_clock(){++clock_reads;return catherine_announcement_frame_clock();}
static bool main_test=false;static unsigned main_kind=13,main_id=2,main_phase=5;
static unsigned total,changed,offexact,checks,edges;static const char*edge="";
static float ff(float x){volatile float y=x;return y;}
static void prepare(unsigned a,unsigned dir,unsigned mode,unsigned pipeline,unsigned suppress){setup(a,dir,1,mode,pipeline);put(m.d,0xbb0,(uintptr_t)load_texture);put(m.d,0xb88,(uint8_t)suppress);m.texture_cache[1]=(uintptr_t)load_texture;m.batch_cache[1]=(uintptr_t)m.batch;put(m.batch,0x48,(uintptr_t)load_texture);
 if(main_test){m.lounge_holder=0;put(m.rootref,0,(uint64_t)0x70009f6a68);put(m.rootref,8,(uintptr_t)m.rootjob);put(m.rootjob,0,(uint64_t)0x70009f8000);put(m.rootjob,0x10,(uintptr_t)m.rootdata);put(m.rootjob,0x150,(uint64_t)0x700009d210);put(m.rootjob,0x160,(uint64_t)0x700009d300);put(m.rootdata,4,main_kind);put(m.movieglobals,0,main_phase);put(m.movieglobals,4,main_id);}
 if(!strcmp(edge,"sentinel-flag"))put(m.rootdata,0,1u);
 if(!strcmp(edge,"sentinel-busy"))put(m.rootdata,0x10,1u);
 if(!strcmp(edge,"tiny-controller"))put(m.rootref,8,0x51000000ull);
 if(!strcmp(edge,"bad-root-controller"))put(m.rootjob,0,0ull);
 if(!strcmp(edge,"bad-root-update"))put(m.rootjob,0x150,0ull);
 if(!strcmp(edge,"bad-root-destructor"))put(m.rootjob,0x160,0ull);
 if(!strcmp(edge,"bad-root-ref"))put(m.rootref,0,0ull);
 if(!strcmp(edge,"root-null"))m.lounge_holder=0;
 if(!strcmp(edge,"wrong-root-type"))put(m.lounge,0,0ull);
 if(!strcmp(edge,"wrong-root-actor"))put(m.lounge,0x80,0ull);
 if(!strcmp(edge,"wrong-job-type"))put(m.bar_job,0,0ull);
 if(!strcmp(edge,"wrong-update"))put(m.bar_job,0x150,0ull);
 if(!strcmp(edge,"wrong-destructor"))put(m.bar_job,0x160,0ull);
 if(!strcmp(edge,"legacy"))m.legacy=1;
 if(!strcmp(edge,"unknown-mode"))put(m.d,0xb98,9u);
 if(!strcmp(edge,"null-texture")){put(m.d,0xbb0,0ull);m.texture_cache[1]=0;put(m.batch,0x48,0ull);}
 }
static void frame(Cpu*c,bool native){if(native)bar_06c670_new(c);else bar_06c670_old(c);if(m.primitive_cursor){assert(m.primitive_cursor<=2);
 if(!strcmp(edge,"factor-half"))put(m.batch,0x50,.5f);
 if(!strcmp(edge,"factor-next"))put(m.batch,0x50,0x3f800001u);
 if(!strcmp(edge,"alpha-edit"))put(m.vertices[3],0x34,.2f);
 if(!strcmp(edge,"late-mode"))put(m.d,0xb98,2u);
 if(!strcmp(edge,"late-direction"))put(m.d,0xb85,uint8_t(1));
 if(!strcmp(edge,"late-opacity"))put(m.d,0xb9c,77u);
 if(!strcmp(edge,"late-texture"))put(m.d,0xbb0,(uintptr_t)load_texture+8);
 if(!strcmp(edge,"late-job"))put(m.bar_job,0x150,0ull);
 if(native&&!strcmp(edge,"retire"))catherine_native_bar_alt_retire();
 if(native&&!strcmp(edge,"reuse"))catherine_native_bar_alt_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);
 c->x[0]=(uintptr_t)m.batch;c->x[1]=3;c->x[30]=0x700007d39cull;if(native)bar_084720_new(c);else bar_084720_old(c);}}
static unsigned compare(unsigned a,unsigned dir,unsigned mode,unsigned pipe,unsigned fp,unsigned suppress,bool admit){
 prepare(a,dir,mode,pipe,suppress);Memory before=m;Cpu old=initial(0x700009e1a0,fp);old.x[0]=(uintptr_t)m.bar_ref;rt_fpcr_sync(&old);ledger.clear();memory_trace.clear();write_trace.clear();if(mode==0)catherine_native_bar_retire();frame(&old,false);Memory expected=m;auto calls=ledger;auto writes=write_trace;auto reads=memory_trace;unsigned csr=_mm_getcsr(),post=LD32((uintptr_t)m.d+0xb9c);
 m=before;Cpu now=initial(0x700009e1a0,fp);now.x[0]=(uintptr_t)m.bar_ref;rt_fpcr_sync(&now);ledger.clear();memory_trace.clear();write_trace.clear();if(mode==0)catherine_native_bar_retire();frame(&now,true);++total;
 assert(!memcmp(&old,&now,sizeof old)&&calls==ledger&&writes==write_trace&&csr==_mm_getcsr());
 if(admit&&!forced_off()&&m.primitive_cursor){unsigned host=_mm_getcsr();_mm_setcsr(0x1f80);float pr=catherine_timing_progress();float alpha=ff(float(post)+ff(pr*(dir?(mode==1?-15.f:-30.f):30.f)));if(alpha<0)alpha=0;if(alpha>153)alpha=153;unsigned want=(unsigned)ff(ff(alpha/255.f)*255.f);if(!pr)want=expected.submitted[12];
  for(unsigned k=0;k<4;k++){unsigned off=24*k+12;if(expected.submitted[off]!=want)++changed;expected.submitted[off]=want;auto pos=(uintptr_t)m.vbase-(uintptr_t)&m+off;assert(pos<sizeof m);((unsigned char*)&expected)[pos]=want;++checks;}_mm_setcsr(host);
 }
 if(memcmp(&expected,&m,sizeof m)){for(unsigned i=0;i<sizeof m;i++)if(((unsigned char*)&m)[i]!=((unsigned char*)&expected)[i]){fprintf(stderr,"MEM frame%u mode%u dir%u pipe%u p%g +%u got%u want%u admit%d\n",total,mode,dir,pipe,catherine_timing_progress(),i,((unsigned char*)&m)[i],((unsigned char*)&expected)[i],admit);break;}abort();}
 if(!high||!bar_policy||forced_off()){if(!(main_test&&!high&&bar_policy&&!forced_off()&&mode==2)){if(reads!=memory_trace)fprintf(stderr,"TRACE main%d high%d policy%d mode%u\n",main_test,high,bar_policy,mode);assert(reads==memory_trace);}++offexact;}
 unsigned before_access=accesses,before_clock=clock_reads,before_policy=policy_reads,host=_mm_getcsr();auto cpu=now;assert(catherine_native_bar_alt_bits(&now,1,2,99,3,0,0,0xaabbccdd)==0xaabbccdd);assert(before_access==accesses&&before_clock==clock_reads&&before_policy==policy_reads&&host==_mm_getcsr()&&!memcmp(&cpu,&now,sizeof now));return post;
}
static void sentinel_cases(){unsigned positives=0,negatives=0;
 for(unsigned entering_high:{0u,1u})for(unsigned same_epoch:{0u,1u})for(unsigned pipeline:{0u,1u}){
 main_test=true;main_kind=13;main_id=2;main_phase=7;edge="";bar_policy=true;high=false;authored_main_reference=false;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));unsigned a=compare(153,1,2,pipeline,0,0,false);
 main_kind=UINT32_MAX;high=entering_high;catherine_timing_publish(bits(entering_high?.000221f:1.f/30));a=compare(a,1,2,pipeline,0,0,false);assert(harness_alt_movie_seen()||forced_off());assert(harness_alt_quiet());
 // An additional callback in EXACTsame sentinel epoch preserves Source multiplicity, never native output.
 a=compare(a,1,2,pipeline,0,0,false);assert(harness_alt_movie_seen()||forced_off());assert(harness_alt_quiet());
 main_kind=2;high=true;authored_main_reference=!forced_off();if(!same_epoch)catherine_timing_publish(bits(.000221f));a=compare(a,1,2,pipeline,0,0,false);
 bool armed=catherine_timing_tick();for(unsigned n=0;n<2;n++){catherine_timing_publish(bits(1.f/60));if(catherine_timing_tick())armed=true;a=compare(a,1,2,pipeline,0,0,armed);}
 ++positives;
 }
 for(unsigned v=0;v<18;v++){
 main_test=true;main_kind=13;main_id=2;main_phase=v==4?5:v==5?6:7;edge="";bar_policy=true;high=false;authored_main_reference=false;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));unsigned a=compare(153,v==6?0:1,2,0,0,0,false);
 if(v>=10&&v<=14)harness_alt_identity_edit(v-10);
 if(v==9)catherine_native_bar_alt_retire();
 main_kind=UINT32_MAX;main_phase=v==7?6:7;catherine_timing_publish(bits(1.f/30));
 if(v==0)main_kind=3;if(v==1)edge="sentinel-flag";if(v==2)edge="sentinel-busy";if(v==3)main_kind=5;if(v==8)main_id=3;
 if(v==15)edge="wrong-job-type";if(v==16)edge="bad-root-controller";if(v==17)edge="bad-root-update";
 a=compare(a,1,2,0,0,0,false);assert(!harness_alt_movie_seen());++negatives;
 }
 // Valid sentinel may NOT repeat in a later epoch or lend permission across a later gap.
 for(unsigned v:{0u,1u,2u}){
 main_test=true;main_kind=13;main_id=2;main_phase=7;edge="";bar_policy=true;high=false;authored_main_reference=false;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));unsigned a=compare(153,1,2,0,0,0,false);main_kind=UINT32_MAX;catherine_timing_publish(bits(1.f/30));a=compare(a,1,2,0,0,0,false);assert(harness_alt_movie_seen()||forced_off());
 if(v==1){main_kind=2;catherine_timing_publish(bits(.000221f));}if(v==2)main_kind=13;else catherine_timing_publish(bits(.000221f));high=true;a=compare(a,1,2,0,0,0,false);assert(!harness_alt_movie_seen());++negatives;
 }
 main_test=false;authored_main_reference=false;edge="";fprintf(stderr,"SENTINEL leaseonly%u same/consecutiveoutput;refusals%u PASS\n",positives,negatives);
}
static void gap_interval_disarm(){
 main_test=true;main_kind=13;main_id=2;main_phase=7;edge="";bar_policy=true;high=true;authored_main_reference=!forced_off();catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned a=compare(153,1,2,0,0,0,true);
 assert(harness_alt_interval_armed()||forced_off());catherine_timing_publish(bits(.000221f));catherine_timing_publish(bits(.000221f));compare(a,1,2,0,0,0,false);assert(!harness_alt_interval_armed());
 main_test=false;authored_main_reference=false;fprintf(stderr,"DELTA2 same-root13 nativeinterval disarm PASS\n");
}
static void delta2_refusal_cases(){unsigned tests=0;
 for(unsigned variant=0;variant<18;variant++){
 main_test=true;main_kind=13;main_id=2;main_phase=variant==0?5:variant==1?6:7;edge="";bar_policy=true;high=false;authored_main_reference=false;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));
 unsigned dir=variant==2?0:1;unsigned a=compare(153,dir,2,0,0,0,false);assert(harness_alt_movie_seen()||forced_off());
 if(variant==3){main_kind=2;main_phase=7;catherine_timing_publish(bits(1.f/30));a=compare(a,1,2,0,0,0,false);}
 if(variant>=6&&variant<=10)harness_alt_identity_edit(variant-6);
 if(variant==11)catherine_native_bar_alt_retire();
 if(variant==5){unsigned ep=(unsigned)(catherine_announcement_frame_clock()>>32);harness_set_epoch(ep-2);}else catherine_timing_publish(bits(1.f/30));
 if(variant==4)catherine_timing_publish(bits(1.f/30));
 main_kind=variant==12?13:2;main_phase=7;high=true;catherine_timing_publish(bits(.000221f));
 if(variant==13)edge="wrong-job-type";if(variant==14)edge="bad-root-controller";if(variant==15)edge="bad-root-update";if(variant==16)edge="bad-root-ref";if(variant==17)edge="bad-root-destructor";
 authored_main_reference=variant==12&&!forced_off();a=compare(a,1,2,0,0,0,false);
 if(variant==12){assert(!harness_alt_interval_armed());}else assert(!harness_alt_movie_seen());++tests;
 }
 main_test=false;authored_main_reference=false;edge="";fprintf(stderr,"DELTA2 refusal%u priorphase/enable/kind/gap/rewind/identity/type/retire PASS\n",tests);
}
static void delta2_handoff_cases(){unsigned tests=0;
 for(unsigned entry_high:{0u,1u})for(unsigned pipeline:{0u,1u}){
 main_test=true;main_kind=13;main_id=2;main_phase=7;edge="";bar_policy=true;high=false;authored_main_reference=false;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));
 unsigned a=compare(153,1,2,pipeline,0,0,false);assert(a==123);assert(harness_alt_movie_seen()||forced_off());
 // Actual publisher twice with no intervening callback: controlled gap, not a claimed live scheduler history.
 catherine_timing_publish(bits(1.f/30));main_kind=2;main_phase=7;high=entry_high;catherine_timing_publish(bits(.000221f));authored_main_reference=entry_high&&!forced_off();
 a=compare(a,1,2,pipeline,0,0,false);assert(harness_alt_movie_seen()||forced_off());
 high=true;authored_main_reference=!forced_off();for(unsigned n=0;n<2;n++){catherine_timing_publish(bits(1.f/60));a=compare(a,1,2,pipeline,0,0,n==1);}
 ++tests;
 }
 main_test=false;authored_main_reference=false;fprintf(stderr,"DELTA2 positive%u low/high-entry actualpublisher/callback PASS\n",tests);
}
static void seed_refusal_cases(){unsigned n=0;
 for(const char*name:{"bad-root-controller","bad-root-update","bad-root-destructor","bad-root-ref","wrong-job-type","wrong-update","wrong-destructor","unknown-phase","unknown-movie","legacy","fresh-cleanup","gap","retired","texture-retarget"}){
 main_test=true;main_kind=13;main_id=2;main_phase=5;high=false;bar_policy=true;edge=name;authored_main_reference=false;catherine_native_bar_alt_retire();
 if(!strcmp(name,"unknown-phase"))main_phase=4;if(!strcmp(name,"unknown-movie"))main_id=999;if(!strcmp(name,"fresh-cleanup")){main_kind=2;main_phase=7;}
 catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));compare(153,0,2,0,0,0,false);
 bool seeded=!strcmp(name,"gap")||!strcmp(name,"retired")||!strcmp(name,"texture-retarget");assert(bool(harness_alt_movie_seen())==(seeded&&!forced_off()));
 if(!strcmp(name,"gap"))catherine_timing_publish(bits(.007f));if(!strcmp(name,"retired"))catherine_native_bar_alt_retire();
 main_kind=2;main_id=2;main_phase=7;edge="";high=true;catherine_timing_publish(bits(.007f));
 if(!strcmp(name,"texture-retarget")){prepare(153,1,2,0,0);put(m.d,0xbb0,(uintptr_t)load_texture+8);Cpu cpu=initial(0x700009e1a0,0);cpu.x[0]=(uintptr_t)m.bar_ref;bar_06c670_new(&cpu);assert(!harness_alt_movie_seen());}
 else compare(153,1,2,0,0,0,false);
 ++n;
 }
 main_test=false;authored_main_reference=false;edge="";fprintf(stderr,"SEED refusals%u Sourcefallback PASS\n",n);
}
static void movie_rate_transition(){
 unsigned sequences=0,duplicates=0;
 for(unsigned rate:{60u,120u,240u,1000u})for(unsigned multiplicity:{1u,2u})for(unsigned pipeline:{0u,1u})for(unsigned low_cleanup:{0u,1u}){
 main_test=true;main_kind=13;main_id=2;main_phase=5;edge="";bar_policy=true;high=false;authored_main_reference=false;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(1.f/30));unsigned a=153;
 for(unsigned call=0;call<multiplicity;call++)a=compare(a,0,2,pipeline,0,0,false);
 assert(harness_alt_movie_seen()||forced_off());
 main_kind=2;main_phase=7;if(low_cleanup){catherine_timing_publish(bits(1.f/30));for(unsigned call=0;call<multiplicity;call++)a=compare(a,1,2,pipeline,0,0,false);assert(harness_alt_movie_seen()||forced_off());}unsigned cleanup_start=a;high=true;authored_main_reference=!forced_off();unsigned tickcount=0,frames=0;bool armed=false;
 while(a&&frames++<1000){catherine_timing_publish(bits(1.f/rate));unsigned step=authored_main_reference?catherine_timing_tick():1;tickcount+=step;if(step)armed=true;for(unsigned call=0;call<multiplicity;call++){unsigned pre=a;a=compare(a,1,2,pipeline,0,0,armed&&call==0);assert(a==(pre<30u*step?0:pre-30u*step));duplicates+=call>0;}if(multiplicity>1)armed=false;}
 assert(a==0);if(!forced_off())assert(tickcount==((cleanup_start+29u)/30u+multiplicity-1)/multiplicity);assert(!harness_alt_movie_seen());++sequences;
 }
 main_test=false;authored_main_reference=false;fprintf(stderr,"SEED transitionsequences%u repeatedcallbacks%u exactcounter/Cpu/writes PASS\n",sequences,duplicates);
}
int main(){
 for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned mode:{1u,2u})for(unsigned pipe:{0u,1u})for(unsigned policy:{0u,1u}){
  high=fps>30;bar_policy=policy;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));unsigned a=0,last=0;bool armed=false;
  for(unsigned i=0;i<90;i++){float dt=1.f/fps;if(i>=40&&i<44)dt=0;catherine_timing_publish(bits(dt));unsigned dir=i<50?0:1;if(dir!=last)armed=false;if(high&&policy&&catherine_timing_tick()&&dt>0)armed=true;a=compare(a,dir,mode,pipe,0,0,armed&&high&&policy);last=dir;}
 }
 for(unsigned mode:{1u,2u})for(unsigned fp:{0x400000u,0x800000u,0xc00000u,0x1000000u,0x2000000u}){
 high=true;bar_policy=true;catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned a=compare(0,0,mode,0,fp,0,!(fp&0xc00000u));catherine_timing_publish(bits(.007f));compare(a,0,mode,1,fp,0,!(fp&0xc00000u));edges+=2;}
 for(const char*name:{"root-null","wrong-root-type","wrong-root-actor","wrong-job-type","wrong-update","wrong-destructor","legacy","unknown-mode","factor-half","factor-next","alpha-edit","late-mode","late-direction","late-opacity","late-texture","late-job","retire","reuse"}){
  high=true;bar_policy=true;edge="";catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned a=compare(0,0,1,0,0,0,true);
  edge=name;catherine_timing_publish(bits(.007f));compare(a,0,1,0,0,0,false);++edges;edge="";
 }
 // Mode/direction/suppression retarget on held frames stays Source until next actual authored producer.
 for(unsigned mode:{1u,2u}){high=true;bar_policy=true;edge="";catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned a=compare(90,0,mode,0,0,0,true);catherine_timing_publish(bits(.007f));a=compare(a,1,mode,0,0,0,false);catherine_timing_publish(bits(.04f));a=compare(a,1,mode,0,0,1,true);catherine_timing_publish(bits(.007f));compare(a,1,mode,0,0,0,false);edges+=3;}
 // Isolated private-math MXCSR transparency: original Source FP cannot mask newly raised status bits.
 high=true;bar_policy=true;edge="";catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned wa=compare(0,0,1,0,0,0,true);catherine_timing_publish(bits(.007f));compare(wa,0,1,0,0,0,true);
 for(unsigned status:{0u,1u,4u,8u,16u,32u,63u}){Cpu probe=initial(0x700008488c,0);probe.x[26]=6;Cpu original=probe;const unsigned saved=_mm_getcsr(),set=(saved&~63u)|status;_mm_setcsr(set);uint32_t raw=LD32((uintptr_t)m.vertices[0]+0x34);float alpha;memcpy(&alpha,&raw,4);unsigned word=0xffffff00u|(unsigned)ff(alpha*255.f);_mm_setcsr(set);(void)catherine_native_bar_alt_bits(&probe,(uintptr_t)m.batch,(uintptr_t)m.quad,0,(uintptr_t)m.vertices[0],raw,0x3f800000u,word);assert(_mm_getcsr()==set&&!memcmp(&original,&probe,sizeof probe));_mm_setcsr(saved);++edges;}
 // Mode0 full callbacks retain their real enabled core; alternate must not affect them.
 main_test=false;edge="";high=true;bar_policy=true;authored_main_reference=false;catherine_native_bar_alt_retire();
 for(unsigned i=0;i<32;i++){catherine_timing_publish(bits(.04f));compare(i%2?60:90,i%2,0,i%2,0,0,false);++edges;}
 // Main movie alpha/control sequence: original30 plus authored reference for corrected highrefresh integer gate.
 main_test=true;main_id=2;edge="";unsigned main_sequences=0,cleanup_sequences=0;
 for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned policy:{0u,1u})for(unsigned pipeline:{0u,1u}){
  catherine_native_bar_alt_retire();high=fps>30;bar_policy=policy;authored_main_reference=high&&policy&&!forced_off();catherine_timing_publish(bits(.2f));unsigned a=0,dir=0,ticks=0;bool armed=false;main_kind=13;main_phase=5;std::vector<unsigned>seq;
  for(unsigned i=0;i<4000&&ticks<32;++i){float dt=1.f/fps;if(i>=13&&i<17)dt=0;catherine_timing_publish(bits(dt));unsigned step=authored_main_reference?catherine_timing_tick():1;ticks+=step;if(ticks>12&&dir==0){dir=1;main_phase=6;armed=false;}if(ticks>14){if(main_kind!=2)armed=false;main_kind=2;main_phase=7;}
   if(step&&dt>0&&high&&policy)armed=true;
   unsigned pre=a;a=compare(a,dir,2,pipeline,0,0,high&&policy&&armed);if(a!=pre)seq.push_back(a);
  }
  std::vector<unsigned>want={30,60,90,120,150,153,123,93,63,33,3,0};assert(seq==want);++main_sequences;if(main_kind==2&&a==0){assert(!harness_alt_movie_seen());++cleanup_sequences;}
 }
 // Unknown/freshcleanup/controllerwrongtype/ID/phase allretain exactoriginal gate andbits.
 high=true;bar_policy=true;authored_main_reference=false;
 for(const char*name:{"tiny-controller","bad-root-controller","bad-root-update","bad-root-destructor","bad-root-ref","fresh-cleanup","unknown-phase","unknown-movie","wrong-mode","legacy"}){
  catherine_native_bar_alt_retire();main_kind=13;main_phase=5;main_id=2;edge=name;
  if(!strcmp(name,"fresh-cleanup")){main_kind=2;main_phase=7;}
  if(!strcmp(name,"unknown-phase"))main_phase=4;
  if(!strcmp(name,"unknown-movie"))main_id=999;
  catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.007f));compare(30,0,!strcmp(name,"wrong-mode")?1:2,0,0,0,false);++edges;
 }
 // In-place mainID retarget cannotborrow cleanuppermission from another movie.
 edge="";main_kind=13;main_phase=5;main_id=2;authored_main_reference=!forced_off();catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));compare(30,0,2,0,0,0,true);main_kind=2;main_phase=7;main_id=3;authored_main_reference=false;catherine_timing_publish(bits(.007f));compare(90,1,2,0,0,0,false);++edges;
 // Every finite story CALL_MOVIE ID is accepted by actual callbacks, preserving current-ID fingerprint.
 for(unsigned id:{1u,2u,3u,4u,5u,6u,8u,10u,12u,14u,15u,16u,17u,18u,19u,20u,21u,22u,37u,108u,110u,112u,401u,402u,403u,405u,407u,409u,410u,411u,413u,414u,415u,416u,417u,419u,420u,423u,429u,430u,431u,432u,433u,434u,435u,436u,437u,438u,439u}){main_id=id;main_kind=13;main_phase=5;edge="";authored_main_reference=!forced_off();catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));unsigned a=compare(0,0,2,0,0,0,true);catherine_timing_publish(bits(.007f));compare(a,0,2,1,0,0,true);edges+=2;}
 // InvalidRoot then correctedsameaddressRoot2 cannot revive old cleanup lease.
 main_id=2;main_kind=13;main_phase=5;edge="";authored_main_reference=!forced_off();catherine_native_bar_alt_retire();catherine_timing_publish(bits(.2f));catherine_timing_publish(bits(.04f));compare(0,0,2,0,0,0,true);edge="bad-root-controller";authored_main_reference=false;catherine_timing_publish(bits(.007f));compare(90,1,2,0,0,0,false);edge="";main_kind=2;main_phase=7;catherine_timing_publish(bits(.007f));compare(60,1,2,0,0,0,false);edges+=2;
 sentinel_cases();gap_interval_disarm();delta2_refusal_cases();delta2_handoff_cases();seed_refusal_cases();movie_rate_transition();
 main_test=false;authored_main_reference=false;
 assert(main_sequences==20&&cleanup_sequences==20);assert(offexact&&edges);if(forced_off())assert(!changed&&!checks);else assert(changed&&checks);printf("{\"passed\":true,\"pairs\":%u,\"changed\":%u,\"corners\":%u,\"off_exact\":%u,\"edge_controls\":%u,\"main_sequences\":%u,\"cleanup_sequences\":%u,\"textured_stride\":24}\n",total,changed,checks,offexact,edges,main_sequences,cleanup_sequences);
}
