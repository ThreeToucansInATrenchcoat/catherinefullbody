static void reset(unsigned age,float opacity,int pipeline){memset(&m,0,sizeof m);memset(m.stack,0xcd,sizeof m.stack);m.worldh=(uintptr_t)m.stage;m.taskh=(uintptr_t)m.task;
 put(m.cc,0x15d8,(uintptr_t)&m.worldh);put(m.cc,0x2640,(uintptr_t)&m.taskh);put(m.cc,0x2650,(uint64_t)0x7000ad96d0ull);put(m.cc,0x2638,(uint64_t)0x7000ad96a8ull);put(m.stage,0,(uint64_t)0x7000ad96e0ull);put(m.stage,0x668,(uintptr_t)m.stage);put(m.stage,0x18,2u);put(m.task,0,(uint64_t)0x7000ad96b8ull);put(m.task,8,10u);
 put(m.cc,0x900,(uintptr_t)&m.counter);m.counter=age;put(m.cc,0x498,(uintptr_t)m.display);put(m.display,0x6480,1280u);put(m.display,0x6484,720u);put(m.app,0x30,(uintptr_t)m.fx);put(m.cc,0x488,(uintptr_t)&m.worldh);m.vbase=(uintptr_t)m.out[0];put(m.display,0x6210,(uintptr_t)&m.vbase);put(m.cc,0x5f60,(uintptr_t)m.formats);
 put(m.fx0,0,(uintptr_t)m.vt0);put(m.fx2,0,(uintptr_t)m.vt2);m.vt0[4]=m.vt2[4]=0x6002;m.vt0[5]=m.vt2[5]=0x6001;m.fx0[0x28]=m.fx2[0x28]=1;
 for(unsigned i=0;i<7;++i)put(m.cc,0x908+8*i,(uintptr_t)(m.saved+i));put(m.cc,0x938,(uintptr_t)m.base);put(m.cc,0x940,(uintptr_t)(m.base+4));put(m.base,0,-30.f);put(m.cc,0x5d98,(uintptr_t)m.renderer);
 const unsigned cs[][2]={{0xea4,0x44870000},{0x1190,0x437f0000},{0x1270,0x44f00000},{0x1590,0x4b7fffff},{0x1950,0x42200000}};for(auto&v:cs)put(m.constants,v[0],v[1]);
 put(m.cc,0xe58,(uintptr_t)&m.vbase);put(m.cc,0xe40,(uintptr_t)&m.vbase);put(m.batch,0x28,(uintptr_t)m.list);put(m.list,0x18,(uintptr_t)m.quad);put(m.batch,0x50,opacity);put(m.batch,0xb0,pipeline?0u:~0u);put(m.quad,8,(uintptr_t)m.links[0]);put(m.quad,0x10,4u);put(m.quad,0x24,6u);
 for(unsigned i=0;i<4;++i){put(m.links[i],0x18,(uintptr_t)m.vertices[i]);put(m.links[i],0x30,i==3?0ull:(uint64_t)(uintptr_t)m.links[i+1]);}
}
static Cpu initial(uint64_t lr,unsigned fp){Cpu c={};for(unsigned i=0;i<31;++i)c.x[i]=0x12340000+i;for(unsigned i=0;i<32;++i)c.v[i]=((u128)(0x56780000+i)<<64)|(0x123456780000ull+i);c.sp=(uintptr_t)(m.stack+sizeof m.stack);c.x[30]=lr;c.fpcr=fp;return c;}
static void draw(Cpu*c,bool candidate){c->x[0]=(uintptr_t)m.batch;c->x[1]=3;c->x[30]=0x700007d39cull;m.alloc=0;if(candidate)draw_new(c);else draw_old(c);}


