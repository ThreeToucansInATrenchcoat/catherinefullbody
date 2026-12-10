"""Strict actual boss-feedback decision/Source-packet wire decoder (not a live reader yet)."""
import struct,math,collections
WIRE=struct.Struct('<12Q17I28s');assert WIRE.size==192
NAMES='sequence frame producer_serial owner effect world stage task generation elapsed_bits base_pair thread kind qualified original returned current target gain authored job_flags embedded_flags metric core_initial event_age timing_tick core_post fpcr validity packet'.split()
def decode(raw):
 if len(raw)%192:raise ValueError('partial record')
 rows=[]
 for values in WIRE.iter_unpack(raw):
  r=dict(zip(NAMES,values))
  if r['kind']not in(0,1,2,3,4)or r['qualified']not in(0,1)or r['validity']&~0x103 or r['validity']>>8!=1:raise ValueError('schema')
  required=('frame','producer_serial','owner','world','thread') if r['kind']>=3 else ('frame','producer_serial','owner','effect','world','stage','task','thread')
  if not all(r[k]for k in required):raise ValueError('identity')
  if r['kind']>=3:
   if r['qualified'] or r['validity']!=0x101 or r['original']!=0x3dcccccd:raise ValueError('color provenance')
   if r['kind']==3:
    if r['world']!=0x7000195ea0 or r['packet']!=bytes(28):raise ValueError('color gain provenance')
   else:
    if r['world']not in(0x70001ab298,0x70001ab394)or r['stage']!=0x7000195ea0 or not r['effect']or not r['base_pair']:raise ValueError('color sink provenance')
    p=r['packet'];words=struct.unpack('<4I',p[:16])
    if words!=tuple(r[k]for k in('current','target','gain','authored')):raise ValueError('color evaluated output')
    if not struct.unpack_from('<I',p,16)[0]&0x20000000 or struct.unpack_from('<2I',p,20)!=(r['original'],r['returned']):raise ValueError('color dirty/gain')
   rows.append(r);continue
  if r['kind'] and not r['qualified']and r['original']!=r['returned']:raise ValueError('unqualified changed')
  if r['kind']==2:
   p=r['packet'];actual=struct.unpack_from('<I',p,8)[0]
   if actual!=r['returned']or p[25:]!=bytes(3):raise ValueError('packet result/tail')
   if p[:8]!=struct.pack('<Q',r['base_pair'])or p[12:25]!=struct.pack('<QIB',0x13f800000,0xffffffff,0):raise ValueError('Source packet semantic bytes')
  elif r['packet']!=bytes(28):raise ValueError('unexpected packet')
  rows.append(r)
 return rows

def f32(x):return struct.unpack('<f',struct.pack('<f',x))[0]
def fl(b):return struct.unpack('<f',struct.pack('<I',b))[0]
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
def source_step(v,target,gain):
 delta=f32(f32(target-v)*gain)
 return target if abs(delta)<fl(0x3c23d70a)else f32(v+delta)
def oracle(r):
 if not r['qualified']or r['validity']&3!=3 or r['fpcr']!=0:return None
 elapsed=struct.unpack('<d',struct.pack('<Q',r['elapsed_bits']))[0]
 if not math.isfinite(elapsed)or elapsed<0 or elapsed>256:raise ValueError('elapsed')
 initial,target,gain=fl(r['core_initial']),fl(r['target']),fl(r['gain']);n=math.floor(elapsed);cur=initial
 for _ in range(min(n,256)):cur=source_step(cur,target,gain)
 post=source_step(cur,target,gain)
 if bits(cur)!=r['current']or bits(post)!=r['authored']or r['authored']!=r['original']or r['core_post']!=r['authored']:raise ValueError('Source authored recurrence')
 p=elapsed-n
 if p==0 or post==target:expected=post
 else:
  nxt=source_step(post,target,gain);w=f32((1.-math.pow(1.-gain,p))/gain);expected=f32(post+f32(f32(nxt-post)*w))
 eb=bits(expected)
 if abs(eb-r['returned'])>1 or (not p and eb!=r['returned']):raise ValueError('native radius formula')
 return dict(p0=p==0,equal=r['original']==r['returned'])
