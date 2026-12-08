"""Compare coherent Colosseum knock-off, fall and reset publications."""
from pathlib import Path
import argparse,json,math,struct

def observation(case):
 assert case['coherent_missed']==0
 validation=case['validation']
 assert validation['user_data_unchanged']and validation['snapshots_unchanged']
 assert validation['exe_sha256']==case['exe_sha256']
 contact=next(r for r in case['coherent']if r['event']==2)
 actor=contact['actor']
 posts=[r for r in case['coherent']if r['actor']==actor and r['event']==1 and r['frame']>=contact['frame']]
 reset=next(r for r in posts if r['frame']>contact['frame']and r['state']==0 and r['action']==4294967295)
 active=[r for r in posts if r['frame']<reset['frame']]
 assert [r['frame']for r in active]==list(range(contact['frame'],reset['frame'])),'Missing player publications'
 assert len({r['model']for r in active})==1
 elapsed=sum(r['delta']for r in active)
 assert all(math.isfinite(r['delta'])and 0<r['delta']<=.1 for r in active)
 origin=next(p for p in case['samples'][0]['players']if p['model']==contact['model'])
 assert math.dist(origin['position'],reset['position'])<.001
 phases=[]
 for row in case['samples']:
  phase=struct.unpack_from('<I',bytes.fromhex(row['task']['bytes']),8)[0]
  if not phases or phase!=phases[-1]:phases.append(phase)
 return dict(fps=case['fps'],exe_sha256=case['exe_sha256'],qa=case['qa'],
  contact_position=contact['position'],reset_position=reset['position'],
  frames=len(active),authored_ticks=sum(r['tick']for r in active),elapsed=elapsed,
  fresh_positions=len({tuple(r['position'])for r in active}),phases=phases)

def validate(path):
 data=json.loads(path.read_text());cases=data['results']
 reference,native=(observation(next(c for c in cases if c['fps']==fps))for fps in (30,240))
 assert reference['exe_sha256']==native['exe_sha256']
 assert math.dist(reference['contact_position'],native['contact_position'])<.001
 assert math.dist(reference['reset_position'],native['reset_position'])<.001
 difference=abs(reference['elapsed']-native['elapsed'])
 assert difference<=1/30+.001,(reference['elapsed'],native['elapsed'],difference)
 assert abs(reference['authored_ticks']-native['authored_ticks'])<=1
 assert native['fresh_positions']>4*reference['fresh_positions']>0
 assert reference['phases']==native['phases']
 return dict(passed=True,input=str(path),reference=reference,native=native,duration_difference=difference,
  scope='Coherent real-input knock-off through player reset, with per-render fall positions. Root phases are asynchronous observations; later round-entry, other floors and modes require separate coverage.')

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--input',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();r=validate(a.input);a.output.write_text(json.dumps(r,indent=2));print(json.dumps(r))
