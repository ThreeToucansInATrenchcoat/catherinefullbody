"""Compare observed live boss clip rates; unobserved phases stay unverified."""
from pathlib import Path
from types import SimpleNamespace
import argparse
import collections
import json
import statistics
import native_motion_actor_probe as qa
ROOT=Path(__file__).resolve().parents[2]

def rates(report):
    segments=[];current=[]
    for row in report['samples']:
        c=row['clip']
        if not c:continue
        if current:
            p=current[-1]
            if row['actor']!=p['actor']or c['id']!=p['clip']['id']or c['elapsed']<p['clip']['elapsed']or row['t']-p['t']>.08:
                segments.append(current);current=[]
        current.append(row)
    if current:segments.append(current)
    values=collections.defaultdict(list)
    for rows in segments:
        if len(rows)<5:continue
        # Drop a boundary sample and compare over a long enough live interval.
        a,b=rows[1],rows[-2];elapsed=b['clip']['elapsed']-a['clip']['elapsed'];wall=b['t']-a['t']
        if wall>.3 and elapsed>.1:values[a['clip']['id']].append(elapsed/wall)
    return {str(k):statistics.median(v)for k,v in values.items()}

def run(args):
    output=args.output;output.parent.mkdir(parents=True,exist_ok=True);rows=[]
    for level in map(int,args.levels.split(',')):
        reports=[]
        for fps in (30,240):
            case=SimpleNamespace(assets_pak=args.assets_pak,exe=args.exe,level=level,fps=fps,seconds=args.seconds,autoplay=not getattr(args,'no_autoplay',False))
            reports.append(qa.run(case))
        reference,candidate=map(rates,reports);shared=reference.keys()&candidate.keys();failures=[]
        for clip in shared:
            if abs(reference[clip]-candidate[clip])>max(.05,reference[clip]*.05):failures.append(dict(clip=clip,reference=reference[clip],candidate=candidate[clip]))
        row=dict(level=level,reference_rates=reference,native_rates=candidate,compared_clips=sorted(shared),failures=failures,
                 qa=[r['qa']for r in reports],actors=[r['actors']for r in reports],
                 status='observed clip rates matched; other phases unverified'if shared and not failures else 'follow-up required')
        rows.append(row);output.write_text(json.dumps(rows,indent=2));print(json.dumps(row),flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe');p.add_argument('--levels',default='10203,10303,10402,10503,10604,10705,10801,10802,10905,10906,11001,11002,11003,11004');p.add_argument('--seconds',type=float,default=25);p.add_argument('--no-autoplay',action='store_true');p.add_argument('--output',type=Path,default=ROOT/'Build/native-motion/boss-matrix.json');run(p.parse_args())
