"""Exact rational rounding oracle, independent from the candidate's Cpu helpers."""
from fractions import Fraction as Q
from pathlib import Path
import struct,json,hashlib
import sys
P=Path(sys.argv[1]).resolve()
def rounded(q):
 if q<0:return rounded(-q)|0x80000000
 if not q:return 0
 n,d=q.numerator,q.denominator;e=n.bit_length()-d.bit_length()
 if(n<d*(1<<e)if e>=0 else n*(1<<-e)<d):e-=1
 assert -126<=e<=127
 shift=23-e;a,b=(n<<shift,d)if shift>=0 else(n,d<<-shift);v,r=divmod(a,b);v+=r*2>b or(r*2==b and v&1)
 if v==1<<24:v>>=1;e+=1
 return((e+127)<<23)|(v-(1<<23))
def value(b):return Q.from_float(struct.unpack('<f',struct.pack('<I',b))[0])
def f(q):return value(rounded(q))
counts=[]
for qa in('0','1'):
 raw=(P/('math-'+qa+'.bin')).read_bytes();count=0
 for a,enable,p,var,fp,source,actual,host in struct.iter_unpack('<8I',raw):
  assert not fp&0xc00000 and 0<=a<=153 and enable in(0,1)and var in(0,1)
  expected_source=int(f(f(Q(a,255))*255))if var else 0
  assert source==expected_source,(a,source,expected_source)
  n=max(Q(0),min(Q(153),f(Q(a)+f(value(p)*(15 if enable else -5)))))
  expected=int(f(f(f(n/255)*1)*255))if var else 0
  if not p:expected=source
  assert actual==host==expected,(a,enable,p,var,actual,host,expected)
  count+=1
 counts.append(dict(qa=qa,corners=count,sha256=hashlib.sha256(raw).hexdigest()))
assert counts[0]['sha256']==counts[1]['sha256']
result=dict(passed=True,runs=counts,comparisons_per_corner=['actual original Source packedbyte','actual candidate packedbyte','independent host-float expectedbyte'],scope='Captured controlled bounded normal finite Source domain under RNE with FZ/DN variants; not universal backend/FP proof')
(P/'rational-result.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
