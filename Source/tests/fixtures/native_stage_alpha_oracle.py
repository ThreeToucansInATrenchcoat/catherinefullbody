"""Independent rational binary32 round-to-nearest oracle; reads actual sink traces."""
from pathlib import Path
from fractions import Fraction as F
import struct,json
W=struct.Struct('<Q14I')
def exact(b):
 e=(b>>23)&255;m=b&0x7fffff;assert b>>31==0 and e!=255
 return F(m)*F(2)**-149 if e==0 else F(m+(1<<23))*F(2)**(e-150)
def rnd(v):
 if not v:return 0
 e=v.numerator.bit_length()-v.denominator.bit_length()
 if v<F(2)**e:e-=1
 shift=max(e-23,-149);s=v/F(2)**shift;q,r=divmod(s.numerator,s.denominator)
 q+=2*r>s.denominator or(2*r==s.denominator and bool(q&1))
 if e<-126:return q
 if q==1<<24:q>>=1;e+=1
 return((e+127)<<23)|(q-(1<<23))
def calc_arg(age,p):
 a=exact(rnd(F(age)+exact(p)));b=exact(rnd(a/20));return int(exact(rnd(b*255)))&255
def pack(arg,opacity):
 a=exact(rnd(F(arg,255)));b=exact(rnd(a*exact(opacity)));return int(exact(rnd(b*255)))&255
def evaluate(path):
 raw=Path(path).read_bytes();assert len(raw)%W.size==0
 counts=dict(rows=0,qualified=0,applied=0,p0=0,positive_quantization_equal=0,nonunit_opacity=0,rejected_raw_edits=0,changed=0);bad=[]
 for r in W.iter_unpack(raw):
  frame,age,p,fpcr,arg,old,new,alpha,opacity,scope,qualified,applied,reason,narg,serial=r
  counts['rows']+=1;valid=bool(scope)
  # Source float decode is independently checked, not inferred from helper decision.
  if valid:
   authored=calc_arg(age,0);decoded=rnd(F(authored,255))
   valid=arg==authored and alpha==decoded and(old&255)==pack(authored,opacity)
  q=int(valid);a=int(valid and p!=0);want=old
  if a:
   want=(old&0xffffff00)|pack(calc_arg(age,p),opacity)
   if narg!=calc_arg(age,p):bad.append(['native-argument',r])
  if (qualified,applied,new)!=(q,a,want):bad.append(['admission-or-value',r,(q,a,want)])
  counts['qualified']+=q;counts['applied']+=a;counts['p0']+=q and p==0
  counts['positive_quantization_equal']+=a and new==old;counts['nonunit_opacity']+=q and opacity!=0x3f800000
  counts['rejected_raw_edits']+=reason==4;counts['changed']+=new!=old
 assert not bad,bad[:8]
 return dict(passed=True,**counts,method='Exact rational binary32 RNE rounding at Source operation boundaries; decisions checked independently, including p0 and quantization-equal applied results.')
if __name__=='__main__':
 import sys
 print(json.dumps(evaluate(sys.argv[1])))
