#include <algorithm>
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <string>
#include "../imports/base/guest-timing/include/confessional_voice.h"
#include "../imports/base/asset_pak.h"
#include "../imports/base/guest-timing/include/regional_phone_mail.h"
#include "../imports/base/guest-timing/include/community_language_pack.h"

static int profile=0,language=-1;
extern "C" int asset_pak_peek_profile(){return profile;}
namespace catherine::community { int selected(){return language;} }

static const catherine::community::Record* find(const catherine::community::Pack& pack,const catherine::community::regional::Lookup& key) {
    if(key.kind==2) {
        const auto it=pack.strings.find({2,key.hash});
        return it!=pack.strings.end()&&it->second.from==key.size?&it->second:nullptr;
    }
    const auto& index=key.kind==1?pack.pages:pack.overlays;
    const auto range=index.equal_range({key.a,key.b});
    for(auto it=range.first;it!=range.second;++it)
        if(it->second.hash==key.hash&&it->second.from==key.size)return &it->second;
    return nullptr;
}

static catherine::community::Bytes read_file(const char* path) {
    std::ifstream file(path,std::ios::binary|std::ios::ate);assert(file);
    catherine::community::Bytes bytes(size_t(file.tellg()));file.seekg(0);
    assert(file.read(reinterpret_cast<char*>(bytes.data()),bytes.size()));return bytes;
}
static void mail(const catherine::community::Pack& english,const char* original,const char* regional) {
    using namespace catherine::community;
    const auto source=read_file(regional),western=read_file(original);
    Bytes manager(8+128*0x65d0,0);
    const unsigned rows=catherine_regional_phone_mail(manager.data(),source.data(),source.size());
    assert(rows==75);
    unsigned checked=0;
    for(unsigned row=0;row<rows;++row) {
        auto* body=manager.data()+8+row*0x65d0+0xb0;
        unsigned size=0;while(size<800&&get<uint16_t>(body+size))size+=2;
        const auto* expected=western.data()+row*0x65d0+308;
        unsigned n=0;while(n<800&&get<uint16_t>(expected+n))n+=2;
        const auto* target=english.lookup(2,expected,n+2);
        const auto* translated=active()->lookup(2,body,size+2);
        Bytes metadata(manager.data()+8+row*0x65d0,manager.data()+8+row*0x65d0+40);
        catherine_community_mail_row(manager.data()+8+row*0x65d0);
        assert(!std::memcmp(metadata.data(),manager.data()+8+row*0x65d0,40));
        if(target&&translated) {
            unsigned length=0;while(length<800&&get<uint16_t>(target+length))length+=2;
            assert(length<800&&!std::memcmp(body,target,length+2));++checked;
        }
    }
    assert(checked>=15);
    std::printf("mail id=%d native_profile=%d rows=%u verified=%u\n",language,profile,rows,checked);
}

int main(int argc,char** argv) {
    assert(argc==2||argc==6);
    {
#ifdef _WIN32
        _putenv_s("RECOMPLAUNCHER_DATA",argv[1]);
#else
        setenv("RECOMPLAUNCHER_DATA",argv[1],1);
#endif
    }
    using namespace catherine::community;
    Bytes bank(256,0),header(32,0),message_owner(0x300,0);
    const auto store=[](uint8_t* p,auto n){std::memcpy(p,&n,sizeof n);};
    store(bank.data()+8,uint32_t(bank.size()));store(header.data()+0x18,uint32_t(16));
    store(bank.data()+16,uint32_t(32));std::memcpy(bank.data()+36,"MSG_ZANGE_030",14);
    store(message_owner.data()+0x18,uint64_t(uintptr_t(header.data())));
    store(message_owner.data()+0x278,uint64_t(uintptr_t(bank.data())));
    const auto owner=uint64_t(uintptr_t(message_owner.data()));
    namespace cv=catherine::confessional_voice;
    assert(cv::question(owner));
    for(int id=first;id<end;++id) {
        const int previous=cv::begin(owner,true);assert(cv::muted);
        const int nested=cv::begin(0,false);assert(!cv::muted);
        cv::restore(nested);assert(cv::muted);cv::restore(previous);assert(!cv::muted);
    }
    cv::begin(owner,false);assert(!cv::muted);
    std::memcpy(bank.data()+36,"MSG_INTRO_030",14);assert(!cv::question(owner));
    cv::begin(owner,true);assert(!cv::muted);
    store(bank.data()+16,uint32_t(255));assert(!cv::question(owner));
    unsigned total_pages=0,total_raw=0,total_art=0,missing_art=0;
    for(int id=first;id<end;++id) {
        const auto path=std::filesystem::path(argv[1])/(std::string(codes[id-first])+".pak");
        profile=0;Pack western;assert(western.load(id,path));
        for(int region=1;region<=2;++region) {
            profile=region;Pack adapted;assert(adapted.load(id,path));
            unsigned pages=0,raw=0,art=0;
            regional::each([&](const regional::Lookup& source,const regional::Lookup& target,const uint8_t*,unsigned count) {
                const auto* expected=find(western,target);
                if(!expected)return;
                const auto* actual=find(adapted,source);
                if(source.kind==8) {
                    if(!actual){++missing_art;return;}
                    assert(actual->vector);
                    assert(labels::valid_text({actual->data,actual->to},source.a,source.b,source.size,adapted.glyphs));
                    ++art;return;
                }
                assert(actual&&actual->to==expected->to);
                assert(!std::memcmp(actual->data,expected->data,actual->to));
                if(source.kind==1)++pages;else ++raw;
            });
            assert(pages>40000&&raw>100&&art>10);
            language=id;
            for(unsigned question=2;question<=97;++question) {
                if(!confessional_ready(question))std::printf("missing confessional %s %u\n",codes[id-first],question);
                assert(confessional_ready(question));
                for(unsigned cell=question*3;cell<question*3+3;++cell) {
                    const auto& key=regional::western_confessional[cell];
                    const auto it=western.strings.find({2,key.hash});
                    assert(it!=western.strings.end()&&it->second.from==key.bytes);
                    const auto output=confessional_text(0x1234,cell);
                    assert(output!=0x1234);
                    assert(!std::memcmp((const void*)(uintptr_t)output,it->second.data,it->second.to));
                }
            }
            assert(!confessional_ready(1)&&!confessional_ready(98));

            if(argc==6) {
                language=id;
                if(region==1)mail(western,argv[2],argv[3]);
                else {mail(western,argv[2],argv[4]);mail(western,argv[2],argv[5]);}
            }
            total_pages+=pages;total_raw+=raw;total_art+=art;
            std::printf("%s region=%d pages=%u raw=%u art=%u\n",codes[id-first],region,pages,raw,art);
        }
    }
    auto* incomplete=const_cast<Pack*>(active());
    incomplete->strings.erase({2,regional::western_confessional[7].hash});
    assert(!confessional_ready(2));
    for(unsigned cell=6;cell<=8;++cell)assert(confessional_text(0x1234,cell)==0x1234);
    std::printf("PASS regional pack aliases: pages=%u raw=%u art=%u skipped_art=%u\n",total_pages,total_raw,total_art,missing_art);
}
