from pathlib import Path
import struct,json,sys
from reader import decode,Reject,Sampler,SIZE,CAP
O=Path(sys.argv[1]).resolve()if len(sys.argv)>1 else Path(__file__).resolve().parent
raw=(O/'records.bin').read_bytes(); assert len(raw)%SIZE==0
rows=[raw[i:i+SIZE]for i in range(0,len(raw),SIZE)]
phase=next(x for x in rows if struct.unpack_from('<I',x,112)[0]==0)
quad=next(x for x in rows if struct.unpack_from('<I',x,112)[0]==1)
checks=[]
def reject(label,data,seq=None):
 if seq is None:seq=struct.unpack_from('<Q',data)[0]
 try:decode(data,seq)
 except Reject:checks.append(label);return
 raise AssertionError(label)
def mutate(data,offset,value,fmt='<I'):
 b=bytearray(data);struct.pack_into(fmt,b,offset,value);return bytes(b)
for x in [phase,quad]:decode(x,struct.unpack_from('<Q',x)[0])
reject('truncated',phase[:-1]);reject('sequence',phase,0)
for name,offset,value,fmt in [('C-zero',32,0,'<Q'),('P-formula',40,1,'<Q'),('H-formula',48,1,'<Q'),('scope',116,2,'<I'),('kind',112,2,'<I'),('bank',120,2,'<I'),('index',124,64,'<I'),('tick',156,2,'<I'),('RGB',148,0,'<I'),('phase-quad',72,1,'<Q')]:reject(name,mutate(phase,offset,value,fmt))
for offset in [132,136,140,144,160,164]:reject('nonfinite-'+str(offset),mutate(phase,offset,0x7fc00000))
reject('duplicate-vertex',mutate(quad,88,struct.unpack_from('<Q',quad,80)[0],'<Q'))
reject('null-resource',mutate(quad,56,0,'<Q'))
reject('wrong-palette',mutate(quad,64,1,'<Q'))
reject('nonfinite-alpha',mutate(quad,176,0x7f800000))
reject('alpha-above-one',mutate(quad,176,0x40000000))
class Memory:
 def __init__(self):self.e=2;self.n=struct.unpack_from('<Q',phase)[0];self.f=0;self.change=False;self.reads=0
 def q(self,a):
  if a==1:self.reads+=1;return self.e+(2 if self.change and self.reads>1 else 0)
  return self.n
 def read(self,a,n):return struct.pack('<I',self.f)if a==3 else phase
def sample_reject(label,configure,after):
 p=Memory();configure(p);a=Sampler(p,1,2,100,3)
 try:a.snapshot(after(p))
 except Reject:checks.append(label);return
 raise AssertionError(label)
sample_reject('odd-epoch',lambda p:setattr(p,'e',3),lambda p:p.n)
sample_reject('fault',lambda p:setattr(p,'f',1),lambda p:p.n)
sample_reject('rewind',lambda p:None,lambda p:p.n+1)
sample_reject('capacity-gap',lambda p:setattr(p,'n',CAP+1),lambda p:0)
sample_reject('changed-publication',lambda p:setattr(p,'change',True),lambda p:p.n-1)
result={'passed':True,'negative_checks':checks,'positive_shapes':2,'captured_rows':len(rows)}
(O/'reader-result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
