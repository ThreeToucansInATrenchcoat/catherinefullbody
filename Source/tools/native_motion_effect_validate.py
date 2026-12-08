"""Compare complete live boss fade curves with the authored 30 FPS run."""
import argparse
import collections
import json
from pathlib import Path

def curves(report):
    groups=collections.defaultdict(list)
    for row in report['samples']:groups[row['owner']].append(row)
    runs=[]
    for rows in groups.values():
        run=[]
        for row in rows:
            if run and (row['elapsed']<=run[-1]['elapsed']or row['target']!=run[-1]['target']):
                runs.append(run);run=[]
            run.append(row)
        if run:runs.append(run)
    good=[]
    for run in runs:
        duration=run[0]['duration']
        if not run or run[0]['elapsed']>.04 or run[-1]['elapsed']<duration-1e-5:continue
        if any(max(abs(a-b)for a,b in zip(left['colour'],right['before']))>1e-5 for left,right in zip(run,run[1:])):continue
        if max(abs(a-b)for a,b in zip(run[0]['before'],run[0]['target']))<.1:continue
        good.append(run)
    return good

def validate(reference,candidate):
    assert reference['fps']==30
    assert candidate['native_updates']>0
    refs=curves(reference);runs=curves(candidate);assert refs and runs
    compared=boundaries=0
    for run in runs:
        matching=[r for r in refs if abs(r[0]['duration']-run[0]['duration'])<1e-5 and r[0]['target']==run[0]['target'] and max(abs(a-b)for a,b in zip(r[0]['before'],run[0]['before']))<1e-4]
        assert matching,('missing reference curve',run[0])
        ref=matching[0]
        for row in ref:
            t=row['elapsed']
            left=[r for r in run if r['elapsed']<=t+1e-7]
            right=[r for r in run if r['elapsed']>=t-1e-7]
            if not right:assert t>=run[-1]['duration']-1e-5;right=[run[-1]]
            a=left[-1]['colour']if left else run[0]['before'];b=right[0]['colour']
            # The native curve is monotonic between neighboring observations.
            # Every exact authored boundary must lie inside that observed range.
            for value,x,y in zip(row['colour'],a,b):assert min(x,y)-2e-5<=value<=max(x,y)+2e-5,(t,value,x,y)
            boundaries+=1
        assert len(run)>len(ref)*2
        compared+=1
    return dict(passed=True,complete_native_curves=compared,authored_boundaries=boundaries,
                reference_updates=reference['observed_updates'],native_updates=candidate['native_updates'])

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('reference',type=Path);p.add_argument('candidate',type=Path);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
    result=validate(json.loads(a.reference.read_text()),json.loads(a.candidate.read_text()))
    result.update(reference=str(a.reference),candidate=str(a.candidate))
    a.output.write_text(json.dumps(result,indent=2));print(json.dumps(result))
