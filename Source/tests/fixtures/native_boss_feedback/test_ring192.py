from pathlib import Path
import json,struct
from reader192 import Reader,Rejected,WIRE,NAMES
D=Path(__file__).resolve().parent;base=dict(zip(NAMES,WIRE.unpack((D/'decision-1.bin').read_bytes()[:192])))
class Memory:
 def __init__(self,cursor,count):self.epoch=2;self.count=count;self.fault=0;self.rows={};self.reads=0;self.changed=False;self.short=False
 def q(self,a):return self.epoch if a==1 else self.count if a==2 else self.fault
 def read(self,a,n):
  self.reads+=1;off=(a-1000)//192;raw=b''.join(self.rows[i]for i in range(off,off+n//192))
  if self.changed:self.epoch+=2
  return raw[:-1]if self.short else raw
checks=[]
for cursor,count in[(0,0),(0,1),(4094,4098),(5000,6000)]:
 m=Memory(cursor,count)
 for seq in range(cursor+1,count+1):
  row=base.copy();row['sequence']=seq;m.rows[seq%4096]=WIRE.pack(*(row[n]for n in NAMES))
 r=Reader(m,1,2,3,1000);r.cursor=cursor;out=r.read();assert len(out)==(count-cursor)*192 and r.cursor==count and m.reads<=2;checks.append('positive-'+str(cursor))
for name in['odd','fault','rewind','gap','short','changed','sequence']:
 m=Memory(0,1);m.rows[1]=WIRE.pack(*(base[n]for n in NAMES));r=Reader(m,1,2,3,1000)
 if name=='odd':m.epoch=3
 if name=='fault':m.fault=1
 if name=='rewind':r.cursor=2
 if name=='gap':m.count=4097
 if name=='short':m.short=True
 if name=='changed':m.changed=True
 if name=='sequence':b=bytearray(m.rows[1]);struct.pack_into('<Q',b,0,2);m.rows[1]=bytes(b)
 before=r.cursor
 try:r.read()
 except Rejected:assert r.cursor==before;checks.append(name)
 else:raise AssertionError(name)
(D/'ring-controls.json').write_text(json.dumps({'passed':True,'checks':checks},indent=2));print('PASS',len(checks))
