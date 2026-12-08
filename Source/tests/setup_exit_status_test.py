"""Exercise the real launcher dispatch blocks without starting a game or installer."""
from pathlib import Path
import json, subprocess

root = Path(__file__).resolve().parents[2]
out = root/'Build/asset-setup/exit-status-tests'
out.mkdir(exist_ok=True)
windows = (root/'Source/imports/timing-audit/pub-geometry-repair-2026-11-19-1795084156536071500/win_launch_geometry_repair.c').read_text()
windows = windows[windows.index('    int setup_status = catherine_asset_setup_launch('):windows.index('    if(!profile_selected&&!explicit_pack)find_auto_asset_pack')]
linux = (root/'Source/platform/launch_linux.inc').read_text()
linux = linux[linux.index('    int status = run_asset_tool(root, args,'):linux.index('    if (!setenv("CATHERINE_ASSET_SETUP_RESTART"')]
code = r'''#include <cassert>
#include <cstdio>
#include <cstdlib>
static int result,prepare_only,redirected,errors,calls;
static int catherine_asset_setup_launch(const wchar_t*,const wchar_t*,const wchar_t*,int){++calls;return result;}
static int run_asset_tool(const char*,char**,char**){++calls;return result;}
static int startup_error(const wchar_t*,bool){++errors;return 2;}
static int asset_setup_error(const char*){++errors;return 2;}
static int windows_dispatch(){const wchar_t *pack_path=nullptr,*game_path=nullptr,*update_path=nullptr;
'''+windows+r'''return 77;}
static int linux_dispatch(){const char* root="private";char* args[24]={};char** progress_arg=args;bool headless=false;
'''+linux+r'''return 77;}
int main(){unsigned checked=0;
for(auto dispatch:{windows_dispatch,linux_dispatch})for(redirected=0;redirected<2;++redirected)
for(prepare_only=0;prepare_only<2;++prepare_only)for(int status:{0,1,2,3,127,42}){
 result=status;errors=calls=0;int actual=dispatch();assert(calls==1);
 if(prepare_only){assert(actual==status && errors==0);}
 else if(status==0){assert(actual==77 && errors==0);}
 else if(status==2){assert(actual==0 && errors==0);}
 else {assert(actual!=0 && actual!=77);if(dispatch==windows_dispatch || status==3 || status==127)assert(errors==1);}
 ++checked;
}
printf("PASS: %u real launcher dispatch checks: quiet cancellation, preserved failures and prepare status.\n",checked);
}
'''
code = '#include <initializer_list>\n'+code
(out/'test.cpp').write_text(code)
manifest = json.loads((root/'Source/build-manifest.json').read_text())
compiler = str(Path(manifest['compiler']).with_name('clang++.exe'))
subprocess.run([compiler, '-std=c++20', '-O2', str(out/'test.cpp'), '-o', str(out/'test.exe')], check=True)
subprocess.run([str(out/'test.exe')], check=True)
(out/'result.json').write_text(json.dumps(dict(passed=True, cases=48, windows=True, linux=True,
    x_and_cancel_exit_successfully=True, real_errors_preserved=True, prepare_status_preserved=True), indent=2))
