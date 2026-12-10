from pathlib import Path
import struct,json,copy
from reader192 import WIRE,NAMES,decode,analyze
D=Path(__file__).resolve().parent
raw=(D/'decision-1.bin').read_bytes();rows=[dict(zip(NAMES,r))for r in WIRE.iter_unpack(raw)];base=rows[:3];assert [x['kind']for x in base]==[0,1,2]and base[1]['qualified']
def wire(rr):return b''.join(WIRE.pack(*(r[n]for n in NAMES))for r in rr)
def bad(name,modify):
 r=copy.deepcopy(base);modify(r)
 try:analyze(wire(r))
 except ValueError:return dict(name=name,rejected=True)
 raise AssertionError('Accepted '+name)
checks=[]
checks.append(bad('gap',lambda r:r[1].update(sequence=99)))
checks.append(bad('unknown-version',lambda r:r[0].update(validity=0x200)))
checks.append(bad('bad-qualified-enum',lambda r:r[1].update(qualified=2)))
checks.append(bad('unqualified-changed',lambda r:r[1].update(qualified=0,returned=r[1]['original']+1)))
def changed_p0(r):
 for n in(1,2):r[n]['returned']+=1
 p=bytearray(r[2]['packet']);struct.pack_into('<I',p,8,r[2]['returned']);r[2]['packet']=bytes(p)
checks.append(bad('p0-one-ULP',changed_p0))
checks.append(bad('NaN-coordinate',lambda r:r[1].update(elapsed_bits=0x7ff8000000000000)))
checks.append(bad('wrong-captured-current',lambda r:r[1].update(current=r[1]['current']+1)))
checks.append(bad('wrong-Source-gain',lambda r:r[1].update(gain=0x3f000000)))
checks.append(bad('packet-byte24',lambda r:r[2].update(packet=r[2]['packet'][:24]+b'\1'+r[2]['packet'][25:])))
checks.append(bad('wire-tail',lambda r:r[2].update(packet=r[2]['packet'][:27]+b'\1')))
checks.append(bad('missing-producer',lambda r:r.pop(0)))
checks.append(bad('missing-helper',lambda r:r.pop(1)))
checks.append(bad('missing-packet',lambda r:r.pop(2)))
checks.append(bad('wrong-packet-thread',lambda r:r[2].update(thread=r[2]['thread']+1)))
checks.append(bad('wrong-packet-owner',lambda r:r[2].update(owner=r[2]['owner']+8)))
checks.append(bad('wrong-provenance',lambda r:r[1].update(embedded_flags=r[1]['embedded_flags']+1)))
checks.append(bad('wrong-packet-RGBA',lambda r:r[2].update(packet=r[2]['packet'][:20]+bytes(4)+r[2]['packet'][24:])))
try:decode(raw[:-1])
except ValueError:checks.append(dict(name='partial-wire',rejected=True))
else:raise AssertionError('partial accepted')
assert analyze(wire(base))['qualified_pairs']==1
(D/'reader-controls.json').write_text(json.dumps({'passed':True,'checks':checks},indent=2));print('PASS',len(checks))
