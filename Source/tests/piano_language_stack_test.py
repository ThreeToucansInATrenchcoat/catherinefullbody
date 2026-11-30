"""Run the native piano help renderer while a locale font uses the guest stack."""
from pathlib import Path
import json
import subprocess

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "Source/imports/timing-audit/frame-advance-audit-2026-11-20/icon-babel-mouse-1795344580423916400/main19-icon-babel-mouse.c"
OUT = ROOT / "Build/language-title/stack-test"


def main():
    source = SOURCE.read_text(encoding="utf-8")
    start = source.index("void f_7000294260(Cpu *c) {")
    native = source[start:source.index("\nvoid ", start + 1)]
    code = r'''
#include "cpu.h"
#include "simd.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#undef FN_ENTER
#define FN_ENTER(x) ((void)0)
static unsigned char stackmem[4096], menu[1024], node[32], font[0x6000];
static unsigned char globals[4096], constants[4096], app[512], fonts[512], resource[64];
static float metrics[32];
static uint64_t expected_sp;
static unsigned rebuilding, calls;
static uintptr_t address(uint64_t a) {
    if(a>=0x7000cc9000ull && a<0x7000cca000ull)return (uintptr_t)globals+(a-0x7000cc9000ull);
    if(a>=0x700079f000ull && a<0x70007a0000ull)return (uintptr_t)constants+(a-0x700079f000ull);
    return (uintptr_t)a;
}
#undef LD64
#undef LD32
#undef LD8
#define LD64(a) (*(uint64_t*)address(a))
#define LD32(a) (*(uint32_t*)address(a))
#define LD8(a) (*(uint8_t*)address(a))
uint64_t catherine_localized_font(Cpu *c,uint64_t object) {
    assert(object==(uintptr_t)font);
    if(c->sp!=expected_sp){fputs("Font rebuild entered above the active piano frame\n",stderr);exit(2);}
    ++calls;
    // A real builder saves registers and locals below its incoming stack cursor.
    if(rebuilding)memset((void*)(uintptr_t)(c->sp-512),0xa5,512);
    return object;
}
void f_700009c1a0(Cpu *c){c->x[0]=(uintptr_t)app;}
void f_700007b8c0(Cpu *c){abort();}
void rt_udf(Cpu *c,uint64_t pc){abort();}
'''
    code += native
    code += r'''
int main(void) {
    ST32((uintptr_t)menu+0x240,0x3f800000);
    ST64((uintptr_t)menu+0x88,(uintptr_t)node);ST64((uintptr_t)node+0x10,(uintptr_t)font);
    ST64((uintptr_t)globals+0x378,(uintptr_t)metrics);
    ST64((uintptr_t)app+0x40,(uintptr_t)fonts);ST64((uintptr_t)fonts+0x98,(uintptr_t)resource);
    for(rebuilding=0;rebuilding<=1;++rebuilding) {
        Cpu c={0};c.sp=(uintptr_t)stackmem+sizeof stackmem;c.x[0]=(uintptr_t)menu;
        for(unsigned i=19;i<=30;++i)c.x[i]=0x12340000+i;
        for(unsigned i=8;i<=15;++i)c.v[i]=0x56780000+i;
        Cpu before=c;expected_sp=c.sp-0xf0;
        f_7000294260(&c);assert(c.sp==before.sp);
        for(unsigned i=19;i<=30;++i)assert(c.x[i]==before.x[i]);
        for(unsigned i=8;i<=15;++i)assert(c.v[i]==before.v[i]);
    }
    assert(calls==2);puts("PASS: cached and rebuilt piano fonts preserve the caller stack and saved registers");
}
'''
    OUT.mkdir(parents=True, exist_ok=True)
    compiler = json.loads((ROOT / "Source/build-manifest.json").read_text(encoding="utf-8"))["compiler"]
    fixture = OUT / "piano_stack.c"
    fixture.write_text(code, encoding="utf-8")
    exe = OUT / "piano_stack.exe"
    subprocess.run([compiler, "-O2", "-I" + str(ROOT / "Source/imports/reference/runtime"),
                    str(fixture), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)


if __name__ == "__main__":
    main()
