"""QA metadata contract; does not use host sin as the guest oracle."""
from pathlib import Path
import struct,json,collections
from fractions import Fraction as F
P=Path(__file__).resolve().parent
W=struct.Struct('<13Q12IfI96sQII12sI4Q4IQ6IQ');assert W.size==376
N='sequence creation_frame frame serial handle job payload texture batch quad buffer producer_caller quad_caller kind status age mode packed_arg batch_alpha_bits first count vertex_count entry fpcr version progress tick vertices index_buffer index_first index_count indices reserved'.split()
def bits(f):return struct.unpack('<I',struct.pack('<f',f))[0]
def fl(b):return struct.unpack('<f',struct.pack('<I',b))[0]
rows=[]
for v in W.iter_unpack((P/'fixture/records-1.bin').read_bytes()):
 r=dict(zip(N,v[:33]));r.update(vertices=v[27],indices=v[31],source_vertices=list(v[33:37]),source_alpha_bits=list(v[37:41]),sine_backend=v[41],loaded_age=v[42],used_age=v[43],stored_age=v[44],fromint_bits=v[45],theta_bits=v[46],sine_bits=v[47],texture_id=v[48]);rows.append(r)
assert len(rows)==9600 and all(r['sequence']==n+1 for n,r in enumerate(rows))
groups=collections.defaultdict(dict)
for r in rows:
 assert r['version']==2 and not r['status']and r['creation_frame']==r['frame']and r['mode']==2 and r['sine_backend']==0x70054f6928
 assert r['producer_caller']==0x70000737d0
 assert r['texture_id']==0x7777
 assert r['fromint_bits']==bits(float(r['used_age']))
 # Same recorded Source multiplication/division boundaries, no sine substitution.
 theta=bits(fl(bits(float(r['used_age'])*fl(0x40c90fdb)))/110.);assert r['theta_bits']==theta
 alpha=int(fl(bits(fl(bits(abs(fl(r['sine_bits']))*178.5))+76.5)))
 assert r['packed_arg']==(0xffffff00|alpha)
 g=groups[r['serial']];assert r['kind']not in g;g[r['kind']]=r
for g in groups.values():
 assert set(g)=={0,1,2}
 producer,pack,submit=[g[k]for k in(0,1,2)]
 for r in(pack,submit):
  assert r['quad_caller']==0x7000073908 and r['count']==4 and r['index_count']==6
  for key in['frame','serial','handle','job','payload','texture','packed_arg','loaded_age','used_age','stored_age','fromint_bits','theta_bits','sine_bits']:assert r[key]==producer[key],key
  assert r['source_alpha_bits']==[bits(float(r['packed_arg']&255)/255.)]*4
 assert pack['reserved']==24 and submit['reserved']==24
 assert submit['entry']in(0x2de4c0,0x2de360)
 for k,uv in enumerate([(0.,0.),(0.,1.),(1.,1.),(1.,0.)]):assert struct.unpack_from('<2f',submit['vertices'],k*24+16)==uv
 assert pack['vertices']==submit['vertices']and pack['source_alpha_bits']==submit['source_alpha_bits']and pack['source_vertices']==submit['source_vertices']
 assert len(set(pack['source_vertices']))==4
 assert struct.unpack('<6H',submit['indices'])==tuple(submit['first']+i for i in(0,1,2,2,3,0))
r=dict(passed=True,wire_size=W.size,records=len(rows),producer_pack_submit_groups=len(groups),ring_wraps=len(rows)//4096,age0_groups=sum(g[0]['used_age']==0 for g in groups.values()),backend='actual trampoline target recorded; fixture import result opaque, no guest sine parity claim')
(P/'wire-test-result.json').write_text(json.dumps(r,indent=2));print(json.dumps(r))
