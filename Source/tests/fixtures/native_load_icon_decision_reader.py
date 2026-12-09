"""Strict bounded ring reader and exact QA152↔LQA376 CPU sink join."""
import struct
W=struct.Struct('<10Q18I');CAPACITY=4096;assert W.size==152
N='sequence frame after_frame batch quad source_vertex caller decision_frame decision_serial provenance_serial ordinal original_word returned_word source_alpha_bits opacity_bits source_used_age source_stored_age progress_bits decision_used_age decision_stored_age decision_progress_bits qualified applied reason fpcr version status reserved'.split();assert len(N)==28
class Rejected(Exception):pass
class Fatal(Exception):pass
def decode(v):
 r=dict(zip(N,v))
 if r['version']!=1 or r['status']or r['reserved']or r['frame']!=r['after_frame']or not r['frame']>>32:raise Fatal('version/status/fullframe')
 if not all(r[k]for k in['batch','quad','source_vertex','provenance_serial'])or r['caller']!=0x700008488c or r['ordinal']>=4:raise Fatal('source-created call identity')
 if r['qualified']not in(0,1)or r['applied']not in(0,1)or r['applied']>r['qualified']:raise Fatal('decision flags')
 if r['progress_bits']>0x3f800000:raise Fatal('actual progress')
 if r['source_stored_age']and r['source_used_age']!=r['source_stored_age']-1:raise Fatal('actual source used/stored')
 if not r['source_stored_age']and r['source_used_age']not in(0,0xffffffff):raise Fatal('initial/wrap source age')
 if (r['original_word']&0xffffff00)!=(r['returned_word']&0xffffff00):raise Fatal('RGB changed')
 if not r['applied']and r['original_word']!=r['returned_word']:raise Fatal('not-applied result changed')
 if r['decision_serial']:
  if r['decision_frame']!=r['frame']or r['decision_used_age']!=r['source_used_age']or r['decision_stored_age']!=r['source_stored_age']or r['decision_progress_bits']!=r['progress_bits']:raise Fatal('actual decision/source mismatch')
 elif any(r[k]for k in['decision_frame','decision_used_age','decision_stored_age','decision_progress_bits']):raise Fatal('empty decision fields')
 if r['qualified']:
  if not r['decision_serial']or not r['source_stored_age']or r['fpcr']&0xc00000 or(r['frame']&0xffffffff)>0x3dcccccd:raise Fatal('qualified identity/clock/fpcr')
  if r['applied']!=int(r['progress_bits']!=0)or r['reason']!=(0 if r['applied']else 12):raise Fatal('p0/applied semantics')
 return r
class Wire:
 def __init__(self,p,symbol):
  self.p=p;self.after=0
  for n,s in [('epoch','epoch'),('sequence','sequence'),('faults','faults'),('ring','samples')]:setattr(self,n,symbol('qa_native_load_icon_'+s))
 def read(self):
  p=self.p;e=p.q(self.epoch)
  if e&1:raise Rejected('writer-active')
  end=p.q(self.sequence);fault=p.q(self.faults)
  if fault:raise Fatal('sticky QA faults '+str(fault))
  if end<self.after or end-self.after>CAPACITY:raise Fatal('ring reset/gap/overwrite')
  chunks=[];at=self.after+1
  while at<=end:
   count=min(end-at+1,CAPACITY-at%CAPACITY);chunks.append(p.read(self.ring+at%CAPACITY*W.size,count*W.size));at+=count
  raw=b''.join(chunks);rows=[]
  for expected,v in enumerate(W.iter_unpack(raw),self.after+1):
   r=decode(v)
   if r['sequence']!=expected:raise Fatal('slot sequence mismatch')
   rows.append(r)
  if p.q(self.epoch)!=e or p.q(self.sequence)!=end or p.q(self.faults)!=fault:raise Rejected('publication changed')
  self.after=end;return dict(records=rows,sequence=end,epoch=e,faults=fault,raw=raw.hex())
def join(decisions,source):
 groups={};errors=[]
 for r in source:
  key=(r['serial'],r['frame']);g=groups.setdefault(key,{})
  if r['kind']in g:raise Fatal('duplicate LQA kind')
  g[r['kind']]=r
 bygroup={}
 for r in decisions:
  key=(r['provenance_serial'],r['frame']);g=bygroup.setdefault(key,{})
  if r['ordinal']in g:raise Fatal('duplicate actual decision ordinal')
  g[r['ordinal']]=r
 if set(groups)!=set(bygroup):raise Fatal('orphan decision/source group')
 for key,g in groups.items():
  if set(g)!={0,1,2}or set(bygroup[key])!={0,1,2,3}:raise Fatal('missing producer/pack/submit/decision')
  a,b,c=[g[k]for k in(0,1,2)]
  if not a['sequence']<b['sequence']<c['sequence']:raise Fatal('source publication order')
  for field in['frame','serial','job','payload','texture','used_age','stored_age','packed_arg','fpcr']: 
   if not a[field]==b[field]==c[field]:raise Fatal('Source producer/sink params '+field)
  for field in['batch','quad','buffer','first','source_vertices','source_alpha_bits','vertices','index_first']:
   if b[field]!=c[field]:raise Fatal('Source pack/submit identity/bytes '+field)
  span=bytes.fromhex(c['vertices'])if isinstance(c['vertices'],str)else c['vertices'];indices=bytes.fromhex(c['indices'])if isinstance(c['indices'],str)else c['indices']
  if len(span)!=96 or struct.unpack('<6H',indices)!=tuple(c['first']+i for i in(0,1,2,2,3,0)):raise Fatal('actual referenced24B span')
  progress=struct.unpack('<I',struct.pack('<f',a['progress']))[0]
  for k,r in bygroup[key].items():
   if(r['batch'],r['quad'],r['source_vertex'])!=(b['batch'],b['quad'],b['source_vertices'][k]):raise Fatal('exact source vertex/quad/batch join')
   if r['source_alpha_bits']!=b['source_alpha_bits'][k]or r['opacity_bits']!=b['batch_alpha_bits']or r['source_used_age']!=a['used_age']or r['source_stored_age']!=a['stored_age']or r['progress_bits']!=progress or r['fpcr']!=a['fpcr']:raise Fatal('exact actual Source operands')
   if struct.unpack_from('<I',span,k*24+12)[0]!=r['returned_word']:raise Fatal('actual returned operand not in submitted span')
 return dict(passed=True,groups=len(groups),decisions=len(decisions),qualified=sum(r['qualified']for r in decisions),applied=sum(r['applied']for r in decisions),qualified_p0=sum(r['qualified']and not r['applied']for r in decisions),quantization_equal_applied=sum(r['applied']and r['original_word']==r['returned_word']for r in decisions),independent_serial_differences=sum(bool(r['decision_serial'])and r['decision_serial']!=r['provenance_serial']for r in decisions))
