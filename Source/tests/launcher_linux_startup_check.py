"""Run native Linux startup against an embedded dummy setup tool, not the game."""
import os
import shutil
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
out = (ROOT / 'Build/launcher-linux-startup-test').resolve()
out.mkdir(exist_ok=True)
payload = out / 'setup.sh'
payload.write_text('#!/bin/sh\nprintf "ARG:%s\\n" "$@"\nprintf "progress 1 Fixture ready\\n"\nexit "${SETUP_RESULT:-0}"\n')
assembly = out / 'payload.s'
assembly.write_text(f'''.section .rodata
.globl catherine_asset_setup_start, catherine_asset_setup_end
catherine_asset_setup_start:
.incbin "{payload}"
catherine_asset_setup_end:
.globl catherine_game_icon_start, catherine_game_icon_end
catherine_game_icon_start:
.byte 0
catherine_game_icon_end:
.globl catherine_setup_logo_start, catherine_setup_logo_end
catherine_setup_logo_start:
.byte 0
catherine_setup_logo_end:
 .globl catherine_setup_paper_start, catherine_setup_paper_end, catherine_setup_brush_start, catherine_setup_brush_end
catherine_setup_paper_start:
catherine_setup_paper_end:
catherine_setup_brush_start:
catherine_setup_brush_end:
.section .note.GNU-stack,"",@progbits
''')
source = out / 'startup.c'
source.write_text('''#include <wchar.h>
#include "launch_linux.inc"
#include <assert.h>
int catherine_dev_save_isolate_startup(void){
    CatherineSetupProgress ui={0};
    ui.page=9;
    assert(!strcmp(setup_command(&ui,785,475,1,0,0),"finish0"));
    assert(!setup_command(&ui,60,230,1,0,0));
    assert(!setup_command(&ui,480,402,1,0,0));
    assert(!strcmp(setup_command(&ui,615,475,1,0,0),"back"));
    assert(!strcmp(setup_command(&ui,785,475,1,0,0),"finish513"));
    return 1;
}
int catherine_guest_main(void){
    const char *expected=getenv("EXPECT_CWD");
    char cwd[4096];
    if(expected&&(!getcwd(cwd,sizeof cwd)||strcmp(cwd,expected)))return 92;
    if(getenv("EXPECT_DATA")&&(!getenv("RECOMPLAUNCHER_DATA")||strcmp(getenv("RECOMPLAUNCHER_DATA"),expected)||
       access("Russian.pak",F_OK)||access("catherine-settings.ini",F_OK)))return 93;
    puts("GUEST-STARTED");return 77;}
int catherine_linux_run(int (*guest)(void)){return guest();}
int catherine_alt_build_mode(void){return 0;}
const char* catherine_app_version(void){return "0.0.0-fixture";}
int asset_pak_initialize(void){return 1;}
int asset_pak_initialize_from_native_path(const char* path){return 1;}
int asset_pak_contains(const char* name){return 1;}
const char* asset_pak_error(void){return "fixture";}
int asset_pak_probe_profile(const wchar_t* path,const char* native_path){return 0;}
int catherine_dev_loader_request(const CatherineDevLoadRequest* request){return 1;}
void catherine_dev_loader_set_startup_menu(int waiting){}
''')
exe = out / 'startup-test'
libraries = subprocess.check_output(['pkg-config', '--cflags', '--libs', 'sdl2', 'cairo'], text=True).split()
subprocess.run(['clang', '-std=gnu17', '-O0', '-I'+str(ROOT/'Source/platform'),
                '-I'+str(ROOT/'Source/imports/base'),
                '-I'+str(ROOT/'Source/imports/base/guest-timing/include'), str(source), str(assembly),
                *libraries, '-o', str(exe)], check=True)
with tempfile.TemporaryDirectory(prefix='launcher paths ', dir=out) as temporary:
    base = Path(temporary)
    data, game, update, keys = [base / name for name in ('data café', 'game copy.nsp', 'update 1.0.1.nsp','local-test.keys')]
    data.mkdir()
    nup = base / 'game copy.nup'
    for path in (game,update,keys,nup): path.write_bytes(b'fixture')
    env = {k:v for k,v in os.environ.items() if not k.startswith(('RECOMPLAUNCHER', 'CATHERINE_', 'NX_'))}
    env.update(RECOMPLAUNCHER_DATA=str(data), SETUP_RESULT='0',NX_HEADLESS='1')
    def run(args, code, environment=env, guest=False):
        result = subprocess.run([str(exe), *args], cwd=base, env=environment, capture_output=True, text=True, timeout=10)
        assert result.returncode == code, (args, result.returncode, result.stderr)
        assert ('GUEST-STARTED' in result.stdout) == guest
        return result.stdout
    output = run(['--prepare', '--game='+str(game), '--update='+str(update),'--keys='+str(keys)], 0)
    for arg in ('--headless', '--launcher-progress', '--packed', '--container-game','--container-update','--keys',str(data), str(game), str(update),str(keys)):
        assert 'ARG:'+arg+'\n' in output, (arg, output)
    assert 'progress 1 Fixture ready' in output
    assert 'ARG:--language-mask' not in output
    assert 'ARG:--language-mask\nARG:513\n' in run(['--prepare','--keep-language=pt-BR','--keep-language=ru'],0)
    run(['--prepare'], 9, dict(env, SETUP_RESULT='9'))
    run(['--prepare', '--game', str(game)], 0)
    output=run(['--prepare','--game='+str(nup)],0)
    assert 'ARG:--container-game\nARG:'+str(nup)+'\n' in output and 'ARG:--keys' not in output
    output=run(['--prepare','--game='+str(game),'--keys='+str(keys),'--update='],0)
    assert 'ARG:--container-update' not in output
    for args in (['--prepare','--game'], ['--prepare','--dev-menu'],
                 ['--prepare','--game='+str(game),'--game='+str(game)]):
        run(args, 2)
    run([], 77, guest=True)
    ordinary = dict(env); ordinary.pop('RECOMPLAUNCHER_DATA')
    run([], 77, ordinary, guest=True)
    assert (data/'cache/assets-setup-work').is_dir()
    install = base / 'direct launch'
    fallback = install / 'recompdata'
    fallback.mkdir(parents=True)
    exe = Path(shutil.copy2(exe, install))
    for resource in out.glob('assets-*.json'):
        shutil.copy2(resource, install)
    for name in ('Russian.pak', 'catherine-settings.ini'):
        (fallback/name).touch()
    run([], 77, dict(ordinary, EXPECT_CWD=str(install)), guest=True)
    (fallback/'assets.pak').touch()
    run([], 77, dict(ordinary, EXPECT_CWD=str(fallback), EXPECT_DATA='1'), guest=True)
    run([], 77, dict(env, EXPECT_PREPARE='0', EXPECT_CWD=str(data)), guest=True)
    ui = dict(ordinary, EXPECT_CWD=str(fallback), NX_HEADLESS='0')
    ui.pop('DISPLAY', None)
    ui.pop('WAYLAND_DISPLAY', None)
    output = run([], 77, ui, guest=True)
    assert 'ARG:--update-root\nARG:' + str(install) + '\n' in output
    assert 'ARG:--root\nARG:' + str(fallback) + '\n' in output
    assert 'ARG:--update-version\n' in output
    assert 'ARG:--update-version' not in run([], 77, dict(ui, RECOMPLAUNCHER='1'), guest=True)
    (install/'assets.pak').touch()
    run([], 77, dict(ordinary, EXPECT_CWD=str(install)), guest=True)
print('Linux launcher startup passed: setup arguments/progress, Unicode/spaces, failure codes and ordinary launch.')
