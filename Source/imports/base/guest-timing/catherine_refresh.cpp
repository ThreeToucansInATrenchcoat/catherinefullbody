#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <charconv>
#include <fstream>
#include <filesystem>
#ifndef _WIN32
#include <cerrno>
#include <unistd.h>
#endif
#include <map>
#include <optional>
#include <sstream>
#include <string_view>
#include <utility>
#include <iterator>
#include <mutex>
#include <string>

#include "../../../platform/launcher_paths.h"
#include "../../../platform/app_version_default.h"
#include "../../../platform/error_context.h"
#include "catherine_refresh.h"
#include "../../../polls/client.h"
#include "catherine_refresh_policy.h"
#include "catherine_shadow_quality.h"
#include "catherine_settings_win.h"
#include "pc_localization.h"
#include "../asset_pak.h"
#include "pc_localization_data.h"
#include "community_language_pack.h"
#include <cstring>

namespace catherine {
namespace {

constexpr int kFpsLimits[] = {30, 40, 60, 120, 240, kUnlimitedFps};

bool valid_fps(int rate) {
    for (int limit : kFpsLimits)
        if (rate == limit) return true;
    return rate == kAutoFps;
}

bool valid_resolution(int height) {
    return height == 0 || height == 720 || height == 1080 || height == 1440 || height == 2160;
}
bool supersampling_enabled();
unsigned scaled_render_height(unsigned height) {
    static const bool twice=[] {const char* e=std::getenv("CATHERINE_RENDER_SCALE");return e && e[0]=='2';}();
    return supersampled_height(height,twice || supersampling_enabled());
}

bool valid_anti_aliasing(int mode) {
    return mode == 0 || mode == 1 || mode == 2 || mode == 3 || mode == 4 || mode == 8 || mode == 16;
}

bool valid_movie_interpolation(int rate) {
    return rate == -1 || rate == 0 || rate == 60 || rate == 120 || rate == 240;
}

bool valid_bindings(uint64_t bindings) {
    unsigned seen = 0;
    for (unsigned logical = 0; logical < 16; ++logical) {
        const unsigned physical = unsigned(bindings >> (logical * 4)) & 15u;
        if ((logical < 12 && physical >= 12) || (logical >= 12 && physical != logical)) return false;
        const unsigned bit = 1u << physical;
        if (seen & bit) return false;
        seen |= bit;
    }
    return true;
}

bool valid_input_settings(const HostSettings& value) {
    return valid_bindings(value.bindings) && valid_keyboard(value.keyboard,value.movement_preset,value.camera_preset) &&
           valid_bindings(value.player2.bindings) && valid_keyboard(value.player2.keyboard,value.player2.movement_preset,value.player2.camera_preset);
}

void copy_input_settings(HostSettings& target,const HostSettings& source) {
    target.bindings=source.bindings;
    target.keyboard=source.keyboard;
    target.movement_preset=source.movement_preset;
    target.camera_preset=source.camera_preset;
    target.swap_sticks=source.swap_sticks;
    target.player2=source.player2;
}

bool same_input_settings(const HostSettings& a,const HostSettings& b) {
    return a.bindings==b.bindings && a.keyboard==b.keyboard &&
           a.camera_preset==b.camera_preset && a.movement_preset==b.movement_preset && a.swap_sticks==b.swap_sticks && a.player2==b.player2;
}

struct DisplayMode {
    int hz = 60;
    int width = 1280;
    int height = 720;
};

HostDisplay primary_display() {
#ifdef _WIN32
    return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
#else
    // The window backend updates this once it has selected a display.
    return {};
#endif
}

DisplayMode query_display_mode(HostDisplay monitor) {
#ifdef _WIN32
    MONITORINFOEXW info{};
    info.cbSize = sizeof info;
    DEVMODEW mode{};
    mode.dmSize = sizeof mode;
    DisplayMode result;
    if (monitor && GetMonitorInfoW(monitor, &info) &&
        EnumDisplaySettingsW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode)) {
        if (mode.dmDisplayFrequency >= 2) result.hz = static_cast<int>(mode.dmDisplayFrequency);
        if (mode.dmPelsWidth && mode.dmPelsHeight) {
            result.width = static_cast<int>(mode.dmPelsWidth);
            result.height = static_cast<int>(mode.dmPelsHeight);
        }
    }
    return result;
#else
    return {monitor.hz, monitor.width, monitor.height};
#endif
}

int auto_height(const DisplayMode& display) {
    for (int height : {2160, 1440, 1080})
        if (display.height >= height && display.width >= height * 16 / 9) return height;
    return 720;
}

std::filesystem::path settings_path() {
    return catherine_data_root() / "catherine-settings.ini";
}

struct Ini : std::map<std::string, std::map<std::string, std::string>> {
    bool black_bar_ultrawide_hint = false, aspect_ratio_hint = false;
    bool anisotropic_hint = false, anisotropic_level_hint = false, dof_hint = false, shadow_filter_hint = false, supersampling_hint = false, distortion_filter_hint = false;
};

std::string lower(std::string text) {
    for (char& c : text) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return text;
}

std::string trim(std::string_view text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    return first == text.npos ? std::string{} :
        std::string(text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1));
}

Ini read_ini(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return {};
    std::string bytes{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    // Older Win32 profile readers also accepted UTF-16LE INIs saved by Notepad.
    if (bytes.starts_with("\xff\xfe")) {
#ifdef _WIN32
        using IniCodeUnit = wchar_t;
#else
        using IniCodeUnit = char16_t;
#endif
        std::basic_string<IniCodeUnit> wide;
        for (size_t i = 2; i + 1 < bytes.size(); i += 2)
            wide.push_back(IniCodeUnit(static_cast<unsigned char>(bytes[i]) |
                                   (unsigned(static_cast<unsigned char>(bytes[i + 1])) << 8)));
#ifdef _WIN32
        const int size = WideCharToMultiByte(CP_UTF8, 0, wide.data(), int(wide.size()), nullptr, 0, nullptr, nullptr);
        bytes.resize(size);
        WideCharToMultiByte(CP_UTF8, 0, wide.data(), int(wide.size()), bytes.data(), size, nullptr, nullptr);
#else
        try {
            bytes = std::filesystem::path(wide).string();
        } catch (const std::filesystem::filesystem_error&) {
            return {};
        }
#endif
    }
    std::istringstream input(std::move(bytes));
    Ini ini;
    std::string line, section;
    while (std::getline(input, line)) {
        if (line.starts_with("\xef\xbb\xbf")) line.erase(0, 3);
        line = trim(line);
        if (line.empty()) continue;
        if (line[0] == ';' || line[0] == '#') {
            const auto hint = lower(trim(std::string_view(line).substr(1)));
            if(section=="catherine") {
                ini.black_bar_ultrawide_hint |= hint.starts_with("blackbarultrawide:");
                ini.aspect_ratio_hint |= hint.starts_with("aspectratio:");
                ini.anisotropic_hint |= hint.starts_with("anisotropicfiltering:");
                ini.anisotropic_level_hint |= hint.starts_with("anisotropicfilteringlevel:");
                ini.dof_hint |= hint.starts_with("depthoffieldscale:");
                ini.shadow_filter_hint |= hint.starts_with("shadowfiltering:");
                ini.distortion_filter_hint |= hint.starts_with("distortionfilter:");
                ini.supersampling_hint |= hint.starts_with("supersampling:");
            }
            continue;
        }
        if (line.front() == '[' && line.back() == ']') {
            section = lower(trim(std::string_view(line).substr(1, line.size() - 2)));
            continue;
        }
        const auto equals = line.find('=');
        if (equals != line.npos)
            ini[section][lower(trim(line.substr(0, equals)))] = trim(line.substr(equals + 1));
    }
    return ini;
}

std::string field(const Ini& ini, const std::string& section, const char* name) {
    const auto group = ini.find(lower(section));
    if (group == ini.end()) return {};
    const auto it = group->second.find(lower(name));
    return it == group->second.end() ? std::string{} : it->second;
}

template<class T>
std::optional<T> parse_integer(std::string_view text, int base = 10) {
    T value{};
    const auto result = std::from_chars(text.data(), text.data() + text.size(), value, base);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) return {};
    return value;
}

int boolean(std::string text, int fallback) {
    text = lower(text);
    if (text == "true" || text == "1") return 1;
    if (text == "false" || text == "0") return 0;
    return fallback;
}

int load_shadow_resolution(const Ini& ini) {
    const auto text = lower(field(ini, "Catherine", "ShadowResolution"));
    if (text == "original" || text == "native") return 2048;
    const auto value = parse_integer<int>(text);
    return value && (*value == 2048 || *value == 4096 || *value == 8192 || *value == 16384) ? *value : 0;
}

