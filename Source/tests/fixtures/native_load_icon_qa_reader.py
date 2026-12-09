import struct,math
W=struct.Struct('<13Q12IfI96sQII12sI4Q4IQ6IQ');assert W.size==376
N='sequence creation_frame frame serial handle job payload texture batch quad buffer producer_caller quad_caller kind status age mode packed_arg batch_alpha_bits first count vertex_count entry fpcr version progress tick vertices index_buffer index_first index_count indices reserved'.split()
class Rejected(Exception):pass
class Fatal(Exception):pass
def decode(v):
 r=dict(zip(N,v[:33]));r.update(source_vertices=list(v[33:37]),source_alpha_bits=list(v[37:41]),sine_backend=v[41],loaded_age=v[42],used_age=v[43],stored_age=v[44],fromint_bits=v[45],theta_bits=v[46],sine_bits=v[47],texture_id=v[48]);r['vertices']=r['vertices'].hex();r['indices']=r['indices'].hex()
 if r['version']!=2 or r['status']or r['reserved']!=(24 if r['kind']else 0)or r['kind']not in(0,1,2)or r['mode']!=2 or r['frame']!=r['creation_frame']or not r['frame']>>32:raise Fatal('wire376 version/status/frame/mode')
 if not all(r[n]for n in['serial','handle','job','payload','texture','texture_id'])or r['producer_caller']!=0x70000737d0:raise Fatal('wire376 producer provenance')
 if r['sine_backend']!=0x70054f6928:raise Fatal('different live sine backend; source review needed')
 if not math.isfinite(r['progress'])or not 0<=r['progress']<=1 or r['tick']not in(0,1):raise Fatal('wire376 publisher fields')
 if r['kind']==0:
  if any(r[n]for n in['batch','quad','buffer','quad_caller','count','index_count','index_buffer'])or r['vertices']!='00'*96 or r['indices']!='00'*12:raise Fatal('wire376 producer-only span')
 else:
  if not all(r[n]for n in['batch','quad','buffer'])or r['quad_caller']!=0x7000073908 or r['count']!=4 or r['index_count']!=6 or r['first']>65532 or len(set(r['source_vertices']))!=4 or not all(r['source_vertices']):raise Fatal('wire376 quad/span provenance')
  if r['kind']==1 and(r['entry']or r['index_buffer']or r['indices']!='00'*12):raise Fatal('wire376 pack-only fields')
  if r['kind']==2 and(r['entry']not in(0x2de4c0,0x2de360)or not r['index_buffer']or r['vertex_count']>65536 or r['first']+4>r['vertex_count']):raise Fatal('wire376 submit span')
 return r
class Wire:
 def __init__(self,p,symbol):
  self.p=p;self.after=0
  for n,s in [('epoch','epoch'),('seq','sequence'),('faults','faults'),('ring','samples')]:setattr(self,n,symbol('qa_load_icon_'+s))
 def read(self):
  p=self.p;e=p.q(self.epoch)
  if e&1:raise Rejected('writer-active')
  end=p.q(self.seq);fault=p.q(self.faults)
  if fault:raise Fatal('sticky observer faults '+str(fault))
  if end<self.after or end-self.after>4096:raise Fatal('ring gap/reset/overwrite')
  parts=[];at=self.after+1
  while at<=end:
   n=min(end-at+1,4096-at%4096);parts.append(p.read(self.ring+at%4096*376,n*376));at+=n
  raw=b''.join(parts);rows=[]
  for n,v in enumerate(W.iter_unpack(raw),self.after+1):
   r=decode(v)
   if r['sequence']!=n:raise Fatal('wrong slot sequence')
   rows.append(r)
  if p.q(self.epoch)!=e or p.q(self.seq)!=end or p.q(self.faults)!=fault:raise Rejected('ring changed')
  self.after=end
  return dict(records=rows,sequence=end,epoch=e,faults=fault,raw=raw.hex())
