"""Asset-free native boss shake: effective Source callbacks, actual publisher,44 numeric bytes.
Controlled RNG, base services and lifecycle delegates; no game/GPU claim.
"""
from pathlib import Path
from native_gauge_test_support import materialize_native_gauge,disabled_include
import hashlib,json,os,subprocess,sys,time
R=next(p for p in Path(__file__).resolve().parents if (p/'Source/build-manifest.json').exists())
FIX=Path(__file__).resolve().parent/'fixtures';NATIVE=Path(__file__).resolve().parents[1]/'native-motion'
P=R/'Build'/('native-boss-shake-test-'+str(time.time_ns()));P.mkdir(parents=True)
sys.path.insert(0,str(R/'Source/tests/fixtures'))
from native_rotation_extract import catalog,effective,manifest
functions=catalog()
def body(name):
 text=functions[name][1];a=text.index('void f_'+name+'(Cpu *c) {');i=text.index('{',a)+1;depth=1
 while depth:depth+=(text[i]=='{')-(text[i]=='}');i+=1
 return materialize_native_gauge(text[a:i])+'\n'
core=['70002e8ad0','700008ace0','70002e8b30','700008b1b0','700007fb60','70002d6370','70002f3a50','700007fb80','700007ff50']
life=['700007d620','700007d790','700007d7b0','700007d7f0','700007d830','700007e450']
names=core+['700007d9a0']+life
current='\n'.join(body(n)for n in core)+body('700007d9a0').replace('void f_700007d9a0(','void f_shake_native(',1)+'\n'+'\n'.join(body(n).replace('void f_'+n+'(','void f_new_'+n+'(',1)for n in life)
base=(FIX/'native_shake_prefix.cpp').read_text()+disabled_include(R)+current+(FIX/'native_shake_original.c').read_text()
compiler=manifest['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=compiler if os.name=='nt'else os.environ.get('CXX','clang++')
clock=effective(next(u for u in manifest['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')))
def run(cmd,name):
 p=subprocess.run(cmd,capture_output=True,text=True);(P/(name+'.log')).write_text(p.stdout+p.stderr);assert p.returncode==0,(name,p.returncode,p.stdout+p.stderr);return p.stdout
run([compiler,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_publish=actual_timing_publish','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(clock),'-o',str(P/'publisher.obj')],'publisher')
command=[cxx,'-std=c++20','-O2','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-I'+str(NATIVE),'-I'+str(FIX),'-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')]
if os.name!='nt':command+=['-pthread']
results={}
for name in ['motion','edges','jitter','admission','threads']:
 if name in ('admission','threads'):code=(FIX/('native_shake_'+name+'.cpp')).read_text()
 else:code=base+((FIX/'native_shake_edges_helpers.cpp').read_text()if name!='motion'else'')+(FIX/('native_shake_'+name+'.cpp')).read_text()
 cpp=P/(name+'.cpp');cpp.write_text(code);exe=P/(name+('.exe'if os.name=='nt'else'.bin'))
 cmd=command+[str(cpp)]+([str(P/'publisher.obj')]if name in('motion','edges','jitter')else[])+['-o',str(exe)];run(cmd,name+'-compile')
 results[name]=[run([str(exe)]+([str(mode)]if name=='threads'else[]),name+'-run-'+str(mode))for mode in([0,1,2]if name=='threads'else[0])]
exe=P/('c11.exe'if os.name=='nt'else'c11.bin');run([compiler,'-std=c11','-O2','-Werror','-D_CRT_SECURE_NO_WARNINGS','-I'+str(NATIVE),str(FIX/'native_shake_c11.c'),'-o',str(exe)],'c11-compile');run([str(exe)],'c11-run')
report=dict(passed=True,asset_free=True,numeric_bytes=44,results=results,Source_functions={n:dict(path=str(functions[n][0]),sha256=hashlib.sha256(body(n).encode()).hexdigest())for n in names},headers={n:hashlib.sha256((NATIVE/n).read_bytes()).hexdigest()for n in['native_shake_flow.h','native_shake_admission.h']},limitations=['Controlled RNG/services and lifecycle delegates; no scheduler/GPU or wholeboss claim.','Causal finite-area hold of logical noise increments; queue plus render quantization can exceed one authored period; Source envelope expiry drops unfinished visual area.'])
(P/'result.json').write_text(json.dumps(report,indent=2));print(P/'result.json')
