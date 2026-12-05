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
int main() {
    const char* original = "sound_JP/catherineFB.acf";
    for (language = 0; language != 8; ++language) {
        const char* expected = language >= 5 ? "sound/catherineFB.acf" : original;
        assert(!strcmp(catherine_regional_asset_path(original), expected));
        assert(!strcmp(catherine_regional_asset_path("sound/catherineFB.acf"),
                       language >= 5 ? "sound/catherineFB.acf" : original));
        assert(!strcmp(catherine_regional_asset_path("sound/voice.acb"), "sound/voice.acb"));
    }
    puts("All eight language routes passed; existing voice-bank paths are preserved.");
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