constexpr const char* actions[] = {
    "Grab", "Cancel", "Phone", "Item", "LeftStickPress", "RightStickPress",
    "PreviousTab", "NextTab", "LeftTrigger", "RightTrigger", "Pause", "View",
    "MoveLeft", "MoveUp", "MoveRight", "MoveDown", "CameraLeft", "CameraUp",
    "CameraRight", "CameraDown", "MouseGrab", "MouseCancel", "ArrowLeft",
    "ArrowUp", "ArrowRight", "ArrowDown", "AlternateConfirm"
};
constexpr const char* pad_buttons[] = {
    "East", "South", "North", "West", "LeftStick", "RightStick",
    "LeftShoulder", "RightShoulder", "LeftTrigger", "RightTrigger", "Plus", "Minus"
};
static_assert(std::size(actions) == kKeyboardBindings);

std::string key_text(unsigned key) {
    const char* name = keyboard_key_name(key);
    return std::string_view(name) == "Key" ? "VK" + std::to_string(key) : name;
}

int parse_key(const std::string& text) {
    const auto name = lower(text);
    if (name.starts_with("vk"))
        return parse_integer<int>(std::string_view(name).substr(2)).value_or(-1);
    for (unsigned i = 1; i <= kWheelDown; ++i) {
        const auto label = keyboard_key_name(i);
        if (std::string_view(label) != "Key" && lower(label) == name) return int(i);
    }
    return -1;
}

void load_profile(const Ini& ini, HostSettings& settings, unsigned player, int version) {
    const auto legacy = [&](const char* key) {
        return field(ini, "Catherine", ((player ? std::string("P2") : "") + key).c_str());
    };
    auto& profile = input_profile(settings, player);
    const auto preset = parse_integer<int>(legacy("MovementPreset")).value_or(0);
    profile.movement_preset = valid_movement_preset(preset) ? preset : 0;
    profile.camera_preset = parse_integer<int>(legacy("CameraPreset")).value_or(0);
    if(!valid_camera_preset(profile.camera_preset,profile.movement_preset))profile.camera_preset=0;
    profile.swap_sticks = boolean(legacy("SwapSticks"), false);
    profile.keyboard = default_keyboard(profile.movement_preset);

    auto old_pad = legacy("Bindings");
    auto packed = parse_integer<uint64_t>(old_pad, 16);
    if (old_pad.size() == 16 && packed && valid_bindings(*packed))
        profile.bindings = version < 6 && *packed == kIdentityBindings ? kDefaultBindings : *packed;
    auto keys = profile.keyboard;
    auto old_keys = legacy("Keyboard");
    if (old_keys.size() == keys.size() * 4) {
        bool valid = true;
        for (unsigned i = 0; i < keys.size(); ++i) {
            auto key = parse_integer<uint16_t>(std::string_view(old_keys).substr(i * 4, 4), 16);
            if (!key) { valid = false; break; }
            keys[i] = *key;
        }
        if (valid && change_movement_preset(keys, profile.movement_preset, profile.movement_preset))
            profile.keyboard = keys;
    }

    const std::string prefix = player ? "Player2." : "Player1.";
    keys = profile.keyboard;
    auto pad = profile.bindings;
    for (unsigned i = 0; i < keys.size(); ++i) {
        const auto text = field(ini, prefix + "Keyboard", actions[i]);
        const int key = parse_key(text);
        const int maximum = keyboard_binding_editable(i) ? kWheelDown : UINT16_MAX;
        if (key >= int(keyboard_binding_editable(i)) && key <= maximum)
            keys[i] = static_cast<uint16_t>(key);
        if (i >= std::size(pad_buttons)) continue;
        const auto button = lower(field(ini, prefix + "Gamepad", actions[i]));
        for (unsigned physical = 0; physical < std::size(pad_buttons); ++physical) {
            if (lower(pad_buttons[physical]) != button) continue;
            pad = (pad & ~(uint64_t{15} << (i * 4))) | (uint64_t{physical} << (i * 4));
            break;
        }
    }
    set_owned_movement_keys(keys, profile.movement_preset);
    if (change_camera_preset(keys,profile.movement_preset,profile.camera_preset)) profile.keyboard = keys;
    if (valid_bindings(pad)) profile.bindings = pad;
}

// Each regional profile exposes only the text sets present in its verified archive.
int text_language(const Ini& ini) {
    const auto value = lower(field(ini, "Catherine", "TextLanguage"));
    // Both packs use ru. Discovery hides the community pack when Russian.pak is present.
    if(value=="ru" && asset_pak_peek_profile()!=3 && community::fresh_russian_available())return community::russian;
    const char* codes[]{"en", "fr", "de", "it", "es", "ja", "zh-tw", "ko", "ru"};
    for (int index=0; index<9; ++index)
        if (value == codes[index]) return index;
    for(int id=community::first; id<community::end; ++id)
        if(value==lower(community::codes[id-community::first])) {
            // Resolve a removed pack to the native default before configuring
            // the live language or a later Save Settings could reselect it.
            if(asset_pak_peek_profile()==3 || community::locate(id).empty())return -1;
            return id;
        }
    return -1; // No explicit preference: choose the installed package default.

}

FpsCounterStyle load_fps_style(const Ini& ini) {
    FpsCounterStyle style;
    const auto size=parse_integer<int>(field(ini,"FPSCounter","Size"));
    if(size&&*size>=8&&*size<=96)style.size=*size;
    auto color=field(ini,"FPSCounter","Color");
    if(color.starts_with("#"))color.erase(0,1);
    if(color.starts_with("0x"))color.erase(0,2);
    if(color.size()==6)if(auto rgb=parse_integer<uint32_t>(color,16))style.color=(*rgb<<8)|255;
    const auto font=field(ini,"FPSCounter","Font");
    if(!font.empty()&&font.size()<=96)style.font=font;
    return style;
}

HostSettings load_settings(const Ini& ini) {
    HostSettings settings;
    const auto counter=parse_integer<int>(field(ini,"FPSCounter","Position")).value_or(0);
    if(counter>=0&&counter<=4)settings.fps_counter=counter;
    const auto value = [&](const char* key) { return field(ini, "Catherine", key); };
    const auto number = [&](const char* key, int fallback) {
        return parse_integer<int>(value(key)).value_or(fallback);
    };
    const int fps = number("Fps", 60), height = number("WindowHeight", 0);
    const int aa = number("AntiAliasing", 0), movie = number("MovieInterpolation", 0);
    const int prompts = number("ButtonPrompts", 0);
    if (valid_fps(fps)) settings.fps = fps;
    if (valid_resolution(height)) settings.window_height = height;
    if (valid_anti_aliasing(aa)) settings.anti_aliasing = aa;
    settings.shadow_resolution=load_shadow_resolution(ini);
    const int filtering=number("AnisotropicFiltering",1), level=number("AnisotropicFilteringLevel",16);
    if(filtering>=0 && filtering<=2)settings.anisotropic_filtering=filtering;
    if(level>=1)settings.anisotropic_filtering_level=level;
    const int dof_scale=number("DepthOfFieldScale",0);
    if(dof_scale>=0 && dof_scale<=100)settings.depth_of_field_scale=dof_scale;
    settings.shadow_filtering=boolean(value("ShadowFiltering"),true);
    settings.distortion_filter=boolean(value("DistortionFilter"),true);
    settings.classic_font=boolean(value("ClassicFont"),false);
    settings.disable_cutscene_watermark=boolean(value("DisableCutsceneWatermark"),false);
    settings.music_volume=std::clamp(number("MusicVolume",100),0,100);
    settings.voice_volume=std::clamp(number("VoiceVolume",100),0,100);
    settings.fmv_subtitles=boolean(value("FMVSubtitles"),true);
    settings.cutscene_subtitles=boolean(value("CutsceneSubtitles"),true);
    settings.skip_startup_logos=boolean(value("SkipStartupLogos"),false);
    settings.supersampling=boolean(value("Supersampling"),false);
    if (valid_movie_interpolation(movie)) settings.movie_interpolation = movie;
    if (prompts >= 0 && prompts <= 4) settings.button_prompts = prompts;
    settings.fullscreen = boolean(value("Fullscreen"), true);
    settings.exclusive_fullscreen = boolean(value("ExclusiveFullscreen"), false);
    confessional::enabled.store(boolean(value("OnlinePolls"),true));
    settings.text_language = text_language(ini);
    const int aspect = number("AspectRatio", 0);
    if (aspect >= 0 && aspect <= 3) settings.aspect_ratio = aspect;
    settings.vsync = boolean(value("VSync"), false);
    settings.triple_buffering = boolean(value("TripleBuffering"), false);
    settings.alt_build_mode = boolean(value("AltBuildMode"), false);
    const int upscaling = number("InternalUpscaling", 1);
    if (upscaling >= 0 && upscaling <= 4) settings.internal_upscaling = upscaling;
    for (unsigned player = 0; player < 2; ++player) {
        load_profile(ini, settings, player, number("Version", 0));
        const auto device = value(player ? "P2Device" : "P1Device");
        if (!device.empty()) settings.input_devices[player] = device;
    }
    if (settings.input_devices[0] == "none") settings.input_devices[0] = "auto";
    if (settings.input_devices[1] == "auto" || settings.input_devices[0] == "auto" ||
        settings.input_devices[0] == settings.input_devices[1]) settings.input_devices[1] = "none";
    return settings;
}

