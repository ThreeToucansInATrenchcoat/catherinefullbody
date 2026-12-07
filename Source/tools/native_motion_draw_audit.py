"""Summarize exact native C3 submissions and flag spacing candidates for review."""
from pathlib import Path
import argparse
import collections
import json
import math
import struct

RECORD=struct.Struct('<7Q32f')

def inspect(path):
    counts=collections.Counter();frames=collections.Counter();modified=0;rows=0;clock_on=0
    last_frame=None;current=collections.defaultdict(set);candidates=[];minima={};maxima=collections.Counter();trailer=0
    def finish(frame):
        if frame is None:return
        by_geometry=collections.Counter()
        for (geometry,basis,x,z),ys in current.items():
            by_geometry[geometry]+=len(ys)
            ordered=sorted(ys)
            for lo,hi in zip(ordered,ordered[1:]):
                gap=hi-lo
                if gap>.001:
                    minima[geometry]=min(minima.get(geometry,math.inf),gap)
                    if gap<130 and len(candidates)<200:
                        candidates.append(dict(frame=frame,geometry=hex(geometry),gap=gap,column=[x,z],heights=[lo,hi]))
        maxima.update({g:max(0,n-maxima[g])for g,n in by_geometry.items()})
    with path.open('rb')as source:
        while blob:=source.read(RECORD.size):
            if len(blob)!=RECORD.size:
                # The hidden QA process can retire before CRT output buffering
                # flushes its final record. Never treat a partial row as data.
                trailer=len(blob);break
            magic,route,frame,clock,geometry,identity,address,*values=RECORD.unpack(blob)
            assert magic==0x314e4f49544f4d52 and route==3,(magic,route)
            raw=values[:16];rendered=values[16:];rows+=1;counts[geometry]+=1;frames[frame]+=1
            modified+=raw!=rendered;clock_on+=bool(clock&0x80000000)
            if last_frame!=frame:finish(last_frame);current.clear();last_frame=frame
            # Unit rigid roots are useful block candidates. Different geometry,
            # orientation or scale must never be collapsed into a single column.
            basis=tuple(round(rendered[i],3)for i in (0,1,2,4,5,6,8,9,10))
            norms=[math.sqrt(sum(rendered[r*4+c]**2 for r in range(3)))for c in range(3)]
            if all(abs(n-1)<.001 for n in norms):
                x,y,z=(rendered[i]for i in (3,7,11))
                current[(geometry,basis,round(x,1),round(z,1))].add(y)
    finish(last_frame)
    report=dict(trace=str(path),records=rows,draw_frames=len(frames),changed_from_native=modified,
        interpolation_clock_on=clock_on,trailing_incomplete_bytes=trailer,
        geometries=[dict(geometry=hex(g),records=n,max_instances=maxima[g],minimum_same_geometry_gap=minima.get(g))for g,n in counts.most_common()],
        spacing_candidates=candidates,
        spacing_status='Candidates need geometry/physical-state review; they are not automatically block overlaps.')
    assert rows,'No native draw submissions captured'
    path.with_suffix('.json').write_text(json.dumps(report,indent=2))
    print(json.dumps({k:v for k,v in report.items()if k not in ('geometries','spacing_candidates')}))
    print('Geometries',len(counts),'spacing candidates',len(candidates))
    return report

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('trace',type=Path);inspect(parser.parse_args().trace)
