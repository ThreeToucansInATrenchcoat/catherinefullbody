"""Compare natural phone-photo phase boundaries and resource handoffs."""
import argparse,json,math
from pathlib import Path

def validate(path):
 data=json.loads(path.read_text());cases=data['cases'];assert len(cases)==2
 reference,native=(next(c for c in cases if c['fps']==fps)for fps in (30,240))
 assert reference['exe_sha256']==native['exe_sha256']
 for c in cases:
  assert c['passed'] and c['validation']['user_data_unchanged'] and c['validation']['snapshots_unchanged']
  assert [x['direction']for x in c['curves']]==['left','right']
 comparisons=[]
 for a,b in zip(reference['curves'],native['curves']):
  assert a['state']==b['state'] and a['after']['state']==b['after']['state']==3
  assert a['after']['position']==b['after']['position']==0
  for c in (a,b):
   old=c['before']['resources'];expected=[old[2],old[0],old[1]]if c['state']==4 else [old[1],old[2],old[0]]
   assert c['after']['resources']==expected
   assert all(math.isfinite(r['position']) and math.isfinite(r['velocity'])for r in c['rows'])
  lo,hi=a['duration_interval'];otherlo,otherhi=b['duration_interval'];gap=max(0.,lo-otherhi,otherlo-hi)
  assert gap<=1/30+.0001,(a['direction'],a['duration_interval'],b['duration_interval'],gap)
  assert b['distinct_positions']>a['distinct_positions']*3>1
  comparisons.append(dict(direction=a['direction'],reference_duration=a['duration_interval'],native_duration=b['duration_interval'],interval_gap=gap,reference_positions=a['distinct_positions'],native_positions=b['distinct_positions']))
 return dict(passed=True,input=str(path),exe_sha256=native['exe_sha256'],comparisons=comparisons,scope='Natural photo phases, endpoints, resource handoffs and fresh positions; asynchronous samples. Exact callback timing and pause/reuse remain separate fixture checks.')

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--input',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();r=validate(a.input);a.output.write_text(json.dumps(r,indent=2));print(json.dumps(r))