// Menu descriptor IDs and guest offsets from f_7000034100/f_7000034720.
// Boolean values use the native first/second option and are documented below.
enum class NativeKind { Choice, Toggle, Brightness, Difficulty };
struct NativeOption { const char* key; unsigned offset; NativeKind kind; };
constexpr NativeOption native_options[] = {
    {"PuzzleType", 0x9b5c, NativeKind::Choice}, {"PuzzleDifficulty", 0x9b58, NativeKind::Difficulty},
    {"Subtitles", 0x300, NativeKind::Toggle}, {"Brightness", 0x2fb, NativeKind::Brightness},
    {"Vibration", 0x2f4, NativeKind::Toggle}, {"InvertCameraY", 0x2f5, NativeKind::Choice},
    {"InvertCameraX", 0x2f6, NativeKind::Choice}, {"BacksideCamera", 0x2f9, NativeKind::Toggle},
    {"Guidelines", 0x2fa, NativeKind::Toggle}, {"RetryAssist", 0x2ff, NativeKind::Toggle},
    {"PuzzleTutorial", 0x2fe, NativeKind::Toggle}, {"VoiceLanguage", 0x301, NativeKind::Choice}
};
constexpr int brightness_steps[] = {-100,-90,-80,-70,-60,-50,-40,-30,-20,-10,0,9,18,27,36,45,54,63,72,81,90};
using NativeValues = std::array<std::optional<int>, std::size(native_options)>;

bool valid_native(const NativeOption& option, int value) {
    if (option.kind == NativeKind::Brightness) return value >= 0 && value <= 100 && value % 5 == 0;
    return value >= 0 && value <= (option.kind == NativeKind::Difficulty ? 3 : 1);
}

int read_native(const unsigned char* game, const NativeOption& option) {
    const int raw = game[option.offset];
    switch (option.kind) {
    case NativeKind::Toggle: return raw == 0;
    case NativeKind::Difficulty: return 3 - raw;
    case NativeKind::Brightness: {
        const int brightness = static_cast<int8_t>(raw);
        const auto step = std::lower_bound(std::begin(brightness_steps), std::end(brightness_steps), brightness);
        return (std::min)(20, int(step - brightness_steps)) * 5;
    }
    default: return raw;
    }
}

void apply_native(unsigned char* game, const NativeOption& option, int value) {
    int raw = value;
    if (option.kind == NativeKind::Toggle) raw = !value;
    if (option.kind == NativeKind::Difficulty) raw = 3 - value;
    if (option.kind == NativeKind::Brightness) raw = brightness_steps[value / 5];
    // Native input tracks a second axis byte. A menu toggle flips both copies.
    if (option.offset == 0x2f5 || option.offset == 0x2f6)
        game[option.offset + 2] ^= game[option.offset] ^ static_cast<unsigned char>(raw);
    game[option.offset] = static_cast<unsigned char>(raw);
}

NativeValues load_native(const Ini& ini) {
    NativeValues values{};
    for (unsigned i = 0; i < values.size(); ++i) {
        const auto& option = native_options[i];
        const auto text = field(ini, "Game", option.key);
        const int value = option.kind == NativeKind::Toggle ? boolean(text, -1)
            : parse_integer<int>(text).value_or(-1);
        if (valid_native(option, value)) values[i] = value;
    }
    return values;
}

std::string app_version_value(std::string value) {
    if(value.empty()||value.size()>64||value.find_first_not_of(
       "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz._+-")!=std::string::npos)
        return CATHERINE_DEFAULT_APP_VERSION;
    return value;
}

std::string load_app_version() {
    // Bound the read before parsing. Never interpret file text as a format string.
    std::ifstream file(catherine_executable_root()/"version.txt",std::ios::binary);
    char buffer[129];file.read(buffer,sizeof buffer);
    if(file.bad()||file.gcount()==sizeof buffer)return CATHERINE_DEFAULT_APP_VERSION;
    std::string value(buffer,static_cast<size_t>(file.gcount()));
    if(value.compare(0,3,"\xef\xbb\xbf")==0)value.erase(0,3);
    const auto first=value.find_first_not_of(" \t\r\n");
    if(first==std::string::npos)return CATHERINE_DEFAULT_APP_VERSION;
    value=value.substr(first,value.find_last_not_of(" \t\r\n")-first+1);
    return app_version_value(std::move(value));
}

const Ini& initial_ini(const std::filesystem::path& path);

static bool copy_language_packs_enabled(const std::filesystem::path& path) {
    return boolean(field(initial_ini(path),"Catherine","CopyLanguagePacks"),true);
}

static void copy_language_packs() {
    namespace fs = std::filesystem;
    const auto exe = catherine_executable_root();
    if (exe.empty()) return;
    auto data = catherine_data_root();
    if (data == exe) data = exe / "recompdata";
    std::error_code ec;
    if (!fs::is_directory(data,ec)) return;
    auto copy_missing = [&](const std::string& name) {
        if (fs::exists(data/name,ec) || ec || fs::exists(data/"LanguagePacks"/name,ec) || ec) return;
        if (!fs::is_regular_file(exe/name,ec)) return;
        if (!fs::copy_file(exe/name,data/name,fs::copy_options::skip_existing,ec) && ec)
            std::fprintf(stderr,"Could not copy language pack %s (%d)\n",name.c_str(),ec.value());
    };
    for (auto code : community::codes) copy_missing(std::string(code)+".pak");
    copy_missing("Russian.pak");
}

