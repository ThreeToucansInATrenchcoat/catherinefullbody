#pragma once
// Process-owned immutable layouts, with an ordinary owned fallback.
#include <array>
#include <cstdlib>
#include <cstdio>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <type_traits>
#include <utility>
#include <vector>
namespace experimental_layout {
inline constexpr uint64_t command_tag=0x4e4c41594f555431ull;
inline int mode(){static const int value=[] {const auto* e=std::getenv("CATHERINE_NATIVE_LAYOUT_POOL");return e?std::atoi(e):1;}();return value;}
inline void recorded(unsigned kind,uint32_t id){
    static thread_local uint64_t queries=0;
    if(++queries==1||queries%100000==0)std::fprintf(stderr,"Native immutable layouts recorded: queries %llu kind %u id %u\n",(unsigned long long)queries,kind,id);
}
inline void replayed(unsigned kind,uint32_t id){
    static thread_local uint64_t queries=0;
    if(++queries==1||queries%100000==0)std::fprintf(stderr,"Native immutable layouts replayed: queries %llu kind %u id %u\n",(unsigned long long)queries,kind,id);
}

inline uint64_t new_pool_cookie(){
    static std::atomic<uint64_t> next{1};
    uint64_t value=next.load(std::memory_order_relaxed);
    while(value!=UINT64_MAX){if(next.compare_exchange_weak(value,value+1,std::memory_order_relaxed))return value;}
    return 0; // Saturation disables only the optional per-thread front cache.
}
template<class Value>struct Row {
    std::array<Value,32> values{};
    uint32_t count=0,id=0,next=0;
};
template<class Value>uint64_t layout_hash(const void* bytes,uint32_t count){
    const size_t size=size_t(count)*sizeof(Value);
    uint64_t first=0,last=0;
    std::memcpy(&first,bytes,std::min(size,sizeof first));
    std::memcpy(&last,static_cast<const uint8_t*>(bytes)+size-std::min(size,sizeof last),std::min(size,sizeof last));
    uint64_t hash=first^(last*0x9e3779b97f4a7c15ull)^(uint64_t(count)*0xbf58476d1ce4e5b9ull);
    hash^=hash>>32;hash^=hash>>16;return hash;
}
template<class Value>struct Front {
    uint64_t cookie=0;
    const Row<Value>* rows[128][2]{};
    const Row<Value>* find(uint64_t owner,uint64_t hash,uint32_t count,const void* bytes){
        if(!owner)return nullptr;
        if(cookie!=owner){cookie=owner;std::memset(rows,0,sizeof rows);return nullptr;}
        for(auto* row:rows[hash&127])if(row&&row->count==count&&!std::memcmp(row->values.data(),bytes,size_t(count)*sizeof(Value)))return row;
        return nullptr;
    }
    void remember(uint64_t owner,uint64_t hash,const Row<Value>* row){
        if(!owner||!row)return;
        if(cookie!=owner){cookie=owner;std::memset(rows,0,sizeof rows);}
        auto& pair=rows[hash&127];pair[1]=pair[0];pair[0]=row;
    }
};
template<class Value,size_t Capacity=4096>class Pool {
    static_assert(std::is_trivially_copyable_v<Value> && Capacity<UINT32_MAX);
    std::array<std::unique_ptr<Row<Value>>,Capacity+1> owned;
    std::array<std::atomic<const Row<Value>*>,Capacity+1> published{};
    std::array<uint32_t,1024> heads{};
    uint32_t used=0;
    std::mutex lock;
    const uint64_t cookie=new_pool_cookie();
public:
    const Row<Value>* intern(uint32_t count,const void* bytes,Front<Value>* front=nullptr){
        if(!bytes||!count||count>32)return nullptr;
        const auto hash=layout_hash<Value>(bytes,count);
        if(front)if(const auto* row=front->find(cookie,hash,count,bytes))return row;
        std::lock_guard guard(lock);
        for(uint32_t id=heads[hash&1023];id;id=owned[id]->next){
            const auto* row=owned[id].get();
            if(row->count==count&&!std::memcmp(row->values.data(),bytes,size_t(count)*sizeof(Value))){
                if(front)front->remember(cookie,hash,row);return row;
            }
        }
        if(used==Capacity)return nullptr;
        auto row=std::make_unique<Row<Value>>();
        row->count=count;row->id=used+1;row->next=heads[hash&1023];
        std::memcpy(row->values.data(),bytes,size_t(count)*sizeof(Value));
        const auto* result=row.get();owned[++used]=std::move(row);heads[hash&1023]=used;
        published[used].store(result,std::memory_order_release);
        if(front)front->remember(cookie,hash,result);return result;
    }
    const Row<Value>* resolve(uint64_t id,uint32_t count)const{
        if(!id||id>Capacity||!count||count>32)return nullptr;
        const auto* row=published[size_t(id)].load(std::memory_order_acquire);
        return row&&row->count==count?row:nullptr;
    }
};
template<class Value>Pool<Value>& pool(){
    // Commands and interpolation templates can outlive recording lists. Bounded
    // rows and IDs live until process exit, independent of static teardown order.
    static auto* value=new Pool<Value>();return *value;
}
template<class Value>class Values {
    std::vector<Value> owned;
    const Value* borrowed=nullptr;
    size_t borrowed_count=0;
    const void* borrowed_identity=nullptr;
    static const Value* empty_storage(){static const Value value{};return &value;}
public:
    using value_type=Value;
    Values()=default;
    template<class It>Values(It first,It last):owned(first,last){}
    Values(const Values& other){if(other.borrowed&&other.borrowed_count)borrow(other.borrowed,other.borrowed_count,other.borrowed_identity);else owned=other.owned;}
    Values& operator=(const Values& other){
        if(this!=&other){if(other.borrowed&&other.borrowed_count)borrow(other.borrowed,other.borrowed_count,other.borrowed_identity);else assign(other.begin(),other.end());}return *this;
    }
    Values(Values&& other)noexcept:owned(std::move(other.owned)),borrowed(std::exchange(other.borrowed,nullptr)),borrowed_count(std::exchange(other.borrowed_count,0)),borrowed_identity(std::exchange(other.borrowed_identity,nullptr)){}
    Values& operator=(Values&& other)noexcept{
        if(this!=&other){owned=std::move(other.owned);borrowed=std::exchange(other.borrowed,nullptr);borrowed_count=std::exchange(other.borrowed_count,0);borrowed_identity=std::exchange(other.borrowed_identity,nullptr);}return *this;
    }
    const Value* data()const{return borrowed?borrowed:owned.data();}
    size_t size()const{return borrowed?borrowed_count:owned.size();}
    size_t capacity()const{return owned.capacity();}
    bool empty()const{return !size();}
    const Value* begin()const{return data();}
    const Value* end()const{return empty()?data():data()+size();}
    const Value& operator[](size_t n)const{return data()[n];}
    const void* identity()const{return borrowed_identity;}
    void borrow(const Value* bytes,size_t count,const void* identity){owned.clear();borrowed=bytes;borrowed_count=count;borrowed_identity=identity;}
    void adopt(const Row<Value>* value){if(value)borrow(value->values.data(),value->count,value);else clear();}
    template<class It>void assign(It first,It last){
        // An empty assignment to a previously nonempty vector retains storage.
        // The compatibility replay uses data()!=nullptr even for a zero count.
        // Preserve that observable property after an immutable nonempty span.
        if(first==last&&borrowed&&owned.capacity()==0){owned.clear();borrowed=empty_storage();borrowed_count=0;borrowed_identity=nullptr;return;}
        owned.assign(first,last);borrowed=nullptr;borrowed_count=0;borrowed_identity=nullptr;
    }
    void clear(){const bool witness=borrowed&&owned.capacity()==0;owned.clear();borrowed=witness?empty_storage():nullptr;borrowed_count=0;borrowed_identity=nullptr;}
    std::vector<Value>& mutable_values(){
        if(borrowed){if(!borrowed_count&&owned.capacity()==0)owned.reserve(1);owned.assign(borrowed,borrowed+borrowed_count);borrowed=nullptr;borrowed_count=0;borrowed_identity=nullptr;}return owned;
    }
    void resize(size_t n){mutable_values().resize(n);}
    bool same(const Values& other)const{
        if(borrowed_identity&&borrowed_identity==other.borrowed_identity&&size()==other.size())return true;
        return size()==other.size()&&(empty()||!std::memcmp(data(),other.data(),size()*sizeof(Value)));
    }
};
}
