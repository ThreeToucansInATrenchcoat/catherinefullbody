"""Compare coherent landing walk publications at matching SDK animation phases.

The publication callback sees the clock before the SDK consumes this frame's
delta. Verify that ordering from adjacent samples before comparing phases.
"""
from pathlib import Path
import argparse,json,math,statistics

def measure(row):
 unique={s['phase']['frame']:s['phase']for s in row['samples']if s.get('phase')and s['phase']['clip']['id']==21}
 values=sorted(unique.values(),key=lambda p:p['frame']);assert len(values)>=10
 errors=[abs(b['clip']['elapsed']-a['clip']['elapsed']-a['delta'])for a,b in zip(values,values[1:])if b['frame']==a['frame']+1]
 assert len(errors)>=8 and max(errors)<.000002,('Clock ordering changed',errors)
 assert all(math.dist(p['component'],p['published'])<.001 for p in values)
 for p in values:p['completed_phase']=p['clip']['elapsed']+p['delta']
 distance=sum(math.dist(a['component'],b['component'])for a,b in zip(values,values[1:]));duration=values[-1]['completed_phase']-values[0]['completed_phase']
 return values,dict(poses=len(values),units_per_animation_second=distance/duration,maximum_clock_order_error=max(errors))

def validate(report):
 results=[]
 for level in sorted({r['level']for r in report['observations']}):
  cases=[r for r in report['observations']if r['level']==level]
  ref=next(r for r in cases if r['fps']==30);native=next(r for r in cases if r['fps']==240)
  a,am=measure(ref);b,bm=measure(native);assert bm['poses']>am['poses']*2
  errors=[]
  for pose in b:
   t=pose['completed_phase']
   if a[0]['completed_phase']<=t<=a[-1]['completed_phase']:
    sample=min(a,key=lambda p:abs(p['completed_phase']-t));errors.append(math.dist(pose['component'],sample['component']))
  assert errors and max(errors)<20,('More than one authored movement step at matching animation phase',level,max(errors))
  relative=abs(bm['units_per_animation_second']/am['units_per_animation_second']-1);assert relative<.05,(level,relative)
  results.append(dict(level=level,passed=True,reference=am,native=bm,rate_error=relative,phase_position_error_median=statistics.median(errors),phase_position_error_max=max(errors)))
 return dict(passed=True,results=results,scope='Observed landing walk publications only; input-to-stop latency, other actions and natural story paths remain separate.')
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--levels',required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 d=json.loads(a.source.read_text());levels=set(map(int,a.levels.split(',')));d['observations']=[r for r in d['observations']if r['level']in levels]
 report=validate(d);report['source']=str(a.source);a.output.write_text(json.dumps(report,indent=2));print(json.dumps(report))
