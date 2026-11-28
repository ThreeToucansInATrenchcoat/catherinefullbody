// Compare the complete original transport against the structural candidate.
#include "root9_transport_reference.h"
#include <random>
#include <tuple>
#include <cstdlib>
#include <memory>
using namespace catherine::root9;
static uint64_t event_number=0;
static void check(bool ok,const char* what){if(!ok){std::fprintf(stderr,"FAIL %s at event %llu\n",what,(unsigned long long)event_number);std::abort();}}
static bool packet_equal(const RigidPacket& a,const RigidPacket& b){
    const auto& x=a.background;const auto& y=b.background;
    return std::tie(x.identity,x.mesh,x.parent,x.resource,x.storage,x.roster,x.rows,x.clock,x.count)==std::tie(y.identity,y.mesh,y.parent,y.resource,y.storage,y.roster,y.rows,y.clock,y.count)&&
        !std::memcmp(&a.owner,&b.owner,sizeof a.owner)&&std::tie(a.mesh,a.serial,a.address,a.size,a.words)==std::tie(b.mesh,b.serial,b.address,b.size,b.words);
}
struct Harness {
    ReferenceRigidTransport a;RigidTransport b;
    ReferenceRigidTransport::Thread at[3]{};RigidTransport::Thread bt[3]{};
    std::map<uint64_t,std::array<uint32_t,16>> memory;
    using Call=std::tuple<unsigned,uint64_t,uint64_t>;
    std::vector<Call> calls_a,calls_b;
    uint64_t generation=1;bool fail_read=false;
    std::vector<uint64_t> probes{0,1000,1064,1128,2000,2064,UINT64_MAX-64,UINT64_MAX-32};
    BackgroundOwner owner{1,100,200,300,400,500,600,0,1};
    auto reader(std::vector<Call>& calls){return [&,log=&calls](uint64_t address,void* to,size_t size){
        log->emplace_back(1,address,size);auto p=memory.find(address);
        if(fail_read||size!=64||p==memory.end())return false;
        std::memcpy(to,p->second.data(),64);return true;
    };}
    auto live(std::vector<Call>& calls){return [&,log=&calls](const RigidPacket& p){log->emplace_back(2,p.background.identity,p.serial);return p.background.identity==generation;};}
    void same_calls(){check(calls_a==calls_b,"callback order/count/arguments");calls_a.clear();calls_b.clear();}
    void verify(){
        same_calls();
        for(unsigned n=0;n<3;++n){
            check(at[n].cursor.valid==bt[n].cursor.valid&&at[n].upload_owned==bt[n].upload_owned,"validity flags");
            if(at[n].cursor.valid)check(at[n].cursor.epoch==bt[n].cursor.epoch&&at[n].cursor.copy.cpu==bt[n].cursor.copy.cpu&&packet_equal(at[n].cursor.copy.packet,bt[n].cursor.copy.packet),"valid cursor");
            const auto& x=at[n].address;const auto& y=bt[n].address;
            check(x.valid==y.valid,"address valid flag");
            if(x.valid)check(std::tie(x.backing,x.base,x.epoch)==std::tie(y.backing,y.base,y.epoch),"valid address");
            if(at[n].upload_owned)check(packet_equal(at[n].latest_upload,bt[n].latest_upload),"owned latest packet");
            RigidPacket previous{};
            check(a.force_bind(at[n],nullptr)==b.force_bind(bt[n],nullptr)&&a.force_bind(at[n],&previous)==b.force_bind(bt[n],&previous),"force bind");
            for(auto gpu:probes)for(unsigned size:{64u,63u}){
                RigidPacket x{},y{};bool ax=a.snapshot(at[n],gpu,size,x,reader(calls_a),live(calls_a));
                bool by=b.snapshot(bt[n],gpu,size,y,reader(calls_b),live(calls_b));
                check(ax==by&&packet_equal(x,y),"snapshot output");same_calls();
            }
        }
    }
    void copied(uint64_t src,bool valid=true){
        ++event_number;auto& words=memory[src];for(unsigned k=0;k<16;++k)words[k]=uint32_t(src+k*17);
        auto p=owner;if(!valid)p.identity=0;
        check(a.copied_background(p,src,reader(calls_a))==b.copied_background(p,src,reader(calls_b)),"copied bool");verify();
    }
    void loaded(unsigned n,uint64_t src){++event_number;a.loaded(at[n],src,reader(calls_a),live(calls_a));b.loaded(bt[n],src,reader(calls_b),live(calls_b));verify();}
    void upload(unsigned n,uint64_t cpu,uint64_t backing,uint64_t offset){++event_number;a.uploaded(at[n],cpu,backing,offset,reader(calls_a),live(calls_a));b.uploaded(bt[n],cpu,backing,offset,reader(calls_b),live(calls_b));verify();}
    void address(unsigned n,uint64_t backing,uint64_t base){++event_number;a.buffer_address(at[n],backing,base,reader(calls_a),live(calls_a));b.buffer_address(bt[n],backing,base,reader(calls_b),live(calls_b));verify();}
    void clear(){++event_number;a.clear();b.clear();verify();}
    void invalidate(uint64_t address,uint64_t size){++event_number;a.invalidate(address,size);b.invalidate(address,size);verify();}
    void retire(uint64_t model){++event_number;a.retire(model);b.retire(model);verify();}
    void owned(unsigned n,uint64_t src,uint64_t dst,uint64_t backing,uint64_t offset){
        copied(src);loaded(n,src);auto& d=memory[dst];const auto& s=memory[src];
        for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c)d[4*r+c]=s[4*c+r];
        upload(n,dst,backing,offset);
    }
};
int main(){
    auto hp=std::make_unique<Harness>();auto& h=*hp;
    // Unowned pending is shared, survives unrelated address callbacks, and
    // materializes before a second row even if it belongs to another thread.
    h.upload(0,700,800,64);h.address(1,900,2000);h.address(2,800,1000);
    h.upload(0,700,800,64);h.upload(1,701,900,0);h.address(2,900,2000);h.address(1,800,1000);
    h.owned(0,400,700,800,64);h.address(1,800,1000);
    for(unsigned d=1;d<64;++d){
        h.clear();h.owned(0,400,700,800,64);h.address(0,800,1000);
        h.loaded(1,0);h.upload(1,700+d,900,0);h.address(1,900,2000);
        h.clear();h.owned(0,400,700,800,64);h.address(0,800,1000);
        h.loaded(1,0);h.upload(1,9999,800,64+d);h.address(2,800,1000);
        h.clear();h.owned(0,400,700,800,64);h.address(0,800,1000);
        h.loaded(1,0);h.upload(1,9999,900,0);h.address(1,900,1064+d);
    }
    for(uint64_t base:{uint64_t(0),UINT64_MAX,UINT64_MAX-64,UINT64_MAX-128}){
        h.upload(0,700,800,64);h.address(2,800,base);
    }
    h.upload(0,0,800,0);h.upload(1,700,0,0);h.upload(2,700,800,UINT64_MAX);
    // A tag can appear after an unowned upload; resolving the latter still
    // erases it in GPU address order.
    h.clear();h.upload(0,1234,888,64);h.owned(1,400,700,800,64);h.address(1,800,1000);h.address(2,888,1000);
    h.owned(0,400,700,800,64);h.address(0,800,1000);h.generation=2;h.verify();h.generation=1;
    h.memory[700][0]^=1;h.verify();h.retire(0);h.invalidate(1064,1);
    // Exercise both map count and per-backing vector bounds.
    for(bool common:{false,true}){
        h.clear();h.loaded(0,0);
        for(unsigned i=0;i<4100;++i)h.upload(i%3,0x100000+i*64,common?0x900000:0x900000+i,128ull*i);
        if(common)h.address(2,0x900000,0x1000000);
        else for(unsigned i=0;i<4100;++i)h.address(i%3,0x900000+i,0x1000000);
    }
    // Copied/tag limits and reusable pending-node paths with owned packets.
    h.clear();h.probes={0x1000000,0x1000040,0x1000080};
    for(unsigned i=0;i<4100;++i){h.owned(i%3,0x200000+i*64,0x300000+i*64,0x900000,128ull*i);h.address((i+1)%3,0x900000,0x1000000);}
    std::mt19937_64 rng(0x403060);
    h.probes={1000,1064,1128,2000,2064,UINT64_MAX-64};
    for(unsigned i=0;i<12000;++i){
        unsigned n=rng()%3;uint64_t cpu=700+(rng()%4)*32,backing=800+rng()%3,offset=(rng()%5)*32;
        switch(rng()%13){
        case 0:h.clear();break;case 1:h.copied(400+(rng()%5)*64);break;
        case 2:h.loaded(n,400+(rng()%6)*64);break;
        case 3:case 4:case 5:h.upload(n,cpu,backing,offset);break;
        case 6:case 7:h.address(n,backing,(rng()%3)*1000);break;
        case 8:h.invalidate((rng()%3)*1000+(rng()%5)*32,rng()%130);break;
        case 9:h.generation=1+rng()%2;h.verify();break;
        case 10:h.fail_read=!h.fail_read;h.verify();break;
        case 11:h.retire(rng()%3);break;
        case 12:h.owned(n,400,700,backing,offset);break;
        }
    }
    experimental_root9::TagOverlapFilter filter;
    for(unsigned d=0;d<64;++d){filter.clear();filter.insert(1000);check(!filter.absent(1000+d)&&!filter.absent(1000-d),"filter byte overlaps");filter.erase(1000);check(filter.absent(1000),"filter balanced erase");}
    filter.clear();for(unsigned i=0;i<65536;++i)filter.insert(1000);check(!filter.absent(1000),"filter saturation conservative");
    filter.erase(1000);check(!filter.absent(1000),"saturated erase conservative");filter.clear();check(filter.absent(1000),"filter reset");
    filter.insert(UINT64_MAX-32);check(!filter.absent(UINT64_MAX-63),"filter maximum address");
    std::printf("PASS %llu full differential events, aliases, callbacks, cross-thread pending, bounds, retirement, filter saturation\n",(unsigned long long)event_number);
}
