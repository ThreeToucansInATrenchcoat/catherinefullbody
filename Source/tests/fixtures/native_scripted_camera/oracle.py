"""Independent Decimal flow oracle; next is from the full original Source callback."""
from pathlib import Path
from decimal import Decimal as D,localcontext
import struct,json,hashlib
P=Path(__file__).parent;raw=(P/'oracle-vectors.bin').read_bytes();assert len(raw)%28==0
def value(b):return struct.unpack('<f',struct.pack('<I',b))[0]
def rounded(x):return struct.unpack('<f',struct.pack('<f',float(x)))[0]
def bits(x):return struct.unpack('<I',struct.pack('<f',x))[0]
def expected(row,precision):
 current,next_,base,mult,p,actual,lane=row
 if value(p)==0:return current
 g=rounded(value(base)*value(mult))
 with localcontext()as ctx:
  ctx.prec=precision
  gd=D.from_float(g);fraction=D.from_float(value(p))
  weight=rounded((1-(1-gd)**fraction)/gd)
 delta=rounded(value(next_)-value(current))
 return bits(rounded(value(current)+rounded(delta*weight)))
rows=list(struct.iter_unpack('<7I',raw));bad=[]
for i,row in enumerate(rows):
 a=expected(row,55);b=expected(row,90);assert a==b,('oracle precision',i)
 if a!=row[5]:bad.append(dict(index=i,expected=a,actual=row[5],lane=row[6]))
report=dict(passed=not bad,rows=len(rows),p0_rows=sum(r[4]==0 for r in rows),roles=sorted({r[6]for r in rows}),mismatches=bad[:10],full_source_next=True,oracle='55/90-digit Decimal power, independent from native log1p/expm1; explicit RNE f32 operations',sha256=hashlib.sha256(raw).hexdigest())
(P/'oracle-result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report));assert report['passed']
