"""Check the compiled lounge clone teardown against absent and repeated-disable states."""
from pathlib import Path
import json
import subprocess
from build_workspace import configure_workspace

ROOT = Path(__file__).resolve().parents[2]
manifest = configure_workspace(ROOT, json.loads((ROOT / 'Source/build-manifest.json').read_text()))
unit = next(row for row in manifest['units'] if row['id'] == 8)
source = Path(unit['source'])
for i, arg in enumerate(unit['command']):
    if arg == '-ivfsoverlay':
        overlay = json.loads(Path(unit['command'][i + 1]).read_text())
        for row in overlay['roots']:
            if row.get('name', '').lower() == source.as_posix().lower():
                source = Path(row['external-contents'])
text = source.read_text()
start = text.index('void f_70000bb340(Cpu *c) {')
end = text.index('\nvoid f_', start + 1)
function = text[start:end]
assert 'catherine_lounge_clone_inactive(c)' in function, (
    f'Selected lounge teardown lacks the inactive-model guard: {source}')
print(f'Checking selected lounge teardown: {source}', flush=True)
out = ROOT / 'Build/bathroom-crash/cleanup-check'
out.mkdir(parents=True, exist_ok=True)
preamble = r'''#include "lounge_clone_cleanup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
volatile int g_fnprof;
static unsigned dispatches, releases, reports;
static uint64_t expected_resource;
void fnprof_hit(uint64_t a,uint64_t b,uint64_t d){abort();}
void rt_udf(Cpu *c,uint64_t pc){abort();}
void rt_dispatch(Cpu *c){
    assert(c->pc==0x12345678);
    assert(c->x[0]==expected_resource);
    ++dispatches;
}
void f_7000086110(Cpu *c){assert(c->x[0]==expected_resource);++releases;}
void catherine_error_report(const char *category,const char *routine,const char *format,...){
    assert(!strcmp(routine,"LG_VIN_DISABLE_CLONE_MODEL"));
    assert(strstr(format,"no active model"));
    ++reports;
}
'''
tests = r'''
int main(void){
    unsigned char owner[0x800]={0}, resource[32]={0}, vtable[64]={0}, stack[256]={0};
    Cpu cpu={0};
    cpu.x[0]=(uintptr_t)owner;cpu.x[19]=0x1919;cpu.x[29]=0x2929;cpu.x[30]=0x3030;
    cpu.sp=(uintptr_t)(stack+sizeof stack);
    Cpu before=cpu;
    // The reporter's state: disable without an active duplicate. Do not touch
    // the guest stack or CPU registers, or call the absent model's destructor.
    f_70000bb340(&cpu);
    assert(!memcmp(&before,&cpu,sizeof cpu));
    assert(dispatches==0 && releases==0 && reports==1);
    f_70000bb340(&cpu);
    assert(!memcmp(&before,&cpu,sizeof cpu));
    assert(dispatches==0 && releases==0 && reports==1);
    // A valid enabled model still runs the original release sequence once.
    expected_resource=(uintptr_t)resource;
    ST64((uintptr_t)owner+0x6c0,(uintptr_t)owner+0x6d0);
    ST64((uintptr_t)owner+0x6e0,expected_resource);
    ST64(expected_resource,(uintptr_t)vtable);
    ST64((uintptr_t)vtable+0x30,0x12345678);
    cpu=before;
    f_70000bb340(&cpu);
    assert(dispatches==1 && releases==1 && reports==1);
    assert(LD64((uintptr_t)owner+0x6c0)==0);
    assert(cpu.sp==before.sp && cpu.x[19]==before.x[19]);
    assert(cpu.x[29]==before.x[29] && cpu.x[30]==before.x[30]);
    // Repeating that completed disable cannot double-release the resource.
    cpu=before;
    f_70000bb340(&cpu);
    assert(!memcmp(&before,&cpu,sizeof cpu));
    assert(dispatches==1 && releases==1 && reports==1);
    puts("PASS: absent model, repeat disable, valid release, preserved CPU/stack, and one diagnostic");
}
'''
fixture = out / 'cleanup_check.c'
fixture.write_text(preamble + function + tests)
exe = out / 'cleanup_check.exe'
subprocess.run([manifest['compiler'], '-std=c11', '-O2', '-fms-runtime-lib=static',
                '-I' + str(ROOT / 'Source/imports/reference/runtime'),
                '-I' + str(ROOT / 'Source/imports/base/guest-timing/include'),
                str(fixture), '-o', str(exe)], cwd=ROOT, check=True)
subprocess.run([str(exe)], cwd=ROOT, check=True)
