from pathlib import Path
import argparse, ctypes as C, hashlib, json, math, subprocess, sys, time

R=next(p for p in Path(__file__).resolve().parents if (p/'Source/build-manifest.json').exists())
FIX=Path(__file__).resolve().parent/'fixtures'
P=R/'Build'/('native-rotation-job-test-'+str(time.time_ns()));P.mkdir(parents=True)
sys.path.insert(0,str(FIX))
from native_rotation_extract import catalog,extract
functions=catalog(include_sdk=True)
mathpins=json.loads((FIX/'native_rotation_math.json').read_text())
names=[row['function']for row in mathpins['functions']]+['70000f5640','70000f5590','700019fc90','700019f840']
bodies=[extract(functions[name][1],name)for name in names]
class Options:sparse=True
args=Options()
declarations='\n'.join('void f_'+name+'(Cpu*);'for name in names)+'\n'
dispatch='void rt_dispatch(Cpu*c){++dispatches;switch(c->pc){'+''.join('case '+target+'ull:return f_'+format(int(target,16),'x')+'(c);'for target in sorted(set(mathpins['slots'].values())))+'default:throw std::runtime_error("unvisited dispatch");}}\n'
old=(FIX/'native_rotation_original.c').read_text()
current=extract(functions['700019f940'][1],'700019f940')
source=(FIX/'native_rotation_prefix.cpp').read_text()+declarations+dispatch+'\n'.join(bodies)+'\n'+old.replace('void f_700019f940(', 'void f_rotation_old(',1)+'\n'+old.replace('void f_700019f940(','void f_rotation_delay(',1)+'\n'+current.replace('void f_700019f940(','void f_rotation_pause(',1)+'\n'+(FIX/'native_rotation_suffix.cpp').read_text()
(P/'rotation-full.cpp').write_text(source)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
cmd=[compiler,'-std=c++20','-O2','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-shared','-I'+str(FIX),'-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(P/'rotation-full.cpp'),'-o',str(P/('rotation-full.dll'if sys.platform=='win32'else'rotation-full.so'))]
if args.sparse:cmd.insert(1,'-DROTATION_SPARSE=1')
if sys.platform!='win32':cmd.insert(1,'-fPIC')
b=subprocess.run(cmd,capture_output=True,text=True);(P/'rotation-full-compile.log').write_text(b.stdout+b.stderr);assert b.returncode==0,b.stderr[-4000:]
class Row(C.Structure):
    _fields_=[('wall',C.c_double),('age',C.c_float),('delay',C.c_float),('quat',C.c_float*4),('finished',C.c_uint32),('pad',C.c_uint32)]
lib=C.CDLL(str(P/('rotation-full.dll'if sys.platform=='win32'else'rotation-full.so')));fn=lib.run_rotation
fn.argtypes=[C.c_void_p,C.c_size_t,C.c_void_p,C.c_size_t,C.c_uint,C.c_uint,C.c_uint,C.c_float,C.c_float,C.c_float,C.c_uint,C.c_uint,C.c_void_p,C.c_uint,C.c_void_p];fn.restype=C.c_int
snapshot_fn=lib.rotation_snapshot;snapshot_fn.argtypes=[C.c_void_p,C.c_size_t];snapshot_fn.restype=C.c_size_t
reads_fn=lib.rotation_reads;reads_fn.argtypes=[C.c_void_p,C.c_size_t];reads_fn.restype=C.c_size_t
def snapshot():
    buf=(C.c_ubyte*100000)();size=snapshot_fn(buf,len(buf));assert size<=len(buf);return bytes(buf[:size])
main=sdk=b''
mainbuf=C.create_string_buffer(main);sdkbuf=C.create_string_buffer(sdk)
def run(variant,rate,relative,delay,duration,angle,pause=0xffffffff,legacy=0):
    rows=(Row*10000)();stats=(C.c_uint64*6)();code=fn(mainbuf,len(main),sdkbuf,len(sdk),variant,rate,relative,delay,duration,angle,pause,legacy,rows,len(rows),stats)
    assert code==0,(variant,rate,relative,delay,duration,angle,code)
    return [dict(wall=r.wall,age=r.age,delay=r.delay,quat=list(r.quat),finished=r.finished)for r in rows[:stats[0]]],list(stats)
results=[]
for relative in [0,1]:
 for angle in [-2.4,.01,.8,2.4,3.14]:
  for delay in [0,.2]:
   for duration in [1/30,1.,2.]:
    base,bs=run(0,30,relative,delay,duration,angle);base_snapshot=snapshot()
    control,cs=run(2,30,relative,delay,duration,angle)
    assert base==control and bs==cs and base_snapshot==snapshot()
    for rate in [60,120,240,1000,777]:
     rows,stats=run(2,rate,relative,delay,duration,angle)
     endpoint=max(abs(a-b)for a,b in zip(base[-1]['quat'],rows[-1]['quat']))
     duration_error=abs(base[-1]['wall']-rows[-1]['wall'])
     results.append(dict(relative=relative,angle=angle,delay=delay,duration=duration,rate=rate,stats=stats,endpoint_error=endpoint,duration_error=duration_error))
     assert stats[-1] and endpoint<.003 and duration_error<=1/30+1e-5,results[-1]
pause_cases=[];old_pause_changes=0;legacy_cases=0
for relative in [0,1]:
 for rate in [60,120,240,1000]:
  for delay,pause_time in [(.2,.1),(.2,.6),(0,.4)]:
   rows,stats=run(2,rate,relative,delay,1.,.8,int(pause_time*rate))
   assert stats[2]==0 and stats[-1],(relative,rate,delay,pause_time,stats)
   old_rows,old_stats=run(1,rate,relative,delay,1.,.8,int(pause_time*rate))
   old_pause_changes+=bool(old_stats[2])
   pause_cases.append(dict(relative=relative,rate=rate,delay=delay,pause_time=pause_time,candidate_changed=stats[2],old_changed=old_stats[2]))
  old_rows,old_stats=run(0,rate,relative,.2,1.,.8,legacy=1);saved=snapshot()
  new_rows,new_stats=run(2,rate,relative,.2,1.,.8,legacy=1)
  assert old_rows==new_rows and old_stats==new_stats and saved==snapshot()
  legacy_cases+=1
assert old_pause_changes>0
(P/('rotation-sparse-result.json'if args.sparse else'rotation-full-result.json')).write_text(json.dumps(dict(passed=True,cases=results,pause_cases=pause_cases,old_pause_changes=old_pause_changes,legacy_exact_cases=legacy_cases,actual_guest_sine_and_acos=True,math_source=mathpins,Source_writes=False,games=0,asset_free=True,current_source=str(functions['700019f940'][0]),source_sha256=hashlib.sha256(current.encode()).hexdigest(),limits='Controlled constructor service and synthetic quaternion inputs. No scheduler/live/GPU or other writers acceptance.'),indent=2))
print(json.dumps(dict(passed=True,cases=len(results),pause_cases=len(pause_cases),old_pause_changes=old_pause_changes,legacy_exact_cases=legacy_cases,worst_endpoint=max(r['endpoint_error']for r in results),worst_duration=max(r['duration_error']for r in results))))
