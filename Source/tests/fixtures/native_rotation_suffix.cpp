EXPORT int run_rotation(const void*main_,size_t main_n,const void*sdk_,size_t sdk_n,unsigned variant,unsigned rate,unsigned relative,float delay,float duration,float angle,unsigned pause_at,unsigned legacy_mode,Row*out,unsigned capacity,uint64_t*stats){
 try{
 main_image=(const unsigned char*)main_;main_size=main_n;sdk_image=(const unsigned char*)sdk_;sdk_size=sdk_n;
 spans.clear();for(auto s:std::initializer_list<Span>{{(uintptr_t)app,sizeof app},{(uintptr_t)job,sizeof job},{(uintptr_t)target,sizeof target},{(uintptr_t)desired,sizeof desired},{(uintptr_t)parent,sizeof parent},{(uintptr_t)identity,sizeof identity},{(uintptr_t)stack_,sizeof stack_}}){memset((void*)(uintptr_t)s.base,0,s.size);spans.push_back(s);}
 memset(fast_coefficients,0,sizeof fast_coefficients);identity_address=(uintptr_t)identity;high=rate>30;legacy=legacy_mode;dt=1.f/rate;calls=dispatches=0;rows.clear();
 ST32((uintptr_t)app+0x68,bits(1.f/30));ST32((uintptr_t)app+0x70,bits(1.f/30));
 Cpu c{};c.sp=(uintptr_t)stack_+sizeof stack_;f_70000f5640(&c);
 ST32((uintptr_t)target+0x1c,bits(1));ST32((uintptr_t)desired+0x14,bits(sinf(angle*.5f)));ST32((uintptr_t)desired+0x1c,bits(cosf(angle*.5f)));
 c={};c.sp=(uintptr_t)stack_+sizeof stack_;c.x[0]=(uintptr_t)job;c.x[1]=(uintptr_t)parent;c.x[2]=(uintptr_t)desired;c.v[0]=bits(duration);c.v[1]=bits(delay);f_700019f840(&c);
 ST64((uintptr_t)job+0x40,(uintptr_t)target);ST8((uintptr_t)job+0x39,relative);c.x[0]=(uintptr_t)job;c.x[1]=0;
 auto fn=variant==0?f_rotation_old:variant==1?f_rotation_delay:f_rotation_pause;
 dt=0;fn(&c);dt=1.f/rate;
 double logical=0,elapsed=0;unsigned previous_tick=0,fresh=0,paused_changed=0;float previous[4]={0,0,0,1};
 for(unsigned frame=0;frame<rate*5;++frame){
  if(rate==777){const float jitter[]={1.f/120,1.f/40,1.f/90,1.f/45};dt=jitter[frame%4];}
  elapsed+=dt;
  logical+=(double)dt*30;unsigned current_tick=(unsigned)floor(logical+1e-6);tick=current_tick>previous_tick;previous_tick=current_tick;
  c.sp=(uintptr_t)stack_+sizeof stack_;c.x[0]=(uintptr_t)job;c.x[1]=1;fn(&c);
  if(c.sp!=(uintptr_t)stack_+sizeof stack_)throw std::runtime_error("guest stack");
  Row row{};row.wall=elapsed;row.age=val(LD32((uintptr_t)job+0xb0));row.delay=val(LD32((uintptr_t)job+0xb8));memcpy(row.quat,target+0x10,16);row.finished=!!c.x[0];
  for(float q:row.quat)if(!std::isfinite(q))throw std::runtime_error("nonfinite output");
  fresh+=memcmp(previous,row.quat,16)!=0;memcpy(previous,row.quat,16);rows.push_back(row);
  if(frame==pause_at&&!row.finished){
   unsigned char saved_job[sizeof job],saved_target[sizeof target];memcpy(saved_job,job,sizeof job);memcpy(saved_target,target,sizeof target);dt=0;tick=0;
   for(unsigned k=0;k<100;++k){c.x[0]=(uintptr_t)job;c.x[1]=1;c.sp=(uintptr_t)stack_+sizeof stack_;fn(&c);}
   paused_changed=memcmp(saved_job,job,sizeof job)||memcmp(saved_target,target,sizeof target);dt=1.f/rate;
  }
  if(row.finished)break;
 }
 last_snapshot.clear();auto append=[&](const void*p,size_t n){auto b=(const unsigned char*)p;last_snapshot.insert(last_snapshot.end(),b,b+n);};
 append(&c,sizeof c);for(auto s:spans)append((const void*)(uintptr_t)s.base,s.size);append(fast_coefficients,sizeof fast_coefficients);
 if(rows.size()>capacity)return 3;memcpy(out,rows.data(),rows.size()*sizeof(Row));stats[0]=rows.size();stats[1]=fresh;stats[2]=paused_changed;stats[3]=calls;stats[4]=dispatches;stats[5]=rows.back().finished;return 0;
 }catch(const std::exception&e){fprintf(stderr,"run_rotation: %s\n",e.what());return 1;}
}
EXPORT size_t rotation_snapshot(void*out,size_t capacity){if(last_snapshot.size()>capacity)return last_snapshot.size();memcpy(out,last_snapshot.data(),last_snapshot.size());return last_snapshot.size();}
EXPORT size_t rotation_reads(uint64_t*out,size_t capacity){if(constant_reads.size()*2>capacity)return constant_reads.size()*2;size_t i=0;for(auto p:constant_reads){out[i++]=p.first;out[i++]=p.second;}return i;}
