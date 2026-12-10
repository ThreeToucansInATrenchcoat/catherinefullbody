"""Asset-free completed native camera setter observer; actual effective callbacks.
25 whole Source snapshots, exact opt-in/default-off extra-read parity, 1420
completed SDK/cache outputs, pause/foreign/wrap/overflow controls. No GPU claim.
"""
from pathlib import Path
from native_gauge_test_support import materialize_native_gauge,disabled_include
import json,os,subprocess,sys,time,hashlib
R=next(p for p in Path(__file__).resolve().parents if (p/'Source/build-manifest.json').exists())
FIX=Path(__file__).resolve().parent/'fixtures';NATIVE=R/'Source/native-motion'
P=R/'Build'/('native-boss-shake-done-test-'+str(time.time_ns()));P.mkdir(parents=True)
sys.path.insert(0,str(FIX))
from native_rotation_extract import catalog,effective,manifest
functions=catalog()
def body(name):
 text=functions[name][1];a=text.index('void f_'+name+'(Cpu *c) {');i=text.index('{',a)+1;depth=1
 while depth:depth+=(text[i]=='{')-(text[i]=='}');i+=1
 return materialize_native_gauge(text[a:i])+'\n'
names=['70002e8ad0','700008ace0','70002e8b30','700008b1b0','700007fb60','70002d6370','70002f3a50','700007fb80','700007ff50']
prefix=(FIX/'native_shake_prefix.cpp').read_text()+disabled_include(R)
prefix=prefix.replace('template<class T>static T read_', 'static uint64_t guest_reads;\ntemplate<class T>static T read_')
prefix=prefix.replace('static T read_(uint64_t p){T v;', 'static T read_(uint64_t p){++guest_reads;T v;')
core='\n'.join(body(n)for n in names)
current=body('700007d9a0').replace('void f_700007d9a0(','void f_shake_native(')
helpers=(FIX/'native_shake_edges_helpers.cpp').read_text().replace('else f_shake(c);','else f_shake_plain(c);')
code=prefix+'\n#include "qa_native_shake_done.h"\n'+core+'\n'+(FIX/'native_shake_done_previous.c').read_text()+'\n'+current+'\n'+helpers+(FIX/'native_shake_done_main.cpp').read_text()
(P/'observer.cpp').write_text(code)
compiler=manifest['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=compiler if os.name=='nt'else os.environ.get('CXX','clang++')
def run(cmd,name):
 p=subprocess.run(cmd,capture_output=True,text=True);(P/(name+'.log')).write_text(p.stdout+p.stderr);assert p.returncode==0,(name,p.stdout+p.stderr);return p.stdout
clock=effective(next(u for u in manifest['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')))
run([compiler,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_publish=actual_timing_publish','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(clock),'-o',str(P/'publisher.obj')],'publisher')
exe=P/('observer.exe'if os.name=='nt'else'observer.bin')
run([cxx,'-std=c++20','-O2','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-I'+str(NATIVE),'-I'+str(FIX),'-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(P/'observer.cpp'),str(P/'publisher.obj'),'-o',str(exe)],'compile')
output=run([str(exe)],'run')
(P/'result.json').write_text(json.dumps(dict(passed=True,actual_effective_callback=True,Source_callback_sha256=hashlib.sha256(body('700007d9a0').encode()).hexdigest(),output=output,scope='Opt-in completed CPU SDK/cache setter evidence, not GPU or allboss acceptance'),indent=2))
print(P/'result.json')
