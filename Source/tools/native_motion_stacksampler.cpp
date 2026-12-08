// Private Beta diagnostic: sampler PID seconds out.csv threads period_ms expected_exe
// expected_exe must exactly match the process and be in the private performance run root.
// Picks the busiest threads, repeatedly freezes each one only long enough to copy
// its context and a bounded stack, resumes it, then unwinds the copy offline using
// every loaded module's .pdata. Writes tid,count,frames(module!rva;...) rows.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <dbghelp.h>
#include <timeapi.h>
#include <intrin.h>
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Module { uint64_t base, end; std::string name; bool loaded = false; std::vector<RUNTIME_FUNCTION> fns; };
static HANDLE proc;
static std::vector<Module> mods;
static const uint8_t* stk; static uint64_t sb, se;

static bool remote(uint64_t a, void* o, size_t n) { SIZE_T g = 0; return ReadProcessMemory(proc, (void*)a, o, n, &g) && g == n; }
static Module* mod_of(uint64_t pc) {
    for (auto& m : mods) if (pc >= m.base && pc < m.end) {
        if (!m.loaded) {
            m.loaded = true;
            IMAGE_DOS_HEADER d{}; IMAGE_NT_HEADERS64 nt{};
            if (remote(m.base, &d, sizeof d) && d.e_magic == IMAGE_DOS_SIGNATURE && remote(m.base + d.e_lfanew, &nt, sizeof nt)) {
                auto dir = nt.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
                if (dir.Size && dir.Size % sizeof(RUNTIME_FUNCTION) == 0) {
                    m.fns.resize(dir.Size / sizeof(RUNTIME_FUNCTION));
                    if (!remote(m.base + dir.VirtualAddress, m.fns.data(), dir.Size)) m.fns.clear();
                }
            }
        }
        return &m;
    }
    return nullptr;
}
static BOOL CALLBACK rd(HANDLE, DWORD64 a, PVOID o, DWORD n, LPDWORD g) {
    *g = 0;
    if (a >= sb && a <= se && n <= se - a) { memcpy(o, stk + (a - sb), n); *g = n; return TRUE; }
    if (mod_of(a) && remote(a, o, n)) { *g = n; return TRUE; }  // immutable image bytes only
    return FALSE;
}
static PVOID CALLBACK fte(HANDLE, DWORD64 pc) {
    Module* m = mod_of(pc); if (!m || m->fns.empty()) return nullptr;
    DWORD rva = DWORD(pc - m->base);
    auto it = std::upper_bound(m->fns.begin(), m->fns.end(), rva, [](DWORD r, const RUNTIME_FUNCTION& f) { return r < f.BeginAddress; });
    if (it == m->fns.begin()) return nullptr; --it;
    return rva < it->EndAddress ? &*it : nullptr;
}
static DWORD64 CALLBACK mb(HANDLE, DWORD64 pc) { Module* m = mod_of(pc); return m ? m->base : 0; }

static uint64_t thread_time(HANDLE h) { FILETIME a{},b{},k{},u{}; if(!GetThreadTimes(h,&a,&b,&k,&u))return 0; return (uint64_t(k.dwHighDateTime)<<32|k.dwLowDateTime)+(uint64_t(u.dwHighDateTime)<<32|u.dwLowDateTime); }
struct T { uint64_t cpu0=0; DWORD id; HANDLE h; uint64_t c0 = 0, cyc = 0, samples = 0, errs = 0; std::string name; };

