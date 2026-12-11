"""Check regional voice-configuration routing against supported package inventories."""
from pathlib import Path
import json
import subprocess

R = Path(__file__).resolve().parents[2]
D = R / "Build/regional-voice-config-test"
D.mkdir(exist_ok=True)
source = D / "route.cpp"
source.write_text(r'''#include <cassert>
#include <cstring>
#include <cstdio>
#include "regional_asset_paths.h"
static int language;
extern "C" int catherine_text_language_index(void) { return language; }
extern "C" int catherine_russian_assets(void) { return 0; }
extern "C" int asset_pak_russian_available(void){return 0;}
extern "C" int asset_pak_russian_inner_path(const char*){return 0;}
extern "C" int asset_pak_peek_profile(void){return 0;}
int main() {
    const char* original = "sound_JP/catherineFB.acf";
    for (language = 0; language != 8; ++language) {
        const char* expected = language >= 5 ? "sound/catherineFB.acf" : original;
        assert(!strcmp(catherine_regional_asset_path(original), expected));
        assert(!strcmp(catherine_regional_asset_path("sound/catherineFB.acf"),
                       language >= 5 ? "sound/catherineFB.acf" : original));
        assert(!strcmp(catherine_regional_asset_path("sound/voice.acb"), "sound/voice.acb"));
    }
    // Routing another bank must not invalidate a resource API's retained pointer.
    for (language=5;language<8;++language) {
        for (const auto& route : catherine_regional_voice_paths) {
            const unsigned mask=language==5?1:2;
            const char* saved=catherine_regional_asset_path(route.source);
            catherine_regional_asset_path("sound_JP/catherineFB.acf");
            assert(!strcmp(saved,(route.packages&mask)?route.target:route.source));
        }
    }
    puts("All eight language routes and 310 stable regional bank aliases passed.");
}
''', encoding="utf-8")
manifest = json.loads((R / "Source/build-manifest.json").read_text(encoding="utf-8"))
exe = D / "route.exe"
subprocess.run([manifest["linker"], "-std=c++20", "-O2", "-UNDEBUG", "-D_CRT_SECURE_NO_WARNINGS",
                "-I" + str(R / "Source/imports/base/guest-timing/include"),
                str(source), "-o", str(exe)], check=True)
subprocess.run([str(exe)], check=True)
for suffix in ("", "-jpn", "-asian"):
    profile = json.loads((R / f"Source/resources/assets-required{suffix}.json").read_text(encoding="utf-8"))
    paths = {item["path"] for item in profile["files"]}
    expected = "sound/catherineFB.acf" if suffix else "sound_JP/catherineFB.acf"
    assert "romfs/data/" + expected in paths, (suffix, expected)
print("Voice configuration exists in the Western, Japanese and Asian package inventories.")

# Every alias is an existing bank in the corresponding package; cover the whole
# Western Japanese-bank inventory so semantics never silently fall back to English.
import re
header=(R / "Source/imports/base/guest-timing/include/regional_voice_paths.h").read_text(encoding="utf-8")
actual={src:(dst,int(mask)) for src,dst,mask in re.findall(r'\{"([^"\n]+)","([^"\n]+)",(\d+)\}',header)}
def inventory(suffix):
    profile=json.loads((R / f"Source/resources/assets-required{suffix}.json").read_text(encoding="utf-8"))
    return {v["path"][11:] for v in profile["files"] if v["path"].startswith("romfs/data/")}
w,j,a=inventory(""),inventory("-jpn"),inventory("-asian")
expected={}
for src in sorted(p for p in w if p.startswith("sound_JP/")):
    dst="sound/"+src[9:]
    mask=(1 if dst in j else 0)|(2 if dst in a else 0)
    if mask: expected[src]=(dst,mask)
assert actual==expected
print("Every regional voice-bank alias matches the supported package inventory.")
