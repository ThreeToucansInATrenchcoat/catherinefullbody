// Exercise the production Win32 update window with deterministic network outcomes.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "../imports/base/native_setup_window.h"
#include <atomic>
#include <cstdio>
#include <stdexcept>

struct Scenario {
    const char* name;
    DWORD delay;
    int code;
    bool skip = false, late = false, play_now = false, accept = false;
};
struct Session { std::atomic<bool> cancelled{false}; };
static Scenario scenario;
static std::atomic<ULONGLONG> started{0};
static int applies;
extern "C" void* catherine_setup_create(const wchar_t*, const wchar_t*,
    void (*)(void*,const wchar_t*,const wchar_t*,double),void*) { return new Session; }
extern "C" void catherine_setup_destroy(void* s) { delete static_cast<Session*>(s); }
extern "C" void catherine_setup_cancel(void* s) { static_cast<Session*>(s)->cancelled = true; }
extern "C" wchar_t* catherine_setup_text(void*, int field, int) {
    const wchar_t* text = field == 6 ? L"v1.3.4" : field == 0 ? L"GitHub is unavailable (test)." : L"";
    size_t bytes = (wcslen(text)+1)*sizeof(wchar_t);
    auto* copy = static_cast<wchar_t*>(CoTaskMemAlloc(bytes)); memcpy(copy,text,bytes); return copy;
}
extern "C" int catherine_setup_operation(void* s, int op, const wchar_t*) {
    if (op == 9) { ++applies; return 0; }
    started = GetTickCount64();
    while (GetTickCount64()-started < scenario.delay) {
        if (static_cast<Session*>(s)->cancelled && !scenario.late) return -2;
        Sleep(2);
    }
    return scenario.code;
}
static catherine_setup_native::Window* active;
static bool passed, checking, offer, failure, skipped;
static ULONGLONG first_visible, error_visible;
static void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
static void CALLBACK Observe(HWND,UINT,UINT_PTR timer,DWORD) {
    auto& w = *active;
    if (!w.hwnd || !started.load()) return;
    auto elapsed = GetTickCount64()-started;
    try {
        bool visible = IsWindowVisible(w.hwnd);
        if (visible && !first_visible) first_visible = elapsed;
        if (w.busy && w.operation == 8 && !skipped) {
            if (elapsed < 900) Check(!visible,"update window flashed during first second");
            if (visible) {
                Check(elapsed >= 990,"checking screen appeared too early");
                Check(w.page == 5 && w.stage == L"Checking for updates...","wrong checking screen");
                wchar_t text[64];GetWindowTextW(w.action,text,64);
                Check(!wcscmp(text,L"Skip") && IsWindowEnabled(w.action),"Skip missing or disabled");
                Check(!IsWindowVisible(w.choices[0]) && !IsWindowVisible(w.paths[0]),"installer controls leaked");
                checking = true;
                if (scenario.skip) {
                    skipped = true;
                    SendMessageW(w.hwnd,WM_COMMAND,400,LPARAM(w.action));
                    Check(!IsWindowVisible(w.hwnd),"Skip did not hide checking screen");
                }
            }
        }
        if (w.page == 6) {
            Check(!skipped && visible && !w.busy,"late or invisible update offer");
            Check(w.stage.find(L"v1.3.4") != std::wstring::npos,"offer lost release version");
            offer = true;
            SendMessageW(w.hwnd,WM_COMMAND,scenario.accept?400:401,0);
        }
        if (w.page == 7) {
            Check(visible && !w.busy && !w.error.empty(),"failure not presented");
            Check(!IsWindowVisible(w.bar),"failure retained progress bar");
            wchar_t text[64];GetWindowTextW(w.action,text,64);
            Check(!wcscmp(text,L"Play Now") && IsWindowEnabled(w.action),"Play Now missing");
            failure = true;
            if (!error_visible) error_visible = elapsed;
            if (scenario.play_now) SendMessageW(w.hwnd,WM_COMMAND,400,0);
        }
        Check(elapsed < 6500,"updater did not return to launch");
    } catch (const std::exception& e) {
        fprintf(stderr,"FAIL %s: %s\n",scenario.name,e.what());passed=false;
        KillTimer(nullptr,timer);w.Cancel();
    }
}
int main(int argc,char** argv) {
    using namespace catherine_setup_native;
    const Scenario cases[] = {
        {"fast-current",150,0},{"near-threshold-current",850,0},
        {"fast-offer",150,1},{"slow-current",1350,0},{"slow-offer",1350,1},
        {"connection-error",150,-1},{"timeout-error",1350,-2},
        {"skip",4000,1,true},{"skip-late-offer",1400,1,true,true},
        {"play-now-error",150,-1,false,false,true},
        {"accept-offer",150,1,false,false,false,true}
    };
    int index=0;
    for (auto test : cases) {
        if(argc>1 && index++!=atoi(argv[1])) continue;
        scenario=test;started=0;applies=0;passed=true;checking=offer=failure=skipped=false;
        first_visible=error_visible=0;
        Window window(L".",L"assets.pak");window.updater=true;window.current_version=L"1.2.2";active=&window;
        auto timer=SetTimer(nullptr,0,10,Observe);
        int result=window.Run();KillTimer(nullptr,timer);
        auto elapsed=GetTickCount64()-started;
        printf("%s observed checking=%d offer=%d error=%d skip=%d elapsed=%llu visible=%llu\n",
               test.name,checking,offer,failure,skipped,elapsed,first_visible);fflush(stdout);
        try {
            Check(passed,"window assertion failed");
            Check(result == (test.accept?0:3),"wrong launch result");
            Check(applies == (test.accept?1:0),"update applied without consent");
            if(test.skip) Check(skipped && !offer && !failure && elapsed<1800,"Skip failed to continue promptly");
            else {
                Check(checking == (test.delay>1000),"unexpected checking screen visibility");
                Check(offer == (test.code>0),"wrong update offer outcome");
                Check(failure == (test.code<0),"wrong error outcome");
                if(test.code==0 && test.delay<1000) Check(!first_visible,"fast check flashed");
                if(failure && !test.play_now) Check(elapsed-error_visible>=2400 && elapsed-error_visible<3000,"error did not auto-dismiss briefly");
            }
        } catch(const std::exception& e) {fprintf(stderr,"FAIL %s: %s\n",test.name,e.what());return 1;}
        printf("PASS %s (%llu ms, first visible %llu ms)\n",test.name,elapsed,first_visible);fflush(stdout);
    }
}
