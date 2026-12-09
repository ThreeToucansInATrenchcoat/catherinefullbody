from pathlib import Path
import struct,json
from wire376 import W,Wire,decode,Fatal,Rejected
P=Path(__file__).resolve().parent;raw=(P/'fixture/records-1.bin').read_bytes();rows=list(W.iter_unpack(raw));assert len(rows)==9600
for v in rows:decode(v)
controls=[]
def reject(name,slot,value):
 v=list(next(v for v in rows if v[13]==2));v[slot]=value
 try:decode(tuple(v))
 except Fatal:controls.append(name)
 else:raise AssertionError(name)
reject('old-wire-version',24,1);reject('wrong-stride',32,16);reject('status',14,1);reject('solid-submit',22,0x2de7e0);reject('unknown-backend',41,0x70054f6929);reject('frame-change',2,123);reject('bad-vertex-count',21,0)
class Fake:
 def __init__(self,end=3):self.end=end;self.epoch=2;self.fault=0;self.moving=False
 def q(self,a):
  if a==1:return self.epoch
  if a==2:return self.end
  if a==3:return self.fault
  raise AssertionError(a)
 def read(self,a,n):
  if self.moving:self.epoch+=2
  slot=(a-1000)//376;return b''.join(raw[((slot+i)-1)*376:(slot+i)*376]for i in range(n//376))
symbols={'qa_load_icon_epoch':1,'qa_load_icon_sequence':2,'qa_load_icon_faults':3,'qa_load_icon_samples':1000}
p=Fake();w=Wire(p,symbols.__getitem__);assert len(w.read()['records'])==3 and w.after==3;assert not w.read()['records'];controls.append('complete-drain')
for name,config,exc in [('gap',dict(end=4097),Fatal),('fault',dict(fault=1),Fatal),('odd',dict(epoch=1),Rejected),('changed',dict(moving=True),Rejected)]:
 p=Fake()
 for k,v in config.items():setattr(p,k,v)
 w=Wire(p,symbols.__getitem__)
 try:w.read()
 except exc:assert w.after==0;controls.append(name)
 else:raise AssertionError(name)
# Actual fixture stream wraps more than twice; per-slot sequences are checked.
assert rows[-1][0]==9600 and max(v[0]for v in rows)==9600
(P/'reader-result.json').write_text(json.dumps(dict(passed=True,wire=376,version=2,records=len(rows),controls=controls),indent=2));print(controls)
