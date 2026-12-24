#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../../platform/setup_languages.h"
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "asset_pak.h"
#include "asset_setup.h"
#include "dev-start/generated/include/dev_loader_native.h"
#include "../../../platform/error_log.h"

int main(void);
int catherine_dev_save_isolate_startup(void);

#ifdef CATHERINE_HIGH_REFRESH_BUILD
#include "catherine_refresh.h"
#include "../../../platform/renderer_defaults.h"

static void configure_high_refresh_renderer(void) {
    // Resolve settings beside the executable before creating the guest or window.
    (void)catherine_internal_render_height();

    for (size_t index = 0; index < ARRAYSIZE(catherine_renderer_defaults); ++index)
        if (!getenv(catherine_renderer_defaults[index][0])) _putenv_s(catherine_renderer_defaults[index][0], catherine_renderer_defaults[index][1]);

    const char *geometry = getenv("NX_WATCHED_GEOMETRY");
    if (geometry && (geometry[0] == '1' || geometry[0] == '2') && geometry[1] == '\0' &&
        !getenv("NX_LINEAR_HEAP_WRITE_WATCH"))
        _putenv_s("NX_LINEAR_HEAP_WRITE_WATCH", "1");
}
#endif

static BOOL has_standard_handle(DWORD kind) {
    HANDLE handle = GetStdHandle(kind);
    return handle && handle != INVALID_HANDLE_VALUE && GetFileType(handle) != FILE_TYPE_UNKNOWN;
}

static int startup_error(const wchar_t *message, BOOL show_dialog) {
    fwprintf(stderr, L"%ls\n", message);
    if (show_dialog)
        MessageBoxW(NULL, message, L"Catherine: Full Body", MB_OK | MB_ICONERROR);
    return 2;
}

// Prefer the installed package itself; compressed file size is not an identity.
static int find_auto_asset_pack(const wchar_t* base,wchar_t* result,DWORD capacity) {
    const wchar_t* names[]={L"assets.pak",L"assets-jpn.pak",L"assets-asian.pak",L"assets-russian.pak"};
    for(unsigned i=0;i<ARRAYSIZE(names);++i){if(swprintf_s(result,capacity,L"%ls\\%ls",base,names[i])<0)return 0;DWORD flags=GetFileAttributesW(result);if(flags!=INVALID_FILE_ATTRIBUTES&&!(flags&FILE_ATTRIBUTE_DIRECTORY))return 1;}
    *result=0;return 0;
}

static int prepare_only, explicit_pack;
static int japanese_profile, asian_profile, russian_profile, profile_selected;
static wchar_t game_path[32768], update_path[32768], keys_path[32768];