bool write_settings(const std::filesystem::path& path, const HostSettings& value, bool devmenu, const NativeValues& native, bool black_bar_ultrawide) {
    if (path.empty()) return false;
    std::ostringstream out;
    out << "[Catherine]\nVersion=7\ndevmenu=" << (devmenu ? "true" : "false")
        << "\n; SkipStartupLogos: true skips startup logos and opening videos to the Press Any Button screen. Restart required."
        << "\nDisableCutsceneWatermark=" << (value.disable_cutscene_watermark?"true":"false")
        << "\nMusicVolume=" << value.music_volume << "\nVoiceVolume=" << value.voice_volume
        << "\nFMVSubtitles=" << (value.fmv_subtitles?"true":"false")
        << "\nCutsceneSubtitles=" << (value.cutscene_subtitles?"true":"false")
        << "\n; Copy missing language packs to an existing RecompLauncher data folder on startup."
        << "\nCopyLanguagePacks=" << (copy_language_packs_enabled(path)?"true":"false")
        << "\nSkipStartupLogos=" << (value.skip_startup_logos?"true":"false")
        << "\nFps=" << value.fps << "\nFullscreen=" << int(value.fullscreen)
        << "\n; Fullscreen=true uses borderless by default; enable ExclusiveFullscreen for driver-managed exclusive mode."
        << "\nExclusiveFullscreen=" << int(value.exclusive_fullscreen)
        << "\nVSync=" << (value.vsync ? "true" : "false")
        << "\nTripleBuffering=" << (value.triple_buffering ? "true" : "false")
        << "\nAltBuildMode=" << (value.alt_build_mode ? "true" : "false")
        << "\n; BlackBarUltrawide: false (default)=expand to the window; true=center a 16:9 picture."
        << "\n; Adds side bars on ultrawide displays. Ignored when AspectRatio is 1, 2 or 3. Restart required."
        << "\nBlackBarUltrawide=" << (black_bar_ultrawide ? "true" : "false")
        << "\n; AspectRatio: 0=Auto (default), 1=16:9, 2=21:9, 3=32:9. Restart required."
        << "\n; Values 1-3 override BlackBarUltrawide; fullscreen/maximized windows fit with black bars."
        << "\n; Windowed startup uses 75% of display width, with height from this ratio (Auto uses display)."
        << "\nAspectRatio=" << value.aspect_ratio
        << "\n; OnlinePolls sends the confessional question number, answer and language to the community poll service."
        << "\n; Set false for offline results only. Restart after editing."
        << "\nOnlinePolls=" << (confessional::enabled.load() ? "true" : "false")
        << "\n; TextLanguage: Western=en (default), fr, de, it, es; Asian=zh-TW (Traditional Chinese, default), ko (Korean)."
        << "\n; Japanese profiles keep Japanese text. Each profile uses only its own installed language resources."
        << "\n; Save Settings applies Western text languages. Added packs on Japanese/Asian installs require a restart. VoiceLanguage is separate."
        << "\n; Additional language packs in LanguagePacks/ use their filename as code, e.g. pt-BR. Restart after switching."
        << (value.text_language<0 ? std::string() : std::string("\nTextLanguage=")+(community::valid(value.text_language) ? community::codes[value.text_language-community::first] : value.text_language == 8 ? "ru" : value.text_language == 7 ? "ko" : value.text_language == 6 ? "zh-TW" : value.text_language == 5 ? "ja" : value.text_language == 1 ? "fr" : value.text_language == 2 ? "de" : value.text_language == 3 ? "it" : value.text_language == 4 ? "es" : "en"))
        << "\n; ShadowResolution: Auto (default), 2048 (original), 4096, 8192, or 16384."
        << "\n; Auto uses 4096 at 720p, 8192 at 1080p/1440p, and 16384 at 2160p and above."
        << "\n; Auto follows internal resolution changes. Changes apply through the graphics preview."
        << "\nShadowResolution=" << (value.shadow_resolution ? std::to_string(value.shadow_resolution) : "Auto")
        << "\n; InternalUpscaling: 0=Off (1280x720), 1=Auto (default)"
        << "\n; 2=1920x1080, 3=2560x1440, 4=3840x2160"
        << "\n; Auto picks the highest level that fits the current screen/window."
        << "\n; Explicit levels are capped to fit; 720p screens use 1280x720."
        << "\nInternalUpscaling=" << value.internal_upscaling
        << "\nWindowHeight=" << value.window_height << "\nAntiAliasing=" << value.anti_aliasing
        << "\n; AnisotropicFiltering: 0=Off, 1=Auto (default), 2=use AnisotropicFilteringLevel."
        << "\n; Auto uses the GPU maximum, including at 4K. Changes apply through the graphics preview."
        << "\nAnisotropicFiltering=" << value.anisotropic_filtering
        << "\n; AnisotropicFilteringLevel: manual level, 1 to the GPU maximum (usually 16)."
        << "\n; Only used in mode 2; values are capped to the GPU limit. 1 disables anisotropy."
        << "\nAnisotropicFilteringLevel=" << value.anisotropic_filtering_level
        << "\n; DepthOfFieldScale: Auto (default), or percent of internal width and height, 1 to 100."
        << "\n; Auto uses half resolution below 1440p (720p/1080p), full resolution at 1440p and above."
        << "\n; 100=full, 50=half, 25=quarter. Auto follows internal resolution changes; manual edits load at startup."
        << "\nDepthOfFieldScale=" << (value.depth_of_field_scale ? std::to_string(value.depth_of_field_scale) : "Auto")
        << "\n; ShadowFiltering: true (default) uses a wider 3x3 shadow comparison filter."
        << "\n; false uses the original shadow filter and costs less GPU time. Apply in Config to preview changes live."
        << "\nShadowFiltering=" << int(value.shadow_filtering)
        << "\n; DistortionFilter: 1=original nightmare edge distortion (default), 0=remove it."
        << "\n; Applies to nightmare puzzles and landings. Changes apply through the graphics preview."
        << "\nDistortionFilter=" << int(value.distortion_filter)
        << "\n; Supersampling: 0=Off (default), 1=double internal width and height, then downsample."
        << "\n; Four times as many pixels: 4K becomes 8K. Uses more GPU time and memory. Apply in Config to preview changes live."
        << "\nSupersampling=" << int(value.supersampling)
        << "\n; ClassicFont: use Chivo in supported languages; applies when settings are saved. Default=false."
        << "\nclassicfont=" << (value.classic_font?"true":"false")
        << "\nMovieInterpolation=" << value.movie_interpolation << "\nButtonPrompts=" << value.button_prompts;
    for (unsigned player = 0; player < 2; ++player) {
        const auto& profile = input_profile(value, player);
        const char* prefix = player ? "P2" : "";
        out << "\n" << prefix << "MovementPreset=" << profile.movement_preset
            << "\n" << prefix << "CameraPreset=" << profile.camera_preset
            << "\n" << prefix << "SwapSticks=" << int(profile.swap_sticks)
            << "\nP" << player + 1 << "Device=" << value.input_devices[player];
    }
    const auto style=load_fps_style(read_ini(path));
    char color[16];std::snprintf(color,sizeof color,"#%06X",style.color>>8);
    out << "\n\n[FPSCounter]\n; Position: 0 Off, 1 Top Left, 2 Top Right, 3 Bottom Left, 4 Bottom Right."
        << "\nPosition=" << value.fps_counter
        << "\n; Size is the digit height at 1080p (8-96); scales with the window height."
        << "\nSize=" << style.size << "\n; Color: #RRGGBB. Font: Fraps, or an installed font family. Restart for style edits."
        << "\nColor=" << color << "\nFont=" << style.font << "\n";
    out << "\n[Game]\n";
    for (unsigned i = 0; i < native.size(); ++i) {
        if (!native[i]) continue;
        const auto& option = native_options[i];
        out << option.key << '=';
        if (option.kind == NativeKind::Toggle) out << (*native[i] ? "true" : "false");
        else out << *native[i];
        out << '\n';
    }
    for (unsigned player = 0; player < 2; ++player) {
        const auto& profile = input_profile(value, player);
        out << "\n[Player" << player + 1 << ".Keyboard]\n";
        for (unsigned i = 0; i < profile.keyboard.size(); ++i)
            out << actions[i] << '=' << key_text(profile.keyboard[i]) << '\n';
        out << "\n[Player" << player + 1 << ".Gamepad]\n";
        for (unsigned i = 0; i < std::size(pad_buttons); ++i)
            out << actions[i] << '=' << pad_buttons[(profile.bindings >> (i * 4)) & 15] << '\n';
    }
    // The updater can record a skip before settings are initialized.
    auto skipped = field(read_ini(path), "Updater", "SkippedVersion");
    if (!skipped.empty()) out << "\n[Updater]\nSkippedVersion=" << skipped << '\n';
    const auto content = out.str();
#ifdef _WIN32
    const auto length = static_cast<DWORD>(content.size());
    const std::wstring temporary = path.native() + L"." + std::to_wstring(GetCurrentProcessId()) + L".tmp";
    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const bool complete = WriteFile(file, content.data(), DWORD(length), &written, nullptr) &&
                          written == DWORD(length) && FlushFileBuffers(file);
    CloseHandle(file);
    if (complete && MoveFileExW(temporary.c_str(), path.c_str(),
                                MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    DeleteFileW(temporary.c_str());
    return false;
#else
    std::string temporary = path.native() + ".XXXXXX";
    const int file = mkstemp(temporary.data());
    if (file < 0) return false;
    size_t written = 0;
    while (written < content.size()) {
        const ssize_t count = write(file, content.data() + written, content.size() - written);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) break;
        written += static_cast<size_t>(count);
    }
    const bool complete = written == content.size() && fsync(file) == 0;
    const bool closed = close(file) == 0;
    if (complete && closed && rename(temporary.c_str(), path.c_str()) == 0) return true;
    unlink(temporary.c_str());
    return false;
#endif
}

const Ini& initial_ini(const std::filesystem::path& path) {
    static const Ini ini = read_ini(path);
    return ini;
}

struct RuntimeSettings {
    const std::filesystem::path path = settings_path();
    std::mutex mutex;
    HostSettings values = load_settings(initial_ini(path));
    HostSettings active_graphics=values;
    std::atomic<bool> disable_cutscene_watermark{values.disable_cutscene_watermark};
    std::atomic<bool> fmv_subtitles{values.fmv_subtitles};
    std::atomic<bool> cutscene_subtitles{values.cutscene_subtitles};
    std::atomic<unsigned> audio_levels{unsigned(values.music_volume | (values.voice_volume<<8))};
    void publish_audio_levels() {
        audio_levels.store(values.music_volume | (values.voice_volume<<8),std::memory_order_relaxed);
    }
    void publish_cutscene_settings() {
        publish_audio_levels();
        disable_cutscene_watermark.store(values.disable_cutscene_watermark,std::memory_order_release);
        fmv_subtitles.store(values.fmv_subtitles,std::memory_order_release);
        cutscene_subtitles.store(values.cutscene_subtitles,std::memory_order_release);
    }
    std::atomic<bool> classic_font{values.classic_font};
    const FpsCounterStyle fps_style=load_fps_style(initial_ini(path));
    const bool skip_startup_logos=boolean(field(initial_ini(path),"Catherine","SkipStartupLogos"),false);
    std::atomic<int> fps_counter{values.fps_counter};
    std::atomic<uint64_t> graphics_version{1};
    std::atomic<unsigned> presentation{unsigned(values.vsync)|(unsigned(values.triple_buffering)<<1)};
    HostSettings config_original;
    int config_original_debug_rate = kAutoFps;
    bool config_editing = false;
    HostSettings bindings_draft;
    bool bindings_editing = false;
    unsigned binding_player = 0;
    DisplayMode display = query_display_mode(primary_display());
    std::atomic<unsigned> internal_height = internal_upscaling_height(values.internal_upscaling, display.width, display.height, values.fullscreen, values.window_height);
    std::atomic<uint64_t> bindings{values.bindings};
    std::atomic<int> anti_aliasing{values.anti_aliasing};
    std::atomic<int> anisotropic_filtering{values.anisotropic_filtering};
    std::atomic<int> anisotropic_filtering_level{values.anisotropic_filtering_level};
    std::atomic<int> depth_of_field_scale{values.depth_of_field_scale};
    std::atomic<bool> shadow_filtering{values.shadow_filtering};
    std::atomic<bool> distortion_filter{values.distortion_filter};
    std::atomic<bool> supersampling{values.supersampling};
    std::atomic<int> button_prompts{values.button_prompts};
    std::atomic<bool> swap_sticks{values.swap_sticks};
    std::array<std::atomic<uint16_t>,kKeyboardBindings> keyboard{};
    std::array<std::atomic<uint16_t>,kKeyboardBindings> player2_keyboard{};
    std::atomic<uint64_t> keyboard_version{1};
    std::atomic<uint64_t> player2_keyboard_version{1};
    RuntimeSettings(){
        if (copy_language_packs_enabled(path)) copy_language_packs();
        for(unsigned i=0;i<kKeyboardBindings;++i){keyboard[i].store(values.keyboard[i]);player2_keyboard[i].store(values.player2.keyboard[i]);}
        if((field(initial_ini(path),"Catherine","ShadowResolution").empty() ||
           field(initial_ini(path),"Catherine","ExclusiveFullscreen").empty() ||
           field(initial_ini(path),"Catherine","CopyLanguagePacks").empty() ||
           field(initial_ini(path),"Catherine","SkipStartupLogos").empty() ||
           field(initial_ini(path),"Catherine","BlackBarUltrawide").empty() ||
           field(initial_ini(path),"Catherine","AspectRatio").empty() ||
           field(initial_ini(path),"Catherine","AnisotropicFiltering").empty() ||
           field(initial_ini(path),"Catherine","AnisotropicFilteringLevel").empty() ||
           field(initial_ini(path),"Catherine","DepthOfFieldScale").empty() ||
           field(initial_ini(path),"Catherine","ShadowFiltering").empty() ||
           field(initial_ini(path),"Catherine","DistortionFilter").empty() ||
           field(initial_ini(path),"Catherine","Supersampling").empty() ||
           field(initial_ini(path),"Catherine","ClassicFont").empty() ||
           field(initial_ini(path),"FPSCounter","Position").empty() ||
           !initial_ini(path).anisotropic_hint || !initial_ini(path).anisotropic_level_hint ||
           !initial_ini(path).distortion_filter_hint || !initial_ini(path).dof_hint || !initial_ini(path).shadow_filter_hint || !initial_ini(path).supersampling_hint ||
           !initial_ini(path).black_bar_ultrawide_hint || !initial_ini(path).aspect_ratio_hint) &&
           !write_settings(path,values,devmenu,native,black_bar_ultrawide))
            std::fprintf(stderr,"Could not update catherine-settings.ini\n");
        publish_error_context();
    }
    void publish_keyboard(){
        for(unsigned i=0;i<kKeyboardBindings;++i){keyboard[i].store(values.keyboard[i],std::memory_order_relaxed);player2_keyboard[i].store(values.player2.keyboard[i],std::memory_order_relaxed);}
        keyboard_version.fetch_add(1,std::memory_order_release);player2_keyboard_version.fetch_add(1,std::memory_order_release);
    }
    int debug_rate = [] {
        if (std::getenv("NX_NO_FRAME_LIMIT")) return kUnlimitedFps;
        const char* rate = std::getenv("CATHERINE_REFRESH_RATE");
        return rate ? refresh::parse_rate(rate) : kAutoFps;
    }();
    std::atomic<int> effective{resolve_rate()};
    std::atomic<int> effective_movie{resolve_movie_rate()};

    const bool devmenu = boolean(field(initial_ini(path), "Catherine", "devmenu"), false);
    NativeValues native = load_native(initial_ini(path));
    // Read legacy progress once for migration into the native system flags.
    const unsigned legacy_intro_flags =
        (boolean(field(initial_ini(path), "Progress", "BabelIntroSeen"), false) ? 1u : 0u) |
        (boolean(field(initial_ini(path), "Progress", "ColosseumIntroSeen"), false) ? 2u : 0u) |
        (boolean(field(initial_ini(path), "Progress", "JokerIntroSeen"), false) ? 8u : 0u);
    // INI-only startup choice, kept outside the shared presentation settings ABI.
    std::atomic<int> shadow_resolution{values.shadow_resolution};
    const bool black_bar_ultrawide = boolean(field(initial_ini(path), "Catherine", "BlackBarUltrawide"), false);
    const int aspect_ratio = values.aspect_ratio;
    std::atomic<int> language{values.text_language};

    int resolve_rate() const {
        if (debug_rate != kAutoFps) return debug_rate;
        if (values.fps != kAutoFps) return values.fps;
        return display.hz > 240 ? kUnlimitedFps : (display.hz < 30 ? 30 : display.hz);
    }

    int resolve_movie_rate() const {
        if (active_graphics.movie_interpolation != -1) return active_graphics.movie_interpolation;
        const int gameplay = resolve_rate();
        const int match = gameplay == kUnlimitedFps ? display.hz : gameplay;
        return match <= 30 ? 0 : std::clamp(match, 30, 240);
    }

    void publish_graphics() {
        if(same_graphics_settings(active_graphics,values))return;
        copy_graphics_settings(active_graphics,values);
        anti_aliasing.store(values.anti_aliasing);anisotropic_filtering.store(values.anisotropic_filtering);
        anisotropic_filtering_level.store(values.anisotropic_filtering_level);
        depth_of_field_scale.store(values.depth_of_field_scale);shadow_resolution.store(values.shadow_resolution);
        fps_counter.store(values.fps_counter,std::memory_order_release);
        shadow_filtering.store(values.shadow_filtering);distortion_filter.store(values.distortion_filter);supersampling.store(values.supersampling);
        internal_height.store(internal_upscaling_height(values.internal_upscaling,display.width,display.height,values.fullscreen,values.window_height));
        presentation.store(unsigned(values.vsync)|(unsigned(values.triple_buffering)<<1),std::memory_order_release);
        graphics_version.fetch_add(1,std::memory_order_release);
    }

    void publish_error_context() const {
        using namespace error_context;
        const auto& g=active_graphics;
        Graphics snapshot{};
        snapshot[Fps]=values.fps;snapshot[Cap]=effective.load(std::memory_order_relaxed);
        snapshot[WindowMode]=display_mode(values);snapshot[WindowHeight]=values.window_height;
        snapshot[AntiAliasing]=g.anti_aliasing;snapshot[Movie]=g.movie_interpolation;
        snapshot[MovieCap]=effective_movie.load(std::memory_order_relaxed);
        snapshot[VSync]=g.vsync;snapshot[TripleBuffering]=g.triple_buffering;
        snapshot[InternalResolution]=g.internal_upscaling;snapshot[InternalHeight]=internal_height.load(std::memory_order_relaxed);
        snapshot[Anisotropic]=g.anisotropic_filtering;snapshot[AnisotropicLevel]=g.anisotropic_filtering_level;
        snapshot[Dof]=g.depth_of_field_scale;snapshot[Distortion]=g.distortion_filter;
        snapshot[ShadowFiltering]=g.shadow_filtering;snapshot[Supersampling]=g.supersampling;
        snapshot[ShadowResolution]=g.shadow_resolution;snapshot[Aspect]=aspect_ratio;
        snapshot[Language]=language.load(std::memory_order_relaxed);
        snapshot[GraphicsPending]=!same_graphics_settings(active_graphics,values);
        error_context::publish(snapshot);
    }
    void publish_rates() {
        effective.store(resolve_rate(), std::memory_order_release);
        effective_movie.store(resolve_movie_rate(), std::memory_order_release);
        publish_error_context();
    }
};

RuntimeSettings& runtime() {
    static RuntimeSettings state;
    return state;
}
bool supersampling_enabled() {return runtime().supersampling.load(std::memory_order_acquire);}
// Regional UI archives were not authored for switching to/from a Western
// translation while native dialogs own their cached font and sprite handles.
// Persist the choice now; activate that cross-region change on next launch.
int live_language_choice(int requested){
    const int profile=asset_pak_peek_profile();
    int active=runtime().language.load(std::memory_order_acquire);
    if(active<0)active=profile==1?5:profile==2?6:0;
    if(community::valid(requested) && !community::loaded(requested))return active;
    if(profile!=0 && requested!=active && (community::valid(requested)||community::valid(active)))return active;
    if(asset_pak_russian_available()&&(profile==1||profile==2)&&active!=requested&&(active==8||requested==8))return active;
    return requested;
}


}  // namespace

