"""Run independent real-input field comparisons; loading alone is not acceptance."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,math,time
from native_motion_field_compare import run,ROOT

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--assets-pak',type=Path,required=True)
    p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe')
    p.add_argument('--levels',default='all')
    p.add_argument('--output',type=Path,required=True)
    a=p.parse_args()
    catalog=json.loads((ROOT/'Build/native-motion/inventory.json').read_text())['destinations']
    levels=[r for r in catalog if r['kind']in(2,3)]
    if a.levels!='all':
        requested=set(map(int,a.levels.split(',')));levels=[r for r in levels if r['id']in requested]
    results=[]
    for target in levels:
        row=dict(id=target['id'],label=target['label'],results=[])
        try:
            for fps in (30,240):
                value=run(SimpleNamespace(exe=a.exe,assets_pak=a.assets_pak,script_cameras=True),target['id'],fps)
                # Full traces are retained by the per-case tool. Keep this index compact.
                row['results'].append({k:v for k,v in value.items()if k not in('samples','stand_samples')})
            ref,native=row['results']
            assert ref['distinct_published']>2,'Reference input did not move Vincent'
            assert native['distinct_published']>ref['distinct_published']*2,'Native publication stayed on the authored cadence'
            distance=math.dist(ref['after']['position'],native['after']['position'])
            assert distance<20,('Endpoint differs beyond one authored input tick',distance)
            row.update(passed=True,endpoint_distance=distance,
                scope='Manual stand/walk publication; story paths, camera curves and other actions remain separate')
        except Exception as error:
            row.update(passed=False,error=repr(error))
        results.append(row)
        a.output.write_text(json.dumps(dict(results=results),indent=2))
        print(json.dumps({k:v for k,v in row.items()if k!='results'}),flush=True)
    passed=sum(r['passed']for r in results)
    print(f'Field stand/walk comparisons: {passed}/{len(results)} passed.',flush=True)
    if passed!=len(results):raise SystemExit(1)
