"""Exercise the real Windows startup code with stubbed game/setup entry points.

Builds only a small test harness, never Catherine or its asset installer.
"""
import json
import os
import shutil
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
# Keys are a file the player picks for this game (read since RecompLauncher 0.95 Beta 1).
profile = json.loads((ROOT / 'recomplauncher.json').read_text(encoding='utf-8'))
inputs = {item['id']: item for item in profile['inputs']}
assert inputs['keys']['role'] == 'key' and inputs['keys']['formats'] == [{'type': 'file', 'extensions': ['keys']}]
assert 'shared' not in inputs['keys']
assert inputs['update']['optional'] is True
# Ask for the keys once an NSP or XCI is picked, and never for a .nup.
assert inputs['game']['role'] == 'game'
assert not inputs['keys'].get('optional', False)
for item, encrypted in (('game', ['nsp', 'xci']), ('update', ['nsp'])):
    assert inputs[item]['formats'] == [{'type': 'file', 'extensions': ['nup']},
                                       {'type': 'file', 'extensions': encrypted, 'requires': ['keys']}]
assert '--keys={input:keys}' in profile['prepare']['args']

unit = next(u for u in json.loads((ROOT / 'Source/build-manifest.json').read_text())['units'] if u['id'] == 2)
out = ROOT / 'Build/launcher-startup-test'
out.mkdir(exist_ok=True)
source = out / 'startup.c'
source.write_text(r'''
#define main fixture_guest_main
#include "SOURCE"
#undef main
#include <assert.h>
int catherine_check_game_updates(void){
    if(getenv("EXPECT_DATA"))assert(_wgetenv(L"RECOMPLAUNCHER_DATA")&&!_wcsicmp(_wgetenv(L"EXPECT_CWD"),_wgetenv(L"RECOMPLAUNCHER_DATA")));
    return 0;
}
void catherine_error_init(void){}
void catherine_error_directory(const wchar_t* directory){(void)directory;}
int catherine_dev_loader_pending(void){return 0;}
int catherine_dev_loader_startup_menu(void){return 0;}
void catherine_dev_loader_set_startup_menu(int v){(void)v;}
int catherine_dev_loader_request(const CatherineDevLoadRequest* r){return 1;}
int catherine_dev_save_isolate_startup(void){return 1;}
unsigned catherine_internal_render_height(void){return 720;}
int asset_pak_initialize(void){return 1;}
int asset_pak_initialize_from(const wchar_t* p){return 1;}
const char* asset_pak_error(void){return "fixture";}
int asset_pak_probe_profile(const wchar_t* path,const char* native_path){return getenv("PRIMARY_PROFILE")?atoi(getenv("PRIMARY_PROFILE")):0;}
int catherine_asset_setup_launch(const wchar_t* pack,const wchar_t* game,const wchar_t* update,int prepare){
    const wchar_t *mask=_wgetenv(L"CATHERINE_LANGUAGE_MASK");
    assert(!!mask == !!getenv("EXPECT_MASK"));
    if(mask)assert(!wcscmp(mask,_wgetenv(L"EXPECT_MASK")));
    assert(prepare == atoi(getenv("EXPECT_PREPARE")));
    const wchar_t* expected=_wgetenv(L"EXPECT_GAME");
    assert(expected ? !_wcsicmp(expected,game) : !*game);
    expected=_wgetenv(L"EXPECT_UPDATE");
    assert(expected ? !_wcsicmp(expected,update) : !*update);
    expected=_wgetenv(L"EXPECT_KEYS");
    if(expected)assert(!_wcsicmp(expected,_wgetenv(L"CATHERINE_INSTALL_KEYS")));
    if(getenv("EXPECT_NO_KEYS"))assert(!_wgetenv(L"CATHERINE_INSTALL_KEYS"));
    wchar_t cwd[32768];assert(GetCurrentDirectoryW(32768,cwd));
    assert(!_wcsicmp(cwd,_wgetenv(L"EXPECT_CWD")));
    if(getenv("RECOMPLAUNCHER_DATA"))assert(!strcmp(getenv("NX_DATA_ROOT"),"."));
    puts("SETUP-CHECKED");
    return atoi(getenv("SETUP_RESULT"));
}
int fixture_guest_main(void){
    if(getenv("EXPECT_DATA")){
        assert(GetFileAttributesW(L"Russian.pak")!=INVALID_FILE_ATTRIBUTES);
        assert(GetFileAttributesW(L"catherine-settings.ini")!=INVALID_FILE_ATTRIBUTES);
    }
    puts("GUEST-STARTED");return 77;}
int main(void){return wWinMain(NULL,NULL,NULL,0);}
'''.replace('SOURCE', unit['source']), encoding='utf-8')
command = unit['command'][:unit['command'].index('-c')]
command = [arg for arg in command if arg not in ('-DNDEBUG', unit['source']) and not arg.startswith('-fprofile')]
exe = out / 'startup-test.exe'
subprocess.run(command + [str(source), '-luser32', '-lshell32', '-o', str(exe)], check=True, cwd=ROOT)
for resource in ['assets-required.json','assets-required-jpn.json','assets-required-asian.json','assets-required-russian.json','assets-profiles.json']:(out / resource).write_text('{}', encoding='utf-8')
with tempfile.TemporaryDirectory(prefix='launcher paths ', dir=out) as temporary:
    base = Path(temporary)
    data, game, update, keys = (base / name for name in ('data cafÃ©', 'game copy.nsp', 'update 1.0.1.nsp', 'local-test.keys'))
    data.mkdir()
    nup = base / 'game copy.nup'
    for path in (game,update,keys,nup): path.write_bytes(b'fixture')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('RECOMPLAUNCHER', 'EXPECT_', 'CATHERINE_', 'NX_'))}
    env.update(EXPECT_PREPARE='1', EXPECT_CWD=str(data), RECOMPLAUNCHER_DATA=str(data), SETUP_RESULT='0')
    def run(args, code, environment=env, guest=False):
        result = subprocess.run([str(exe), *args], cwd=base, env=environment, capture_output=True, timeout=10)
        assert result.returncode == code, (args, result.returncode, result.stderr)
        assert (b'GUEST-STARTED' in result.stdout) == guest, result.stdout
        return result
    run(['--prepare'], 0)
    run(['--prepare','--keep-language=pt-BR','--keep-language=ru'],0,dict(env,EXPECT_MASK='513'))
    run(['--prepare'],0,dict(env,RECOMPLAUNCHER_DATA=str(out),EXPECT_CWD=str(out)))
    run(['--prepare','--assets-pak',str(base/'x.pak')],0)
    run(['--prepare','--profile','japanese'],0,dict(env,EXPECT_CWD=str(data/'Japanese')))
    run(['--profile','japanese'],77,dict(env,EXPECT_PREPARE='0',EXPECT_CWD=str(data/'Japanese')),guest=True)
    run(['--prepare','--profile','asian'],0,dict(env,EXPECT_CWD=str(data/'Asian')))
    run(['--profile','asian'],77,dict(env,EXPECT_PREPARE='0',EXPECT_CWD=str(data/'Asian')),guest=True)
    run(['--prepare','--profile','russian'],0,dict(env,EXPECT_CWD=str(data/'Russian')))
    run(['--profile','russian'],77,dict(env,EXPECT_PREPARE='0',EXPECT_CWD=str(data/'Russian')),guest=True)
    run(['--profile','western'],77,dict(env,EXPECT_PREPARE='0'),guest=True)
    run(['--prepare', '--game=' + str(game), '--update=' + str(update)], 0,
        dict(env, EXPECT_GAME=str(game), EXPECT_UPDATE=str(update)))
    run(['--prepare', '--game', str(game)], 0, dict(env, EXPECT_GAME=str(game)))
    run(['--prepare', '--game='+str(nup)], 0, dict(env, EXPECT_GAME=str(nup), EXPECT_NO_KEYS='1'))
    run(['--prepare','--game='+str(game),'--keys='+str(keys),'--update='],0,dict(env,EXPECT_GAME=str(game),EXPECT_KEYS=str(keys)))
    run(['--game='+str(game),'--keys='+str(keys)],77,dict(env,EXPECT_PREPARE='0',EXPECT_GAME=str(game),EXPECT_KEYS=str(keys)),guest=True)
    run(['--prepare'], 9, dict(env, SETUP_RESULT='9'))
    for args in (['--prepare', '--game'],
                 ['--prepare', '--dev-menu'], ['--profile','unknown'],
                 ['--prepare', '--game=' + str(game), '--game=' + str(game)]):
        run(args, 2)
    run([], 77, dict(env, EXPECT_PREPARE='0'), guest=True)
    (data/'assets.pak').write_bytes(b'variable compressed size')
    run(['--prepare','--profile','japanese'],0,dict(env,PRIMARY_PROFILE='1'))
    (data/'assets.pak').unlink()
    ordinary = dict(env, EXPECT_CWD=str(out), EXPECT_PREPARE='0')
    ordinary.pop('RECOMPLAUNCHER_DATA')
    run([], 77, ordinary, guest=True)
    assert (data / 'assets-required.json').read_text() == '{}'
    assert not (data / 'cache').exists()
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
    (install/'assets.pak').touch()
    run([], 77, dict(ordinary, EXPECT_CWD=str(install)), guest=True)

