"""Independent exact-rational binary32 oracle for the actual packed-alpha sink.

Uses traced per-load source alpha, packed argument, opacity, FPCR and submitted bytes.
No implementation header or C arithmetic mirror is imported.
"""
from pathlib import Path
from fractions import Fraction as F
import struct,json
def exact(bits):
 e=(bits>>23)&255;m=bits&0x7fffff;assert not bits>>31 and e!=255
 if e==0:return F(m)*F(2)**(-149)
 return F(m+(1<<23))*F(2)**(e-150)
def rnd(value,mode):
 if not value:return 0
 exponent=value.numerator.bit_length()-value.denominator.bit_length()
 if value<F(2)**exponent:exponent-=1
 assert exponent>=-126
 scaled=value/F(2)**(exponent-23);q,r=divmod(scaled.numerator,scaled.denominator)
 if mode==0:q+=2*r>scaled.denominator or (2*r==scaled.denominator and bool(q&1))
 elif mode==1:q+=r!=0 # toward +infinity; positive operands
 if q==(1<<24):q>>=1;exponent+=1
 return ((exponent+127)<<23)|(q-(1<<23))

def evaluate(raw):
    assert len(raw)%96==0
    checks=nonunit=equal_byte_edits=raw_alpha_checks=0;bad=[];reject_ignore_opacity=0
    for off in range(0,len(raw),96):
     arg,opacity,fpcr,edited=struct.unpack_from('<IIII',raw,off);mode=(fpcr>>22)&3
     author_bits=rnd(F(arg&255,255),mode);author_alpha=exact(author_bits)
     assert arg<256
     for i in range(4):
      actual_source=struct.unpack_from('<I',raw,off+16+4*i)[0];raw_alpha_checks+=1;assert actual_source==author_bits+edited
      a=exact(actual_source);b=exact(rnd(a*exact(opacity),mode));c=exact(rnd(b*255,mode));want=int(c)
      got=struct.unpack_from('<I',raw,off+32+16*i+12)[0];checks+=1
      if got!=want:bad.append(dict(case=off//96,vertex=i,got=got,want=want))
      no_opacity=int(exact(rnd(a*255,mode)))
      reject_ignore_opacity+=got!=no_opacity
      if edited:
       author_packed=int(exact(rnd(exact(rnd(author_alpha*exact(opacity),mode))*255,mode)))
       assert got==author_packed and actual_source!=author_bits;equal_byte_edits+=1
     nonunit+=opacity!=0x3f800000
    report=dict(passed=not bad,cases=len(raw)//96,packed_vertex_checks=checks,actual_source_alpha_checks=raw_alpha_checks,quantization_equal_raw_alpha_edits=equal_byte_edits,nonunit_opacity_cases=nonunit,mismatches=bad,missing_opacity_negative_discriminations=reject_ignore_opacity,method='exact rational float32 rounding per recordedFPCR; actual per-LD source alpha ->times actual batch opacity ->times255; source packed byte/255 independently checked, including+1ULP edits')
    assert report['passed'] and report['quantization_equal_raw_alpha_edits']==8
    return report