static unsigned cases,cpu_bad,mem_bad,ledger_bad,reads_bad,records_bad;static uint64_t cursor;static FILE*wire,*control_wire;static uint64_t decision_cursor;static FILE*decision_wire;
static void setup(unsigned mode,unsigned age){reset(0,1.f,0);memset(load_payload,0,sizeof load_payload);memset(load_job,0,sizeof load_job);memset(load_ref,0,sizeof load_ref);memset(load_texture,0,sizeof load_texture);load_vt[0]=0x7000003480;
 put(m.cc,0xfe8,(uintptr_t)load_vt-0x10);put(m.cc,0x58,(uint64_t)0x70009f6a58);put(load_ref,0,(uint64_t)0x70009f6a68);put(load_ref,8,(uintptr_t)load_job);put(load_job,0,(uintptr_t)load_vt);put(load_job,0x10,(uintptr_t)load_payload);put(load_job,0x150,(uint64_t)0x70000737d0);put(load_job,0x160,(uint64_t)0x7000073940);put(load_payload,0,(uint64_t)0x70009f53c0);put(load_payload,8,mode);put(load_payload,0x20,(uintptr_t)load_texture);put(load_payload,0x28,age);put(load_texture,8,(uint64_t)0x7777);
 put(m.cc,0xac8,(uintptr_t)&m.batch_flag);put(m.cc,0xc98,(uintptr_t)&m.pool_age);put(m.cc,0xc90,(uintptr_t)&m.pool_index);put(m.cc,0xc80,(uintptr_t)m.batch_pool);put(m.cc,0xca8,(uintptr_t)m.texture_cache);put(m.cc,0xca0,(uintptr_t)m.batch_cache);m.batch_pool[0]=(uintptr_t)m.batch;

 const unsigned cs[][2]={{0xb24,0x40c90fdb},{0x170c,0x42dc0000},{0x1dcc,0x43328000},{0x1414,0x42990000},{0xf74,0x44dc0000},{0xb28,0x44100000}};for(auto&v:cs)put(m.constants,v[0],v[1]);}
static void decision_drain(){assert(!(qa_native_load_icon_epoch&1)&&!qa_native_load_icon_faults);uint64_t end=qa_native_load_icon_sequence;assert(end>=decision_cursor&&end-decision_cursor<=4096);for(uint64_t n=decision_cursor+1;n<=end;++n){const auto&r=qa_native_load_icon_samples[n%4096];assert(r.sequence==n&&r.version==1&&!r.status&&!r.reserved);assert(fwrite(&r,sizeof r,1,decision_wire)==1);}decision_cursor=end;}
static void drain(){assert(!(qa_load_icon_epoch&1)&&!qa_load_icon_faults);const uint64_t end=qa_load_icon_sequence;assert(end-cursor<=4096);for(uint64_t n=cursor+1;n<=end;++n){const auto&r=qa_load_icon_samples[n%4096];assert(r.sequence==n&&r.frame==r.creation_frame&&r.version==2);if(r.kind==2){for(unsigned k=0;k<4;++k){assert(!memcmp(r.vertices+24*k+16,m.vertices[k]+0x40,8));}}assert(fwrite(&r,sizeof r,1,wire)==1);}cursor=end;}

