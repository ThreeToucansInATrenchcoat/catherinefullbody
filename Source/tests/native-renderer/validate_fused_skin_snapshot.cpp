#include <atomic>
#include <memory>
#include <new>
#include <cstdlib>
#include <cstdio>
#include <random>
#include <chrono>
#include <vector>
static std::atomic<uint64_t> allocations{0};
void* operator new(size_t size){void* p=std::malloc(size?size:1);if(!p)throw std::bad_alloc();allocations.fetch_add(1,std::memory_order_relaxed);return p;}
void operator delete(void* p)noexcept{std::free(p);}
void operator delete(void* p,size_t)noexcept{std::free(p);}
#include "interpolated-skin-output.h"
#include "fused_snapshot_reference.h"
using namespace nx::nvn::replay;

static void prepared_produced(VerifiedSkinOutputs& tracker,const uint8_t* p,uint64_t count,uint64_t stride,const uint8_t* source){
 std::vector<uint8_t> packed;
 if(source&&p&&count&&stride>=12){packed.resize(count*12);experimental_xyz::scalar(packed.data(),source,count,stride);}
 // Exercise both valid prepared buffers and shape mismatch fallback.
 static unsigned calls=0;if(++calls%3==0)packed.push_back(91);
 tracker.produced(p,count,stride,source,&packed);
}

