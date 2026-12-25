#pragma once
#include <atomic>
#include "../imports/graphics/src/nvn/poll_badge.h"
#include <chrono>
#include <cstdlib>
#include <memory>
#include <string>
#include <thread>
#include <charconv>
#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#pragma comment(lib,"winhttp.lib")
#else
#include <dlfcn.h>
#endif

extern "C" int catherine_display_language_index(void);
extern "C" int catherine_confessional_western_ready(unsigned question);

namespace confessional {
using namespace std::chrono;
static std::atomic<bool> enabled{true};
// Resource locale and question locale are separate. Added packs present the
// Western questions and must never contribute to Japanese/Asian statistics.
inline int question_language(int resource_language) {
    const int selected=catherine_display_language_index();
    return selected>=9 && selected<19 ? 0 : resource_language;
}
constexpr auto budget = milliseconds(1250);
constexpr char host[] = "catherine-confessional-test.three-toucans-games.workers.dev";

static std::string post(std::string body) {
    std::string result;
#ifdef _WIN32
    using Handle = std::unique_ptr<void,decltype(&WinHttpCloseHandle)>;
    Handle session(WinHttpOpen(L"Catherine-Full-Body/2.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        nullptr,nullptr,0),WinHttpCloseHandle);
    if(!session || !WinHttpSetTimeouts(session.get(),500,500,600,1000)) return {};
    std::wstring domain(host,host+sizeof(host)-1);
    Handle server(WinHttpConnect(session.get(),domain.c_str(),443,0),WinHttpCloseHandle);
    if(!server) return {};
    Handle request(WinHttpOpenRequest(server.get(),L"POST",L"/vote",nullptr,nullptr,nullptr,
        WINHTTP_FLAG_SECURE),WinHttpCloseHandle);
    DWORD policy=WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    DWORD n=DWORD(body.size()), status=0, len=sizeof(status);
    if(!request || !WinHttpSetOption(request.get(),WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy))
        || !WinHttpSendRequest(request.get(),L"Content-Type: application/octet-stream",DWORD(-1),body.data(),n,n,0)
        || !WinHttpReceiveResponse(request.get(),nullptr)
        || !WinHttpQueryHeaders(request.get(),WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,
             nullptr,&status,&len,nullptr) || status!=200) return {};
    for(;;) {
        char buf[64];
        DWORD count=0;
        if(!WinHttpReadData(request.get(),buf,sizeof(buf),&count) || result.size()+count>48) return {};
        if(!count) break;
        result.append(buf,count);
    }
#else
    // Optional system libcurl, stable easy API ABI. No process or shell involved.
    static void* lib=dlopen("libcurl.so.4",RTLD_NOW|RTLD_LOCAL);
    if(!lib) return {};
    auto init=(void*(*)())dlsym(lib,"curl_easy_init");
    auto set=(int(*)(void*,int,...))dlsym(lib,"curl_easy_setopt");
    auto run=(int(*)(void*))dlsym(lib,"curl_easy_perform");
    auto info=(int(*)(void*,int,...))dlsym(lib,"curl_easy_getinfo");
    auto done=(void(*)(void*))dlsym(lib,"curl_easy_cleanup");
    auto append=(void*(*)(void*,const char*))dlsym(lib,"curl_slist_append");
    auto release=(void(*)(void*))dlsym(lib,"curl_slist_free_all");
    if(!init||!set||!run||!info||!done||!append||!release) return {};
    std::unique_ptr<void,decltype(done)> easy(init(),done);
    std::unique_ptr<void,decltype(release)> headers(append(nullptr,"Content-Type: application/octet-stream"),release);
    auto receive=+[](char* data,size_t size,size_t count,void* out)->size_t {
        auto& s=*static_cast<std::string*>(out);
        if(size*count>48-s.size()) return 0;
        s.append(data,size*count);
        return size*count;
    };
    std::string url=std::string("https://")+host+"/vote";
    auto h=easy.get();
    long status=0;
    if(!h||!headers||set(h,10002,url.c_str())||set(h,10018,"Catherine-Full-Body/2.0")
        ||set(h,10023,headers.get())||set(h,10015,body.c_str())||set(h,99,1L)
        ||set(h,155,1250L)||set(h,20011,receive)||set(h,10001,&result)
        ||run(h)||info(h,0x200002,&status)||status!=200) return {};
#endif
    return result;
}

struct Request {
    unsigned question, language;
    steady_clock::time_point deadline=steady_clock::now()+budget;
    std::atomic<int> percent{-1};
    Request(unsigned q,unsigned l):question(q),language(l){}
    void complete(const std::string& reply) {
        unsigned fields[4]{};
        const char* p=reply.data();
        const char* end=p+reply.size();
        for(int i=0;i<4;++i) {
            auto r=std::from_chars(p,end,fields[i]);
            if(r.ec!=std::errc{}) return;
            p=r.ptr;
            if(i<3 && (p==end || *p++!=',')) return;
        }
        auto [id,lang,a,total]=fields;
        if(p==end && id==question && lang==language && a<=total &&
           steady_clock::now()<=deadline)
            percent.store(total ? int((100ull*a+total/2)/total) : poll_badge::low_sample);
    }
};
// Only the game thread owns pending. Late completions can only update their own request.
static std::shared_ptr<Request> pending;
}
extern "C" void catherine_poll_begin(unsigned q,unsigned answer,int lang) {
    using namespace confessional;
    poll_badge::low_sample_language.store(-1);
    pending.reset();
    lang=question_language(lang);
    if(!enabled.load() || q<2 || q>97 || answer>1 || lang<0 || lang>8) return;
    if(catherine_display_language_index()>=9 && !catherine_confessional_western_ready(q))return;
    try {
        pending=std::make_shared<Request>(q,lang);
        auto body=std::to_string(q)+","+std::to_string(lang)+","+std::to_string(answer);
        std::thread([request=pending,body]{
            try { request->complete(post(body)); }
            catch(...) {}
        }).detach();
    } catch(...) { pending.reset(); }
}
extern "C" int catherine_poll_result(unsigned q,int lang) {
    lang=confessional::question_language(lang);
    auto r=std::move(confessional::pending);
    const int value=r && r->question==q && r->language==unsigned(lang) ? r->percent.load() : -1;
    poll_badge::low_sample_language.store(value==poll_badge::low_sample ? lang : -1);
    return value;
}