HostSettings host_settings() {
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    auto value=state.values;if(value.text_language<0)value.text_language=catherine_text_language_index();return value;
}

bool store_host_settings(const HostSettings& value, bool explicit_fps) {
    if (!valid_fps(value.fps) || !valid_resolution(value.window_height) ||
        !valid_anti_aliasing(value.anti_aliasing) || !valid_movie_interpolation(value.movie_interpolation) ||
        value.anisotropic_filtering<0 || value.anisotropic_filtering>2 || value.anisotropic_filtering_level<1 ||
        value.depth_of_field_scale<0 || value.depth_of_field_scale>100 || value.fps_counter<0 || value.fps_counter>4 ||
        (value.shadow_resolution!=0&&value.shadow_resolution!=2048&&value.shadow_resolution!=4096&&value.shadow_resolution!=8192&&value.shadow_resolution!=16384) ||
        !valid_input_settings(value)||value.button_prompts<0||value.button_prompts>4||value.internal_upscaling<0||value.internal_upscaling>4||value.text_language<0||value.text_language>=community::end) return false;
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    // Config choices preview except text language, which applies after Save Settings succeeds.
    if (!state.config_editing && !write_settings(state.path, value, state.devmenu, state.native, state.black_bar_ultrawide)) return false;
    if (explicit_fps || value.fps != state.values.fps) state.debug_rate = kAutoFps;
    const bool keyboard_changed=state.values.keyboard!=value.keyboard||state.values.player2.keyboard!=value.player2.keyboard;
    state.values = value;
    if(state.config_editing)state.publish_audio_levels();
    else {state.publish_cutscene_settings();state.language.store(live_language_choice(value.text_language),std::memory_order_release);state.classic_font.store(value.classic_font,std::memory_order_release);}
    if(keyboard_changed)state.publish_keyboard();
    state.bindings.store(value.bindings, std::memory_order_release);
    state.swap_sticks.store(value.swap_sticks, std::memory_order_release);
    if(!state.config_editing)state.publish_graphics();
    state.button_prompts.store(value.button_prompts,std::memory_order_release);
    state.publish_rates();
    return true;
}