static const wchar_t *read_launch_arguments(wchar_t *path, DWORD capacity) {
    int argc = 0;
    wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return L"Could not read the launch arguments.";
    int language_mask = 0;
    _wputenv_s(L"CATHERINE_LANGUAGE_MASK", L"");
    for (int i = 1; i < argc; ++i) if (!wcscmp(argv[i], L"--prepare")) prepare_only = 1;
    const wchar_t *error = NULL;
    uint32_t target = 0;
    BOOL startup_menu = FALSE;
    for (int index = 1; index < argc; ++index) {
        if (prepare_only && !wcsncmp(argv[index], L"--keep-language=", 16)) {
            int i = 0;
            while (i < setup_language_count && wcscmp(argv[index]+16, setup_languages[i].code)) ++i;
            if (i == setup_language_count) { error=L"Unknown language pack."; break; }
            language_mask |= 1 << i;
            wchar_t mask[16];
            swprintf_s(mask, ARRAYSIZE(mask), L"%d", language_mask);
            _wputenv_s(L"CATHERINE_LANGUAGE_MASK", mask);
            continue;
        }
        if (wcscmp(argv[index], L"--prepare") == 0) { prepare_only = 1; continue; }
        if (!wcscmp(argv[index], L"--profile")) {
            if(profile_selected || ++index>=argc || (wcscmp(argv[index],L"western") && wcscmp(argv[index],L"japanese") && wcscmp(argv[index],L"asian") && wcscmp(argv[index],L"russian"))) {error=L"Use --profile western, --profile japanese --profile asian or --profile russian.";break;}
            profile_selected=1;japanese_profile=!wcscmp(argv[index],L"japanese");asian_profile=!wcscmp(argv[index],L"asian");russian_profile=!wcscmp(argv[index],L"russian");continue;
        }
        wchar_t *source = NULL;
        const wchar_t *value = NULL;
        if (!wcsncmp(argv[index], L"--game=", 7)) { source = game_path; value = argv[index] + 7; }
        else if (!wcsncmp(argv[index], L"--update=", 9)) { source = update_path; value = argv[index] + 9; }
        else if (!wcsncmp(argv[index], L"--keys=", 7)) { source = keys_path; value = argv[index] + 7; }
        else if (!wcscmp(argv[index], L"--game") || !wcscmp(argv[index], L"--update") || !wcscmp(argv[index], L"--keys")) {
            source = !wcscmp(argv[index], L"--game") ? game_path : !wcscmp(argv[index], L"--update") ? update_path : keys_path;
            if (++index < argc) value = argv[index];
        }
        if (source) {
            if(source==update_path && value && !*value)continue; // Optional launcher input.
            if (*source || !value || !*value || !wcsncmp(value, L"--", 2)) {
                error = L"Use --game=FILE.nup (or .nsp/.xci with --keys=KEYS_FILE) and optionally --update=FILE.nup (or .nsp)."; break;
            }
            DWORD count = GetFullPathNameW(value, 32768, source, NULL);
            // Do not require original sources after assets.pak has been built.
            // The converter validates file types and accessibility only if needed.
            if(!count || count>=32768) {
                error = L"Could not resolve the supplied installation file path."; break;
            }
            if(source==keys_path && _wputenv_s(L"CATHERINE_INSTALL_KEYS",keys_path)){error=L"Could not pass the keys-file path to setup.";break;}
            continue;
        }
        if (wcscmp(argv[index], L"--dev-level") == 0) {
            if (target || startup_menu || ++index >= argc || argv[index][0] < L'0' || argv[index][0] > L'9') {
                error = L"Use --dev-level followed by one numeric destination ID, or use --dev-menu.";
                break;
            }
            wchar_t *end;
            const unsigned long long value = wcstoull(argv[index], &end, 10);
            if (*end || !value || value > UINT32_MAX) {
                error = L"The --dev-level destination ID must be a positive decimal number.";
                break;
            }
            target = (uint32_t)value;
            continue;
        }
        if (wcscmp(argv[index], L"--dev-menu") == 0) {
            if (target || startup_menu) {
                error = L"Choose one startup option, --dev-level ID or --dev-menu.";
                break;
            }
            startup_menu = TRUE;
            continue;
        }
        if (wcscmp(argv[index], L"--assets-pak") != 0) continue;
        if (*path || index + 1 >= argc || !*argv[index + 1] ||
            wcsncmp(argv[index + 1], L"--", 2) == 0) {
            error = L"Use --assets-pak followed by the path to your shared asset pack.";
            break;
        }
        // Resolve relative paths before the launcher changes the working directory.
        explicit_pack=1;
        const DWORD length = GetFullPathNameW(argv[++index], capacity, path, NULL);
        if (!length || length >= capacity) {
            error = L"Could not resolve the path supplied to --assets-pak.";
            break;
        }
    }
    LocalFree(argv);
    if (error) return error;
    if (prepare_only && (target || startup_menu)) return L"--prepare cannot be combined with developer options.";
    if (target) {
        CatherineDevLoadRequest request = {0};
        request.version = CATHERINE_DEV_LOADER_VERSION;
        request.target_id = target;
        request.difficulty = -1;
        request.route = -1;
        if (!catherine_dev_loader_request(&request))
            return L"Unknown or unavailable destination ID. Run --dev-menu to see the available destinations and IDs.";
    }
    if (startup_menu) catherine_dev_loader_set_startup_menu(1);
    return NULL;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR command_line, int show) {
    catherine_error_init();
    (void)instance;
    (void)previous;
    (void)command_line;
    (void)show;

    BOOL redirected = has_standard_handle(STD_ERROR_HANDLE);
    wchar_t pack_path[32768] = {0};
    const wchar_t *argument_error = read_launch_arguments(pack_path, ARRAYSIZE(pack_path));
    if (argument_error) return startup_error(argument_error, !redirected && !prepare_only);
    wchar_t directory[32768];
    DWORD length = GetModuleFileNameW(NULL, directory, ARRAYSIZE(directory));
    wchar_t *filename = length && length < ARRAYSIZE(directory) ? wcsrchr(directory, L'\\') : NULL;
    if (!filename)
        return startup_error(L"Could not locate the Catherine executable.", !redirected);
    filename[1] = L'\0';

    wchar_t data[32768], manifest[32768];
    DWORD data_length = GetEnvironmentVariableW(L"RECOMPLAUNCHER_DATA", data, ARRAYSIZE(data));
    if(data_length>=ARRAYSIZE(data))return startup_error(L"The game data path is too long.",FALSE);
    // A direct launch of a launcher install must use its settings even during the update check.
    if (!data_length && !*pack_path && wcslen(directory) + ARRAYSIZE(L"recompdata\\assets.pak") <= ARRAYSIZE(manifest)) {
        wcscpy_s(manifest, ARRAYSIZE(manifest), directory);
        wcscat_s(manifest, ARRAYSIZE(manifest), L"assets.pak");
        DWORD flags = GetFileAttributesW(manifest);
        if (flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_DIRECTORY)) {
            wcscpy_s(manifest, ARRAYSIZE(manifest), directory);
            wcscat_s(manifest, ARRAYSIZE(manifest), L"recompdata\\assets.pak");
            flags = GetFileAttributesW(manifest);
            if (flags != INVALID_FILE_ATTRIBUTES && !(flags & FILE_ATTRIBUTE_DIRECTORY)) {
                *wcsrchr(manifest, L'\\') = 0;
                wcscpy_s(data, ARRAYSIZE(data), manifest);
                data_length = (DWORD)wcslen(data);
                if (_wputenv_s(L"RECOMPLAUNCHER_DATA", data))
                    return startup_error(L"Could not select the launcher data directory.", FALSE);
            }
        }
    }
    if (!prepare_only && !game_path[0] && !catherine_dev_loader_pending() && catherine_check_game_updates()) return 0;
    if(!data_length && !profile_selected && !*pack_path){
        wchar_t current[32768],found[32768];DWORD n=GetCurrentDirectoryW(ARRAYSIZE(current),current);
        if(n&&n<ARRAYSIZE(current)&&find_auto_asset_pack(current,found,ARRAYSIZE(found))){wcscpy_s(data,ARRAYSIZE(data),current);data_length=n;}
    }
    wchar_t primary_pack[32768];WIN32_FILE_ATTRIBUTE_DATA primary_info;
    unsigned long long primary_bytes=0;
    if(swprintf_s(primary_pack,ARRAYSIZE(primary_pack),L"%ls\\assets.pak",data_length?data:directory)>=0&&GetFileAttributesExW(primary_pack,GetFileExInfoStandard,&primary_info))
        primary_bytes=((unsigned long long)primary_info.nFileSizeHigh<<32)|primary_info.nFileSizeLow;
    const int primary_profile=profile_selected&&primary_bytes?asset_pak_probe_profile(primary_pack,NULL):0;
    const int requested_profile=japanese_profile?1:asian_profile?2:russian_profile?3:0;
    const int separate_profile=profile_selected && requested_profile!=primary_profile;
    if(separate_profile) {
        wchar_t base[32768];
        if(data_length>=ARRAYSIZE(data))return startup_error(L"The game data path is too long.",FALSE);
        wcscpy_s(base,ARRAYSIZE(base),data_length?data:directory);
        if(swprintf_s(data,ARRAYSIZE(data),L"%ls\\%ls",base,japanese_profile?L"Japanese":asian_profile?L"Asian":russian_profile?L"Russian":L"Western")<0 ||
           (!CreateDirectoryW(data,NULL)&&GetLastError()!=ERROR_ALREADY_EXISTS))
            return startup_error(L"Could not create the selected profile data folder.",FALSE);
        if(_wputenv_s(L"RECOMPLAUNCHER_DATA",data)!=0)return startup_error(L"Could not select the selected profile data folder.",FALSE);
        data_length=(DWORD)wcslen(data);
    }
    if (data_length) {
        if (data_length >= ARRAYSIZE(data) || !SetCurrentDirectoryW(data))
            return startup_error(L"RECOMPLAUNCHER_DATA must name an existing writable folder.", FALSE);
        if (!GetCurrentDirectoryW(ARRAYSIZE(data), data) || _wputenv_s(L"RECOMPLAUNCHER_DATA", data) != 0)
            return startup_error(L"Could not resolve the launcher data directory.", FALSE);
        const wchar_t *resources[]={L"assets-required.json",L"assets-required-jpn.json",L"assets-required-asian.json",L"assets-required-russian.json",L"assets-profiles.json"};
        for(size_t i=0;i<ARRAYSIZE(resources);++i) {
            DWORD target_length=GetFullPathNameW(resources[i],ARRAYSIZE(primary_pack),primary_pack,NULL);
            if(!target_length || target_length>=ARRAYSIZE(primary_pack) ||
               swprintf_s(manifest,ARRAYSIZE(manifest),L"%ls%ls",directory,resources[i])<0 ||
               (_wcsicmp(manifest,primary_pack)!=0 && !CopyFileW(manifest,primary_pack,FALSE)))
                return startup_error(L"Could not copy the asset version lists into the game data folder.",FALSE);
        }
        _putenv_s("NX_DATA_ROOT", ".");
        wcscpy_s(directory, ARRAYSIZE(directory), data);
    }
    // Use the launcher data folder when supplied; ordinary launches use the executable folder.
    if (!SetCurrentDirectoryW(directory))
        return startup_error(L"Could not open the folder containing Catherine.exe.", !redirected);
    if ((catherine_dev_loader_pending() || catherine_dev_loader_startup_menu()) &&
        catherine_dev_save_isolate_startup() != 1)
        return startup_error(L"Could not prepare a temporary save for the requested DEV launch.", !redirected);

    catherine_error_directory(directory);
    // Explicit error reports own catherine-error.log. Keep normal diagnostics
    // available to an attached console/QA pipe without creating routine logs.
    FILE *log;
    if (!redirected) _wfreopen_s(&log, L"NUL", L"w", stderr);
    if (!has_standard_handle(STD_OUTPUT_HANDLE))
        _wfreopen_s(&log, L"NUL", L"w", stdout);

    if((japanese_profile || asian_profile || russian_profile) && separate_profile && !*pack_path && !GetFullPathNameW(japanese_profile?L"assets-jpn.pak":asian_profile?L"assets-asian.pak":L"assets-russian.pak",ARRAYSIZE(pack_path),pack_path,NULL))
        return startup_error(L"Could not resolve the Japanese asset package.",FALSE);
    if(!profile_selected && !*pack_path)find_auto_asset_pack(directory,pack_path,ARRAYSIZE(pack_path));
    int setup_status = catherine_asset_setup_launch(pack_path, game_path, update_path, prepare_only);
    if (prepare_only) return setup_status;
    // Closing setup is an intentional exit, not a startup failure.
    if (setup_status == 2) return 0;
    if (setup_status)
        return startup_error(L"Asset setup did not complete. See assets-errors.log in the game data folder.",
                             !redirected && !getenv("NX_HEADLESS"));
    if(!profile_selected&&!explicit_pack)find_auto_asset_pack(directory,pack_path,ARRAYSIZE(pack_path));
    int packed = *pack_path ? asset_pak_initialize_from(pack_path) : asset_pak_initialize();
    if (packed < 0) {
        if (*pack_path) {
            fwprintf(stderr, L"Could not read %ls: %hs\n", pack_path, asset_pak_error());
            return startup_error(L"Could not read the shared asset pack. Check the file passed to --assets-pak.",
                                 !redirected);
        }
        fwprintf(stderr, L"assets.pak: %hs\n", asset_pak_error());
        return startup_error(L"assets.pak could not be opened after the launch attempt. See assets-errors.log for details.", !redirected);
    }
    if (!packed) { // Development and legacy packages may still use loose assets.
        const DWORD loose_assets = GetFileAttributesW(L"assets");
        if (loose_assets == INVALID_FILE_ATTRIBUTES || !(loose_assets & FILE_ATTRIBUTE_DIRECTORY))
            return startup_error(L"Missing assets.pak. Place it beside Catherine.exe or pass its path with --assets-pak.",
                                 !redirected);
        const wchar_t *required[] = {
            L"assets\\main.image", L"assets\\subsdk0.image", L"assets\\subsdk1.image", L"assets\\sdk.image",
            L"assets\\romfs\\romfs.bin", L"assets\\spirv\\results.tsv"
        };
        for (size_t index = 0; index < ARRAYSIZE(required); ++index) {
            DWORD attributes = GetFileAttributesW(required[index]);
            if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) {
                wchar_t message[256];
                swprintf_s(message, ARRAYSIZE(message), L"Missing %ls. Run the Catherine asset extractor to prepare assets.pak.",
                           required[index]);
                return startup_error(message, !redirected);
            }
        }
    }
#ifdef CATHERINE_HIGH_REFRESH_BUILD
    configure_high_refresh_renderer();
#endif
    return main();
}

#else
#include "C:/catherine/recomp/Source/platform/launch_linux.inc"
#endif
