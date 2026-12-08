"""Validate coherent live fall displacement against authored 30 FPS steps.

Only the initial fall/clip-20 velocity path is accepted here. The later death
placement and its scene transition deliberately remain separate checks.
"""
from pathlib import Path
import argparse,collections,json,math

def fall_frames(report):
 assert report['coherent_missed']==0,'Coherent records were lost'
 groups=collections.defaultdict(dict)
 for row in report['coherent']:groups[(row['actor'],row['frame'])][row['event']]=row
 pairs=[v for v in groups.values()if 0 in v and 1 in v]
 start=next(v for v in pairs if v[1]['state']==0x801 and v[1]['clip']['id']==20 and v[0]['fall_step']==30)
 actor=start[0]['actor'];first=start[0]['frame'];out=[]
 for pair in pairs:
  a,b=pair[0],pair[1]
  if a['actor']!=actor or a['frame']<first:continue
  if b['state']!=0x801 or b['clip']['id']!=20:break
  assert a['frame']==first+len(out),'A complete fall frame is missing'
  out.append(pair)
 assert len(out)>=5,'Insufficient initial fall coverage'
 return out

def validate(reference,candidate):
 ref=fall_frames(reference);native=fall_frames(candidate)
 assert reference['fps']==30 and candidate['fps']!=30
 ref_origin=ref[0][0]['position'][1];origin=native[0][0]['position'][1]
 # The unchanged reference must still consume the authored 30,10,10... steps.
 for index,pair in enumerate(ref):
  assert abs((ref_origin-pair[1]['position'][1])-(30+10*index))<.001
 samples=[];elapsed=0
 for pair in native:
  row=pair[1];elapsed+=row['delta'];distance=origin-row['position'][1]
  assert row['delta']>=0 and math.isfinite(distance)
  expected=900*min(elapsed,1/30)+300*max(0,elapsed-1/30)
  samples.append(dict(time=elapsed,distance=distance,error=abs(distance-expected)))
 max_error=max(s['error']for s in samples)
 assert max_error<.02,('Native impulse integration mismatch',candidate['fps'],max_error)
 matched=[];sampling_bound=max(900*v[1]['delta']for v in native)+.02
 for index,pair in enumerate(ref):
  t=(index+1)/30
  if t>elapsed:break
  nearest=min(samples,key=lambda s:abs(s['time']-t));distance=ref_origin-pair[1]['position'][1]
  assert abs(nearest['distance']-distance)<=sampling_bound
  matched.append(dict(reference_time=t,reference_distance=distance,native_time=nearest['time'],native_distance=nearest['distance']))
 assert len(matched)>=5,'Too few shared authored boundaries'
 fresh=len({pair[1]['position'][1]for pair in native})
 assert fresh>=len(native)*.9,'The falling pose is still held between updates'
 return dict(passed=True,fps=candidate['fps'],qa=candidate['qa'],reference_qa=reference['qa'],
  coherent_frames=len(native),fresh_positions=fresh,max_distance_error=max_error,matched_boundaries=matched,
  scope='Initial fall velocity and authored impulse only; death placement remains unverified.')

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--reference',type=Path,required=True);p.add_argument('--candidates',type=Path,nargs='+',required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 reference=next(r for r in json.loads(a.reference.read_text())['results']if r['fps']==30)
 cases=[r for path in a.candidates for r in json.loads(path.read_text())['results']if r['fps']!=30]
 assert cases
 rows=[validate(reference,r)for r in cases];a.output.write_text(json.dumps(dict(passed=True,results=rows),indent=2))
 print(json.dumps(dict(passed=len(rows),cases=[dict(fps=r['fps'],frames=r['coherent_frames'],error=r['max_distance_error'])for r in rows])))
