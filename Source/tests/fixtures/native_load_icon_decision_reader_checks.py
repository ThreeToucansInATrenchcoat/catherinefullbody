from pathlib import Path
import struct,json,copy,sys
from native_load_icon_decision_reader import W,decode,Wire,Fatal,Rejected,join
P=Path(__file__).resolve().parent;D=P/'fixture';raw=(D/'decisions-1-1.bin').read_bytes();values=list(W.iter_unpack(raw));valid=[decode(v)for v in values];checks=[]
def reject(name,changes,index=None):
 v=list(values[index if index is not None else next(i for i,r in enumerate(valid)if r['qualified']and r['applied'])])
 for k,x in changes.items():v[k]=x(v[k])if callable(x)else x
 try:decode(v)
 except Fatal:checks.append(name)
 else:raise AssertionError(name)
reject('version',{25:2});reject('status',{26:1});reject('reserved',{27:1});reject('caller',{6:0x70000849d4});reject('missing-provenance',{9:0});reject('ordinal',{10:4});reject('RGB',{12:lambda v:v^0x100});reject('not-applied-result',{22:0,21:0,12:lambda v:v^1});reject('applied-without-qualified',{21:0});reject('decision-frame',{7:lambda v:v+1});reject('source-age',{16:lambda v:v+1});reject('progress',{17:0x7fc00000});reject('qualified-progress-mismatch',{20:0});reject('p0-labeled-applied',{17:0,20:0});reject('decision-no-serial',{8:0})
# p0 no-apply row is synthetic from an actual-qualified row; all other Source
# provenance retained. Mutating its result must refuse even if RGB unchanged.
i=next(i for i,r in enumerate(valid)if r['qualified']);v=list(values[i]);v[17]=v[20]=0;v[22]=0;v[23]=12;v[12]=v[11];assert decode(v)['qualified'];v[12]^=1
try:decode(v)
except Fatal:checks.append('p0-return-edit')
else:raise AssertionError('p0-return-edit')
class Probe:
 def __init__(self):self.epoch=2;self.seq=3;self.fault=0;self.changed=False
 def q(self,a):return{1:self.epoch,2:self.seq,3:self.fault}[a]
 def read(self,a,n):
  if self.changed:self.epoch+=2
  slot=(a-1000)//152;return b''.join(raw[(slot+j-1)*152:(slot+j)*152]for j in range(n//152))
names={'qa_native_load_icon_epoch':1,'qa_native_load_icon_sequence':2,'qa_native_load_icon_faults':3,'qa_native_load_icon_samples':1000}
for name,field,value,exc in[('odd','epoch',1,Rejected),('gap','seq',4097,Fatal),('fault','fault',1,Fatal),('changed','changed',True,Rejected)]:
 p=Probe();setattr(p,field,value);w=Wire(p,names.__getitem__)
 try:w.read()
 except exc:assert w.after==0;checks.append(name)
 else:raise AssertionError(name)
p=Probe();w=Wire(p,names.__getitem__);assert len(w.read()['records'])==3 and w.after==3;assert not w.read()['records'];checks.append('complete-final-drain')
# Stream spanned17ring wraps; no capacity assumptions or independent-serial
# equality are allowed when joining actual submitted source spans.
from wire376 import W as L,decode as dl
source=[dl(v)for v in L.iter_unpack((D/'records-1-1.bin').read_bytes())]
for name,dec,src in[('missing-decision',valid[:-1],source),('missing-submit',valid,source[:-1]),('duplicate-decision',valid+[valid[-1]],source)]:
 try:join(dec,src)
 except Fatal:checks.append(name)
 else:raise AssertionError(name)
bad=copy.deepcopy(valid[:4]);bad[0]['source_vertex']+=8
try:join(bad,source[:3])
except Fatal:checks.append('wrong-exact-vertex')
else:raise AssertionError('wrong-exact-vertex')
(P/'reader-result.json').write_text(json.dumps(dict(passed=True,wire=152,version=1,rows=len(valid),wraps=len(valid)//4096,checks=checks),indent=2));print(len(checks),'strict reader controls PASS')
