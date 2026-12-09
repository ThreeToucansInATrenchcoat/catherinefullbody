from fractions import Fraction as F
import struct
def exact(bits):
 e=(bits>>23)&255;m=bits&0x7fffff;assert not bits>>31 and e!=255
 if e==0:return F(m)*F(2)**(-149)
 return F(m+(1<<23))*F(2)**(e-150)
def rnd(value,mode):
 if not value:return 0
 exp=value.numerator.bit_length()-value.denominator.bit_length()
 if value<F(2)**exp:exp-=1
 assert exp>=-126,'unsupported subnormal arithmetic'
 scaled=value/F(2)**(exp-23);q,r=divmod(scaled.numerator,scaled.denominator)
 if mode==0:q+=2*r>scaled.denominator or(2*r==scaled.denominator and bool(q&1))
 elif mode==1:q+=r!=0
 if q==1<<24:q>>=1;exp+=1
 return((exp+127)<<23)|(q-(1<<23))