int main(int argc, char** argv) {
    if (argc != 7) return 2;
    DWORD pid = strtoul(argv[1], nullptr, 10); double dur = atof(argv[2]);
    size_t keep = argc > 4 ? strtoul(argv[4], nullptr, 10) : 10; unsigned period = argc > 5 ? strtoul(argv[5], nullptr, 10) : 2;
    if (!pid || dur <= 0 || dur > 60) return 2;
    proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, pid); if (!proc) return 3;
    wchar_t path[32768]; DWORD len = 32768; if (!QueryFullProcessImageNameW(proc, 0, path, &len)) return 3;
    std::wstring p = path; for (auto& ch : p) ch = towlower(ch);
    wchar_t expected[32768]{};
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, argv[6], -1, expected, 32768)) return 3;
    std::wstring requested = expected; for (auto& ch : requested) { ch = towlower(ch); if (ch == L'/') ch = L'\\'; }
    const std::wstring root = L"c:\\catherine\\recomp-beta\\build\\native-motion\\performance\\runs\\";
    if (p != requested || p.rfind(root, 0) != 0 || p.size() <= root.size() + 14 ||
        p.substr(p.size()-14) != L"\\catherine.exe") { fprintf(stderr, "not the exact private performance image\n"); return 3; }
    HANDLE ms = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid); MODULEENTRY32 me{}; me.dwSize = sizeof me;
    if (ms == INVALID_HANDLE_VALUE || !Module32First(ms, &me)) return 3;
    do { mods.push_back({(uintptr_t)me.modBaseAddr, (uintptr_t)me.modBaseAddr + me.modBaseSize, me.szModule}); } while (Module32Next(ms, &me));
    CloseHandle(ms);
    std::vector<T> ts;
    HANDLE sn = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); THREADENTRY32 e{}; e.dwSize = sizeof e;
    if (Thread32First(sn, &e)) do {
        if (e.th32OwnerProcessID != pid) continue;
        HANDLE h = OpenThread(THREAD_GET_CONTEXT | THREAD_SUSPEND_RESUME | THREAD_QUERY_LIMITED_INFORMATION, FALSE, e.th32ThreadID);
        if (h) { T t{};t.id=e.th32ThreadID;t.h=h; QueryThreadCycleTime(h, &t.c0); ts.push_back(t); }
    } while (Thread32Next(sn, &e));
    CloseHandle(sn);
    Sleep(500);
    for (auto& t : ts) { uint64_t v = 0; QueryThreadCycleTime(t.h, &v); t.cyc = v - t.c0;
        PWSTR d = nullptr; if (SUCCEEDED(GetThreadDescription(t.h, &d)) && d) { char b[256]; WideCharToMultiByte(CP_UTF8, 0, d, -1, b, 256, 0, 0); t.name = b; LocalFree(d); } }
    std::sort(ts.begin(), ts.end(), [](auto& a, auto& b) { return a.cyc > b.cyc; });
    for (size_t i = keep; i < ts.size(); ++i) CloseHandle(ts[i].h);
    if (ts.size() > keep) ts.resize(keep);
    for (auto& t : ts) { QueryThreadCycleTime(t.h, &t.c0); t.cpu0=thread_time(t.h); }
    std::vector<uint8_t> buf(256 * 1024);
    std::map<std::pair<DWORD, std::vector<uint64_t>>, uint64_t> hits;
    LARGE_INTEGER f; QueryPerformanceFrequency(&f);
    auto now = [] { LARGE_INTEGER v; QueryPerformanceCounter(&v); return uint64_t(v.QuadPart); };
    uint64_t start = now(), end = start + uint64_t(dur * f.QuadPart); bool fatal = false;
    std::vector<uint64_t> lastc(ts.size()); for (size_t i = 0; i < ts.size(); ++i) QueryThreadCycleTime(ts[i].h, &lastc[i]);
    timeBeginPeriod(1);
    while (now() < end && !fatal) {
        for (size_t i = 0; i < ts.size(); ++i) {
            auto& t = ts[i];
            uint64_t cy = 0; QueryThreadCycleTime(t.h, &cy); bool active = cy != lastc[i]; lastc[i] = cy;
            alignas(16) CONTEXT c{}; c.ContextFlags = CONTEXT_FULL; SIZE_T got = 0; BOOL ok = FALSE; DWORD res = DWORD(-1);
            MEMORY_BASIC_INFORMATION pg{};
            DWORD prior = SuspendThread(t.h);
            if (prior != DWORD(-1)) {
                ok = GetThreadContext(t.h, &c);
                if (ok && VirtualQueryEx(proc, (void*)c.Rsp, &pg, sizeof pg) && pg.State == MEM_COMMIT && !(pg.Protect & PAGE_GUARD)) {
                    size_t n = std::min<size_t>(buf.size(), (uintptr_t)pg.BaseAddress + pg.RegionSize - c.Rsp);
                    ok = ReadProcessMemory(proc, (void*)c.Rsp, buf.data(), n, &got);
                } else ok = FALSE;
                res = ResumeThread(t.h);
            }
            if (prior == DWORD(-1)) { ++t.errs; continue; }
            if (res == DWORD(-1)) { fatal = true; break; }
            if (prior || !ok || !got) { ++t.errs; continue; }
            stk = buf.data(); sb = c.Rsp; se = c.Rsp + got;
            STACKFRAME64 fr{}; fr.AddrPC = {c.Rip, 0, AddrModeFlat}; fr.AddrStack = {c.Rsp, 0, AddrModeFlat}; fr.AddrFrame = {c.Rbp, 0, AddrModeFlat};
            std::vector<uint64_t> chain{active ? c.Rip : 1}; uint64_t psp = c.Rsp;
            if (active) chain[0] = c.Rip; else { chain.clear(); chain.push_back(1); chain.push_back(c.Rip); }
            for (unsigned d = 0; d < 24; ++d) {
                if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, proc, t.h, &fr, &c, rd, fte, mb, nullptr)) break;
                if (!mod_of(fr.AddrPC.Offset) || fr.AddrStack.Offset < psp || fr.AddrStack.Offset >= se) break;
                if (fr.AddrPC.Offset == chain.back() && fr.AddrStack.Offset == psp) { if (d == 0) continue; break; }
                chain.push_back(fr.AddrPC.Offset); psp = fr.AddrStack.Offset;
            }
            ++t.samples; ++hits[{t.id, std::move(chain)}];
        }
        Sleep(period);
    }
    timeEndPeriod(1);
    double wall = double(now() - start) / f.QuadPart;
    FILE* o = fopen(argv[3], "wb"); if (!o) return 3;
    fprintf(o, "tid,count,frames\n");
    auto fmt = [&](uint64_t a) -> std::string {
        if (a == 1) return "<idle>";
        Module* m = mod_of(a); char b[512];
        if (m) snprintf(b, sizeof b, "%s!0x%llx", m->name.c_str(), (unsigned long long)(a - m->base)); else snprintf(b, sizeof b, "?!0x%llx", (unsigned long long)a);
        return b;
    };
    for (auto& [k, n] : hits) {
        fprintf(o, "%lu,%llu,\"", k.first, (unsigned long long)n);
        for (size_t i = 0; i < k.second.size(); ++i) fprintf(o, "%s%s", i ? ";" : "", fmt(k.second[i]).c_str());
        fprintf(o, "\"\n");
    }
    fclose(o);
    std::string tp = std::string(argv[3]) + ".threads.csv"; FILE* tf = fopen(tp.c_str(), "wb");
    fprintf(tf, "tid,name,cycle_busy_fraction,samples,errors,cpu_busy_fraction\n");
    LARGE_INTEGER hz; QueryPerformanceFrequency(&hz);
    // cycles -> approximate busy fraction using measured TSC rate over the wall window
    uint64_t t0 = __rdtsc(); Sleep(100); double tsc_hz = double(__rdtsc() - t0) * 10.0;
    for (size_t i = 0; i < ts.size(); ++i) {
        uint64_t v = 0; QueryThreadCycleTime(ts[i].h, &v);
        fprintf(tf, "%lu,\"%s\",%.3f,%llu,%llu,%.4f\n", ts[i].id, ts[i].name.c_str(), double(v - ts[i].c0) / tsc_hz / (wall + 0.1),
                (unsigned long long)ts[i].samples, (unsigned long long)ts[i].errs, double(thread_time(ts[i].h)-ts[i].cpu0)*1e-7/(wall+0.1));
        CloseHandle(ts[i].h);
    }
    fclose(tf);
    printf("sampled %zu threads for %.2fs, fatal=%d\n", ts.size(), wall, int(fatal));
    return fatal ? 4 : 0;
}
