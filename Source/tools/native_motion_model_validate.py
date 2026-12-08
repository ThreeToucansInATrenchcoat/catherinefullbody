"""Compare continuously advancing authored model clips; retain stopped end poses."""
from pathlib import Path
import argparse,collections,gzip,json,statistics

def load(path):
 return json.loads(gzip.decompress(path.read_bytes())if path.suffix=='.gz'else path.read_text())

def rates(report):
 assert report['coherent_missed']==0,'Common-model observations were lost'
 owners=collections.defaultdict(dict)
 for row in report['samples']:owners[row['model'],tuple(row['ids'])][row['frame']]=row
 values=collections.defaultdict(list)
 for (model,ids),frames in owners.items():
  if ids[0]==0xffffffff:continue  # These need resource-path identity before a cross-run match.
  segments=[];segment=[];time=0
  for row in sorted(frames.values(),key=lambda r:r['frame']):
   if not row['clip']:continue
   # Reaching an authored held endpoint is not slow animation. Keep that
   # lifecycle separate from the preceding continuously advancing interval.
   if segment and (row['clip']['id']!=segment[-1][0]['clip']['id']or row['clip']['elapsed']<=segment[-1][0]['clip']['elapsed']or row['frame']!=segment[-1][0]['frame']+1):
    segments.append(segment);segment=[];time=0
   time+=row['delta'];segment.append((row,time))
  if segment:segments.append(segment)
  for segment in segments:
   if len(segment)<8:continue
   (a,ta),(b,tb)=segment[2],segment[-3];duration=tb-ta;advance=b['clip']['elapsed']-a['clip']['elapsed']
   if duration>.4 and advance>.1:values[ids,a['clip']['id']].append(dict(rate=advance/duration,frames=len(segment)))
 return {k:dict(rate=statistics.median(x['rate']for x in v),segments=len(v),frames=sum(x['frames']for x in v))for k,v in values.items()}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--input',type=Path,required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--expected-levels');a=p.parse_args()
 cases=load(a.input)['results'];cases=[load(Path(r['artifact']))if 'artifact'in r else r for r in cases];results=[]
 if a.expected_levels:
  expected=set(map(int,a.expected_levels.split(',')));assert {r['level']for r in cases}==expected,'An expected scene was not captured'
  assert all(any(r['level']==level and r['fps']==fps for r in cases)for level in expected for fps in(30,240)),'A reference or native scene capture is missing'
 for level in sorted({r['level']for r in cases}):
  reference=next(r for r in cases if r['level']==level and r['fps']==30);native=next(r for r in cases if r['level']==level and r['fps']>30)
  r,n=rates(reference),rates(native)
  for key in sorted(r.keys()&n.keys()):
   error=abs(n[key]['rate']/r[key]['rate']-1)
   fresh=n[key]['frames']>2*r[key]['frames']
   results.append(dict(level=level,model_ids=key[0],clip=key[1],reference=r[key],native=n[key],relative_error=error,passed=error<.05 and fresh))
 assert results,'No matching continuously advancing authored model clips'
 result=dict(passed=all(r['passed']for r in results),results=results,scope='Observed continuously advancing model clips; stopped endpoints, root motion and unobserved phases remain separate.')
 a.output.write_text(json.dumps(result,indent=2));print(json.dumps(dict(passed=result['passed'],compared=len(results),max_relative_error=max(r['relative_error']for r in results),failures=[r for r in results if not r['passed']])))
 if not result['passed']:raise SystemExit(1)
