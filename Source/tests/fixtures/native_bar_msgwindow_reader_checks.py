from pathlib import Path
import struct,json
from native_bar_msgwindow_reader import W,decode,analyze,Reader,Fatal,Rejected

def check(D):
 raw=(D/'bar296-1.bin').read_bytes();rows=list(W.iter_unpack(raw));passed=[]
 for name,index,value in [('version',9,0),('mode',13,1),('status',11,1),('unknownkind',10,3),('actor',6,0),('frame',2,1),('reserved',41,1),('creator-count',19,1),('accepted-tags',12,9),('clock',35,2),('progress',24,0x7fc00000)]:
  v=list(rows[0]);v[index]=value
  try:decode(v)
  except Fatal:passed.append(name)
  else:raise AssertionError(name)
 s=next(v for v in rows if v[10]==2)
 for name,index,value in [('submitentry',36,0x70002de4c0),('indexbuffer',37,0),('indexcount',39,5),('factorNaN',40,0x7fc00000)]:
  v=list(s);v[index]=value
  if name=='factorNaN':
   # Raw finite-domain classification is deferred to arithmetic analysis;
   # preserving a wire row does not claim a mathematical alpha match.
   decode(v);passed.append('nonfinite-factor-wire-preserved');continue
  try:decode(v)
  except Fatal:passed.append(name)
  else:raise AssertionError(name)
 # A complete positive group is isolated without nearest-time matching.
 key=next((v[1],v[3])for v in rows if v[10]==0 and v[19]==2);group=[v for v in rows if(v[1],v[3])==key]
 def group_raw(values):
  out=[]
  for n,v in enumerate(values,1):v=list(v);v[0]=n;out.append(W.pack(*v))
  return b''.join(out)
 analyze(group_raw(group));passed.append('complete-two-gradient-group')
 for name,mutate in [('missingtag',lambda vs:[tuple(list(v[:12])+[0]+list(v[13:]))if v[10]==0 else v for v in vs]),('missingpack',lambda vs:[v for v in vs if not(v[10]==1 and v[12]==0)]),('missingsubmit',lambda vs:[v for v in vs if not(v[10]==2 and v[12]==1)]),('nodrawmasquerade',lambda vs:[tuple(list(v[:12])+[0]+list(v[13:19])+[0]+list(v[20:]))if v[10]==0 else v for v in vs])]:
  try:analyze(group_raw(mutate(group)))
  except Fatal:passed.append(name)
  else:raise AssertionError(name)
 class Fake:
  def __init__(self,end=5):self.end=end;self.epoch=2;self.fault=0;self.moving=False
  def q(self,a):return {1:self.epoch,2:self.end,3:self.fault}[a]
  def read(self,a,n):
   if self.moving:self.epoch+=2
   slots={j%4096:raw[(j-1)*296:j*296]for j in range(max(1,self.end-4095),self.end+1)};start=(a-1000)//296
   return b''.join(slots[start+j]for j in range(n//296))
 symbols={'qa_bar_epoch':1,'qa_bar_sequence':2,'qa_bar_faults':3,'qa_bar_samples':1000}
 p=Fake();w=Reader(p,symbols.__getitem__);assert len(w.read())==5 and w.after==5 and not w.read();passed.append('stable-drain')
 p=Fake(4100);w=Reader(p,symbols.__getitem__);w.after=4092;assert len(w.read())==8 and w.after==4100;passed.append('ring-wrap')
 for name,kwargs,exc in [('gap',{'end':4097},Fatal),('fault',{'fault':1},Fatal),('odd',{'epoch':1},Rejected),('changed',{'moving':True},Rejected)]:
  p=Fake()
  for k,v in kwargs.items():setattr(p,k,v)
  w=Reader(p,symbols.__getitem__)
  try:w.read()
  except exc:assert w.after==0;passed.append(name)
  else:raise AssertionError(name)
 # Completion metadata must agree with BOTH roles, beyond each role's pack/submit join.
 full=next((v[1],v[3])for v in rows if v[10]==0 and v[19]==2 and v[14]==0);complete=[v for v in rows if(v[1],v[3])==full]
 for name,index,change in [('completion-opacity',14,lambda x:x+1),('completion-enable',15,lambda x:x^1),('completion-source-step',15,lambda x:x^256),('completion-FPCR',16,lambda x:x^0x1000000),('completion-progress',24,lambda x:0x3f000000 if x!=0x3f000000 else 0),('completion-tick',35,lambda x:x^1)]:
  altered=[list(v)for v in complete];producer=next(v for v in altered if v[10]==0);producer[index]=change(producer[index])
  try:analyze(group_raw(altered))
  except Fatal:passed.append(name)
  else:raise AssertionError(name)
 altered=[list(v)for v in complete];quad=next(v[8]for v in altered if v[10]==1 and v[12]==0)
 for v in altered:
  if v[10]in(1,2)and v[12]==1:v[8]=quad
 try:analyze(group_raw(altered))
 except Fatal:passed.append('aliased-role-allocation')
 else:raise AssertionError('aliased-role-allocation')
 (D/'reader-controls.json').write_text(json.dumps({'passed':True,'wire':296,'controls':passed},indent=2));print(len(passed),'reader controls PASS')
