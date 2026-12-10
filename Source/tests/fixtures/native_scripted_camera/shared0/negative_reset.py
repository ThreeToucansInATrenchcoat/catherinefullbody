from pathlib import Path
import subprocess,sys,json
P=Path(__file__).parent;f=P/'196010.source.c';original=f.read_bytes();s=f.read_text();needle='    catherine_scripted_boss_camera_reset(x19);';assert s.count(needle)==1
try:
 f.write_text(s.replace(needle,''));(P/'common.exe').unlink(missing_ok=True);r=subprocess.run([sys.executable,str(P/'build_common.py')],cwd=P,capture_output=True,text=True);(P/'negative-common-reset.log').write_text(r.stdout+r.stderr);assert (P/'common.exe').exists(),'actual parent mutation compile failed';assert r.returncode!=0,'removed reset admitted';runtime=(P/'run.log').read_text();assert 'assert' in runtime.lower() and 'fail' in runtime.lower(),'not a reset-gap assertion';assert 'UNSUPPORTED' not in runtime and 'unqualified constant' not in runtime
finally:f.write_bytes(original)
(P/'negative-reset-result.json').write_text(json.dumps({'passed':True,'removed_reset_rejected':True,'mutated_actual_production_parent':True,'source_candidate_restored':f.read_bytes()==original,'failure_tail':r.stderr[-1000:]},indent=2)+'\n');print('removed pre-mode0 reset rejected; callback restored')