def analyze(raw):
 rows=decode(raw);color_gains={};color_sinks=[];producers={};pending=collections.defaultdict(collections.deque);pairs=[];previous=None
 for r in rows:
  if previous is not None and r['sequence']!=previous+1:raise ValueError('gap')
  previous=r['sequence']
  if r['kind']>=3:
   ck=(r['frame'],r['producer_serial'],r['owner'],r['thread'])
   if r['kind']==3:
    if ck in color_gains:raise ValueError('duplicate color gain')
    color_gains[ck]=r
   else:
    if ck not in color_gains:raise ValueError('missing color gain')
    src=color_gains[ck]
    if any(r[k]!=src[k]for k in('original','returned','fpcr','timing_tick')):raise ValueError('color gain/sink identity')
    color_sinks.append(r)
   continue
  key=(r['frame'],r['producer_serial'],r['owner'],r['effect'])
  if r['kind']==0:
   if key in producers:raise ValueError('duplicate producer')
   producers[key]=r
  elif r['kind']==1:
   if key not in producers:raise ValueError('missing producer')
   source=producers[key]
   for k in ('world','stage','task','current','target','gain','authored','job_flags','embedded_flags','metric','base_pair'):
    if r[k]!=source[k]:raise ValueError('producer/helper provenance '+k)
   pending[key+(r['thread'],)].append(r)
  else:
   q=pending[key+(r['thread'],)]
   if not q:raise ValueError('orphan packet')
   helper=q.popleft()
   for k in NAMES:
    if k not in('sequence','kind','packet','validity')and r[k]!=helper[k]:raise ValueError('helper/packet identity '+k)
  
   if helper['qualified']and helper['validity']&3==3 and r['validity']&3!=3:raise ValueError('packet lost qualified metadata')
   oracle(helper);pairs.append((helper,r))
 if any(pending.values()):raise ValueError('missing packet tail')
 return {'color_gain_records':len(color_gains),'color_sink_records':len(color_sinks),'color_changed_operands':sum(r['original']!=r['returned']for r in color_gains.values()),'records':len(rows),'producers':len(producers),'pairs':len(pairs),'qualified_pairs':sum(h['qualified']for h,p in pairs),'changed_pairs':sum(h['original']!=h['returned']for h,p in pairs),'qualified_equal':sum(h['qualified']and h['original']==h['returned']for h,p in pairs),'metadata_valid':sum(h['validity']&3==3 for h,p in pairs)}

class Rejected(ValueError):pass
class Reader:
 def __init__(self,p,epoch,sequence,faults,records):self.p=p;self.addresses=(epoch,sequence,faults,records);self.cursor=0
 def state(self):return tuple(self.p.q(a)for a in self.addresses[:3])
 def read(self):
  before=self.state();e,count,f=before
  if e&1 or f:raise Rejected('odd/fault')
  if count<self.cursor or count-self.cursor>4096:raise Rejected('rewind/gap')
  available=count-self.cursor;start=(self.cursor+1)%4096;first=min(available,4096-start);pieces=[]
  if first:pieces.append(self.p.read(self.addresses[3]+start*192,first*192))
  if available>first:pieces.append(self.p.read(self.addresses[3],(available-first)*192))
  if self.state()!=before:raise Rejected('changed publication')
  raw=b''.join(pieces)
  if len(raw)!=available*192:raise Rejected('short wire')
  rows=decode(raw)
  if any(r['sequence']!=self.cursor+i+1 for i,r in enumerate(rows)):raise Rejected('sequence')
  self.cursor=count;return raw
 def final(self):
  raw=self.read();a=self.state();b=self.state()
  if a!=b or a[0]&1 or a[2]or a[1]!=self.cursor:raise Rejected('final drain')
  return raw,dict(epoch=a[0],sequence=a[1],faults=a[2],cursor=self.cursor)
