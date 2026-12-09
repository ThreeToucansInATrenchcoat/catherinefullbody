"""Version1 controlled confessional192 CPU records; main/optional scope staysunproven."""
import struct,math
SIZE=192;CAP=4096;S=struct.Struct('<14Q20I')
class Reject(Exception):pass
def decode(data,sequence):
 if len(data)!=SIZE:raise Reject('truncated record')
 v=S.unpack(data);names=['sequence','frame','serial','generation','c','p','h','resource','palette','quad'];r=dict(zip(names,v[:10]));r['vertices']=v[10:14];fields=['kind','scope_flags','bank','index','rng','pre','delta','post','sine','color','fpcr','tick','progress','guest_dt','owner_phase','owner_age'];r.update(zip(fields,v[14:30]));r['alpha']=v[30:34]
 if r['sequence']!=sequence or not all(r[k]for k in ['frame','serial','generation','c','p','h']):raise Reject('sequence/identity')
 if r['p']!=r['c']+0x300 or r['h']!=r['p']+0x38 or r['scope_flags']!=1:raise Reject('typed formula/scope')
 if r['kind']not in(0,1)or r['bank']>1 or r['index']>=64:raise Reject('kind/bank/index')
 if r['tick']>1:raise Reject('tick')
 for k in ['pre','delta','post','sine','progress','guest_dt']:
  if not math.isfinite(struct.unpack('<f',struct.pack('<I',r[k]))[0]):raise Reject('nonfinite '+k)
 if r['color']>>8!=0xffffff:raise Reject('source RGB')
 if r['kind']==0:
  if r['quad']or r['palette']or any(r['vertices'])or any(r['alpha']):raise Reject('phase row shape')
 else:
  if not r['quad']or not r['resource']or r['palette']!=r['h']+(0x324 if r['bank']else 0x11c)or any(not p for p in r['vertices'])or len(set(r['vertices']))!=4:raise Reject('created quad provenance')
  for b in r['alpha']:
   x=struct.unpack('<f',struct.pack('<I',b))[0]
   if not math.isfinite(x)or not 0<=x<=1:raise Reject('alpha')
 return r
class Sampler:
 def __init__(self,p,epoch,sequence,records,faults):self.p=p;self.epoch=epoch;self.sequence=sequence;self.records=records;self.faults=faults
 def snapshot(self,after):
  p=self.p;e=p.q(self.epoch)
  if e&1:raise Reject('writer active')
  faults=struct.unpack('<I',p.read(self.faults,4))[0];n=p.q(self.sequence)
  if faults:raise Reject('writer faults')
  if n<after or n-after>CAP:raise Reject('rewind/gap')
  rows=[decode(p.read(self.records+(i&4095)*SIZE,SIZE),i)for i in range(after+1,n+1)]
  if p.q(self.epoch)!=e or p.q(self.sequence)!=n or struct.unpack('<I',p.read(self.faults,4))[0]!=faults:raise Reject('publication changed')
  return dict(epoch=e,sequence=n,rows=rows,authoritative=True)
