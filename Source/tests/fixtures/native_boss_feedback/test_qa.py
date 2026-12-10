from pathlib import Path
import subprocess,os,json,sys,shutil
from reader192 import analyze,decode
D=Path(__file__).resolve().parent
results=[]
for flag in ('0','1','true','01'):
 env=os.environ.copy();env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK']=flag;env['CATHERINE_QA_NATIVE_TASK_FILTER']='0';env['CATHERINE_QA_NATIVE_DISTORTION']='0'
 r=subprocess.run([str(D/'fixture.exe'),str(D/'numeric-constants.bin')],cwd=D,env=env,capture_output=True,text=True,timeout=40);(D/('qa-'+flag+'.log')).write_text(r.stdout+r.stderr);assert not r.returncode,(flag,r.stdout,r.stderr)
 raw=(D/'decision-packets.bin').read_bytes();count=json.loads((D/'qa-count.json').read_text());(D/('decision-'+flag+'.bin')).write_bytes(raw)
 if flag=='1':
  stats=analyze(raw);assert stats['qualified_pairs']and stats['changed_pairs']and stats['qualified_equal']and stats['color_sink_records']==1602 and stats['color_changed_operands'];assert count['records']==stats['records']and count['epoch']==2*stats['records']and not count['faults'];assert stats['records']>4096
 else:assert not raw and count=={'records':0,'faults':0,'epoch':0};stats=count
 results.append({'flag':flag,'stats':stats,'callback':r.stdout.splitlines()[-1]})
assert all(r['callback']==results[0]['callback']for r in results)
(D/'qa-result.json').write_text(json.dumps({'passed':True,'results':results},indent=2));print(json.dumps({'passed':True,'results':results}))
