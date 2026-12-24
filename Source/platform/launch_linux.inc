#include <dirent.h>
#include "asset_pak.h"
#include "asset_setup_window_linux.h"
#include "renderer_defaults.h"
#include "dev-start/generated/include/dev_loader_native.h"
#include <SDL2/SDL.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/prctl.h>
#include <sys/wait.h>

int catherine_dev_save_isolate_startup(void);
int catherine_guest_main(void);
int catherine_linux_run(int (*guest)(void));

extern const unsigned char catherine_asset_setup_start[], catherine_asset_setup_end[];

extern const char* catherine_app_version(void);
static int prepare_only, language_mask = -1;
static char *game_source, *update_source, *keys_source, *requested_pack;

static int asset_setup_error(const char *message) {
    fprintf(stderr, "%s\n", message);
    const char *headless = getenv("NX_HEADLESS");
    if (!prepare_only && (!headless || strcmp(headless, "1")) && (getenv("DISPLAY") || getenv("WAYLAND_DISPLAY")))
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Catherine asset setup", message, NULL);
    return 2;
}

static int asset_tool_error(const char *text) {
    fprintf(stderr, "%s\n", text);
    return 127;
}

static int run_asset_tool(const char *root, char **args, char **progress_arg) {
    size_t size = (uintptr_t)catherine_asset_setup_end - (uintptr_t)catherine_asset_setup_start;
    char work[4096], temporary[4096], installer[4096];
    if (snprintf(work, sizeof work, "%s/%s", root, getenv("RECOMPLAUNCHER_DATA") ? "cache/assets-setup-work" : "assets-setup-work") >= (int)sizeof work ||
        snprintf(temporary, sizeof temporary, "%s/.setup-XXXXXX", work) >= (int)sizeof temporary)
        return asset_tool_error("The installer path is too long.");
    if (mkdir(work, 0700) && errno != EEXIST)
        return asset_tool_error("Could not create the asset setup work directory.");
    if (!mkdtemp(temporary))
        return asset_tool_error("Could not create a directory for the embedded asset installer.");
    if (snprintf(installer, sizeof installer, "%s/CatherineAssetSetup", temporary) >= (int)sizeof installer) {
        rmdir(temporary);
        return asset_tool_error("The installer path is too long.");
    }
    int fd = open(installer, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0700);
    if (fd < 0) {
        rmdir(temporary);
        return asset_tool_error("Could not unpack the embedded asset installer.");
    }
    size_t written = 0;
    while (written < size) {
        ssize_t n = write(fd, catherine_asset_setup_start + written, size - written);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) break;
        written += (size_t)n;
    }
    int failed = written != size;
    if (close(fd) || failed) {
        unlink(installer);
        rmdir(temporary);
        return asset_tool_error("Could not unpack the embedded asset installer.");
    }

    int events[2] = {-1, -1}, controls[2] = {-1, -1};
    if (progress_arg && !pipe(events)) {
        if (fcntl(events[0], F_SETFL, O_NONBLOCK) < 0 ||
            socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, controls) < 0) {
            close(events[0]);close(events[1]);
            events[0] = events[1] = -1;
        }
    }
    args[0] = installer;
    if (events[0] >= 0) *progress_arg = "--native-progress";
    pid_t parent = getpid();
    pid_t child = fork();
    if (child < 0) {
        if (events[0] >= 0) { close(events[0]); close(events[1]);close(controls[0]);close(controls[1]); }
        unlink(installer);
        rmdir(temporary);
        return asset_tool_error("Could not start the embedded asset tool.");
    }
    if (!child) {
        // Cancelling launcher setup must not leave the embedded installer running.
        if (prepare_only && (prctl(PR_SET_PDEATHSIG, SIGTERM) || getppid() != parent)) _exit(127);
        if (events[0] >= 0) {
            close(events[0]);close(controls[1]);
            if (dup2(controls[0], STDIN_FILENO) < 0) _exit(127);
            if (controls[0] != STDIN_FILENO) close(controls[0]);
            if (dup2(events[1], STDOUT_FILENO) < 0) _exit(127);
            if (events[1] != STDOUT_FILENO) close(events[1]);
        }
        if (!setenv("DOTNET_BUNDLE_EXTRACT_BASE_DIR", work, 1))
            execv(installer, args);
        _exit(127);
    }
    int status;
    pid_t result;
    if (events[0] >= 0) {
        close(events[1]);close(controls[0]);
        result = catherine_monitor_setup(child, events[0], controls[1], &status);
    } else {
        do { result = waitpid(child, &status, 0); } while (result < 0 && errno == EINTR);
    }
    unlink(installer);
    rmdir(temporary);
    if (result > 0 && WIFSIGNALED(status) && WTERMSIG(status) == SIGINT) return 2;
    if (result < 0 || !WIFEXITED(status)) return 127;
    return WEXITSTATUS(status);
}

