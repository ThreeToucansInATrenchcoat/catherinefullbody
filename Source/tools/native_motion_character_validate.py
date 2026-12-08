"""Compare coherent ordinary-character clip clocks and native falling steps."""
from pathlib import Path
import argparse,collections,json,statistics,math

def inspect(report):
 assert report['coherent_missed']==0,'Coherent character records were lost'
 identities={(r['actor'],r['model']):tuple(r['ids'])for r in report['samples']if r['ids'][0]!=0xffffffff}
 pairs=collections.defaultdict(dict);owners=collections.defaultdict(list)
 for row in report['coherent']:
  identity=(row['actor'],row['model'])
  if identity not in identities:continue
  pairs[(*identity,row['frame'])][row['event']]=row
  if row['event']==1:owners[identity].append(row)
 fall_errors=[];fresh_falls=0
 for pair in pairs.values():
  if 0 not in pair or 1 not in pair:continue
  a,b=pair[0],pair[1]
  if a['state']==b['state']==0x801 and a['clip']['id']==b['clip']['id']==20 and a['delta']>0:
   expected=a['fall_step']*(a['delta']*30 if report['fps']>30 else 1)
   error=abs(a['position'][1]-b['position'][1]-expected)
   fall_errors.append(error);fresh_falls+=a['position']!=b['position']
 actions=collections.defaultdict(list)
 for identity in identities:
  complete=[pair for key,pair in pairs.items()if key[:2]==identity and 0 in pair and 1 in pair]
  active=[];previous_state=None;started=False
  for pair in complete:
   a,b=pair[0],pair[1]
   if b['state']in (0x2001,0x10001):
    if not active:started=previous_state is not None and previous_state!=b['state']
    active.append(pair)
   elif active:
    state=active[0][1]['state'];origin=active[0][0]['position'];end=b['position']
    if started and b['state']==0 and all(x[1]['state']==state for x in active):
     distance=math.dist(origin,end);elapsed=0;endpoint_time=None
     for x in active+[pair]:
      elapsed+=x[1]['delta']
      if endpoint_time is None and math.dist(x[1]['position'],end)<.01:endpoint_time=elapsed
     if state==0x10001 or abs(distance-150)<.01:
      actions[state].append(dict(duration=sum(x[1]['delta']for x in active),distance=distance,endpoint_time=endpoint_time,
       positions=len({tuple(x[1]['position'])for x in active+[pair]}),
       max_turn_root_error=max(math.dist(origin,x[1]['position'])for x in active)))
    active=[]
   previous_state=b['state']
 values=collections.defaultdict(list);fresh=collections.Counter();observed=set()
 for identity,rows in owners.items():
  segments=[];segment=[];elapsed=0
  for row in rows:
   key=(row['state'],row['clip']['id'])
   observed.add(key)
   if segment and (key!=(segment[-1][0]['state'],segment[-1][0]['clip']['id'])or row['frame']!=segment[-1][0]['frame']+1 or row['clip']['elapsed']<segment[-1][0]['clip']['elapsed']):
    segments.append(segment);segment=[];elapsed=0
   elapsed+=row['delta'];segment.append((row,elapsed))
  if segment:segments.append(segment)
  for segment in segments:
   if len(segment)<8:continue
   (first,ta),(last,tb)=segment[2],segment[-3]
   duration=tb-ta;clip=last['clip']['elapsed']-first['clip']['elapsed']
   if duration<.4 or clip<.1:continue
   key=(*identities[identity],first['state'],first['clip']['id'])
   values[key].append(clip/duration)
   fresh[key]+=len({r['clip']['elapsed']for r,t in segment})
 return dict(actions=dict(actions),rates={k:dict(rate=statistics.median(v),segments=len(v),fresh_clip_times=fresh[k])for k,v in values.items()},
             falling_frames=len(fall_errors),fresh_falls=fresh_falls,max_fall_error=max(fall_errors)if fall_errors else None,
             observed_states=sorted(observed))

def validate(reference,candidate):
 assert reference['fps']==30 and candidate['fps']>30
 r,n=inspect(reference),inspect(candidate);rows=[]
 for key in sorted(r['rates'].keys()&n['rates'].keys()):
  a,b=r['rates'][key],n['rates'][key];error=abs(b['rate']/a['rate']-1)
  rows.append(dict(model_ids=key[:4],state=key[4],clip=key[5],reference=a,native=b,relative_error=error,passed=error<.05))
 assert rows,'No shared continuously observed ordinary-character clips'
 action_rows=[]
 for state in (0x10001,0x2001):
  a,b=r['actions'].get(state,[]),n['actions'].get(state,[])
  assert len(a)>=5 and len(b)>=5,('Insufficient complete short actions',state,len(a),len(b))
  metric='endpoint_time'if state==0x2001 else 'duration'
  reference_time=statistics.median(x[metric]for x in a);native_time=statistics.median(x[metric]for x in b)
  okay=abs(reference_time-native_time)<1/30+.005
  if state==0x10001:okay=okay and all(x['max_turn_root_error']<.01 for x in a+b)
  else:okay=okay and statistics.median(x['positions']for x in b)>2*statistics.median(x['positions']for x in a)
  action_rows.append(dict(state=state,reference_count=len(a),native_count=len(b),reference_time=reference_time,native_time=native_time,passed=okay))
 fall_ok=all(x['falling_frames']>=20 and x['max_fall_error']<.03 and x['fresh_falls']==x['falling_frames']for x in (r,n))
 return dict(passed=fall_ok and all(x['passed']for x in rows+action_rows),results=rows,short_actions=action_rows,
  reference_fall={k:v for k,v in r.items()if k not in('rates','actions')},native_fall={k:v for k,v in n.items()if k not in('rates','actions')},
  qa=[reference['qa'],candidate['qa']],scope='Naturally observed ordinary-character states and fall velocity; unobserved actions remain separate.')

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--reference',type=Path,required=True);p.add_argument('--candidate',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 result=validate(json.loads(a.reference.read_text()),json.loads(a.candidate.read_text()))
 a.output.write_text(json.dumps(result,indent=2));print(json.dumps(dict(passed=result['passed'],compared=len(result['results']),short_actions=result['short_actions'],reference_fall=result['reference_fall'],native_fall=result['native_fall'])))
 if not result['passed']:raise SystemExit(1)
