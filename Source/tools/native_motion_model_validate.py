"""Compare continuously advancing authored model clips; retain stopped end poses."""
from pathlib import Path
import argparse,collections,gzip,json,statistics

def load(path):
 return json.loads(gzip.decompress(path.read_bytes())if path.suffix=='.gz'else path.read_text())

# These filename resources were identified in ordinary title startup. They can
# remain alive while a requested scene loads; their clips cannot establish that
# another scene animated. Numeric/other filename identities remain unchanged.
TITLE_RESOURCES = frozenset({
 'title/title_filter.gmd', 'field/bg/e_f091_001.gmd',
 'field/obj/e_m091_008.gmd',
 *(f'field/obj/m091_{i:03}.gmd' for i in (1,2,3,4,5,7,9,10,11,12)),
})

def rates(report):
 assert report['coherent_missed']==0,'Common-model observations were lost'
 assert report.get('resource_missed',0)==0,'Model resource identity observations were lost'
 resources={}
 for resource in report.get('resources',[]):
  if resource['kind']!=3 or not resource['serial'] or not resource['path']:continue
  identity=(resource['model'],resource['path'])
  assert resource['serial']not in resources or resources[resource['serial']]==identity,'Conflicting model resource identities'
  resources[resource['serial']]=identity
 owners=collections.defaultdict(dict)
 for row in report['samples']:
  ids=tuple(row['ids']);serial=row.get('resource_serial',0)
  if ids[0]==0xffffffff:
   if not serial:continue  # Older captures retain anonymous models as discovery.
   assert serial in resources and resources[serial][0]==row['model'],'Filename model lacks a completed binding for its lifetime'
   path=resources[serial][1]
   if report['level']!=0 and path.replace('\\','/').lower()in TITLE_RESOURCES:continue
   ids=('path',path)
  owners[row['model'],ids,serial][row['frame']]=row
 values=collections.defaultdict(list)
 for (model,ids,serial),frames in owners.items():
  segments=[];segment=[];time=0
  for row in sorted(frames.values(),key=lambda r:r['frame']):
   if not row['clip']:continue
   # Reaching an authored held endpoint is not slow animation. Keep that
   # lifecycle separate from the preceding continuously advancing interval.
   if segment and (row['clip']['id']!=segment[-1][0]['clip']['id']or row['clip']['elapsed']<=segment[-1][0]['clip']['elapsed']or row['frame']!=segment[-1][0]['frame']+1):
    segments.append(segment);segment=[];time=0
   # The SDK consumes the preceding publication's elapsed clock. The current
   # global clock is published after that advance, so assigning it backwards
   # can turn a loader stall into a spurious animation-speed mismatch.
   if segment:time+=segment[-1][0]['delta']
   segment.append((row,time))
  if segment:segments.append(segment)
  for segment in segments:
   if len(segment)<8:continue
   (a,ta),(b,tb)=segment[2],segment[-3];duration=tb-ta;advance=b['clip']['elapsed']-a['clip']['elapsed']
   if duration>.4 and advance>.1:values[ids,a['clip']['id']].append(dict(rate=advance/duration,frames=len(segment)))
 return {k:dict(rate=statistics.median(x['rate']for x in v),segments=len(v),frames=sum(x['frames']for x in v))for k,v in values.items()}

def compare_cases(cases,expected_levels=None):
 levels=set(expected_levels) if expected_levels is not None else {r['level']for r in cases}
 results=[];coverage=[]
 for level in sorted(levels):
  references=[r for r in cases if r['level']==level and r['fps']==30]
  natives=[r for r in cases if r['level']==level and r['fps']>30]
  if len(references)!=1 or len(natives)!=1:
   coverage.append(dict(level=level,compared=0,passed=False,reason='One reference and one native capture are required'));continue
  r,n=rates(references[0]),rates(natives[0]);shared=r.keys()&n.keys()
  for key in sorted(shared,key=repr):
   error=abs(n[key]['rate']/r[key]['rate']-1)
   fresh=n[key]['frames']>2*r[key]['frames']
   results.append(dict(level=level,model_ids=key[0],clip=key[1],reference=r[key],native=n[key],relative_error=error,passed=error<.05 and fresh))
  coverage.append(dict(level=level,compared=len(shared),passed=bool(shared) and all(row['passed']for row in results if row['level']==level),reason=None if shared else 'No shared advancing clips; this scene is not accepted'))
 return dict(passed=bool(coverage) and all(r['passed']for r in coverage),levels=coverage,results=results,scope='Observed continuously advancing model clips; stopped endpoints, root motion and unobserved phases remain separate.')

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--input',type=Path,required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--expected-levels');a=p.parse_args()
 cases=load(a.input)['results'];cases=[load(Path(r['artifact']))if 'artifact'in r else r for r in cases]
 expected=set(map(int,a.expected_levels.split(',')))if a.expected_levels else None
 result=compare_cases(cases,expected)
 a.output.write_text(json.dumps(result,indent=2));print(json.dumps(dict(passed=result['passed'],compared=len(result['results']),max_relative_error=max((r['relative_error']for r in result['results']),default=None),failed_levels=[r for r in result['levels']if not r['passed']],failures=[r for r in result['results']if not r['passed']])))
 if not result['passed']:raise SystemExit(1)