static void multi_before_draw(){if(getenv("ICON_FOURTH_EDIT")){uint32_t a;memcpy(&a,m.vertices[3]+0x34,4);put(m.vertices[3],0x34,a^1u);}
 if(const char*g=getenv("LOAD_ICON_GUARD")){
  if(!strcmp(g,"explicit-indices")){const uint16_t v[6]={0,1,2,2,3,0};memcpy(m.indices,v,12);put(m.quad,0x18,(uintptr_t)m.indices);}
  if(!strcmp(g,"wrong-texture"))put(m.batch,0x48,(uintptr_t)load_texture+8);
  if(!strcmp(g,"fifth-link"))put(m.links[3],0x30,(uintptr_t)m.extra_links[0][0]);
  if(!strcmp(g,"duplicate-vertex"))put(m.links[3],0x18,(uintptr_t)m.vertices[2]);
 }
 const char*e=getenv("LOAD_ICON_BATCH_POSITION");if(!e)return;unsigned at=(unsigned)atoi(e);assert(at<3);
 unsigned char*nodes[3];unsigned extra=0;
 for(unsigned i=0;i<3;++i){if(i==at){nodes[i]=m.list;continue;}unsigned j=extra++;auto*q=m.extra_quads[j];nodes[i]=m.extra_lists[j];put(nodes[i],0x18,(uintptr_t)q);put(q,8,(uintptr_t)m.extra_links[j][0]);put(q,0x10,4u);put(q,0x24,6u);
  for(unsigned k=0;k<4;++k){auto*l=m.extra_links[j][k];put(l,0x18,(uintptr_t)m.extra_vertices[j][k]);put(l,0x30,k==3?0ull:(uint64_t)(uintptr_t)m.extra_links[j][k+1]);auto*v=m.extra_vertices[j][k];put(v,0x10,float(11+i+k));put(v,0x14,float(17+i-k));put(v,0x18,.25f);for(unsigned lane=0;lane<4;++lane)put(v,0x28+lane*4,.2f*(lane+1));put(v,0x40,.125f*(k+1));put(v,0x44,.25f*(k+1));}}
 for(unsigned i=0;i<3;++i)put(nodes[i],0x30,i==2?0ull:(uint64_t)(uintptr_t)nodes[i+1]);put(m.batch,0x28,(uintptr_t)nodes[0]);put(m.batch,0x40,12u);put(m.batch,0x44,18u);
}

