#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "../imports/base/native_setup_window.h"
#include <stdio.h>
extern "C" int catherine_setup_native_probe(const char *);
void *cancel_session = nullptr;
bool cancel_shader = false;
bool cancel_folder = false;
void report(void *, const wchar_t *stage, const wchar_t *detail, double fraction) {
    if (cancel_folder && !wcscmp(stage,L"Building assets.pak") && fraction > 0) catherine_setup_cancel(cancel_session);
    if (cancel_shader && wcsstr(stage, L"Generating") && fraction > 0)
        catherine_setup_cancel(cancel_session);
    static double last = -1;
    if (fraction >= 1 || fraction - last > .05 || fraction < last) {
        fwprintf(stdout, L"%.1f%% %ls %ls\n", fraction * 100, stage, detail);
        fflush(stdout);
        last = fraction;
    }
}
// Regression: a parent repaint must not wipe out native buttons or progress bars.
static catherine_setup_native::Window* repaint_window=nullptr;
static bool repaint_passed=false;
static std::vector<unsigned char> ReadControlPixels(HWND control){
    RECT bounds;GetClientRect(control,&bounds);int width=bounds.right,height=bounds.bottom;
    HDC source=GetDC(control),target=CreateCompatibleDC(source);
    BITMAPINFO info={};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=width;info.bmiHeader.biHeight=-height;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;
    void* pixels=nullptr;HBITMAP bitmap=CreateDIBSection(source,&info,DIB_RGB_COLORS,&pixels,nullptr,0);auto old=SelectObject(target,bitmap);
    memset(pixels,0,size_t(width)*height*4);BitBlt(target,0,0,width,height,source,0,0,SRCCOPY);
    std::vector<unsigned char> result(static_cast<unsigned char*>(pixels),static_cast<unsigned char*>(pixels)+size_t(width)*height*4);
    SelectObject(target,old);DeleteObject(bitmap);DeleteDC(target);ReleaseDC(control,source);return result;
}
static void CALLBACK RepaintTest(HWND,UINT,UINT_PTR timer,DWORD){
    auto& window=*repaint_window;if(!window.hwnd)return;KillTimer(nullptr,timer);
    window.Show(5);
    if(!window.bar){fwprintf(stdout,L"Progress control was not created\n");window.result=2;DestroyWindow(window.hwnd);return;}
    SendMessageW(window.bar,PBM_SETMARQUEE,FALSE,0);
    RedrawWindow(window.hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_ALLCHILDREN);
    auto before=ReadControlPixels(window.action);LONG_PTR style=GetWindowLongPtrW(window.hwnd,GWL_STYLE);
    // First reproduce the reported bug by temporarily removing child clipping.
    SetWindowLongPtrW(window.hwnd,GWL_STYLE,style&~WS_CLIPCHILDREN);
    RedrawWindow(window.hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_NOCHILDREN);
    bool reproduced=ReadControlPixels(window.action)!=before;
    SetWindowLongPtrW(window.hwnd,GWL_STYLE,style);
    RedrawWindow(window.hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_ALLCHILDREN);
    before=ReadControlPixels(window.action);bool stable=true;
    for(int frame=0;frame<30;frame++){
        for(int i=0;i<1000;i++){
            auto file=L"romfs/data/file-"+std::to_wstring(frame*1000+i)+L".bin";
            catherine_setup_native::Window::Progress(&window,L"Checking game files",file.c_str(),.5);
        }
        window.FlushProgress();
        RedrawWindow(window.hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_NOCHILDREN);
        if(ReadControlPixels(window.action)!=before)stable=false;
    }
    fwprintf(stdout,L"progress position=%ld range=%ld control=%p\n",long(SendMessageW(window.bar,PBM_GETPOS,0,0)),long(SendMessageW(window.bar,PBM_GETRANGE,FALSE,0)),window.bar);
    bool latest_retained=window.detail==L"romfs/data/file-29999.bin";
    window.SetProgress(500, false); UpdateWindow(window.bar);
    auto bar_pixels=ReadControlPixels(window.bar);int pink_pixels=0;
    for(size_t i=0;i+3<bar_pixels.size();i+=4)if(bar_pixels[i]==116&&bar_pixels[i+1]==0&&bar_pixels[i+2]==245)pink_pixels++;
    RECT bar_bounds;GetClientRect(window.bar,&bar_bounds);int expected=bar_bounds.right*bar_bounds.bottom/2;
    bool fill_visible=abs(pink_pixels-expected)<=bar_bounds.bottom;
    window.operation=4;catherine_setup_native::Window::Progress(&window,L"Checking game folders",L"romfs/data/Base.cpk",0);window.FlushProgress();
    bool checking_visible=window.progress_indeterminate;
    fwprintf(stdout,L"progress rendered pink pixels=%d expected=%d scanning activity=%d\n",pink_pixels,expected,checking_visible);
    repaint_passed=reproduced&&stable&&fill_visible&&checking_visible&&latest_retained;
    fwprintf(stdout,L"repaint regression: old failure reproduced=%d controls stable=%d latest file retained=%d\n",reproduced,stable,latest_retained);
    window.result=2;DestroyWindow(window.hwnd);
}
static catherine_setup_native::Window* container_window=nullptr;
static bool container_passed=false;
static void CALLBACK ContainerVisibilityTest(HWND,UINT,UINT_PTR timer,DWORD){
    KillTimer(nullptr,timer);auto& w=*container_window;w.Show(1);
    auto visible=[&]{return IsWindowVisible(w.paths[2]) && IsWindowVisible(w.browse[2]);};
    bool ok=!visible() && w.stage==L"Select your keys and base game (a .nup needs no keys):";
    auto keys=std::wstring(L"C:/catherine/")+L"prod"+L".keys";
    ok=ok && catherine_setup_operation(w.session,1,keys.c_str())==0;
    w.Show(1);ok=ok&&!visible();
    for(auto file:{L"game.nsp",L"japan.nsp",L"chinese.nsp"}){
        auto path=std::wstring(L"C:/catherine/")+file;
        int code=catherine_setup_operation(w.session,2,path.c_str());w.Show(1);
        bool expected=!wcscmp(file,L"game.nsp");
        bool correct=code==0 && visible()==expected && w.UpdateAvailable()==expected;
        fwprintf(stdout,L"%ls update row visible=%d expected=%d passed=%d\n",file,visible(),expected,correct);
        ok=ok&&correct;
        if(expected){
            w.busy=true;w.operation=2;w.Layout();ok=ok&&!visible();w.busy=false;w.Layout();ok=ok&&visible();
            int rejected=catherine_setup_operation(w.session,3,path.c_str());
            w.operation=3;w.Finished(rejected);
            bool warning=rejected<0 && w.update_rejected && w.error.empty() &&
                w.stage==L"Select your keys and base game (a .nup needs no keys):" && visible() && IsWindowEnabled(w.action);
            fwprintf(stdout,L"rejected update: inline warning=%d base ready=%d\n",warning,w.Text(5)==L"ready");
            ok=ok&&warning;
        }
    }
    container_passed=ok;w.result=2;DestroyWindow(w.hwnd);
}
int wmain(int argc, wchar_t **argv) {
    if(argc>2&&!wcscmp(argv[1],L"--container-visibility-test")){
        catherine_setup_native::Window window(argv[2],std::wstring(argv[2])+L"/assets.pak");container_window=&window;
        SetTimer(nullptr,0,150,ContainerVisibilityTest);window.Run();return container_passed?0:1;
    }
    if(argc>2&&!wcscmp(argv[1],L"--repaint-test")){
        catherine_setup_native::Window window(argv[2],std::wstring(argv[2])+L"/assets.pak");repaint_window=&window;
        SetTimer(nullptr,0,150,RepaintTest);int status=window.Run();fwprintf(stdout,L"window status=%d last error=%lu\n",status,GetLastError());fflush(stdout);return repaint_passed?0:1;
    }
    if(argc>3&&(!wcscmp(argv[1],L"--folder")||!wcscmp(argv[1],L"--folder-cancel"))){
        auto pack=std::wstring(argv[2])+L"/assets.pak";auto handle=catherine_setup_create(argv[2],pack.c_str(),report,nullptr);
        cancel_session=handle;cancel_folder=!wcscmp(argv[1],L"--folder-cancel");
        int count=catherine_setup_operation(handle,4,argv[3]);int code=count==1?catherine_setup_operation(handle,5,argv[3]):-1;
        auto error=catherine_setup_text(handle,0,0);fwprintf(stdout,L"folder result=%d candidates=%d error=%ls\n",code,count,error);CoTaskMemFree(error);catherine_setup_destroy(handle);return cancel_folder&&code==-2?0:code?1:0;
    }
    if (argc > 1 && !wcscmp(argv[1], L"--ui")) {
        catherine_setup_native::Window window(argv[2], std::wstring(argv[2]) + L"/assets.pak");
        return window.Run() == 2 ? 0 : 1;
    }
    if (argc > 2 && (!wcscmp(argv[1], L"--scan") || !wcscmp(argv[1], L"--install") ||
                     !wcscmp(argv[1], L"--shaders") || !wcscmp(argv[1], L"--cancel-shaders"))) {
        auto pack = std::wstring(argv[2]) + L"/assets.pak";
        auto s = catherine_setup_create(argv[2], pack.c_str(), report, nullptr);
        if (!s)
            return 1;
        int code = 0;
        cancel_session = s;
        cancel_shader = !wcscmp(argv[1], L"--cancel-shaders");
        if (!wcscmp(argv[1], L"--shaders") || cancel_shader)
            code = catherine_setup_operation(s, 7, L"");
        else {
            code = catherine_setup_operation(s, 1, argv[4]);
            if (!code)
                code = catherine_setup_operation(s, 2, argv[3]);
            if (!code && argc > 5)
                code = catherine_setup_operation(s, 3, argv[5]);
            if (!code && !wcscmp(argv[1], L"--install"))
                code = catherine_setup_operation(s, 6, L"");
        }
        auto error = catherine_setup_text(s, 0, 0);
        auto locale = catherine_setup_text(s, 1, 0);
        fwprintf(stdout, L"native result=%d region=%ls error=%ls\n", code, locale, error);
        CoTaskMemFree(error);
        CoTaskMemFree(locale);
        catherine_setup_destroy(s);
        return cancel_shader && code == -2 ? 0 : code ? 1 : 0;
    }
    char root[32768];
    WideCharToMultiByte(CP_UTF8, 0, argv[1], -1, root, sizeof(root), nullptr, nullptr);
    int n = catherine_setup_native_probe(root);
    printf("native manifest probe: %d\n", n);
    return n > 0 ? 0 : 1;
}
