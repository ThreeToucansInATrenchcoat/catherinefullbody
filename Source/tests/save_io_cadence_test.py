"""Run the shipped save-job entry gates against the real authored/render clock."""
from pathlib import Path
import json
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
AUDIT = ROOT / "Source/imports/timing-audit"
FRAME = AUDIT / "frame-advance-audit-2026-11-20"
UNITS = [
    (FRAME / "event-movie-fade-boundary-1795293775599735300/candidate/main1-gesture-stage-skip.c", "f_700003f820"),
    (FRAME / "mf14-guest-root-units-1795326299055484900/main2-dialogstandard/candidate/main2-dialogstandard.c", "f_7000073c60"),
]
entries = []
for path, name in UNITS:
    source = path.read_text()
    start = source.index(f"void {name}(Cpu *c) {{")
    # Replace the emulated job body with a counter, preserving the actual entry
    # code and its pending return. The real clock decides when each body runs.
    end = source.index("    Flags F = {0};", start)
    entries.append(source[start:end] + "    ++advances;\n}\n")

code = r'''
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef struct {uint64_t x[32],sp;} Cpu;
static unsigned high,legacy,advances;
int catherine_high_refresh_active(void){return high;}
/* Keep this authored-clock comparison independent of native scope discovery. */
int catherine_native_walk_sample(void){return 0;}
#define LD8(address) (assert((address)==0x7000d06360ull),legacy)
#define FN_ENTER(address) ((void)0)
#include "timing-ticks.c"
ENTRIES
static void check(void (*job)(Cpu*),unsigned fps){
    Cpu c;memset(&c,0x5a,sizeof c);
    high=0;catherine_timing_publish(0);high=fps>30;legacy=0;advances=0;
    float delta=1.f/fps;uint32_t bits;memcpy(&bits,&delta,4);
    for(unsigned frame=0;frame<fps;++frame){
        catherine_timing_publish(bits);Cpu before=c;unsigned prior=advances;
        job(&c);
        if(advances==prior){
            assert(c.x[0]==0);before.x[0]=0;assert(!memcmp(&before,&c,sizeof c));
        }
    }
    assert(advances==30);
    // The existing native/legacy 30 FPS mode must not be throttled again.
    legacy=1;high=1;advances=0;
    for(unsigned i=0;i<60;++i)job(&c);
    assert(advances==60);
}
int main(void){
    unsigned rates[]={30,60,120,240,1000,2500};
    for(unsigned i=0;i<sizeof rates/sizeof rates[0];++i){
        check(f_700003f820,rates[i]);check(f_7000073c60,rates[i]);
    }
    puts("Save jobs: 30 authored updates at 30/60/120/240/1000/2500 FPS; pending returns and legacy mode passed");
}
'''.replace("ENTRIES", "\n".join(entries))

with tempfile.TemporaryDirectory(prefix="catherine-save-cadence-") as directory:
    folder = Path(directory)
    source, exe = folder / "check.c", folder / "check.exe"
    source.write_text(code)
    compiler = json.loads((ROOT / "Source/build-manifest.json").read_text())["compiler"]
    clock = AUDIT / "boss-cadence-evidence/practical-rocket-camera-interpolation-release"
    subprocess.run([compiler, "-O2", "-I" + str(clock), str(source), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True, timeout=10)
