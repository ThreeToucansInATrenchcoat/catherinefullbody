"""Version1 296B CPU command observer. Unknown arithmetic stays explicit."""
import struct,math
from fractions import Fraction
W=struct.Struct('<9Q16I4Q4I64s12sIQQ4I');assert W.size==296
class Rejected(Exception):pass
class Fatal(Exception):pass
class Unknown(Exception):pass
def finite_bits(v):return (v&0x7f800000)!=0x7f800000
def value(v):
 if not finite_bits(v):raise Unknown('nonfinite Source operand')
 return Fraction.from_float(struct.unpack('<f',struct.pack('<I',v))[0])
def rounded(q,fpcr):
 if not q:return 0
 if q<0:raise Unknown('negative operand outside bounded color oracle')
 n,d=q.numerator,q.denominator;e=n.bit_length()-d.bit_length()
 if (n<d*(1<<e)if e>=0 else n*(1<<-e)<d):e-=1
 if e<-126 or e>127:raise Unknown('outside normal finite color domain')
 shift=23-e;a,b=(n<<shift,d)if shift>=0 else(n,d<<-shift);v,r=divmod(a,b);mode=(fpcr>>22)&3
 if mode==0:v+=r*2>b or (r*2==b and v&1)
 elif mode==1:v+=r!=0
 if v==(1<<24):v>>=1;e+=1
 return ((e+127)<<23)|(v-(1<<23))
def expected_alpha(word,factor,fpcr):
 a=word&255;source=rounded(Fraction(a,255),fpcr);one=rounded(value(source)*value(factor),fpcr);two=rounded(value(one)*255,fpcr);v=value(two)
 if not 0<=v<256:raise Unknown('packed alpha outside uint8')
 return source,int(v)
def decode(v):
 if len(v)!=42:raise Fatal('wire tuple')
 r=dict(zip(['sequence','frame','creation_frame','serial','job','root','actor','batch','quad','version','kind','status','role','mode','opacity','enable_flags','fpcr','fpsr','first','count'],v[:20]));r.update(rgba=tuple(v[20:24]),progress_bits=v[24],source_vertices=tuple(v[25:29]),source_alpha=tuple(v[29:33]),vertices=v[33],indices=v[34],tick=v[35],submit_entry=v[36],index_buffer=v[37],index_first=v[38],index_count=v[39],batch_alpha_bits=v[40],reserved=v[41])
 if r['version']!=1 or r['status'] or r['kind']not in(0,1,2)or r['mode']!=0 or r['reserved']:raise Fatal('wire/version/status/mode')
 if not r['sequence']or not r['serial']or not(r['frame']>>32)or r['frame']!=r['creation_frame']or not r['job']or not r['root']or r['actor']!=r['root']+0x80:raise Fatal('lifetime identities')
 p=struct.unpack('<f',struct.pack('<I',r['progress_bits']))[0]
 if not math.isfinite(p)or not 0<=p<=1 or r['tick']not in(0,1)or r['opacity']>153 or r['enable_flags']&~0x1ff:raise Fatal('clock/scalar')
 if r['kind']==0:
  if r['count']not in(0,2)or r['role']!=r['count']or r['batch']or r['quad']:raise Fatal('actual creator count versus accepted tag count')
 else:
  if r['role']not in(0,1)or not r['batch']or not r['quad']or len(set(r['source_vertices']))!=4 or not all(r['source_vertices'])or r['first']>65532 or r['index_count']!=6:raise Fatal('quad/source span')
  a=r['opacity'];words=((0,a,a,0),(a,0,0,a))[r['role']]
  if r['rgba']!=words:raise Fatal('Source gradient inputs')
  if r['kind']==1 and r['count']!=4:raise Fatal('pack vertex count')
  if r['kind']==2:
   if r['count']>65536 or r['first']+4>r['count']or not r['index_buffer']or r['submit_entry']not in(0x70002de6b0,0x70002de7e0):raise Fatal('submission provenance')
   want=tuple(r['first']+x for x in(0,1,2,2,3,0))
   if struct.unpack('<6H',r['indices'])!=want:raise Fatal('actual submitted indices')
 return r
def analyze(raw):
 if len(raw)%W.size:raise Fatal('truncated wire')
 groups={};last=0;corners=unknown=0
 for v in W.iter_unpack(raw):
  r=decode(v)
  if r['sequence']!=last+1:raise Fatal('sequence gap')
  last=r['sequence'];key=(r['frame'],r['serial'],r['job'],r['root'],r['actor']);g=groups.setdefault(key,{})
  label=(r['kind'],r['role']if r['kind'] else 0)
  if label in g:raise Fatal('duplicate completed stage')
  g[label]=r
  if r['kind']:
   for k,word in enumerate(r['rgba']):
    try:s,a=expected_alpha(word,r['batch_alpha_bits'],r['fpcr'])
    except Unknown:unknown+=1;continue
    if s!=r['source_alpha'][k]or struct.unpack_from('<I',r['vertices'],16*k+12)[0]!=a:raise Fatal('Source-f32 alpha oracle')
    corners+=1
 no_draw=0
 for g in groups.values():
  p=g.get((0,0))
  if p is None:raise Fatal('missing producer completion')
  want={(0,0)}if p['count']==0 else{(0,0),(1,0),(1,1),(2,0),(2,1)}
  if set(g)!=want:raise Fatal('orphan/missing tag/pack/submit')
  if not p['count']:no_draw+=1
  else:
   if g[1,0]['quad']==g[1,1]['quad']:raise Fatal('two Source gradient allocations alias')
   for role in(0,1):
    a,b=g[1,role],g[2,role]
    for f in ['frame','creation_frame','serial','job','root','actor','mode','opacity','enable_flags','fpcr','progress_bits','tick']:
     if p[f]!=a[f] or p[f]!=b[f]:raise Fatal('changed producer/quad '+f)
    for f in ['batch','quad','rgba','source_vertices','source_alpha','vertices','first','index_first','batch_alpha_bits','opacity','enable_flags','fpcr','progress_bits','tick']:
     if a[f]!=b[f]:raise Fatal('changed pack/submit '+f)
 return {'passed':True,'wire':296,'records':last,'groups':len(groups),'source_only_no_draw':no_draw,'exact_corners':corners,'unknown_corners':unknown}
class Reader:
 def __init__(self,p,symbol):self.p=p;self.symbol=symbol;self.after=0
 def read(self):
  p=self.p;e=self.symbol('qa_bar_epoch');c=self.symbol('qa_bar_sequence');fault=self.symbol('qa_bar_faults');base=self.symbol('qa_bar_samples');before=p.q(e)
  if before&1:raise Rejected('writer active')
  end=p.q(c)
  if p.q(fault):raise Fatal('observer fault')
  if end<self.after or end-self.after>4096:raise Fatal('lost sequence')
  data=bytearray();n=self.after+1
  while n<=end:
   slot=n%4096;count=min(end-n+1,4096-slot);b=p.read(base+slot*296,count*296)
   if len(b)!=count*296:raise Rejected('short read')
   data.extend(b);n+=count
  if p.q(e)!=before or p.q(e)&1:raise Rejected('moving publication')
  if p.q(c)!=end or p.q(fault):raise Rejected('changed publication')
  rows=[]
  for n,v in enumerate(W.iter_unpack(data),self.after+1):
   if v[0]!=n:raise Rejected('slot overwritten')
   rows.append(decode(v))
  self.after=end;return rows
