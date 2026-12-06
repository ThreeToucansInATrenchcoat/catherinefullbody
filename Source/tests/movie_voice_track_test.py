"""Exercise the actual native movie track-selection branch for every voice."""
from pathlib import Path
import json
import subprocess

root = Path(__file__).resolve().parents[2]
manifest = json.loads((root / 'Source/build-manifest.json').read_text(encoding='utf-8'))
source = Path(next(u['source'] for u in manifest['units'] if u['id'] == 9)).read_text(encoding='utf-8')
start = source.index('L_70000f9d50:;')
branch = source[start:source.index('\nvoid f_70000f9da0', start)]
branch = branch[:branch.index('    goto L_70000f9ce4;')]
code = r'''
#include "cpu.h"
#include "movie_voice_track.h"
#include <assert.h>
#include <stdio.h>
static unsigned char game[0x400];
static unsigned selected;
static void f_700009bed0(Cpu *c) { c->x[0]=(uintptr_t)game; }
static void f_700033aef0(Cpu *c) {
    assert(c->x[0]==0x12345678); selected=(unsigned)c->x[1];
}
static void select_track(Cpu *c) {
    uint64_t x0=0,x8=0,x9=0,x19=c->x[19],x30=0,sp_=c->sp;
''' + branch + r'''
}
int main(void) {
    unsigned char player[0x800]={0}, stack[256]={0};
    ST64((uintptr_t)player+8,0x12345678);
    unsigned cases=0;
    for (unsigned japanese=0;japanese<2;++japanese)
    for (unsigned count=0;count<=15;++count)
    for (unsigned voice=0;voice<14;++voice) {
        game[0x301]=japanese;
        ST32((uintptr_t)player+0x6fc,voice);
        ST32((uintptr_t)stack+0x4c,count);
        Cpu c={0};c.x[19]=(uintptr_t)player;c.sp=(uintptr_t)stack;
        select_track(&c);
        const unsigned authored=count==14?voice:count<3?1:voice+1;
        const unsigned expected=!japanese || authored>=count?0:authored;
        assert(selected==expected);
        if(count)assert(selected<count);
        assert(LD32((uintptr_t)player+0x6fc)==voice);
        ++cases;
    }
    assert(catherine_movie_voice_track(1,14,14)==0);
    assert(catherine_movie_voice_track(1,~0u,15)==1);
    printf("PASS %u native movie selections: all 14 voices, Japanese-only and Western tracks, English and short movies; preference unchanged\n",cases);
}
'''
out = root / 'Build/ideal-voice/native-movie-track.c'
out.parent.mkdir(parents=True, exist_ok=True)
out.write_text(code, encoding='utf-8')
exe = out.with_suffix('.exe')
subprocess.run([manifest['compiler'], '-std=c11', '-O1', '-UNDEBUG',
                '-I'+str(root/'Source/imports/base/dev-start/runtime-nofn'),
                '-I'+str(root/'Source/imports/base/guest-timing/include'),
                str(out), '-o', str(exe)], check=True)
subprocess.run([str(exe)], check=True)
