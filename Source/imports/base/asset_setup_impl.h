// Native setup backend linked into the game; no executable extraction or process launch.
#include "asset_setup.h"
#include "native_setup_window.h"
#include <filesystem>
#include <mutex>
namespace {
std::mutex setup_mutex;
struct SetupProgress {
    bool container = false;
    ULONGLONG last = 0;
    std::wstring stage;
};
void setup_progress(void *user, const wchar_t *stage, const wchar_t *detail, double fraction) {
    auto *state = static_cast<SetupProgress *>(user);
    ULONGLONG now = GetTickCount64();
    if (state && now - state->last < 100 && fraction < 1 && state->stage == stage)
        return;
    if (state) {
        state->last = now;
        state->stage = stage;
    }
    if (state && state->container) {
        if (!wcscmp(stage, L"Preparing game modules"))
            fraction = .02;
        else if (!wcscmp(stage, L"Building assets.pak"))
            fraction = .05 + .80 * std::clamp(fraction, 0., 1.);
        else if (!wcscmp(stage, L"Generating Vulkan shaders"))
            fraction = .85 + .13 * std::clamp(fraction, 0., 1.);
        else if (!wcscmp(stage, L"Saving Vulkan shaders"))
            fraction = .98 + .02 * std::clamp(fraction, 0., 1.);
        else
            fraction = .01;
    }
    auto utf8 = [](const wchar_t *text) {
        int n = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
        std::string result(n > 0 ? n : 1, '\0');
        if (n > 0)
            WideCharToMultiByte(CP_UTF8, 0, text, -1, result.data(), n, nullptr, nullptr);
        for (char &c : result)
            if (c == '\r' || c == '\n')
                c = ' ';
        return result;
    };
    auto s = utf8(stage), d = utf8(detail);
    fprintf(stdout, "progress %.3f %s: %s\n", std::clamp(fraction, 0., 1.), s.c_str(), d.c_str());
    fflush(stdout);
}
void setup_failure(void *session) {
    wchar_t *message = catherine_setup_text(session, 0, 0);
    if (message) {
        fwprintf(stderr, L"Asset setup: %ls\n", message);
        CoTaskMemFree(message);
    }
}
} // namespace
extern "C" int catherine_asset_setup_launch(const wchar_t *pack_path, const wchar_t *game,
                                            const wchar_t *update, int prepare) {
    std::lock_guard<std::mutex> lock(setup_mutex);
    wchar_t current[32768];
    if (!GetCurrentDirectoryW(32768, current))
        return 1;
    std::filesystem::path pack = pack_path && *pack_path ? std::filesystem::absolute(pack_path)
                                                         : std::filesystem::path(current) / L"assets.pak";
    bool hidden = prepare || (game && *game);
    for (const char *name : {"NX_HEADLESS", "CATHERINE_PERF_BACKGROUND"})
        if (const char *value = getenv(name); value && atoi(value))
            hidden = true;
    if (!std::filesystem::exists(pack) && !hidden) {
        catherine_setup_native::Window window(current, pack.wstring());
        return window.Run();
    }
    SetupProgress progress;
    progress.container = game && *game;
    void *session = catherine_setup_create(current, pack.c_str(), setup_progress, &progress);
    if (!session)
        return 1;
    int code = 0;
    if (std::filesystem::exists(pack))
        code = catherine_setup_operation(session, 7, L"");
    else if (game && *game) {
        if (std::filesystem::is_directory(game))
            code = catherine_setup_operation(session, 5, game);
        else {
            const wchar_t *keys = _wgetenv(L"CATHERINE_INSTALL_KEYS");
            code = catherine_setup_operation(session, 1, keys ? keys : L"");
            if (!code)
                code = catherine_setup_operation(session, 2, game);
            if (!code && update && *update)
                code = catherine_setup_operation(session, 3, update);
            if (!code)
                code = catherine_setup_operation(session, 6, L"");
        }
    } else
        code = 1;
    if (!code && prepare)
        if (const wchar_t *mask = _wgetenv(L"CATHERINE_LANGUAGE_MASK"))
            code = catherine_setup_operation(session, 12, mask);
    if (code)
        setup_failure(session);
    if (!code && (prepare || (game && *game))) {
        fprintf(stdout, "progress 1.000 Assets ready\n");
        fflush(stdout);
    }
    catherine_setup_destroy(session);
    return code == -2 ? 2 : code ? 1 : 0;
}
extern "C" int catherine_asset_setup(const wchar_t *pack_path) {
    return catherine_asset_setup_launch(pack_path, nullptr, nullptr, 0);
}
extern "C" int catherine_translate_shader(const char *hash, const uint8_t *code, size_t size,
                                          const uint8_t *control, void **binary, size_t *length,
                                          char **resources) {
    if (strlen(hash) != 16 || strspn(hash, "0123456789abcdef") != 16 || size > 16 * 1024 * 1024)
        return 0;
    std::lock_guard<std::mutex> lock(setup_mutex);
    void *bytes = nullptr;
    char *text = nullptr;
    int count = 0;
    if (!catherine_setup_translate(code, int(size), control, &bytes, &count, &text))
        return 0;
    *binary = malloc(count);
    *resources = text ? static_cast<char *>(malloc(strlen(text) + 1)) : nullptr;
    if (!*binary || !*resources) {
        free(*binary);
        free(*resources);
        *binary = nullptr;
        *resources = nullptr;
        CoTaskMemFree(bytes);
        CoTaskMemFree(text);
        return 0;
    }
    memcpy(*binary, bytes, count);
    strcpy(*resources, text);
    *length = count;
    CoTaskMemFree(bytes);
    CoTaskMemFree(text);
    return 1;
}

extern "C" const char* catherine_app_version(void);
extern "C" int catherine_check_game_updates(void) {
    if (getenv("CATHERINE_UPDATE_RESTARTED")) {
        _putenv_s("CATHERINE_UPDATE_RESTARTED", "");
        if (const char* value=getenv("CATHERINE_UPDATE_PARENT_PID")){
            DWORD pid=strtoul(value,nullptr,10);_putenv_s("CATHERINE_UPDATE_PARENT_PID", "");
            if(pid && pid!=GetCurrentProcessId())if(HANDLE parent=OpenProcess(SYNCHRONIZE,FALSE,pid)){WaitForSingleObject(parent,10000);CloseHandle(parent);}
        }
        wchar_t executable[32768];
        if(GetModuleFileNameW(nullptr,executable,32768)){
            auto root=std::filesystem::path(executable).parent_path();auto pack=root/L"assets.pak";
            if(void* session=catherine_setup_create(root.c_str(),pack.c_str(),nullptr,nullptr)){catherine_setup_operation(session,10,L"");catherine_setup_destroy(session);}
        }
        return 0;
    }
    if (getenv("NX_HEADLESS") || getenv("CATHERINE_PERF_BACKGROUND") || getenv("CATHERINE_SKIP_UPDATE_CHECK")) return 0;
    if (getenv("RECOMPLAUNCHER")) return 0; // The launcher installs updates itself.
    wchar_t executable[32768];
    if (!GetModuleFileNameW(nullptr, executable, 32768)) return 0;
    auto root = std::filesystem::path(executable).parent_path();
    catherine_setup_native::Window window(root.wstring(), (root / L"assets.pak").wstring());
    window.updater = true;
    const std::string version = catherine_app_version();
    window.current_version.assign(version.begin(), version.end());
    return window.Run() == 0 ? 1 : 0;
}
