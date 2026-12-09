"""Actual guest sine evaluator + independent rational operation oracle."""
from pathlib import Path
import struct,json,subprocess,sys,os,hashlib
from fractions import Fraction as F
P=Path(__file__).resolve().parent;R=Path(os.environ['ICON_TEST_ROOT']);D=P/'fixture'
from native_load_icon_fp import exact,rnd
s=Path(os.environ['ICON_ORACLE_SOURCE']).read_text()
(P/'independent-curve.cpp').write_text(s);cc=json.loads((R/'Source/build-manifest.json').read_text())['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');p=subprocess.run([cxx,'-std=c++20','-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(P/'independent-curve.cpp'),'-o',str(P/'independent-curve.exe')],capture_output=True,text=True);assert p.returncode==0,p.stderr[-2000:]
trace=Path(sys.argv[2])if len(sys.argv)==3 and sys.argv[1]=='--trace'else D/'icon-trace-0.bin'
rows=list(struct.iter_unpack('<14I',trace.read_bytes()))
if trace==D/'icon-trace-0.bin':
 other=list(struct.iter_unpack('<14I',(D/'icon-trace-1.bin').read_bytes()));assert rows==other,'QA flags alter decisions/results'
keys=sorted({(r[0],r[2],r[5],r[3])for r in rows if r[8]})
p=subprocess.run([str(P/'independent-curve.exe')],input=''.join(' '.join(f'{x:x}'for x in k)+'\n'for k in keys),capture_output=True,text=True);assert p.returncode==0,p.stderr
values={k:tuple(int(x,16)for x in line.split())for k,line in zip(keys,p.stdout.splitlines())};assert len(values)==len(keys)
qualified=applied=changed=equal=0
for used,stored,progress,fpcr,raw,opacity,old,new,q,a,reason,ordinal,source_age,source_progress in rows:
 assert(old&0xffffff00)==(new&0xffffff00)
 if not a:assert new==old
 if q:
  qualified+=1;assert stored==source_age and used==source_age-1 and progress==source_progress and not fpcr&0xc00000
  oldarg,oldraw,oldword,t,sine,arg,decoded,word=values[(used,progress,opacity,fpcr)]
  assert raw==oldraw and(old&255)==(oldword&255)
  age=rnd(F(used),0)
  if progress:age=rnd(exact(age)+exact(progress),0)
  assert t==rnd(exact(rnd(exact(age)*exact(0x40c90fdb),0))/110,0)
  sine&=0x7fffffff;assert sine<=0x3f800000
  alpha=int(exact(rnd(exact(rnd(exact(sine)*F(357,2),0))+F(153,2),0)))
  assert arg==0xffffff00|alpha and decoded==rnd(F(alpha,255),0)
  low=int(exact(rnd(exact(rnd(exact(decoded)*exact(opacity),0))*255,0)))&255;assert(word&255)==low
  if a:assert progress and new==(old&0xffffff00)|low
 if a:applied+=1;changed+=new!=old;equal+=new==old
assert qualified>40000 and applied>40000 and changed>30000 and equal>1000
result=dict(passed=True,rows=len(rows),qualified=qualified,applied=applied,changed=changed,quantization_equal_applied=equal,unique_actual_guest_coordinates=len(keys),QAoff_on_exact_same_decisions=True,oracle='Independent exact rational binary32 Source-operation chain plus separatelycompiled selected actual guest sine; actual source-age/progress recorded independently of decision fields',Source_writes=False,native_live_claim=False)
(P/'oracle-result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
