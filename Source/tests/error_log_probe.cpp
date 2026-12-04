// Own-process diagnostic fixture. Never opens game assets, saves or settings.
#include "../platform/error_log_impl.h"
#include <thread>
#include <stdexcept>

static void guest(char *text,size_t count){snprintf(text,count,"fixture guest routine f_7000123450");}
__declspec(noinline) void error_log_probe_fault(){*reinterpret_cast<volatile int*>(uintptr_t(0x123))=7;}
__declspec(noinline) void error_log_probe_overflow(unsigned depth){volatile char page[4096];page[depth&4095]=char(depth);error_log_probe_overflow(depth+1);if(page[0])std::abort();}
__declspec(noinline) void error_log_probe_report(){CATHERINE_ERROR("Renderer","Deliberate diagnostic error, VkResult -4");}
__declspec(noinline) void error_log_probe_handled(){__try{error_log_probe_fault();}__except(EXCEPTION_EXECUTE_HANDLER){}}
int main(int argc,char **argv){
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    catherine_error_init();catherine_error_guest_provider(guest);
    catherine_error_gpu("diagnostic fixture GPU; driver 123.45");
    using namespace catherine::error_context;
    Graphics graphics{};graphics[Fps]=60;graphics[Cap]=60;graphics[WindowMode]=1;
    graphics[AntiAliasing]=2;graphics[InternalResolution]=1;graphics[InternalHeight]=720;
    graphics[Anisotropic]=1;graphics[AnisotropicLevel]=16;graphics[Distortion]=1;
    graphics[ShadowFiltering]=1;
    publish(graphics);
    catherine::render_status::initialized.store(true);
    catherine::render_status::render_extent.store(extent(1280,720));
    catherine::render_status::window_extent.store(extent(1920,1080));
    const char *mode=argc>1?argv[1]:"quiet";
    if(!strcmp(mode,"quiet"))return 0;
    if(!strcmp(mode,"handled-av")){error_log_probe_handled();return 0;}
    if(!strcmp(mode,"asset")){fprintf(stderr,"assets: verification complete\nCould not open assets.pak\n");return 0;}
    if(!strcmp(mode,"cpu-error")){
        graphics[AntiAliasing]=5;publish(graphics);
        error_log_probe_report();return 0;
    }
    if(!strcmp(mode,"error")){error_log_probe_report();error_log_probe_report();return 0;}
    if(!strcmp(mode,"fatal")){CATHERINE_FATAL("Runtime","Deliberate fatal error");return 0;}
    if(!strcmp(mode,"av")){error_log_probe_fault();return 1;}
    if(!strcmp(mode,"worker-av")){std::thread([]{error_log_probe_fault();}).join();return 1;}
    if(!strcmp(mode,"contended-crash")){AcquireSRWLockExclusive(&catherine_errors::writer);error_log_probe_fault();return 1;}
    if(!strcmp(mode,"overflow")){error_log_probe_overflow(0);return 1;}
    if(!strcmp(mode,"abort")){std::abort();}
    if(!strcmp(mode,"terminate")){std::terminate();}
    if(!strcmp(mode,"cpp-exception")){throw std::runtime_error("fixture");}
    return 2;
}
