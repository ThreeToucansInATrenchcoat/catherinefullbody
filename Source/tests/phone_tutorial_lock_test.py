"""Run pointer regressions with the native tutorial card-dimming routine."""
from pathlib import Path
import json,subprocess
r=Path(__file__).resolve().parents[2];m=json.loads((r/'Source/build-manifest.json').read_text())
p=r/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/phone-state5-unit-1795295619356223200/candidate/main0-phone-recurrence.c'
s=p.read_text();a=s.index('void f_700000efd0(Cpu *c) {');b=s.index('\nvoid f_',a+1);native=s[a:b]
a=s.index('void f_7000027470(Cpu *c) {');b=s.index('\nvoid f_',a+1);native+='\n'+s[a:b]
s=(r/'Source/tests/phone_mouse_test.c').read_text().replace('typedef struct { uint64_t x[32],v[32]; } Cpu;', '')
s='#include "cpu.h"\n#undef LD8\n#undef LD32\n#undef LD64\n#undef ST8\n#undef ST16\n#undef ST32\n#undef ST64\n#define NATIVE_TUTORIAL_LOCK_TEST 1\n'+s
s=s.replace('int main(void){',native+'\nint main(void){')
s=s.replace('#define ST32(a,v)', '#define ST16(a,v) (*(uint16_t*)AT(a)=(v))\n#define ST32(a,v)')
d=r/'Build/phone-tutorial-lock-test';d.mkdir(parents=True,exist_ok=True);out=d/'native.c';out.write_text(s)
exe=out.with_suffix('.exe')
subprocess.run([m['compiler'],'-std=c11','-O1','-UNDEBUG','-ISource/imports/base/dev-start/runtime-nofn','-ISource/imports/base/guest-timing/include',str(out),'-o',str(exe)],cwd=r,check=True)
subprocess.run([str(exe)],check=True)
print('Native tutorial guards: hover alone cannot redirect automatic confirmation under either global lock; local locks, clicks, Choose, scrolling and release remain correct.')
