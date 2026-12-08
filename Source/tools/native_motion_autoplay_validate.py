"""Validate the naturally executed 9-6 pull and subsequent autoplay route.

These asynchronous captures establish actual decisions, logical block endpoints
and continued progress. They do not establish coherent per-render trajectories.
"""
import argparse,json
from pathlib import Path

def load(path):
 d=json.loads(path.read_text());assert d['passed'],path
 assert d['validation']['user_data_unchanged']and d['validation']['snapshots_unchanged'],path
 assert not d.get('renderer_env'),('Unexpected comparison override',path)
 return d

def pull(d):
 rows=[r for r in d['samples']if r.get('cursor')==406 and r['player_state'][0]==11
       and r.get('grab',{}).get('position')==[8,103,40]and r['grab']['block']!='0x0']
 assert rows,'The real scripted pull was not observed'
 owner=rows[0]['grab']['block']
 settled=[r for r in d['samples']if r.get('cursor')==406 and any(
  c['owner']==owner and c.get('position')==[8,103,39] and not(c.get('block_flags',0)&0xe2)
  for c in r.get('cells',[]))]
 assert settled,'The pulled block did not reach its expected settled cell'
 return dict(pull_samples=len(rows),first_pull=rows[0]['t'],first_settled=settled[0]['t'],
             block=owner,endpoint=[8,103,39])

def validate(before,reference,native):
 b,r,n=map(load,(before,reference,native))
 assert b['fps']==n['fps']==240 and r['fps']==30
 assert r['exe_sha256']==n['exe_sha256'],'Use a matched candidate executable'
 assert b.get('notice',{}).get('question_type')==84
 assert b['notice']['position']==[1200.,15375.,5850.]
 assert all(x['player_state'][0]!=11 for x in b['samples']if x.get('cursor')==406)
 cases=[]
 for path,d in ((reference,r),(native,n)):
  assert not d.get('notice'),('Autoplay stopped unexpectedly',path)
  maximum=max(x.get('cursor',0)for x in d['samples']);height=max(x['player_grid'][1]for x in d['samples'])
  assert maximum>420 and height>=107,(maximum,height)
  cases.append(dict(artifact=str(path),fps=d['fps'],exe_sha256=d['exe_sha256'],maximum_cursor=maximum,highest_grid_y=height,pull=pull(d)))
 return dict(passed=True,before=str(before),cases=cases,scope='Natural scripted pull, settled logical endpoint and continued route only; not whole-floor completion or coherent motion timing acceptance.')

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__)
 for k in ('before','reference','native','output'):p.add_argument('--'+k,type=Path,required=True)
 a=p.parse_args();result=validate(a.before,a.reference,a.native);a.output.write_text(json.dumps(result,indent=2));print(json.dumps(result),flush=True)
