
static void qa_set_environment(const char*name,const char*value){
#ifdef _WIN32
 _putenv_s(name,value);
#else
 setenv(name,value,1);
#endif
}

int main(){try{
 spans={{(uintptr_t)camera,sizeof camera},{(uintptr_t)app,sizeof app},{(uintptr_t)stack_,sizeof stack_},{(uintptr_t)basis,sizeof basis},{(uintptr_t)sdk,sizeof sdk}};
 unsigned exacts=0,records=0;
 for(const char*env:{"","0","01","true","1"})for(unsigned rate:{30,60,120,240,1000}){
  qa_set_environment("CATHERINE_QA_NATIVE_SHAKE_DONE",env);Snapshot baseline{};uint64_t reads=0;
  for(unsigned variant=0;variant<2;++variant){
   Cpu c=setup(rate);qa_native_shake_done_count=qa_native_shake_done_sequence=0;guest_reads=0;double time=0;
   for(unsigned frame=1;frame<=rate;++frame){
    time+=1.f/rate;call(&c,variant,time,1.f/rate,frame);
    if(variant&&env[0]=='1'&&!env[1]&&rate>30){
     auto&q=qa_native_shake_done_rows[(qa_native_shake_done_count-1)%4096];
     if(!qa_native_shake_done_count||q.serial!=frame||q.frame!=frame_clock||q.owner!=(uintptr_t)camera||q.sdk!=(uintptr_t)sdk||q.input_time!=bits((float)time)||memcmp(q.cache,camera+0x130,12)||memcmp(q.sdk_offset,sdk+0xa0,12)||memcmp(q.cache,q.sdk_offset,12)||q.queued>4||qa_native_shake_done_sequence!=2*qa_native_shake_done_count)throw std::runtime_error("after-sink record mismatch");
     ++records;
    }
   }
   auto current=shot(c);
   if(!variant){baseline=current;reads=guest_reads;}
   else{exact(baseline,current);++exacts;
    if(!(env[0]=='1'&&!env[1]&&rate>30)&&(qa_native_shake_done_count||guest_reads!=reads))throw std::runtime_error("disabled observer guest reads/records");}
  }
 }
 qa_set_environment("CATHERINE_QA_NATIVE_SHAKE_DONE","1");
 {Cpu c=setup(60);qa_native_shake_done_count=qa_native_shake_done_sequence=0;
  call(&c,true,1./60,1.f/60,1);auto count=qa_native_shake_done_count;
  for(unsigned i=0;i<100;++i)call(&c,true,1./60,0,2+i);
  if(qa_native_shake_done_count!=count)throw std::runtime_error("paused call published completed sink");
  call(&c,true,2./60,1.f/60,102,0x1234);
  if(qa_native_shake_done_count!=count)throw std::runtime_error("foreign caller published");}
 qa_native_shake_done_count=qa_native_shake_done_sequence=0;
 for(unsigned i=0;i<5000;++i){QaNativeShakeDone row{};row.owner=i;qa_native_shake_done_publish(row);}
 for(uint64_t i=5000-4096;i<5000;++i)if(qa_native_shake_done_rows[i%4096].serial!=i+1||qa_native_shake_done_rows[i%4096].owner!=i)throw std::runtime_error("ring wrap");
 qa_native_shake_done_count=UINT64_MAX/2;qa_native_shake_done_sequence=UINT64_MAX-1;
 QaNativeShakeDone row{};qa_native_shake_done_publish(row);
 if(qa_native_shake_done_count!=UINT64_MAX/2||qa_native_shake_done_sequence!=UINT64_MAX-1)throw std::runtime_error("sequence overflow");
 printf("PASS Source snapshots=%u completed records=%u pause100/foreign/wrap5000/overflow sizeof=%zu\n",exacts,records,sizeof(QaNativeShakeDone));return 0;
 }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 1;}}