HostSettings bindings_settings() {
    auto& state=runtime();std::lock_guard lock(state.mutex);
    return state.bindings_editing?state.bindings_draft:state.values;
}

void begin_bindings_settings(unsigned player) {
    auto& state=runtime();std::lock_guard lock(state.mutex);
    if(state.bindings_editing)return;
    state.binding_player=player?1:0;
    state.bindings_draft=state.values;state.bindings_editing=true;
}

bool store_bindings_draft(const HostSettings& value) {
    if(!valid_input_settings(value))return false;
    auto& state=runtime();std::lock_guard lock(state.mutex);
    if(!state.bindings_editing){state.bindings_draft=state.values;state.bindings_editing=true;}
    input_profile(state.bindings_draft,state.binding_player)=input_profile(value,state.binding_player);
    return true;
}

bool bindings_settings_dirty() {
    auto& state=runtime();std::lock_guard lock(state.mutex);
    return state.bindings_editing&&input_profile(state.bindings_draft,state.binding_player)!=input_profile(state.values,state.binding_player);
}

bool bindings_settings_active() {
    auto& state=runtime();std::lock_guard lock(state.mutex);return state.bindings_editing;
}

bool save_bindings_settings() {
    auto& state=runtime();std::lock_guard lock(state.mutex);
    if(!state.bindings_editing)return true;
    // Input Apply is an independent transaction: do not persist the main Config draft.
    auto persisted=state.config_editing?state.config_original:state.values;
    input_profile(persisted,state.binding_player)=input_profile(state.bindings_draft,state.binding_player);
    if(!write_settings(state.path, persisted, state.devmenu, state.native, state.black_bar_ultrawide))return false;
    const bool keyboard_changed=state.values.keyboard!=state.bindings_draft.keyboard||state.values.player2.keyboard!=state.bindings_draft.player2.keyboard;
    input_profile(state.values,state.binding_player)=input_profile(state.bindings_draft,state.binding_player);
    if(state.config_editing)input_profile(state.config_original,state.binding_player)=input_profile(state.bindings_draft,state.binding_player);
    if(keyboard_changed)state.publish_keyboard();
    state.bindings.store(state.values.bindings,std::memory_order_release);
    state.swap_sticks.store(state.values.swap_sticks,std::memory_order_release);
    state.bindings_draft=state.values;
    return true;
}

void discard_bindings_settings() {
    auto& state=runtime();std::lock_guard lock(state.mutex);
    state.bindings_draft=state.values;state.bindings_editing=false;
}

bool controller_swap_sticks(){return runtime().swap_sticks.load(std::memory_order_acquire);}

void begin_config_settings() {
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    if (state.config_editing) return;
    state.config_original = state.values;
    state.config_original_debug_rate = state.debug_rate;
    state.config_editing = true;
}

bool save_config_settings() {
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    if (!state.config_editing) return true;
    if(!same_graphics_settings(state.active_graphics,state.values))return false;
    if (!write_settings(state.path, state.values, state.devmenu, state.native, state.black_bar_ultrawide)) return false;
    state.language.store(live_language_choice(state.values.text_language),std::memory_order_release);
    state.publish_cutscene_settings();
    state.classic_font.store(state.values.classic_font,std::memory_order_release);
    state.config_original = state.values;
    state.config_original_debug_rate = state.debug_rate;
    return true;
}

bool end_config_settings() {
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    if (!state.config_editing) return false;
    state.config_editing = false;
    state.bindings_editing = false;
    const bool keyboard_changed=state.values.keyboard!=state.config_original.keyboard||state.values.player2.keyboard!=state.config_original.player2.keyboard;
    state.values = state.config_original;
    state.language.store(live_language_choice(state.values.text_language),std::memory_order_release);
    state.publish_cutscene_settings();
    state.classic_font.store(state.values.classic_font,std::memory_order_release);
    if(keyboard_changed)state.publish_keyboard();
    state.debug_rate = state.config_original_debug_rate;
    state.bindings.store(state.values.bindings, std::memory_order_release);
    state.swap_sticks.store(state.values.swap_sticks, std::memory_order_release);
    state.publish_graphics();
    state.button_prompts.store(state.values.button_prompts,std::memory_order_release);
    state.publish_rates();
    return true;
}

unsigned keyboard_binding(unsigned index,unsigned player){
    if(index>=kKeyboardBindings)return 0;
    auto& state=runtime();return (player?state.player2_keyboard[index]:state.keyboard[index]).load(std::memory_order_relaxed);
}
uint64_t keyboard_binding_version(unsigned player){
    auto& state=runtime();return (player?state.player2_keyboard_version:state.keyboard_version).load(std::memory_order_acquire);
}

const FpsCounterStyle& fps_counter_style(){return runtime().fps_style;}
int requested_fps_counter(){return runtime().fps_counter.load(std::memory_order_acquire);}
HostSettings active_graphics_settings(){auto& state=runtime();std::lock_guard lock(state.mutex);return state.active_graphics;}
bool graphics_settings_pending(){auto& state=runtime();std::lock_guard lock(state.mutex);return !same_graphics_settings(state.active_graphics,state.values);}
void apply_graphics_settings(){auto& state=runtime();std::lock_guard lock(state.mutex);state.publish_graphics();state.publish_rates();}
void restore_graphics_settings(const HostSettings& value){auto& state=runtime();std::lock_guard lock(state.mutex);copy_graphics_settings(state.values,value);state.publish_graphics();state.publish_rates();}
uint64_t graphics_settings_version(){return runtime().graphics_version.load(std::memory_order_acquire);}
unsigned requested_presentation_settings(){return runtime().presentation.load(std::memory_order_acquire);}

unsigned display_render_height(HostDisplay monitor, bool fullscreen, int window_height) {
    const auto display = query_display_mode(monitor);
    return scaled_render_height(internal_upscaling_height(active_graphics_settings().internal_upscaling, display.width, display.height, fullscreen, window_height));
}

