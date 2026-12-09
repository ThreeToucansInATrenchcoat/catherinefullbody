from pathlib import Path
import struct,json,copy
from reader368 import *
O=Path(__file__).parent;data=(O/'post-records.bin').read_bytes();rows=[data[i:i+368] for i in range(0,len(data),368)];decoded=[decode(r) for r in rows]
checks=[]
def reject(name,fn):
 try:fn()
 except ValueError:checks.append(name);return
 raise AssertionError(name)
base=list(WIRE.unpack(rows[0]));names=['source.'+n for n in S64+S32]+P64+P32
mutations={'version':2,'sequence':0,'token':0,'batch':0,'source.kind':0,'source.generation':0,'source.serial':0,'join_flags':0,'frame':base[names.index('frame')]^1,'source.c':0,'source.p':0,'source.resource':0,'source.bank':2,'source.index':64,'source.palette':0,'source.vertex0':0,'source.vertex1':base[names.index('source.vertex0')],'pure_high':2,'legacy':256,'have':2,'core_flags':128,'source.alpha0':0x7fc00000,'post_alpha0':0x3f800001,'fpcr':base[names.index('fpcr')]^1}
for k,v in mutations.items():
 x=base.copy();x[names.index(k)]=v;reject(k,lambda x=x:decode(WIRE.pack(*x)))
x=base.copy();x[names.index('legacy')]=2;assert decode(WIRE.pack(*x))['legacy']==2
# Metadata refusal fixtures remain observable; do not filter by native valid.
assert any(not r['app_type_ok'] for r in decoded);assert any(not r['batch_factor_valid'] for r in decoded)
assert any(not r['core_flags']&1 for r in decoded)
A={'epoch':0x10,'sequence':0x20,'faults':0x30,'records':0x1000};state={'epoch':2,'sequence':len(rows),'faults':0};ring={}
for raw in rows:
 r=decode(raw);ring[r['sequence']&4095]=raw
reads=0;change=None
def read(p,n):
 global reads
 reads+=1
 for k in ('epoch','sequence','faults'):
  if p==A[k]:
   value=state[k]
   if change==k and reads>3:value+=2 if k=='epoch' else 1
   return struct.pack('<I' if n==4 else '<Q',value)
 assert p>=A['records'] and n==368
 return ring[(p-A['records'])//368]
cursor=len(rows)-4096;n,got=read_snapshot(read,A,cursor);assert n==len(rows) and len(got)==4096
reject('ring gap',lambda:read_snapshot(read,A,0))
reject('rewind',lambda:read_snapshot(read,A,len(rows)+1))
state['epoch']=3;reject('odd',lambda:read_snapshot(read,A,cursor));state['epoch']=2
state['faults']=1;reject('fault',lambda:read_snapshot(read,A,cursor));state['faults']=0
for k in ('epoch','sequence','faults'):
 reads=0;change=k;reject('changed '+k,lambda:read_snapshot(read,A,cursor))
change=None
index=(cursor+1)&4095;saved=ring[index];ring[index]=rows[0];reject('overwrite',lambda:read_snapshot(read,A,cursor));ring[index]=saved
reject('truncated',lambda:decode(rows[0][:-1]))
result={'passed':True,'rows':len(rows),'ring_wrapped':len(rows)>4096,'negative_checks':len(checks),'checks':checks,'fallback_app_rows':sum(not r['app_type_ok'] for r in decoded),'fallback_batch_rows':sum(not r['batch_factor_valid'] for r in decoded),'unbound_context_rows':sum(not r['core_flags']&1 for r in decoded)}
(O/'reader-result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
