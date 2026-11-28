#include "native_immutable_layout.h"
#include <cstdio>
#include <cstdlib>
#include <random>
#include <thread>
using namespace experimental_layout;
struct Attribute {uint32_t format=0,offset=0,stream=0;};
static void check(bool ok){if(!ok)std::abort();}
template<class T>static bool equal(const Values<T>& v,const std::vector<T>& r){return v.size()==r.size()&&(r.empty()||!std::memcmp(v.data(),r.data(),r.size()*sizeof(T)));}
int main(){
 // A zero-sized vector exposes whether it retained earlier nonempty storage.
 // Borrowed blobs preserve that property without allocating during clear.
 Values<uint8_t> blob;std::vector<uint8_t> standard;uint8_t bytes[3]{1,2,3};
 blob.borrow(bytes,3,bytes);standard.assign(bytes,bytes+3);blob.clear();standard.clear();
 check(blob.empty()&&bool(blob.data())==bool(standard.data())&&blob.capacity()==0);
 Values<uint8_t> empty_copy=blob;std::vector<uint8_t> standard_copy=standard;
 check(bool(empty_copy.data())==bool(standard_copy.data()));
 Values<uint8_t> fresh;std::vector<uint8_t> standard_fresh;fresh=blob;standard_fresh=standard;
 check(bool(fresh.data())==bool(standard_fresh.data()));
 blob=empty_copy;standard=standard_copy;check(bool(blob.data())==bool(standard.data()));
 Values<uint8_t> moved_empty(std::move(blob));std::vector<uint8_t> standard_move(std::move(standard));
 check(bool(moved_empty.data())==bool(standard_move.data()));
 auto heap=std::make_unique<Pool<Attribute,37>>();auto& p=*heap;Front<Attribute> front;
 std::array<Attribute,32> input{};std::vector<const Row<Attribute>*> rows;
 for(unsigned i=0;i<37;++i){input[1].offset=i;auto* row=p.intern(32,input.data(),&front);check(row&&row->id==i+1&&row->values[1].offset==i);rows.push_back(row);}
 input[1].offset=100;check(!p.intern(32,input.data(),&front));
 for(unsigned i=0;i<37;++i){input[1].offset=i;check(p.intern(32,input.data(),&front)==rows[i]);check(p.resolve(rows[i]->id,32)==rows[i]);check(!p.resolve(rows[i]->id,31));}
 check(!p.resolve(0,32)&&!p.resolve(38,32)&&!p.resolve(UINT64_MAX,32)&&!p.intern(0,input.data())&&!p.intern(33,input.data())&&!p.intern(1,nullptr));
 Values<Attribute> value;value.adopt(rows[0]);Values<Attribute> copy=value;
 value.mutable_values()[1].offset=900;check(copy[1].offset==0&&value[1].offset==900&&rows[0]->values[1].offset==0);
 copy=value;check(copy[1].offset==900&&!copy.identity());value.clear();check(copy[1].offset==900);
 value.adopt(rows[5]);copy=value;value.adopt(rows[7]);check(copy[1].offset==5&&value[1].offset==7);
 copy=std::move(value);check(copy[1].offset==7&&value.empty());Values<Attribute> moved(std::move(copy));check(moved[1].offset==7&&copy.empty());
 auto parallel=std::make_unique<Pool<Attribute,512>>();
 std::array<std::array<const Row<Attribute>*,100>,4> outputs{};
 std::array<std::thread,4> workers;
 for(unsigned t=0;t<4;++t)workers[t]=std::thread([&,t]{Front<Attribute> cache;std::array<Attribute,5> a{};for(unsigned round=0;round<50;++round)for(unsigned n=0;n<100;++n){a[2].offset=n;auto* r=parallel->intern(5,a.data(),&cache);check(r&&r->values[2].offset==n&&parallel->resolve(r->id,5)==r);outputs[t][n]=r;}});
 for(auto& w:workers)w.join();for(unsigned n=0;n<100;++n)for(unsigned t=1;t<4;++t)check(outputs[t][n]==outputs[0][n]);
 // A cached row from a destroyed pool must never be used after address reuse.
 alignas(Pool<Attribute,1>) std::byte storage[sizeof(Pool<Attribute,1>)];
 Front<Attribute> reused;auto* old=new(storage)Pool<Attribute,1>();input={};input[0].offset=17;check(old->intern(1,input.data(),&reused));old->~Pool();
 auto* next=new(storage)Pool<Attribute,1>();input[0].offset=19;auto* latest=next->intern(1,input.data(),&reused);check(latest&&latest->values[0].offset==19);next->~Pool();
 // Replay A/B/A and mixed pooled/fallback commands against ordinary vectors.
 std::mt19937 rng(0x32109);auto random_pool=std::make_unique<Pool<Attribute,53>>();Front<Attribute> random_front;
 Values<Attribute> current,saved;std::vector<Attribute> reference,saved_reference;
 for(unsigned n=0;n<100000;++n){
  unsigned size=rng()%33;std::vector<Attribute> bytes(size);for(auto& a:bytes){a.format=rng()%8;a.offset=rng()%16;a.stream=rng()%3;}
  if(n%4==0&&n>0)bytes=saved_reference;
  reference=bytes;
  const auto* row=n%3?random_pool->intern(uint32_t(bytes.size()),bytes.data(),&random_front):nullptr;
  if(row)current.adopt(row);else current.assign(bytes.begin(),bytes.end());
  check(equal(current,reference));
  Values<Attribute> snapshot=current;auto expected=reference;
  if(!bytes.empty())bytes[0].offset^=1;check(equal(snapshot,expected));
  if(n%5==0){saved=current;saved_reference=reference;}
  check(current.same(snapshot)&&snapshot.same(current));
  current.clear();check(current.empty()&&equal(snapshot,expected));current=std::move(snapshot);check(equal(current,reference));
 }
 std::puts("PASS immutable layouts: collision chains, bounded stable IDs, concurrent publication, lifetime reuse, copy/materialize/move and 100000 mixed replay states");
}