# The real update check over a stubbed setup backend: never under RecompLauncher, which installs releases itself.
check = out / 'update-check.cpp'
check.write_text(r'''
#define NOMINMAX
#include "SOURCE"
#include <cstdio>
static int sessions, checks;
extern "C" const char* catherine_app_version(){++checks;return "0.0.0";}
extern "C" void* catherine_setup_create(const wchar_t*,const wchar_t*,void (*)(void*,const wchar_t*,const wchar_t*,double),void*){++sessions;return nullptr;}
extern "C" void catherine_setup_destroy(void*){}
extern "C" void catherine_setup_cancel(void*){}
extern "C" wchar_t* catherine_setup_text(void*,int,int){return nullptr;}
extern "C" int catherine_setup_operation(void*,int,const wchar_t*){return 0;}
extern "C" int catherine_setup_translate(const unsigned char*,int,const unsigned char*,void**,int*,char**){return 0;}
int main(){catherine_check_game_updates();printf("%d %d",sessions,checks);}
'''.replace('SOURCE', (ROOT / 'Source/imports/base/asset_setup_impl.h').as_posix()), encoding='utf-8')
compiler = json.loads((ROOT / 'Source/build-manifest.json').read_text())['linker']
libraries = ['-l' + name for name in ('user32', 'gdi32', 'gdiplus', 'comctl32', 'ole32', 'shell32', 'uuid', 'comdlg32')]
subprocess.run([compiler, '--target=x86_64-pc-windows-msvc', '-std=c++20', '-fms-runtime-lib=static',
                '-D_CRT_SECURE_NO_WARNINGS', str(check), *libraries, '-o', str(out / 'update-check.exe')], check=True)
env = {k: v for k, v in os.environ.items() if not k.startswith(('RECOMPLAUNCHER', 'CATHERINE_', 'NX_'))}
for extra, expected in (({}, b'1 1'), ({'RECOMPLAUNCHER_DATA': str(out)}, b'1 1'), ({'RECOMPLAUNCHER': '1'}, b'0 0'),
                        ({'CATHERINE_UPDATE_RESTARTED': '1'}, b'1 0')):  # cleanup only
    result = subprocess.run([str(out / 'update-check.exe')], env=dict(env, **extra), capture_output=True, check=True, timeout=10)
    assert result.stdout == expected, (extra, result.stdout)
print('Launcher startup passed: Unicode/spaces, optional update, failure codes, data paths, setup-only and ordinary launch.')