void check(bool ok){if(!ok)std::abort();}
template<class Snapshot>uint64_t trimmed_trial(uint8_t* bytes){auto s=std::make_unique<Snapshot>();s->begin_submit();s->produced(bytes,1024,32,bytes);s->overwrite(bytes+32,1023*32);auto before=allocations.load();s->produced(bytes,1,32,bytes);return allocations.load()-before;}
void counters(const OriginalVerifiedSkinOutputs& a,const VerifiedSkinOutputs& b){check(a.memo_hits105==b.memo_hits105&&a.memo_checked105==b.memo_checked105&&a.memo_wrong105==b.memo_wrong105&&a.page_queries==b.page_queries&&a.page_rejects==b.page_rejects);}
template<class Snapshot>std::pair<uint64_t,double> allocation_trial(uint8_t* bytes){auto s=std::make_unique<Snapshot>();s->begin_submit();for(unsigned n=0;n<32;++n)s->produced(bytes,1024,32,bytes);uint64_t before=allocations.load();auto t0=std::chrono::steady_clock::now();for(unsigned n=0;n<1000;++n)s->produced(bytes,1024,32,bytes);return {allocations.load()-before,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t0).count()/1000};}
int main(){auto original=std::make_unique<OriginalVerifiedSkinOutputs>();auto candidate=std::make_unique<VerifiedSkinOutputs>();std::vector<uint8_t>guest(2<<20),source(2<<20);std::mt19937_64 random(440077);for(size_t n=0;n<guest.size();++n){guest[n]=uint8_t(random());source[n]=uint8_t(random());}original->begin_submit();candidate->begin_submit();uint64_t queries=0,events=0;
 for(unsigned n=0;n<6000;++n){const uint64_t offset=(random()%128)*8192+random()%512;auto* p=guest.data()+offset;auto* from=source.data()+offset;const uint64_t count=random()%129,stride=std::array<uint64_t,6>{12,16,24,32,48,80}[random()%6],bytes=count*stride;
  switch(n%12){
   case 0:case 1:case 2:original->produced(p,count,stride,p);prepared_produced(*candidate,p,count,stride,p);break;
   case 3:original->produced(p,count,stride,p);prepared_produced(*candidate,p,count,stride,p);original->produced(p,count,stride,p);prepared_produced(*candidate,p,count,stride,p);break;
   case 4:{original->produced(p,count,stride,p);prepared_produced(*candidate,p,count,stride,p);uint64_t start=bytes?random()%bytes:0,length=bytes?random()%(bytes-start+1):0;original->overwrite(p+start,length);candidate->overwrite(p+start,length);break;}
   case 5:original->produced(p,count,stride,nullptr);prepared_produced(*candidate,p,count,stride,nullptr);original->seal_write_back(from,p,bytes);candidate->seal_write_back(from,p,bytes);std::memcpy(p,from,bytes);original->write_back(from,p,bytes);candidate->write_back(from,p,bytes);break;
   case 6:original->seal_write_back(from,p,bytes);candidate->seal_write_back(from,p,bytes);std::memcpy(p,from,bytes);original->write_back(from,p,bytes);candidate->write_back(from,p,bytes);break;
   case 7:original->overwrite(p,bytes);candidate->overwrite(p,bytes);std::memcpy(p,from,bytes);break;
   case 8:original->begin_submit();candidate->begin_submit();break;
   case 9:original->produced(p,count,stride,nullptr);prepared_produced(*candidate,p,count,stride,nullptr);break;
   case 10:if(bytes)p[random()%bytes]^=0x80;original->begin_submit();candidate->begin_submit();break;
   case 11:if(n%97==0){original->clear();candidate->clear();}original->produced(p,0,stride,p);prepared_produced(*candidate,p,0,stride,p);break;
  }
  ++events;
  const bool unavailable=n%37==0;auto view=[&](const uint8_t* q,uint64_t)->const uint8_t*{return unavailable?nullptr:q;};
  for(unsigned q=0;q<6;++q){auto* at=q%2?p+(q%3)*stride:guest.data()+(random()%128)*8192;const uint64_t length=random()%16;check(original->contains(at,length,view)==candidate->contains(at,length,view));check(original->positions(at,count,stride,view)==candidate->positions(at,count,stride,view));queries+=2;}
  counters(*original,*candidate);
 }
 // A trimmed large snapshot must not retain its oversized allocation when replaced.
 if(std::getenv("CATHERINE_PARALLEL141")&&std::getenv("CATHERINE_PARALLEL141")[0]=='1')check(trimmed_trial<OriginalVerifiedSkinOutputs>(guest.data())==trimmed_trial<VerifiedSkinOutputs>(guest.data()));
 
 // Retired-record pruning and persistent/fenced states beyond the record cap.
 original->clear();candidate->clear();original->begin_submit();candidate->begin_submit();auto view=[](const uint8_t* q,uint64_t){return q;};
 for(unsigned n=0;n<1200;++n){auto* p=guest.data()+n*32;original->produced(p,1,32,p);prepared_produced(*candidate,p,1,32,p);original->seal_write_back(p,p,32);candidate->seal_write_back(p,p,32);original->write_back(p,p,32);candidate->write_back(p,p,32);check(original->contains(p,12,view)==candidate->contains(p,12,view));++queries;}
 for(unsigned n=0;n<1200;++n){auto* p=guest.data()+n*32;check(original->positions(p,1,32,view)==candidate->positions(p,1,32,view));++queries;}counters(*original,*candidate);
 // Snapshot byte-budget pruning: each producer owns six MiB of exact XYZ data.
 original->clear();candidate->clear();original->begin_submit();candidate->begin_submit();std::vector<uint8_t>big(8*6*1024*1024,0x73);constexpr uint64_t count=524288,span=count*12;
 for(unsigned n=0;n<8;++n){auto* p=big.data()+n*span;original->produced(p,count,12,p);prepared_produced(*candidate,p,count,12,p);original->seal_write_back(p,p,span);candidate->seal_write_back(p,p,span);original->write_back(p,p,span);candidate->write_back(p,p,span);check(original->positions(p,count,12,view)==candidate->positions(p,count,12,view));++queries;}
 for(unsigned n=0;n<8;++n){auto* p=big.data()+n*span;check(original->positions(p,count,12,view)==candidate->positions(p,count,12,view));++queries;}counters(*original,*candidate);original.reset();candidate.reset();
 auto old=allocation_trial<OriginalVerifiedSkinOutputs>(guest.data()),now=allocation_trial<VerifiedSkinOutputs>(guest.data());check(old.first==now.first);
 std::printf("PASS %llu ordered events / %llu original API comparisons, overlapping CPU/GPU producers, slices, stale/null views, fenced write-back, record/32MiB limits; allocations %llu -> %llu per 1000 replacements; kernel %.3f -> %.3f us/replacement\n",(unsigned long long)events,(unsigned long long)queries,(unsigned long long)old.first,(unsigned long long)now.first,old.second,now.second);
}
