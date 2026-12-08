"""Compare actual NPC clip clocks, grouping interleaved observations by owner."""
from pathlib import Path
import argparse,collections,json,statistics

def rates(report):
 values=collections.defaultdict(list)
 for case in report['cases']:
  owners=collections.defaultdict(list)
  for row in case['samples']:
   if row['clip']and row['ids'][0]!=2:owners[(row['owner'],row['model'])].append(row)
  for rows in owners.values():
   segment=[];segments=[]
   for row in rows:
    if segment and(row['clip']['id']!=segment[-1]['clip']['id']or
      row['clip']['elapsed']<segment[-1]['clip']['elapsed']or row['t']-segment[-1]['t']>.15):
     segments.append(segment);segment=[]
    segment.append(row)
   if segment:segments.append(segment)
   for rows in segments:
    if len(rows)<8:continue
    first,last=rows[2],rows[-3];wall=last['t']-first['t'];elapsed=last['clip']['elapsed']-first['clip']['elapsed']
    if wall<1 or elapsed<.1:continue
    key=(case['level'],tuple(first['ids']),first['clip']['id'])
    values[key].append(elapsed/wall)
 return {key:dict(rate=statistics.median(v),segments=len(v))for key,v in values.items()}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--reference',type=Path,required=True);p.add_argument('--candidate',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 reference=rates(json.loads(a.reference.read_text()));candidate=rates(json.loads(a.candidate.read_text()));results=[]
 for key in sorted(reference.keys()&candidate.keys()):
  r,n=reference[key],candidate[key];error=abs(n['rate']/r['rate']-1)
  results.append(dict(level=key[0],model_ids=key[1],clip=key[2],reference=r,native=n,relative_error=error,passed=error<.05))
 assert results,'No shared continuously observed NPC clips'
 passed=all(r['passed']for r in results)
 a.output.write_text(json.dumps(dict(passed=passed,results=results,
  reference=str(a.reference),candidate=str(a.candidate),scope='Observed NPC clip clocks; natural spatial story paths remain separate.'),indent=2))
 print(json.dumps(dict(passed=passed,compared=len(results),maximum_relative_error=max(r['relative_error']for r in results))))
 if not passed:raise SystemExit(1)