static int run_asset_setup(const char *root, char **argv, char *install_root) {
    const char *hidden = getenv("NX_HEADLESS");
    int headless = prepare_only || game_source || (hidden && !strcmp(hidden, "1"));
    char *args[28] = {NULL, "--root", (char *)root};
    int count = 3;
    // The launcher installs updates itself.
    if (!headless && !getenv("CATHERINE_UPDATE_RESTARTED") && !getenv("CATHERINE_SKIP_UPDATE_CHECK") &&
        !getenv("RECOMPLAUNCHER")) {
        args[count++]="--update-version"; args[count++]=(char*)catherine_app_version();
    }
    args[count++]="--update-root"; args[count++]=install_root;
    unsetenv("CATHERINE_UPDATE_RESTARTED");
    if(requested_pack){args[count++]="--pack";args[count++]=requested_pack;}
    if (game_source) { args[count++] = "--container-game"; args[count++] = game_source; }
    if (update_source) { args[count++] = "--container-update"; args[count++] = update_source; }
    if (keys_source) { args[count++] = "--keys"; args[count++] = keys_source; }
    char mask[16];
    if (prepare_only && language_mask >= 0) {
        snprintf(mask,sizeof mask,"%d",language_mask);
        args[count++] = "--language-mask"; args[count++] = mask;
    }
    if (prepare_only) { args[count++] = "--packed"; args[count++] = "--launcher-progress"; }
    char **progress_arg = &args[count];
    if (headless) args[count++] = "--headless";
    int status = run_asset_tool(root, args, !headless && (getenv("DISPLAY") || getenv("WAYLAND_DISPLAY"))
                                            ? progress_arg : NULL);
    if (prepare_only) return status;
    if (status == 2) return 0; // User closed/cancelled setup.
    if (status == 127)
        return asset_setup_error("The asset installer stopped unexpectedly. See assets-errors.log.");
    if (status == 3)
        return asset_setup_error("Asset setup failed. Install KDialog or Zenity for desktop prompts and see assets-errors.log.");
    if(status==4){
        char updated[4096];if(snprintf(updated,sizeof updated,"%s/catherine",install_root)>=(int)sizeof updated)return asset_setup_error("The updated executable path is too long.");
        setenv("CATHERINE_UPDATE_RESTARTED","1",1);execv(updated,argv);
        return asset_setup_error("The update was installed. Restart Catherine to play.");
    }
    if (status != 0) return status;
    if (!setenv("CATHERINE_ASSET_SETUP_RESTART", "1", 1))
        execv("/proc/self/exe", argv);
    return asset_setup_error("Assets were installed. Start Catherine again to play.");
}

static char* find_auto_asset_pack(const char* root) {
    const char* names[]={"assets.pak","assets-jpn.pak","assets-asian.pak","assets-russian.pak"};
    for(unsigned i=0;i<4;++i){char path[4096];struct stat info;if(snprintf(path,sizeof path,"%s/%s",root,names[i])<(int)sizeof path&&!stat(path,&info)&&S_ISREG(info.st_mode))return strdup(path);}
    return NULL;
}

