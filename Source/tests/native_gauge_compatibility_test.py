"""Strict callback adapter and real disabled gauge core, actual SDK stores."""
from pathlib import Path
import argparse,json,os,re,subprocess,sys,time
A=argparse.ArgumentParser()
A.add_argument('--root',type=Path)
A.add_argument('--header',type=Path)
A.add_argument('--output-root',type=Path)
a=A.parse_args()
R=a.root or next(p for p in Path(__file__).resolve().parents if(p/'Source/build-manifest.json').exists())
D=a.output_root or R/'Build'/('native-gauge-compatibility-'+str(time.time_ns()))
D.mkdir(parents=True,exist_ok=True)
if a.header:os.environ['CATHERINE_GAUGE_TEST_HEADER']=str(a.header.resolve())
import native_gauge_test_support as g
checks=[]
for n,v in g.M.items():
 assert g.sha(g.materialize_native_gauge(v['original']))==v['candidate_sha256']
 checks.append(n+'oldexactreattach')
 assert g.materialize_native_gauge(v['candidate'])==v['candidate']
 checks.append(n+'actualcandidateunchanged')
 for label,text in [('baselineedit',v['original']+'\n/*unknown*/'),('candidateedit',v['candidate']+'\n/*unknown*/')]:
  try:g.materialize_native_gauge(text)
  except AssertionError:checks.append(n+label)
  else:raise AssertionError((n,label))
 calls=re.findall(r'\bf_7000[a-f0-9]+\(c\)',v['original'])
 if calls:
  try:g.materialize_native_gauge(v['original'].replace(calls[0],'deleted_source_call(c)',1))
  except AssertionError:checks.append(n+'missingSourcecall')
  else:raise AssertionError(n+'missingSourcecall')
try:g.materialize_native_gauge('void f_7000abcdef(Cpu *c) { catherine_native_gauge_reset(); }')
except AssertionError:checks.append('unknowninsertion')
else:raise AssertionError('unknowninsertion')
assert g.materialize_native_gauge('void f_7000abcdef(Cpu *c) { return; }')=='void f_7000abcdef(Cpu *c) { return; }'
checks.append('unrelatedexact')
sys.path.insert(0,str(R/'Source/tests/fixtures'))
import native_rotation_extract as e
cat=e.catalog()
sdk='\n'.join(g.materialize_native_gauge(e.extract(cat[n][1],n)) for n in ['70002e8ad0','70002e8af0'])
api=r'''
int main(){
 Cpu c={0};c.x[30]=0x700006eba4ull;u128 v=1234567;
 catherine_native_gauge_reset();
 catherine_native_gauge_begin(&c,0xdeadbeef);
 catherine_native_gauge_curve(&c,0xdeadbeef);
 catherine_native_gauge_prepare(&c,0xdeadbeef,0);
 catherine_native_gauge_needle_begin(&c,0xdeadbeef,0);
 catherine_native_gauge_capture_normal(&c,0xdeadbeef,0);
 catherine_native_gauge_capture_impulse(&c,0xdeadbeef,0);
 catherine_native_gauge_needle_commit(&c,0xdeadbeef);
 catherine_native_gauge_D_prepare(&c,0xdeadbeef,0xdeadbeef);
 catherine_native_gauge_clip(&c);
 if(catherine_native_gauge_bits(&c,0xdeadbeef,v)!=v||catherine_native_gauge_rotation_bits(&c,0xdeadbeef,v)!=v)return 2;
 _Alignas(16)unsigned char node[0x200]={0};
 _Alignas(16)u128 value=((u128)0x1122334455667788ull<<64)|0x99aabbccddeeff00ull;
 c.x[0]=(uintptr_t)node;c.x[1]=(uintptr_t)&value;c.x[30]=0x700008ad00ull;
 Cpu expected=c;expected.v[0]=value;f_70002e8ad0(&c);
 if(memcmp(node+0xa0,&value,16)||memcmp(&c,&expected,sizeof c))return 3;
 c.x[30]=0x700008ad50ull;expected=c;expected.v[0]=value;f_70002e8af0(&c);
 if(memcmp(node+0xb0,&value,16)||memcmp(&c,&expected,sizeof c))return 4;
 return 0;
}
'''
cc=e.manifest['compiler']if os.name=='nt'else os.environ.get('CC','clang')
inc=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')]
outputs={}
for lang in ['c','cpp']:
 code=('#include <cmath>\n'if lang=='cpp'else'')+g.disabled_include(R)+'\n'+sdk+'\n'+api
 p=D/('actual-disabled.'+lang);p.write_text(code)
 exe=D/('actual-disabled-'+lang+('.exe'if os.name=='nt'else'.bin'))
 q=subprocess.run([cc,'-std='+('c11'if lang=='c'else'c++20'),'-O2','-ffp-contract=off','-march=x86-64-v3',*inc,str(p),'-o',str(exe)],capture_output=True,text=True)
 (D/(lang+'-compile.log')).write_text(q.stdout+q.stderr)
 assert q.returncode==0,q.stderr[-2000:]
 q=subprocess.run([str(exe)],capture_output=True,text=True)
 assert q.returncode==0,(lang,q.returncode,q.stderr)
 outputs[lang]='PASS all13APIs actual2SDKstores wholeCpu'
bridge=(g.F/'native_gauge_disabled.c').read_text()
assert 'gauge_fixture_false(void){return 0;}'in bridge
(D/'mutant-disabled.c').write_text(bridge.replace('gauge_fixture_false(void){return 0;}','gauge_fixture_false(void){return 1;}'))
header=os.environ.get('CATHERINE_GAUGE_TEST_HEADER',str(R/'Source/native-motion/native_gauge_curve.h'))
mutant='#define CATHERINE_GAUGE_TEST_HEADER "'+Path(header).resolve().as_posix()+'"\n#include "'+(D/'mutant-disabled.c').resolve().as_posix()+'"\nint main(){Cpu c={0};c.x[30]=0x700006eba4ull;catherine_native_gauge_begin(&c,0xdeadbeef);return 0;}'
(D/'tripwire.c').write_text(mutant)
exe=D/'tripwire.exe'
q=subprocess.run([cc,'-std=c11','-O2',*inc,str(D/'tripwire.c'),'-o',str(exe)],capture_output=True,text=True)
assert q.returncode==0,q.stderr[-1500:]
q=subprocess.run([str(exe)],capture_output=True)
assert q.returncode!=0,'falsepolicy tripwire survived'
report={'passed':True,'Source_changed':False,'assets':False,'adapter_checks':len(checks),'checks':checks,'real_core_smoke':outputs,'compiled_falsepolicy_mutant_rejected':True,'actual_sdk_hashes':{n:g.sha(e.extract(cat[n][1],n))for n in ['70002e8ad0','70002e8af0']}}
(D/'result.json').write_text(json.dumps(report,indent=2))
print(D/'result.json')