int requested_anti_aliasing() {
    return anti_aliasing_samples(runtime().anti_aliasing.load(std::memory_order_acquire));
}
int requested_post_anti_aliasing() {
    const auto mode=runtime().anti_aliasing.load(std::memory_order_acquire);
    return mode==1?1:(mode==3 || mode==16)?2:0;
}
int requested_anisotropic_filtering() {return runtime().anisotropic_filtering.load(std::memory_order_acquire);}
int requested_anisotropic_filtering_level() {return runtime().anisotropic_filtering_level.load(std::memory_order_acquire);}
bool requested_shadow_filtering() {return runtime().shadow_filtering;}
bool requested_distortion_filter() {return runtime().distortion_filter;}
bool requested_supersampling() {return runtime().supersampling;}
int button_prompt_style(){return runtime().button_prompts.load(std::memory_order_acquire);}

void update_display_mode(HostDisplay monitor) {
    const DisplayMode display = query_display_mode(monitor);
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    state.display = display;
    state.publish_rates();
}

#ifndef _WIN32
void initialize_display_mode(HostDisplay monitor, bool fullscreen, int window_height) {
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    state.display = query_display_mode(monitor);
    state.internal_height = internal_upscaling_height(state.values.internal_upscaling, state.display.width, state.display.height, fullscreen, window_height);
    state.publish_rates();
}
#endif

int step_fps_limit(int effective, int direction) {
    if (direction > 0) {
        if (effective == kUnlimitedFps) return kUnlimitedFps;
        for (int limit : kFpsLimits)
            if (limit == kUnlimitedFps || limit > effective) return limit;
    } else if (direction < 0) {
        if (effective == kUnlimitedFps) return 240;
        for (int index = int(std::size(kFpsLimits)) - 2; index >= 0; --index)
            if (kFpsLimits[index] < effective) return kFpsLimits[index];
        return 30;
    }
    return effective;
}

uint64_t remap_pad_buttons(uint64_t buttons) {
    const uint64_t map = pad_binding_map();
    if (map == kIdentityBindings || !buttons) return buttons;
    uint64_t result = buttons & ~uint64_t{0xffff};
    for (unsigned logical = 0; logical < 16; ++logical) {
        const unsigned physical = unsigned(map >> (logical * 4)) & 15u;
        result |= ((buttons >> physical) & 1u) << logical;
    }
    return result;
}

uint64_t pad_binding_map() {
    return runtime().bindings.load(std::memory_order_acquire);
}

}  // namespace catherine

int catherine::community::selected() {
    const int id=catherine::runtime().language.load(std::memory_order_acquire);
    return valid(id)&&asset_pak_peek_profile()!=3?id:-1;
}
extern "C" int catherine_confessional_western_ready(unsigned question) {return catherine::community::confessional_ready(question);}
extern "C" int catherine_community_font(void){return catherine::community::font_data()!=nullptr;}
extern "C" int catherine_display_language_index(void) {
    const int overlay=catherine::community::selected();
    return overlay>=0 ? overlay : catherine_text_language_index();
}
static_assert(catherine::community::end-catherine::community::first==CATHERINE_LANGUAGE_OVERLAYS);

extern "C" int catherine_requested_refresh_rate(void) {
    return catherine::runtime().effective.load(std::memory_order_acquire);
}

extern "C" const char* catherine_app_version(void) {
    static const std::string value=catherine::load_app_version();
    return value.c_str();
}

extern "C" int catherine_disable_cutscene_watermark(void) {
    return catherine::runtime().disable_cutscene_watermark.load(std::memory_order_acquire);
}
extern "C" unsigned catherine_audio_levels(void) {
    return catherine::runtime().audio_levels.load(std::memory_order_relaxed);
}
extern "C" int catherine_fmv_subtitles(void) {
    return catherine::runtime().fmv_subtitles.load(std::memory_order_acquire);
}
extern "C" int catherine_cutscene_subtitles(void) {
    return catherine::runtime().cutscene_subtitles.load(std::memory_order_acquire);
}
extern "C" int catherine_skip_startup_logos(void) {
    return catherine::runtime().skip_startup_logos;
}

extern "C" int catherine_requested_movie_interpolation(void) {
    return catherine::runtime().effective_movie.load(std::memory_order_acquire);
}

extern "C" unsigned catherine_internal_render_height(void) {
    return catherine::scaled_render_height(catherine::runtime().internal_height);
}
extern "C" unsigned catherine_depth_of_field_scale(void) {
    return unsigned(catherine::runtime().depth_of_field_scale);
}

extern "C" int catherine_dev_enabled(void) {
    return catherine::runtime().devmenu;
}

extern "C" int catherine_shadow_resolution_setting(void) {
    return catherine::runtime().shadow_resolution;
}

extern "C" const char* catherine_pc_localize(const char* english) {
    if (!english) return "";
    const int language=catherine_text_language_index();
    if(const auto* text=catherine::community::localize(english))return text;
    if (language<1 || language>8) return english;
    // These regional Config atlases retain English category headings.
    if (language>=5 && !std::strcmp(english,"Adv. Graphics")) return english;
    for (const auto& row : catherine_pc_translations)
        if (!std::strcmp(english,row.english)) return row.translated[language-1];
    return english; // Device names, button letters and numeric values are literal.
}

extern "C" unsigned catherine_pc_text_utf16(uint16_t* output, unsigned capacity, const char* english) {
    if (!output || !capacity) return 0;
    const auto* source=reinterpret_cast<const unsigned char*>(catherine_pc_localize(english));
    unsigned used=0;
    while (*source && used+1<capacity) {
        uint32_t code=*source++;
        if (code>=0x80) {
            const unsigned extra=code>=0xf0&&code<=0xf4?3:code>=0xe0&&code<0xf0?2:code>=0xc2&&code<0xe0?1:0;
            const uint32_t minimum=extra==3?0x10000:extra==2?0x800:0x80;
            code=extra?code&((1u<<(6-extra))-1):0xfffd;
            bool valid=extra!=0;
            for (unsigned i=0;i<extra;++i) {
                if ((*source&0xc0)!=0x80) {valid=false;break;}
                code=(code<<6)|(*source++&63);
            }
            if (!valid || code<minimum || code>0x10ffff || (code>=0xd800&&code<=0xdfff)) code=0xfffd;
        }
        if (code>0xffff) {
            if (used+2>=capacity) break;
            code-=0x10000;output[used++]=uint16_t(0xd800+(code>>10));code=0xdc00+(code&1023);
        }
        output[used++]=uint16_t(code);
    }
    output[used]=0;
    return used;
}

extern "C" const uint16_t* catherine_pc_localize_utf16(const char* english) {
    static thread_local uint16_t text[256];
    catherine_pc_text_utf16(text,256,english);
    return text;
}

extern "C" int catherine_russian_assets(void){
    if(asset_pak_peek_profile()==0 && catherine::community::fresh_russian_available())return 0;
    return asset_pak_russian_available() || asset_pak_peek_contains("western/main.image");
}

extern "C" int catherine_text_language_index(void) {
    const int profile=asset_pak_peek_profile();
    const int selected=catherine::runtime().language.load(std::memory_order_acquire);
    if(catherine::community::valid(selected) && profile==0)return 0;
    if(selected==8 && asset_pak_russian_available())return 8;
    if (profile==1) return 5;
    if (profile==2) return selected==7 ? 7 : 6;
    // Both Western archive layouts use the same five built-in languages.
    if (selected>=0 && selected<5) return selected;
    return asset_pak_peek_contains("western/main.image") ? 8 : 0;
}

// Keep the replacement alive for all native faces and validate the bundled bytes.
extern "C" const void* catherine_classic_font_data(void) {
    const int language=catherine_text_language_index();
    if(language==8 && asset_pak_russian_available() && !catherine::runtime().classic_font.load(std::memory_order_acquire))return asset_pak_russian_font();
    if(const auto* face=catherine::community::font_data())return face;
    const auto lang=catherine::community::selected();
    if(!(catherine::community::valid(lang) && asset_pak_peek_profile()!=0) && lang!=catherine::community::turkish && lang!=catherine::community::russian && (!catherine::runtime().classic_font.load(std::memory_order_acquire) || (language>=5 && language!=8)))return nullptr;
    static const std::string bytes=[]{
        std::ifstream file(catherine_executable_root()/"CathAssets/Fonts/Chivo-Regular.ttf",std::ios::binary|std::ios::ate);
        if(!file || file.tellg()!=93756)return std::string{};
        std::string data(93756,'\0');file.seekg(0);
        if(!file.read(data.data(),data.size()))return std::string{};
        uint64_t hash=14695981039346656037ull;
        for(unsigned char byte:data)hash=(hash^byte)*1099511628211ull;
        return hash==17532900266875750400ull?data:std::string{};
    }();
    return bytes.empty()?nullptr:bytes.data();
}

extern "C" const char* catherine_text_language_code(void) {
    if (catherine_text_language_index()==5) return "ja";
    if (asset_pak_peek_profile()==2) return "en-US"; // Regional path adapter uses the canonical resource table.
    const int language = catherine::runtime().language.load(std::memory_order_acquire);
    return language == 1 ? "fr" : language == 2 ? "de" :
           language == 3 ? "it" : language == 4 ? "es" : "en-US";
}