int main(int argc, char **argv) {
    for (int i = 1; i < argc; ++i) if (!strcmp(argv[i], "--prepare")) prepare_only = 1;
    char executable[4096];
    ssize_t length = readlink("/proc/self/exe", executable, sizeof(executable) - 1);
    if (length <= 0 || length == sizeof(executable) - 1) return 2;
    executable[length] = 0;
    *strrchr(executable, '/') = 0;
    int japanese_profile=0,asian_profile=0,russian_profile=0,profile_selected=0;
    for(int i=1;i<argc;++i)if(!strcmp(argv[i],"--profile")){
        if(profile_selected||++i>=argc||(strcmp(argv[i],"western")&&strcmp(argv[i],"japanese")&&strcmp(argv[i],"asian")&&strcmp(argv[i],"russian")))return asset_setup_error("Use --profile western, --profile japanese --profile asian or --profile russian.");
        profile_selected=1;japanese_profile=!strcmp(argv[i],"japanese");asian_profile=!strcmp(argv[i],"asian");russian_profile=!strcmp(argv[i],"russian");
    }
    char install_root[4096];
    strcpy(install_root, executable);
    const char *requested_data = getenv("RECOMPLAUNCHER_DATA");
    int explicit_pack = 0;
    for (int i = 1; i < argc; ++i)
        if (!strcmp(argv[i], "--assets-pak")) explicit_pack = 1;
    if ((!requested_data || !*requested_data) && !explicit_pack) {
        char candidate[4096];
        struct stat info;
        if (snprintf(candidate, sizeof candidate, "%s/assets.pak", executable) < (int)sizeof candidate &&
            (stat(candidate, &info) || !S_ISREG(info.st_mode)) &&
            snprintf(candidate, sizeof candidate, "%s/recompdata/assets.pak", executable) < (int)sizeof candidate &&
            !stat(candidate, &info) && S_ISREG(info.st_mode)) {
            *strrchr(candidate, '/') = 0;
            if (setenv("RECOMPLAUNCHER_DATA", candidate, 1)) return 2;
            requested_data = getenv("RECOMPLAUNCHER_DATA");
        }
    }
    if((!requested_data||!*requested_data)&&!profile_selected){char current[4096];if(getcwd(current,sizeof current)){char* found=find_auto_asset_pack(current);if(found){free(found);if(setenv("RECOMPLAUNCHER_DATA",current,1))return 2;requested_data=getenv("RECOMPLAUNCHER_DATA");}}}
    char primary_pack[4096];struct stat primary_info;long long primary_bytes=0;
    if(snprintf(primary_pack,sizeof primary_pack,"%s/assets.pak",requested_data&&*requested_data?requested_data:executable)<(int)sizeof primary_pack&&!stat(primary_pack,&primary_info))primary_bytes=primary_info.st_size;
    int primary_profile=profile_selected&&primary_bytes?asset_pak_probe_profile(NULL,primary_pack):0;
    int requested_profile=japanese_profile?1:asian_profile?2:russian_profile?3:0;
    int separate_profile=profile_selected&&requested_profile!=primary_profile;
    if(separate_profile){
        char selected[4096];
        if(snprintf(selected,sizeof selected,"%s/%s",requested_data&&*requested_data?requested_data:executable,japanese_profile?"Japanese":asian_profile?"Asian":russian_profile?"Russian":"Western")>=(int)sizeof selected||(mkdir(selected,0700)&&errno!=EEXIST)||setenv("RECOMPLAUNCHER_DATA",selected,1))return asset_setup_error("Could not create the selected profile data folder.");
        requested_data=getenv("RECOMPLAUNCHER_DATA");
    }
    if (requested_data && *requested_data) {
        char *data = realpath(requested_data, NULL);
        struct stat info;
        if (!data || stat(data, &info) || !S_ISDIR(info.st_mode) || strlen(data) >= sizeof executable) {
            free(data); return asset_setup_error("RECOMPLAUNCHER_DATA must name an existing writable folder.");
        }
        if (setenv("RECOMPLAUNCHER_DATA", data, 1)) { free(data); return 2; }
        char cache[4096];
        if (snprintf(cache, sizeof cache, "%s/cache", data) >= (int)sizeof cache ||
            (mkdir(cache, 0700) && errno != EEXIST)) { free(data); return 2; }
        if (setenv("NX_DATA_ROOT", ".", 1)) { free(data); return 2; }
        strcpy(executable, data);
        free(data);
    }
    if (argc == 5 && !strcmp(argv[1], "--translate-shader")) {
        char *args[] = {NULL, "--translate", argv[2], argv[3], argv[4], NULL};
        return run_asset_tool(executable, args, NULL);
    }

    uint32_t target = 0;
    int menu = 0;
    char *pack = NULL;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--prepare")) continue;
        if (prepare_only && !strncmp(argv[i], "--keep-language=",16)) {
            int n = 0;
            while (n < setup_language_count && strcmp(argv[i]+16,setup_languages[n].code)) ++n;
            if (n == setup_language_count) return asset_setup_error("Unknown language pack.");
            if (language_mask < 0) language_mask = 0;
            language_mask |= 1 << n;
            continue;
        }
        if (!strcmp(argv[i], "--profile")) {++i;continue;}
        char **destination = NULL;
        const char *value = NULL;
        if (!strncmp(argv[i], "--game=", 7)) { destination = &game_source; value = argv[i] + 7; }
        else if (!strncmp(argv[i], "--update=", 9)) { destination = &update_source; value = argv[i] + 9; }
        else if (!strncmp(argv[i], "--keys=", 7)) { destination = &keys_source; value = argv[i] + 7; }
        else if (!strcmp(argv[i], "--game") || !strcmp(argv[i], "--update") || !strcmp(argv[i], "--keys")) {
            destination = !strcmp(argv[i], "--game") ? &game_source : !strcmp(argv[i], "--update") ? &update_source : &keys_source;
            if (++i < argc) value = argv[i];
        }
        if (destination) {
            if(destination==&update_source && value && !*value)continue;
            if (*destination || !value || !*value)
                return asset_setup_error("Use --game=FILE.nup (or .nsp/.xci with --keys=KEYS_FILE) and optionally --update=FILE.nup (or .nsp).");
            *destination=realpath(value,NULL);
            if(!*destination){if(*value=='/')*destination=strdup(value);else{char cwd[4096];if(!getcwd(cwd,sizeof cwd))return 2;size_t length=strlen(cwd)+strlen(value)+2;*destination=malloc(length);if(*destination)snprintf(*destination,length,"%s/%s",cwd,value);}}
            if(!*destination)return asset_setup_error("Could not resolve the supplied installation file path.");
            continue;
        }
        if (!strcmp(argv[i], "--assets-pak") && !pack && i + 1 < argc) {
            pack = realpath(argv[++i], NULL);
            if (!pack) return asset_setup_error("Could not open the specified --assets-pak path.");
        } else if (!strcmp(argv[i], "--dev-menu") && !target && !menu) {
            menu = 1;
        } else if (!strcmp(argv[i], "--dev-level") && !menu && !target && i + 1 < argc) {
            const char *value = argv[++i];
            char *end;
            errno = 0;
            unsigned long number = strtoul(value, &end, 10);
            if (errno || *end || *value < '0' || *value > '9' || !number || number > UINT32_MAX) {
                fputs("--dev-level requires a positive decimal destination ID.\n", stderr);
                return 2;
            }
            target = number;
        } else {
            fputs("Usage: catherine [--prepare] [--game=FILE.nup|FILE.nsp|FILE.xci] [--keys=KEYS_FILE] [--update=FILE.nup|FILE.nsp] [--assets-pak PATH] [--dev-menu | --dev-level ID]\n", stderr);
            return 2;
        }
    }

    if (prepare_only && (target || menu))
        return asset_setup_error("--prepare cannot be combined with developer options.");
    if((japanese_profile||asian_profile||russian_profile)&&separate_profile&&!pack){char selected[4096];if(snprintf(selected,sizeof selected,"%s/%s",executable,japanese_profile?"assets-jpn.pak":asian_profile?"assets-asian.pak":"assets-russian.pak")>=(int)sizeof selected)return asset_setup_error("The package path is too long.");pack=strdup(selected);if(!pack)return 2;}
    if(!profile_selected&&!pack)pack=find_auto_asset_pack(executable);
    requested_pack=pack?strdup(pack):NULL;
    if (chdir(executable)) { perror("Could not enter the game data directory"); return 2; }
    if (prepare_only) return run_asset_setup(executable, argv, install_root);

    int restarted = getenv("CATHERINE_ASSET_SETUP_RESTART") != NULL;
    unsetenv("CATHERINE_ASSET_SETUP_RESTART");
    // Region identification and missing-shader preparation happen before the
    // global reader opens the archive, including for explicitly supplied packs.
    if(!restarted)return run_asset_setup(executable, argv, install_root);
    int packed = pack ? asset_pak_initialize_from_native_path(pack) : asset_pak_initialize();
    int has_shaders = packed == 1 && asset_pak_contains("spirv/results.tsv");
    int supplied = pack != NULL;
    free(pack);
    if (packed < 0) {
        char message[512];
        snprintf(message, sizeof message, "Could not open assets.pak: %s", asset_pak_error());
        return asset_setup_error(message);
    }
    if (!has_shaders) {
        return asset_setup_error("Catherine requires an assets.pak containing the Vulkan shaders.");
    }
    if (chdir(executable)) { perror("Could not enter the executable directory"); return 2; }
    if (target) {
        CatherineDevLoadRequest request = {0};
        request.version = CATHERINE_DEV_LOADER_VERSION;
        request.target_id = target;
        request.difficulty = request.route = -1;
        if (!catherine_dev_loader_request(&request)) {
            fputs("Unknown or unavailable developer destination.\n", stderr);
            return 2;
        }
    }
    if (menu) catherine_dev_loader_set_startup_menu(1);
    if ((target || menu || getenv("CATHERINE_TEST_ISOLATE_SAVE")) && catherine_dev_save_isolate_startup() != 1) {
        fputs("Could not isolate the session save.\n", stderr);
        return 2;
    }
    for (size_t i = 0; i < sizeof(catherine_renderer_defaults) / sizeof(catherine_renderer_defaults[0]); ++i)
        setenv(catherine_renderer_defaults[i][0], catherine_renderer_defaults[i][1], 0);
    const char *geometry = getenv("NX_WATCHED_GEOMETRY");
    if (geometry && (geometry[0] == '1' || geometry[0] == '2') && !geometry[1])
        setenv("NX_LINEAR_HEAP_WRITE_WATCH", "1", 0);
    return catherine_linux_run(catherine_guest_main);
}
