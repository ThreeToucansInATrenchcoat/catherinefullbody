"""Real-input comparison on every Rapunzel floor, with serial private processes.

Optional shared sessions also exercise level reload/lifetime reuse. This is one manual
movement per floor, not a claim that every action or scripted event is covered.
"""
from pathlib import Path
from types import SimpleNamespace
import argparse,hashlib,json,time
import test_localized_ui as ui
import native_motion_compare as qa
ROOT=Path(__file__).resolve().parents[2]

def run(a):
 catalog=json.loads((ROOT/'Build/native-motion/inventory.json').read_text())['destinations']
 targets=[r for r in catalog if r['kind']==8]
 if a.levels!='all':
  requested=set(map(int,a.levels.split(',')));targets=[r for r in targets if r['id']in requested]
 assert targets
 digest=hashlib.sha256(a.exe.read_bytes()).hexdigest()
 refs={};rows=[];sessions=[]
 preferred={}
 if a.direction_reference:
  prior=json.loads(a.direction_reference.read_text());preferred={int(k):v.get('direction')for k,v in prior['destinations'].items()}
 reference_path=a.output.with_name(a.output.stem+'-references.json')
 if a.resume and reference_path.exists():
  saved=json.loads(reference_path.read_text());assert saved['exe_sha256']==digest,'Resume requires the same executable'
  refs={int(k):v for k,v in saved['destinations'].items()}
 if a.resume and a.output.exists():
  saved=json.loads(a.output.read_text());assert saved['exe_sha256']==digest,'Resume requires the same executable'
  rows=saved['results'];sessions=saved['sessions']
 a.output.parent.mkdir(parents=True,exist_ok=True)
 for fps in (30,240):
  tag=f'rapunzel-sweep-{fps}-{time.time_ns()}';ini=a.output.parent/(tag+'.ini')
  ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
  flags=[f'{name}={int(fps>30)}'for name in ('CATHERINE_NATIVE_WALK','CATHERINE_NATIVE_CAMERA','CATHERINE_NATIVE_BLOCKS','CATHERINE_DIRECT_CHARACTERS','CATHERINE_DIRECT_PLAYER')]
  ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
  s=ui.Session('en',level=targets[0]['id'],settings_from=ini,renderer_env=flags)if a.shared_session else None
  if s:sessions.append(str(s.folder))
  try:
   for target in targets:
    level=target['id'];case=SimpleNamespace(exe=a.exe,assets_pak=a.assets_pak,level=level,player=1,session=s,captures=False)
    if fps==30:
     if level in refs:continue
     attempts=[]
     directions=[preferred[level]]if preferred.get(level)else []
     directions += [d for d in('up','left','right','down')if d not in directions]
     for direction in directions:
      case.direction=direction
      try:
       reference=qa.run(case,30);qa.validate_reference_quality(reference);refs[level]=dict(direction=direction,result=reference,attempts=attempts)
       print(json.dumps(dict(level=level,fps=fps,direction=direction,status='reference captured')),flush=True);break
      except Exception as error:attempts.append(dict(direction=direction,error=repr(error),qa=str(ROOT/'Build/ultrawide'/(ui.a.prefix+'-en'))))
     else:refs[level]=dict(error='No usable reference direction',attempts=attempts)
     reference_path.write_text(json.dumps(dict(exe_sha256=digest,destinations=refs),indent=2))
    else:
     if any(r['level']==level for r in rows):continue
     ref=refs[level];row=dict(level=level,label=target['label'],passed=False)
     try:
      assert 'result'in ref,ref
      case.direction=ref['direction'];native=qa.run(case,240);results=[ref['result'],native]
      row.update(direction=case.direction,results=results);qa.validate(results)
      row.update(passed=True)
     except Exception as error:row.update(error=repr(error))
     rows.append(row);a.output.write_text(json.dumps(dict(exe_sha256=digest,sessions=sessions,results=rows,coverage='One real-input movement per floor; other actions and events remain separate.'),indent=2))
     print(json.dumps({k:v for k,v in row.items()if k!='results'}),flush=True)
  finally:
   if s:s.close()
 passed=sum(r['passed']for r in rows);print(json.dumps(dict(passed=passed,total=len(rows))),flush=True)
 if passed!=len(targets):raise SystemExit(1)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--levels',default='all');p.add_argument('--shared-session',action='store_true');p.add_argument('--resume',action='store_true');p.add_argument('--output',type=Path,required=True);p.add_argument('--direction-reference',type=Path);run(p.parse_args())
