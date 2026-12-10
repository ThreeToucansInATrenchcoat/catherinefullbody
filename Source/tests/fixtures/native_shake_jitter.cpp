struct Logical{unsigned char camera[0x700],sdk[0x200];unsigned rng;std::vector<uint64_t> ledger;};
int main(int argc,char**argv){try{
 if(argc!=1)return 2;
 spans={{(uintptr_t)camera,sizeof camera},{(uintptr_t)app,sizeof app},{(uintptr_t)stack_,sizeof stack_},{(uintptr_t)basis,sizeof basis},{(uintptr_t)sdk,sizeof sdk}};
 const float patterns[][8]={{.017f,.032f,.018f,.033f,.003f,.004f,.043f,.001f},{1.f/240,.049f,.001f,1.f/120,.02f,.005f,.027f,.001f},{.001f,.001f,.001f,.001f,.001f,.001f,.001f,.001f}};
 unsigned comparisons=0;
 for(unsigned pattern=0;pattern<3;++pattern){std::vector<Logical> reference;double largest_queue=0,max_lag=0;unsigned emits=0;
  for(unsigned variant=0;variant<2;++variant){Cpu c=setup(60);ST32((uintptr_t)camera+0x640,bits(100));double time=0;for(unsigned frame=1;frame<=500;++frame){float dt=patterns[pattern][(frame-1)%8];time+=dt;call(&c,variant,time,dt,frame);Logical row{};memcpy(row.camera,camera,sizeof camera);memcpy(row.sdk,sdk,sizeof sdk);memset(row.camera+0x130,0,12);memset(row.sdk+0xa0,0,16);row.rng=rng_calls;row.ledger=trace;
   if(!variant)reference.push_back(row);else{auto&r=reference[frame-1];if(memcmp(row.camera,r.camera,sizeof camera)||memcmp(row.sdk,r.sdk,sizeof sdk)||row.rng!=r.rng||row.ledger!=r.ledger)throw std::runtime_error("jitter changed logical Source or service order");if(!native_shake_owners[0].valid)throw std::runtime_error("unexpected jitter fallback");auto&s=native_shake_owners[0].motion;double queued=0;for(unsigned k=0;k<s.count;++k)queued+=s.queue[k].remaining;largest_queue=fmax(largest_queue,queued);if(tick){++emits;max_lag=fmax(max_lag,queued);}++comparisons;}
  }}
  printf("pattern=%u logical_comparisons=500 producer_events=%u max_queued_s=%.9g event_completion_lag_s=%.9g (render_quantization_extra)\n",pattern,emits,largest_queue,max_lag);
 }
 printf("PASS total=%u actual_callback+publisher jitter comparisons\n",comparisons);return 0;
 }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 1;}}