extern "C" uint32_t harness_icon_argument(void);
static unsigned direct_controls;
static uint32_t direct_call(uint32_t raw,uint32_t opacity,uint32_t original,CatherineNativeLoadIconDecision*d){
 Cpu before=last_pack_cpu;Memory snapshot=m;auto calls=ledger;_mm_setcsr(_mm_getcsr()&~0x3fu);unsigned mx=_mm_getcsr();uint32_t r=catherine_native_load_icon_bits(&last_pack_cpu,last_batch,last_quad,last_ordinal,last_vertex,raw,opacity,original,d);
 assert(!memcmp(&before,&last_pack_cpu,sizeof before)&&!memcmp(&snapshot,&m,sizeof m)&&calls==ledger&&mx==_mm_getcsr());assert((r&0xffffff00u)==(original&0xffffff00u));++direct_controls;return r;
}
static void render_dt(uint32_t age,float dt,unsigned fpcr=0,unsigned legacy=0){
 setup(2,age);m.legacy=legacy;high=true;catherine_timing_publish(bits(dt));Cpu c=initial(0x700009e1a0ull,fpcr);rt_fpcr_sync(&c);c.x[0]=(uintptr_t)load_ref;logical_cpu=&c;update_new(&c);draw(&c,true);
}
static void rearm(uint32_t fromint,uint32_t argument){
 uint32_t stored=LD32((uintptr_t)load_payload+0x28);catherine_native_load_icon_retire((uintptr_t)load_payload);
 catherine_native_load_icon_begin(&last_pack_cpu,(uintptr_t)load_ref,(uintptr_t)load_payload,stored,stored-1u,fromint);
 catherine_native_load_icon_argument(argument,stored);catherine_native_load_icon_alloc(last_batch,last_quad);catherine_native_load_icon_tag(last_batch,last_quad,0x7000073908ull);catherine_native_load_icon_end();
}
static void icon_control_tests(){
 icon_enabled=1;icon_trace=tmpfile();assert(icon_trace);high=false;catherine_timing_publish(bits(0.f));
 render_dt(7,.005f);assert(last_decision.applied&&last_decision.qualified);
 {unsigned before_sampler=sampler_calls,before_policy=policy_queries,before_reads=accesses;for(unsigned i=0;i<10000;++i){CatherineNativeLoadIconDecision no={};uint32_t value=catherine_native_load_icon_bits(&last_pack_cpu,last_batch+8,last_quad,last_ordinal,last_vertex,last_raw,last_opacity,last_original,&no);assert(value==last_original&&!no.qualified&&!no.applied);}assert(sampler_calls==before_sampler&&policy_queries==before_policy&&accesses==before_reads);}
CatherineNativeLoadIconDecision d={};uint32_t partial=direct_call(last_raw,last_opacity,last_original,&d);assert(d.applied&&d.qualified);uint32_t stored=LD32((uintptr_t)load_payload+0x28);
 render_dt(stored,0.f);uint32_t held=direct_call(last_raw,last_opacity,last_original,&d);assert(d.applied&&held==partial);
 render_dt(stored,.004f);assert(last_decision.applied);uint32_t resumed=direct_call(last_raw,last_opacity,last_original,&d);assert(d.applied&&(resumed&255u)>=(held&255u));
 assert(direct_call(last_raw^1u,last_opacity,last_original,&d)==last_original&&!d.qualified&&(d.reason==11||d.reason==14)); /* quantization-equal raw edit */
 uint32_t fourth;memcpy(&fourth,m.vertices[3]+0x34,4);put(m.vertices[3],0x34,fourth^1u);for(unsigned k=0;k<4;++k){last_ordinal=k;last_vertex=(uintptr_t)m.vertices[k];assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified&&d.reason==14);}put(m.vertices[3],0x34,fourth);last_ordinal=3;last_vertex=(uintptr_t)m.vertices[3];
 uint32_t edited=last_original^1u;assert(direct_call(last_raw,last_opacity,edited,&d)==edited&&!d.qualified&&d.reason==13);
 uint32_t rgb=last_original^0x42000000u;uint32_t changed=direct_call(last_raw,last_opacity,rgb,&d);assert(d.applied&&(changed&0xffffff00u)==(rgb&0xffffff00u));
 uint32_t fp=last_pack_cpu.fpcr;last_pack_cpu.fpcr=1u<<22;assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified);last_pack_cpu.fpcr=fp;
 for(uint32_t opacity:{0u,0x7fc00000u,0x7f800000u,0xbf800000u})assert(direct_call(last_raw,opacity,last_original,&d)==last_original&&!d.qualified);
 put(m.links[3],0x30,(uintptr_t)m.extra_links[0][0]);assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified);put(m.links[3],0x30,0ull);
 uint64_t texture=LD64((uintptr_t)m.batch+0x48);put(m.batch,0x48,texture+8);assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified);put(m.batch,0x48,texture);
 load_backend^=8;assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified);load_backend^=8;
 uint32_t arg=harness_icon_argument(),fromint=bits(float(stored-1));rearm(fromint^1u,arg);assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified&&d.reason==10);
 rearm(fromint,arg^1u);assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified&&d.reason==11);
 rearm(fromint,arg);assert(direct_call(last_raw,last_opacity,last_original,&d)!=last_original&&d.applied);uint64_t old_serial=d.serial;
 catherine_native_load_icon_alloc(last_batch,last_quad);assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified); /* same-address ABA */
 rearm(fromint,arg);direct_call(last_raw,last_opacity,last_original,&d);assert(d.applied&&d.serial!=old_serial);
 catherine_native_load_icon_retire((uintptr_t)load_payload);assert(direct_call(last_raw,last_opacity,last_original,&d)==last_original&&!d.qualified);{unsigned before_sampler=sampler_calls,before_policy=policy_queries,before_reads=accesses;for(unsigned i=0;i<10000;++i){CatherineNativeLoadIconDecision no={};assert(catherine_native_load_icon_bits(&last_pack_cpu,last_batch,last_quad,last_ordinal,last_vertex,last_raw,last_opacity,last_original,&no)==last_original&&!no.qualified);}assert(sampler_calls==before_sampler&&policy_queries==before_policy&&accesses==before_reads);}
 render_dt(0,0.f);assert(!last_decision.applied&&!last_decision.qualified); /* new lifetime at partial global fraction */
 high=false;catherine_timing_publish(bits(0.f));render_dt(7,0.f);assert(last_decision.qualified&&!last_decision.applied&&last_decision.reason==12); /* actual Source p0 */
 render_dt(7,-1.f);assert(!last_decision.applied&&!last_decision.qualified);
 render_dt(7,.005f,0,1);assert(!last_decision.applied&&!last_decision.qualified);
 render_dt(7,.005f,1u<<22);assert(!last_decision.applied&&!last_decision.qualified);
 fclose(icon_trace);printf("{\"passed\":true,\"direct_controls\":%u,\"pause_zero_dt_same_parameter_hold\":true,\"p0_exact_original\":true,\"age0_original\":true,\"ABA_retire\":true,\"raw_word_backend_fences\":true}\n",direct_controls);
}
static void icon_tiny_test(const char*target){
 setup(2,3);icon_enabled=1;high=true;catherine_timing_publish(bits(.016f));memset(tiny_world,0,8);memset(tiny_stage,0,8);memset(tiny_task,0,8);Cpu c=initial(0,0);uint64_t h=(uintptr_t)load_ref,p=(uintptr_t)load_payload;
 if(!strcmp(target,"handle"))h=0x51000000;if(!strcmp(target,"job"))put(load_ref,8,(uint64_t)0x52000000);if(!strcmp(target,"payload")){p=0x53000000;put(load_job,0x10,p);}catherine_native_load_icon_begin(&c,h,p,3,2,bits(2));catherine_native_load_icon_end();puts("native-tiny8-fence PASS");
}

