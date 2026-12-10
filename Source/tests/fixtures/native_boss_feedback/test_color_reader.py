from pathlib import Path
import json,struct
from reader192 import decode,analyze,WIRE,NAMES
D=Path(__file__).resolve().parent
rows=decode((D/'decision-1.bin').read_bytes());g=next(r for r in rows if r['kind']==3);s=next(r for r in rows if r['kind']==4 and r['producer_serial']==g['producer_serial'])
def wire(rr):return b''.join(WIRE.pack(*(r[k]for k in NAMES))for r in rr)
base=[dict(g),dict(s)];base[0]['sequence']=1;base[1]['sequence']=2
assert analyze(wire(base))['color_sink_records']==1
checks=[]
def bad(name,change):
 r=[dict(x)for x in base];change(r)
 try:analyze(wire(r))
 except ValueError:checks.append(name);return
 raise AssertionError(name)
bad('source-f32-edited',lambda r:r[1].update(current=r[1]['current']^1))
bad('wrong-model',lambda r:r[1].update(effect=0))
bad('wrong-parent',lambda r:r[1].update(stage=0x7000195ea4))
bad('wrong-setter',lambda r:r[1].update(world=0x70001ab299))
bad('wrong-thread',lambda r:r[1].update(thread=r[1]['thread']+1))
bad('wrong-frame',lambda r:r[1].update(frame=r[1]['frame']+(1<<32)))
bad('gain-result-edit',lambda r:r[1].update(returned=r[1]['returned']^1))
bad('dirty-cleared',lambda r:r[1].update(packet=r[1]['packet'][:16]+bytes(4)+r[1]['packet'][20:]))
bad('invented-color-decision',lambda r:r[1].update(qualified=1))
bad('missing-gain',lambda r:r.pop(0))
(D/'color-reader-controls.json').write_text(json.dumps({'passed':True,'checks':checks},indent=2));print('PASS',len(checks))