extern "C" double catherine_forced_aspect_ratio(void) {
    const int mode=catherine::runtime().aspect_ratio;
    return mode==1 ? 16.0/9.0 : mode==2 ? 21.0/9.0 : mode==3 ? 32.0/9.0 : 0.0;
}
extern "C" int catherine_black_bar_ultrawide_enabled(void) {
    const auto& state=catherine::runtime();
    return !state.aspect_ratio && state.black_bar_ultrawide;
}


#include "C:/catherine/recomp/Source/platform/rumble.h"
extern "C" void catherine_load_native_config(unsigned char* game, int load_campaign_defaults) {
    using namespace catherine;
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    bool missing = false;
    for (unsigned i = 0; i < state.native.size(); ++i) {
        const auto& option = native_options[i];
        if (!state.native[i]) {
            const int inherited = read_native(game, option);
            if (!valid_native(option, inherited)) continue;
            state.native[i] = inherited;
            missing = true;
        }
        // The canonical executable uses 1 for Japanese, including Ideal Voice
        // availability and CatherineVoiceChange. Regional path aliases handle sound/.
        if(option.offset==0x301 && catherine_regional_audio_only() && *state.native[i]!=1) {
            state.native[i]=1;missing=true;
        }
        if (i >= 2 || load_campaign_defaults) apply_native(game, option, *state.native[i]);
    }
    rumble::enabled.store(game[0x2f4] == 0);
    if (missing && !write_settings(state.path, state.values, state.devmenu, state.native, state.black_bar_ultrawide))
        std::fprintf(stderr, "Could not initialize catherine-settings.ini\n");
}

extern "C" int catherine_save_native_config(const unsigned char* game, int campaign_options_editable) {
    using namespace catherine;
    auto& state = runtime();
    std::lock_guard lock(state.mutex);
    if(state.config_editing&&!same_graphics_settings(state.active_graphics,state.values))return 0;
    auto next = state.native;
    for (unsigned i = 0; i < next.size(); ++i) {
        if (i < 2 && !campaign_options_editable) continue;
        const int value = read_native(game, native_options[i]);
        if (valid_native(native_options[i], value)) next[i] = value;
    }
    if (!write_settings(state.path, state.values, state.devmenu, next, state.black_bar_ultrawide)) return 0;
    state.native = next;
    rumble::enabled.store(game[0x2f4] == 0);
    state.publish_cutscene_settings();
    state.classic_font.store(state.values.classic_font,std::memory_order_release);
    state.config_original = state.values;
    state.config_original_debug_rate = state.debug_rate;
    return 1;
}

// The authored common script already checks and sets 0x9f0/0x9f1/0x9f3.
// Preserve introductions recorded by older PC builds in those same native bits.
extern "C" unsigned catherine_legacy_intro_flags(void) {
    return catherine::runtime().legacy_intro_flags;
}

// Title menus accept a pointer for either keyboard assignment or P1 Auto.
extern "C" int catherine_title_mouse_enabled() {
    const auto settings = catherine::host_settings();
    return settings.input_devices[0] == "auto" ||
           settings.input_devices[0] == "keyboard" ||
           settings.input_devices[1] == "keyboard";
}

// Transient native menu ownership; never persisted to the user's settings.
static std::atomic<unsigned> catherine_menu_cursor_owners{0};
extern "C" void catherine_menu_cursor_set(unsigned owner, int visible) {
    if (visible) catherine_menu_cursor_owners.fetch_or(owner, std::memory_order_relaxed);
    else catherine_menu_cursor_owners.fetch_and(~owner, std::memory_order_relaxed);
}
extern "C" int catherine_menu_cursor_visible(void) {
    return catherine_menu_cursor_owners.load(std::memory_order_relaxed) != 0;
}

// Separate presentation ownership from cursor and input policy.
static std::atomic<unsigned> catherine_ui_canvas_owners{0};
extern "C" void catherine_ui_canvas_set(unsigned owner, int active) {
    if (active) catherine_ui_canvas_owners.fetch_or(owner,std::memory_order_relaxed);
    else catherine_ui_canvas_owners.fetch_and(~owner,std::memory_order_relaxed);
}
static std::atomic<unsigned> catherine_menu_navigation_owners{0};
extern "C" void catherine_menu_navigation_set(unsigned owner, int active) {
    if(active)catherine_menu_navigation_owners.fetch_or(owner,std::memory_order_relaxed);
    else catherine_menu_navigation_owners.fetch_and(~owner,std::memory_order_relaxed);
}
extern "C" int catherine_menu_navigation_active(void) {
    const unsigned owners=catherine_ui_canvas_owners.load(std::memory_order_relaxed);
    const unsigned cursors=catherine_menu_cursor_owners.load(std::memory_order_relaxed);
    // Pause navigation follows its native live menu, independently of the HUD
    // and its cursor close animation. Other pointer menus and save panels are live.
    return catherine_menu_navigation_owners.load(std::memory_order_relaxed) ||
           (owners&(2u|4u)) || (cursors&~1u);
}
extern "C" int catherine_ui_canvas_centered(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&~256u) != 0 ||
           catherine_menu_cursor_visible();
}
extern "C" int catherine_ui_canvas_arcade(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&512u)!=0;
}
extern "C" int catherine_ui_canvas_piano(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&1024u)!=0;
}
extern "C" int catherine_ui_canvas_authored_menu(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&1u)!=0;
}
extern "C" int catherine_ui_canvas_preserve_hud(void) {
    // Field overlays and pre-play fades have persistent gameplay HUD groups.
    const unsigned owners=catherine_ui_canvas_owners.load(std::memory_order_relaxed);
    const unsigned cursors=catherine_menu_cursor_owners.load(std::memory_order_relaxed);
    return (owners&(16u|64u))!=0 || ((owners&256u)!=0 && !(cursors&~1u));
}
extern "C" int catherine_ui_canvas_puzzle_hud(void) {
    // Native pause close keeps cursor bit1 active while its HUD becomes visible.
    // Config and other full menus use different bits and share the font atlas;
    // their controls must remain on the authored menu canvas rather than HUD edges.
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&256u)!=0 &&
           !(catherine_menu_cursor_owners.load(std::memory_order_relaxed)&~1u);
}
extern "C" int catherine_ui_canvas_stage_world_hud(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&64u)!=0;
}
extern "C" int catherine_ui_canvas_bar_hud(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&128u)!=0;
}
extern "C" int catherine_ui_canvas_field_hud(void) {
    return (catherine_ui_canvas_owners.load(std::memory_order_relaxed)&~(128u|8u))==16u &&
           !catherine_menu_cursor_visible();
}

extern "C" int catherine_alt_build_mode(void) {
    auto& state=catherine::runtime();std::lock_guard lock(state.mutex);return state.values.alt_build_mode;
}

extern "C" int catherine_text_language_count(void){
    const int profile=asset_pak_peek_profile();
    return (profile==1?1:profile==2?2:5)+(catherine_russian_assets()?1:0)
        +(profile!=3?int(catherine::community::installed().size()):0);
}
extern "C" int catherine_text_language_at(int index){
    const int profile=asset_pak_peek_profile(),base=profile==1?5:profile==2?6:0,count=profile==1?1:profile==2?2:5;
    if(index<count)return base+(std::max)(0,index);
    index-=count;
    if(catherine_russian_assets() && index--==0)return 8;
    if(profile!=3 && unsigned(index)<catherine::community::installed().size())return catherine::community::installed()[index];
    return base;
}

extern "C" unsigned catherine_font_face_variant(void){
    // Shaped packs reuse the same private glyph codes for different scripts.
    if(catherine::community::font_data())return unsigned(catherine::community::selected());
    if(catherine_text_language_index()==8 && asset_pak_russian_available() && !catherine::runtime().classic_font.load(std::memory_order_acquire))return 2;
    return catherine_classic_font_data()?1:0;
}

extern "C" int catherine_regional_audio_only(void){int profile=asset_pak_peek_profile();return profile==1||profile==2;}

extern "C" int catherine_russian_language_restart(void){
    const int profile=asset_pak_peek_profile();
    return (profile==1||profile==2)&&(asset_pak_russian_available() || !catherine::community::installed().empty());
}

#include "include/confessional_voice.h"
extern "C" int catherine_mute_question_voice(uint64_t command) {
    const bool muted=catherine::confessional_voice::muted;
    if(muted)catherine::community::trace("question-voice-muted",command,true);
    return muted;
}
extern "C" int catherine_question_voice_scope(uint64_t message) {
    return catherine::confessional_voice::begin(message,catherine::community::active()!=nullptr);
}
extern "C" void catherine_question_voice_restore(int previous) {
    catherine::confessional_voice::restore(previous);
}