int main(){if(const char*t=getenv("ICON_TINY")){icon_tiny_test(t);return 0;}if(getenv("ICON_CONTROLS")){icon_control_tests();{FILE*f=fopen("control-decisions152.bin","wb");for(uint64_t n=1;n<=qa_native_load_icon_sequence;++n){auto&r=qa_native_load_icon_samples[n%4096];assert(r.sequence==n);fwrite(&r,sizeof r,1,f);}fclose(f);f=fopen("control-records376.bin","wb");for(uint64_t n=1;n<=qa_load_icon_sequence;++n){auto&r=qa_load_icon_samples[n%4096];assert(r.sequence==n);fwrite(&r,sizeof r,1,f);}fclose(f);}return 0;}if(getenv("LOAD_ICON_CONSTRUCTOR")){setup(2,3);Cpu c=initial(0x7777,0);auto call=[&](uint64_t texture){c.x[0]=1;c.x[1]=texture;ledger.clear();f_700007b270(&c);assert(c.x[0]==(uintptr_t)m.batch);};
 call((uintptr_t)load_texture);assert(m.pool_age==1&&m.texture_cache[1]==(uintptr_t)load_texture&&m.batch_cache[1]==(uintptr_t)m.batch&&LD64((uintptr_t)m.batch+0x48)==(uintptr_t)load_texture);assert(ledger.size()==3);
 call((uintptr_t)load_texture);assert(m.pool_age==1&&ledger.empty());m.batch_pool[1]=(uintptr_t)m.batch;
 call((uintptr_t)load_texture+8);assert(m.pool_age==2&&m.texture_cache[1]==(uintptr_t)load_texture+8&&LD64((uintptr_t)m.batch+0x48)==(uintptr_t)load_texture+8&&ledger.size()==3);puts("constructor-new/cached/texture-miss PASS");return 0;}
if(const char*target=getenv("LOAD_ICON_TINY")){setup(2,3);memset(tiny_world,0,8);memset(tiny_stage,0,8);memset(tiny_task,0,8);high=true;catherine_timing_publish(bits(.016f));Cpu c=initial(0,0);uint64_t handle=(uintptr_t)load_ref,payload=(uintptr_t)load_payload;if(!strcmp(target,"handle"))handle=0x51000000;if(!strcmp(target,"job"))put(load_ref,8,(uint64_t)0x52000000);if(!strcmp(target,"payload")){payload=0x53000000;put(load_job,0x10,payload);}catherine_qa_load_icon_begin(&c,handle,payload,3,2,bits(2));catherine_qa_load_icon_finish(&c);assert(!qa_load_icon_sequence);return 0;}
 icon_enabled=getenv("ICON_NATIVE")&&strcmp(getenv("ICON_NATIVE"),"0");icon_trace=fopen("icon-trace.bin","wb");assert(icon_trace);wire=fopen("records.bin","wb");control_wire=fopen("baseline-control376.bin","wb");decision_wire=fopen("decisions152.bin","wb");assert(wire&&control_wire&&decision_wire);for(unsigned repeat=0;repeat<20;++repeat)for(unsigned fps:{30u,60u,120u,240u,1000u})for(unsigned fp:{0u,1u<<24,1u<<25,3u<<24})for(unsigned mode:{0u,1u,2u,3u})for(unsigned age:{0u,1u,2u,54u,55u,56u,109u,110u,28u,0x7fffffffu,0xffffffffu})for(unsigned pipeline:{0u,1u})for(unsigned hold:{0u,1u}){
 setup(mode,age);put(m.batch,0xb0,pipeline?0u:~0u);high=fps>30;catherine_timing_publish(bits(0.f));catherine_timing_publish(bits(hold?.001f:1.f/30));Memory initial_m=m;unsigned char before_payload[0x30],before_job[0x168];memcpy(before_payload,load_payload,0x30);memcpy(before_job,load_job,0x168);
 Cpu a=initial(0x700009e1a0ull,fp);rt_fpcr_sync(&a);a.x[0]=(uintptr_t)load_ref;logical_cpu=&a;ledger.clear();unsigned old_sampler_before=sampler_calls;unsigned begin=accesses;update_old(&a);if(mode==2){multi_before_draw();draw(&a,false);}unsigned oldreads=accesses-begin;{FILE*save=wire;wire=control_wire;drain();wire=save;}unsigned old_sampler_delta=sampler_calls-old_sampler_before;Memory want=m;unsigned char wantpayload[0x30];memcpy(wantpayload,load_payload,0x30);auto calls=ledger;
 m=initial_m;memcpy(load_payload,before_payload,0x30);memcpy(load_job,before_job,0x168);Cpu b=initial(0x700009e1a0ull,fp);rt_fpcr_sync(&b);b.x[0]=(uintptr_t)load_ref;logical_cpu=&b;ledger.clear();unsigned new_sampler_before=sampler_calls;begin=accesses;update_new(&b);if(mode==2){if(const char*life=getenv("LOAD_ICON_LIFECYCLE")){if(!strcmp(life,"retire"))catherine_qa_load_icon_retire((uintptr_t)load_payload);if(!strcmp(life,"reuse"))catherine_qa_load_icon_alloc((uintptr_t)m.batch,(uintptr_t)m.quad);if(!strcmp(life,"late"))catherine_timing_publish(bits(.001f));}multi_before_draw();draw(&b,true);}unsigned newreads=accesses-begin;assert(sampler_calls-new_sampler_before==old_sampler_delta);
 for(unsigned k=0;k<4;++k){m.out[0][24*k+12]=want.out[0][24*k+12];m.submitted[24*k+12]=want.submitted[24*k+12];}++cases;cpu_bad+=memcmp(&a,&b,sizeof a)!=0;mem_bad+=memcmp(&m,&want,sizeof m)!=0||memcmp(load_payload,wantpayload,0x30)!=0||memcmp(load_job,before_job,0x168)!=0;ledger_bad+=ledger!=calls;const char*env=getenv("CATHERINE_QA_LOAD_ICON");if(!icon_enabled)reads_bad+=oldreads!=newreads;drain();decision_drain();
 }fclose(icon_trace);fclose(wire);fclose(control_wire);fclose(decision_wire);printf("{\"cases\":%u,\"CPU\":%u,\"guest_memory\":%u,\"ledger\":%u,\"QAoff_added_read_mismatches\":%u,\"records\":%llu}\n",cases,cpu_bad,mem_bad,ledger_bad,reads_bad,(unsigned long long)cursor);assert(icon_rows==70400);return cpu_bad||mem_bad||ledger_bad||reads_bad;}
