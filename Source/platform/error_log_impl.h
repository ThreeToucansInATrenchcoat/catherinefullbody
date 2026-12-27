// Included once by game.cpp. Explicit error events only: never a stdout/stderr sink.
#pragma once
#include "error_log.h"
#include "error_context.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <exception>
#include <csignal>
#include <initializer_list>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <intrin.h>
#include <dbghelp.h>
#include <new>
#include <process.h>
#pragma comment(lib, "advapi32.lib")

namespace catherine_errors {
static SRWLOCK writer = SRWLOCK_INIT, gpu_lock = SRWLOCK_INIT;
static INIT_ONCE initialized = INIT_ONCE_STATIC_INIT;
static wchar_t executable[32768], directory[32768];
// Crash reporting may be running on the stack-overflow reserve. Large path
// buffers belong to the writer, not to the faulting thread's remaining stack.
static wchar_t log_path[32768], previous_path[32768], module_path[32768];
static char system_info[4096], gpu_info[2048] = "GPU: not initialized\n";
static char record[65536];
static size_t used;
static bool session_written, launcher_output;
static thread_local bool reporting;
static void (*guest_provider)(char *, size_t);
using Undecorate = DWORD (WINAPI *)(PCSTR, PSTR, DWORD, DWORD);
static Undecorate undecorate;
struct Symbol { uint32_t rva, name; };
static const Symbol *symbols;
static const char *names;
static uint32_t symbol_count, names_size, image_size;
static char build_id[65] = "unavailable";
static uint64_t seen[128];
static unsigned seen_count;
static LONG emergency_busy;
static char emergency_record[16384];
static wchar_t emergency_path[32768];

static void runtime_context(char* text,size_t capacity) {
    auto reader=[](uint64_t address,void* out,size_t size) {
        SIZE_T read=0;
        return address>=0x10000 && size<=0x7fffffffffffULL && address<=0x7fffffffffffULL-size &&
            ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(uintptr_t(address)),out,size,&read) && read==size;
    };
    catherine::error_context::format(text,capacity,reader);
}
static void append(const char *format, ...) {
    if (used >= sizeof(record) - 1) return;
    va_list args; va_start(args, format);
    const int n = vsnprintf(record + used, sizeof(record) - used, format, args);
    va_end(args);
    if (n > 0) used += size_t(n) < sizeof(record)-used ? size_t(n) : sizeof(record)-used-1;
}
static void utf8(const wchar_t *from, char *to, size_t capacity) {
    if (!WideCharToMultiByte(CP_UTF8, 0, from, -1, to, int(capacity), nullptr, nullptr)) *to=0;
}
static void registry_text(HKEY root, const wchar_t *key, const wchar_t *value, char *out, size_t count) {
    wchar_t text[256]{}; DWORD size=sizeof(text);
    if (RegGetValueW(root,key,value,RRF_RT_REG_SZ,nullptr,text,&size)==ERROR_SUCCESS) utf8(text,out,count);
}
// The index is an overlay appended after linking. It cannot alter code RVAs and
// always travels with its executable, including private QA copies and ZIPs.
static void load_symbols() {
    HANDLE file=CreateFileW(executable,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr);
    if(file==INVALID_HANDLE_VALUE)return;
    LARGE_INTEGER length{},at{}; DWORD got=0; unsigned char footer[16]{},header[56]{};
    if(!GetFileSizeEx(file,&length)||length.QuadPart<72) {CloseHandle(file);return;}
    at.QuadPart=length.QuadPart-16;
    uint64_t bytes=0;
    if(SetFilePointerEx(file,at,nullptr,FILE_BEGIN)&&ReadFile(file,footer,16,&got,nullptr)&&got==16&&
       !memcmp(footer+8,"CTHESYM1",8)) memcpy(&bytes,footer,8);
    if(bytes<56||bytes>32*1024*1024||bytes>uint64_t(length.QuadPart-16)){CloseHandle(file);return;}
    at.QuadPart=length.QuadPart-16-LONGLONG(bytes);
    if(!SetFilePointerEx(file,at,nullptr,FILE_BEGIN)||!ReadFile(file,header,56,&got,nullptr)||got!=56||
       memcmp(header,"CTHIDX01",8)){CloseHandle(file);return;}
    uint32_t version=0,count=0,string_bytes=0;memcpy(&version,header+8,4);memcpy(&count,header+12,4);
    memcpy(&string_bytes,header+16,4);memcpy(&image_size,header+20,4);
    if(version!=1||!count||count>200000||uint64_t(count)*8+string_bytes+56!=bytes){CloseHandle(file);return;}
    auto *data=static_cast<unsigned char*>(VirtualAlloc(nullptr,SIZE_T(bytes-56),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    if(!data){CloseHandle(file);return;}
    if(!ReadFile(file,data,DWORD(bytes-56),&got,nullptr)||got!=bytes-56){VirtualFree(data,0,MEM_RELEASE);CloseHandle(file);return;}
    CloseHandle(file);
    const auto *table=reinterpret_cast<const Symbol*>(data);const char *strings=reinterpret_cast<const char*>(data+count*8);
    for(uint32_t i=0;i<count;++i)if(table[i].rva>=image_size||table[i].name>=string_bytes||
       !memchr(strings+table[i].name,0,string_bytes-table[i].name)||(i&&table[i-1].rva>table[i].rva)){
        VirtualFree(data,0,MEM_RELEASE);return;
    }
    symbols=table;names=strings;symbol_count=count;names_size=string_bytes;
    for(unsigned i=0;i<32;++i)snprintf(build_id+i*2,3,"%02x",header[24+i]);
    DWORD old=0;VirtualProtect(data,SIZE_T(bytes-56),PAGE_READONLY,&old);
}
// A launcher can stop draining its pipe while the game is reporting a crash.
// Allocate the pipe worker before any fault. It owns a copy even after timeout.
static HANDLE pipe_request, pipe_done;
static SRWLOCK pipe_writer = SRWLOCK_INIT;
static char pipe_record[sizeof record];
static DWORD pipe_length;
static void write_stream(HANDLE stream,const char* bytes,DWORD length) {
    DWORD sent=0;
    while(length && WriteFile(stream,bytes,length,&sent,nullptr) && sent){
        bytes+=sent;
        length-=sent;
    }
}
static DWORD WINAPI pipe_worker(void*) {
    while(WaitForSingleObject(pipe_request,INFINITE)==WAIT_OBJECT_0){
        write_stream(GetStdHandle(STD_ERROR_HANDLE),pipe_record,pipe_length);
        SetEvent(pipe_done);
    }
    return 0;
}
static void prepare_pipe() {
    if(GetFileType(GetStdHandle(STD_ERROR_HANDLE))!=FILE_TYPE_PIPE)return;
    pipe_request=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    pipe_done=CreateEventW(nullptr,TRUE,TRUE,nullptr);
    HANDLE worker=pipe_request&&pipe_done ? CreateThread(nullptr,0,pipe_worker,nullptr,0,nullptr) : nullptr;
    if(worker){CloseHandle(worker);return;}
    if(pipe_request)CloseHandle(pipe_request);
    if(pipe_done)CloseHandle(pipe_done);
    pipe_request=pipe_done=nullptr;
}
static BOOL CALLBACK initialize(PINIT_ONCE, PVOID, PVOID*) {
    GetModuleFileNameW(nullptr,executable,DWORD(sizeof(executable)/sizeof(*executable)));
    wcscpy_s(directory,executable);if(auto *slash=wcsrchr(directory,L'\\'))*slash=0;
    wchar_t data[32768];DWORD n=GetEnvironmentVariableW(L"RECOMPLAUNCHER_DATA",data,32768);
    if(n&&n<32768){wcscpy_s(directory,data);launcher_output=true;prepare_pipe();}
    OSVERSIONINFOEXW os{};os.dwOSVersionInfoSize=sizeof(os);
    using Version=LONG(WINAPI*)(OSVERSIONINFOW*);
    auto version=reinterpret_cast<Version>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion"));
    if(version)version(reinterpret_cast<OSVERSIONINFOW*>(&os));
    DWORD ubr=0,size=sizeof(ubr);
    RegGetValueW(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",L"UBR",RRF_RT_REG_DWORD,nullptr,&ubr,&size);
    char release[128]{},cpu[256]{};
    registry_text(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",L"DisplayVersion",release,sizeof release);
    registry_text(HKEY_LOCAL_MACHINE,L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",L"ProcessorNameString",cpu,sizeof cpu);
    SYSTEM_INFO info{};GetNativeSystemInfo(&info);MEMORYSTATUSEX memory{};memory.dwLength=sizeof(memory);GlobalMemoryStatusEx(&memory);
    int features[4]{};__cpuidex(features,7,0);
    snprintf(system_info,sizeof system_info,
        "OS: Windows %s %s (%lu.%lu.%lu.%lu), architecture %u\nCPU: %s; %lu logical processors; AVX2 %s\nRAM: %.0f MiB\n",
        os.dwBuildNumber>=22000?"11":"10",release,os.dwMajorVersion,os.dwMinorVersion,os.dwBuildNumber,ubr,
        info.wProcessorArchitecture,cpu,GetActiveProcessorCount(ALL_PROCESSOR_GROUPS),(features[1]&(1<<5))?"yes":"no",
        double(memory.ullTotalPhys)/(1024*1024));
    if(HMODULE debug=LoadLibraryW(L"dbghelp.dll"))undecorate=reinterpret_cast<Undecorate>(GetProcAddress(debug,"UnDecorateSymbolName"));
    load_symbols();return TRUE;
}
static void init(){InitOnceExecuteOnce(&initialized,initialize,nullptr,nullptr);}
static void describe(uint64_t pc) {
    MEMORY_BASIC_INFORMATION region{};char module[1024]{};
    uint64_t base=0;
    if(VirtualQuery(reinterpret_cast<void*>(uintptr_t(pc)),&region,sizeof region))base=uint64_t(uintptr_t(region.AllocationBase));
    if(base&&GetModuleFileNameW(reinterpret_cast<HMODULE>(uintptr_t(base)),module_path,32768)){
        const wchar_t *name=wcsrchr(module_path,L'\\');utf8(name?name+1:module_path,module,sizeof module);
    }
    append("0x%016llx %s+0x%llx",(unsigned long long)pc,*module?module:"unknown",(unsigned long long)(pc-base));
    if(symbols&&base==uint64_t(uintptr_t(GetModuleHandleW(nullptr)))&&pc-base<image_size){
        uint32_t l=0,h=symbol_count;const uint32_t rva=uint32_t(pc-base);
        while(l<h){uint32_t m=l+(h-l)/2;if(symbols[m].rva<=rva)l=m+1;else h=m;}
        if(l){const Symbol &s=symbols[l-1];const char *name=names+s.name;char plain[1024]{};
            if(undecorate&&*name=='?'&&undecorate(name,plain,sizeof plain,UNDNAME_NAME_ONLY))name=plain;
            append(" [%s+0x%x]",name,rva-s.rva);
        }
    }
    append("\n");
}
static bool unwind(CONTEXT *context) {
    __try {
        DWORD64 image=0,frame=0;void *handler=nullptr;
        PRUNTIME_FUNCTION function=RtlLookupFunctionEntry(context->Rip,&image,nullptr);
        if(function)RtlVirtualUnwind(UNW_FLAG_NHANDLER,image,context->Rip,function,context,&handler,&frame,nullptr);
        else {DWORD64 next=0;SIZE_T got=0;if(!ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(uintptr_t(context->Rsp)),&next,sizeof next,&got)||got!=sizeof next)return false;context->Rip=next;context->Rsp+=8;}
        return true;
    } __except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
static void stack(CONTEXT *context) {
    CONTEXT walk=*context;
    append("Native stack (inlined callees may appear under their containing function):\n");
    for(unsigned i=0;i<32&&walk.Rip;++i){
        append("  #%u ",i);describe(walk.Rip);
        const DWORD64 prior_pc=walk.Rip,prior_sp=walk.Rsp;
        if(!unwind(&walk)||walk.Rsp<prior_sp||walk.Rsp-prior_sp>1024*1024||(walk.Rip==prior_pc&&walk.Rsp==prior_sp))break;
    }
}
static bool duplicate(const char *category,const char *routine,const char *message) {
    uint64_t hash=1469598103934665603ull;
    for(const char *text:{category,routine,message})for(;*text;++text)hash=(hash^uint8_t(*text))*1099511628211ull;
    for(unsigned i=0;i<seen_count;++i)if(seen[i]==hash)return true;
    if(seen_count==128)return true;
    seen[seen_count++]=hash;return false;
}
static HANDLE open_log() {
    if(swprintf_s(log_path,L"%ls\\catherine-error.log",directory)<0)return INVALID_HANDLE_VALUE;
    WIN32_FILE_ATTRIBUTE_DATA attributes{};
    if(GetFileAttributesExW(log_path,GetFileExInfoStandard,&attributes)&&
       (attributes.nFileSizeHigh||attributes.nFileSizeLow>=1024*1024)){
        if(swprintf_s(previous_path,L"%ls\\catherine-error.previous.log",directory)>=0)
            MoveFileExW(log_path,previous_path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
        session_written=false;
    }
    HANDLE file=CreateFileW(log_path,FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE){
        // Portable installs normally write beside the game. A read-only install
        // still gets a shareable report in the user's local application folder.
        static wchar_t local[32768];DWORD count=GetEnvironmentVariableW(L"LOCALAPPDATA",local,32768);
        if(count&&count<32768&&swprintf_s(previous_path,L"%ls\\Catherine Full Body",local)>=0&&
           (CreateDirectoryW(previous_path,nullptr)||GetLastError()==ERROR_ALREADY_EXISTS)&&
           swprintf_s(log_path,L"%ls\\catherine-error.log",previous_path)>=0){
            file=CreateFileW(log_path,FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
            if(file!=INVALID_HANDLE_VALUE){wcscpy_s(directory,previous_path);session_written=false;}
        }
    }
    return file;
}
// RecompLauncher captures stderr. Avoid CRT stream locks on a faulting thread.
static void mirror_report(const char *bytes, DWORD length) {
    if(!launcher_output)return;
    HANDLE stream=GetStdHandle(STD_ERROR_HANDLE);
    if(!stream||stream==INVALID_HANDLE_VALUE)return;
    if(GetFileType(stream)!=FILE_TYPE_PIPE){write_stream(stream,bytes,length);return;}
    if(!pipe_done || length>sizeof pipe_record || !TryAcquireSRWLockExclusive(&pipe_writer))return;
    if(WaitForSingleObject(pipe_done,0)==WAIT_OBJECT_0){
        ResetEvent(pipe_done);
        memcpy(pipe_record,bytes,length);
        pipe_length=length;
        SetEvent(pipe_request);
        // Local file is already flushed. Never wait indefinitely for the launcher.
        WaitForSingleObject(pipe_done,200);
    }
    ReleaseSRWLockExclusive(&pipe_writer);
}
static void emergency(const char *category,const char *routine,const char *message,EXCEPTION_POINTERS *exception){
    if(InterlockedCompareExchange(&emergency_busy,1,0))return;
    const uint64_t pc=exception&&exception->ContextRecord?exception->ContextRecord->Rip:0;
    const uint32_t rva=uint32_t(pc-uint64_t(uintptr_t(GetModuleHandleW(nullptr))));
    const char *function="unknown";uint32_t l=0,h=symbol_count;
    if(pc&&symbols&&rva<image_size){while(l<h){uint32_t m=l+(h-l)/2;if(symbols[m].rva<=rva)l=m+1;else h=m;}if(l)function=names+symbols[l-1].name;}
    char guest[1024]{};if(guest_provider)guest_provider(guest,sizeof guest);
    char runtime[3072]{};runtime_context(runtime,sizeof runtime);
    int n=snprintf(emergency_record,sizeof emergency_record,
        "\nFATAL %s; pid=%lu tid=%lu; routine=%s\nBuild image SHA256: %s\nEmbedded function index: %u symbols\n%s%s\n%sGuest context: %s\nWindows exception: 0x%08lx; instruction 0x%llx [%s]\nAnother error report held the writer; native stack unavailable.\n",
        category,GetCurrentProcessId(),GetCurrentThreadId(),routine,build_id,symbol_count,system_info,message,runtime,guest,
        exception&&exception->ExceptionRecord?exception->ExceptionRecord->ExceptionCode:0,(unsigned long long)pc,function);
    size_t length=n>0?size_t(n)<sizeof emergency_record?size_t(n):sizeof emergency_record-1:0;
    if(TryAcquireSRWLockShared(&gpu_lock)){n=snprintf(emergency_record+length,sizeof emergency_record-length,"%s",gpu_info);if(n>0)length+=size_t(n)<sizeof emergency_record-length?size_t(n):sizeof emergency_record-length-1;ReleaseSRWLockShared(&gpu_lock);}
    n=snprintf(emergency_record+length,sizeof emergency_record-length,"End of error report.\n");if(n>0)length+=size_t(n)<sizeof emergency_record-length?size_t(n):sizeof emergency_record-length-1;
    if(swprintf_s(emergency_path,L"%ls\\catherine-error.log",directory)>=0){
        HANDLE file=CreateFileW(emergency_path,FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(file!=INVALID_HANDLE_VALUE){DWORD wrote=0;WriteFile(file,emergency_record,DWORD(length),&wrote,nullptr);FlushFileBuffers(file);CloseHandle(file);}
    }
    mirror_report(emergency_record,DWORD(length));
    InterlockedExchange(&emergency_busy,0);
}
static void write(const char *category,const char *routine,const char *message,EXCEPTION_POINTERS *exception,bool fatal) {
    init();if(reporting)return;reporting=true;
    if(fatal){if(!TryAcquireSRWLockExclusive(&writer)){emergency(category,routine,message,exception);reporting=false;return;}}
    else AcquireSRWLockExclusive(&writer);
    if(!fatal&&duplicate(category,routine,message)){ReleaseSRWLockExclusive(&writer);reporting=false;return;}
    HANDLE file=open_log();
    if(file==INVALID_HANDLE_VALUE&&!launcher_output){ReleaseSRWLockExclusive(&writer);reporting=false;return;}
    used=0;
    SYSTEMTIME time{};GetSystemTime(&time);
    append("\n[%04u-%02u-%02u %02u:%02u:%02u.%03u UTC] %s %s; pid=%lu tid=%lu; routine=%s\n",
        time.wYear,time.wMonth,time.wDay,time.wHour,time.wMinute,time.wSecond,time.wMilliseconds,
        fatal?"FATAL":"ERROR",category,GetCurrentProcessId(),GetCurrentThreadId(),routine);
    if(!session_written||fatal){
        append("Build image SHA256 (before symbol overlay): %s\nEmbedded function index: %u symbols\n%s",build_id,symbol_count,system_info);
        MEMORYSTATUSEX memory{};memory.dwLength=sizeof(memory);if(GlobalMemoryStatusEx(&memory))
            append("Available RAM: %.0f MiB; memory load: %lu%%; uptime: %llu ms\n",double(memory.ullAvailPhys)/(1024*1024),memory.dwMemoryLoad,(unsigned long long)GetTickCount64());
    }
    if(TryAcquireSRWLockShared(&gpu_lock)){append("%s",gpu_info);ReleaseSRWLockShared(&gpu_lock);}
    append("%s\n",message);
    char runtime[3072]{};runtime_context(runtime,sizeof runtime);append("%s",runtime);
    if(guest_provider){char guest[1024]{};guest_provider(guest,sizeof guest);append("Guest context: %s\n",guest);}
    if(exception&&exception->ExceptionRecord&&exception->ContextRecord){
        const EXCEPTION_RECORD &e=*exception->ExceptionRecord;const CONTEXT &c=*exception->ContextRecord;
        append("Windows exception: 0x%08lx; faulting instruction: ",e.ExceptionCode);describe(uint64_t(uintptr_t(e.ExceptionAddress)));
        if((e.ExceptionCode==EXCEPTION_ACCESS_VIOLATION||e.ExceptionCode==EXCEPTION_IN_PAGE_ERROR)&&e.NumberParameters>=2)
            append("Memory access: %s address 0x%016llx\n",e.ExceptionInformation[0]==0?"read":e.ExceptionInformation[0]==1?"write":"execute",(unsigned long long)e.ExceptionInformation[1]);
        append("RIP=%016llx RSP=%016llx RBP=%016llx RAX=%016llx RBX=%016llx RCX=%016llx RDX=%016llx R8=%016llx R9=%016llx\n",
            c.Rip,c.Rsp,c.Rbp,c.Rax,c.Rbx,c.Rcx,c.Rdx,c.R8,c.R9);
        stack(exception->ContextRecord);
    }else {CONTEXT context{};RtlCaptureContext(&context);stack(&context);}
    append("End of error report.\n");DWORD written=0;
    if(file!=INVALID_HANDLE_VALUE){
        if(WriteFile(file,record,DWORD(used),&written,nullptr)&&written==used)session_written=true;
        FlushFileBuffers(file);CloseHandle(file);
    }
    mirror_report(record,DWORD(used));
    ReleaseSRWLockExclusive(&writer);reporting=false;
}
static LONG WINAPI exception_filter(EXCEPTION_POINTERS *exception){
    const bool cpp=exception&&exception->ExceptionRecord&&exception->ExceptionRecord->ExceptionCode==0xe06d7363;
    write("Crash",cpp?"unhandled C++ exception":"unhandled Windows exception",cpp?"Unhandled C++ exception.":"The game terminated unexpectedly.",exception,true);
    return EXCEPTION_EXECUTE_HANDLER;
}
static void abort_handler(int){write("Crash","abort","The runtime called abort().",nullptr,true);_exit(3);}
static void terminate_handler(){write("Crash","std::terminate","Unhandled C++ exception or termination.",nullptr,true);_exit(3);}
static void invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned,uintptr_t){write("Crash","invalid_parameter","The C runtime rejected an invalid parameter.",nullptr,true);_exit(3);}
static void pure_call(){write("Crash","purecall","A pure virtual function was called.",nullptr,true);_exit(3);}
}
extern "C" void catherine_error_init(void){
    catherine_errors::init();ULONG reserve=128*1024;SetThreadStackGuarantee(&reserve);
    SetUnhandledExceptionFilter(catherine_errors::exception_filter);
    std::set_terminate(catherine_errors::terminate_handler);std::signal(SIGABRT,catherine_errors::abort_handler);
    _set_invalid_parameter_handler(catherine_errors::invalid_parameter);_set_purecall_handler(catherine_errors::pure_call);
}
extern "C" void catherine_error_directory(const wchar_t *directory){
    catherine_errors::init();AcquireSRWLockExclusive(&catherine_errors::writer);
    wcscpy_s(catherine_errors::directory,directory);ReleaseSRWLockExclusive(&catherine_errors::writer);
}
extern "C" void catherine_error_gpu(const char *description){
    AcquireSRWLockExclusive(&catherine_errors::gpu_lock);snprintf(catherine_errors::gpu_info,sizeof(catherine_errors::gpu_info),"GPU/driver: %s\n",description);ReleaseSRWLockExclusive(&catherine_errors::gpu_lock);
}
extern "C" void catherine_error_guest_provider(void (*provider)(char *,size_t)){catherine_errors::guest_provider=provider;}
extern "C" long catherine_error_exception(void *exception){return catherine_errors::exception_filter(static_cast<EXCEPTION_POINTERS*>(exception));}
extern "C" void catherine_error_reportv(const char *category,const char *routine,const char *format,va_list args){
    char message[4096];vsnprintf(message,sizeof message,format,args);catherine_errors::write(category,routine,message,nullptr,false);
}
extern "C" void catherine_error_report(const char *category,const char *routine,const char *format,...){
    va_list args;va_start(args,format);catherine_error_reportv(category,routine,format,args);va_end(args);
}
extern "C" void catherine_error_fatal(const char *category,const char *routine,const char *format,...){
    char message[4096];va_list args;va_start(args,format);vsnprintf(message,sizeof message,format,args);va_end(args);
    catherine_errors::write(category,routine,message,nullptr,true);
}
#else
// Keep the shared renderer ABI portable. Windows owns the native crash handler;
// explicit non-Windows errors also stay separate from asset/stdout diagnostics.
#include <mutex>
#include <sys/utsname.h>
#if defined(__linux__)
#include <sys/uio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>
#endif
#include "launcher_paths.h"
#if defined(__linux__)
// Use an independent pipe description: never set O_NONBLOCK on inherited stderr.
static void mirror_linux_pipe(const char* bytes,size_t size) {
    int fd=open("/proc/self/fd/2",O_WRONLY|O_NONBLOCK|O_CLOEXEC);
    if(fd<0)return;
    sigset_t set,old,pending;
    sigemptyset(&set);sigaddset(&set,SIGPIPE);
    if(pthread_sigmask(SIG_BLOCK,&set,&old)==0){
        sigpending(&pending);
        if(::write(fd,bytes,size)<0 && errno==EPIPE && !sigismember(&pending,SIGPIPE)){
            timespec zero{};
            sigtimedwait(&set,nullptr,&zero);
        }
        pthread_sigmask(SIG_SETMASK,&old,nullptr);
    }
    close(fd);
}
#endif
namespace {std::mutex error_mutex;char error_gpu[2048]="not initialized";}
extern "C" void catherine_error_init(void){}
extern "C" void catherine_error_guest_provider(void (*)(char *,size_t)){}
extern "C" void catherine_error_gpu(const char *text){std::lock_guard guard(error_mutex);snprintf(error_gpu,sizeof error_gpu,"%s",text);}
extern "C" void catherine_error_reportv(const char *category,const char *routine,const char *format,va_list args){
    std::lock_guard guard(error_mutex);
    FILE *file=std::fopen((catherine_data_root()/"catherine-error.log").c_str(),"a");
    const char *data=std::getenv("RECOMPLAUNCHER_DATA");
    bool mirror=data&&*data;
    if(!file&&!mirror)return;
    utsname os{};uname(&os);
    auto reader=[](uint64_t address,void* out,size_t size) {
#if defined(__linux__)
        if(address<0x10000||size>0x7fffffffffffULL||address>0x7fffffffffffULL-size)return false;
        iovec local{out,size},remote{reinterpret_cast<void*>(uintptr_t(address)),size};
        return process_vm_readv(getpid(),&local,1,&remote,1,0)==ssize_t(size);
#else
        return false;
#endif
    };
    char runtime[3072]{};catherine::error_context::format(runtime,sizeof runtime,reader);
    FILE* output=mirror ? stderr : nullptr;
#if defined(__linux__)
    char* text=nullptr;
    size_t size=0;
    struct stat st{};
    if(mirror && fstat(STDERR_FILENO,&st)==0 && S_ISFIFO(st.st_mode))
        output=open_memstream(&text,&size);
#endif
    for(FILE *out : {file, output}){
        if(!out)continue;
        std::fprintf(out,"ERROR %s routine=%s; %s %s %s; GPU/driver %s\n",category,routine,os.sysname,os.release,os.machine,error_gpu);
        va_list copy;va_copy(copy,args);
        std::vfprintf(out,format,copy);
        va_end(copy);
        std::fputc('\n',out);
        std::fputs(runtime,out);
        if(out==stderr)std::fflush(out);
        else std::fclose(out);
    }
#if defined(__linux__)
    if(text){mirror_linux_pipe(text,size);std::free(text);}
#endif
}
extern "C" void catherine_error_report(const char *category,const char *routine,const char *format,...){va_list args;va_start(args,format);catherine_error_reportv(category,routine,format,args);va_end(args);}
extern "C" void catherine_error_fatal(const char *category,const char *routine,const char *format,...){va_list args;va_start(args,format);catherine_error_reportv(category,routine,format,args);va_end(args);}
#endif
