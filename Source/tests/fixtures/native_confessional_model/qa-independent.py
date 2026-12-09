from pathlib import Path
import json,re,subprocess,hashlib,argparse,os
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--output-root',type=Path,required=True);a=ap.parse_args();R=a.root.resolve();O=a.output_root.resolve();F=O/'actual-source';s=(O/'fixture.cpp').read_text()
s=re.sub(r'\bqa_cf_[a-z]+\([^;\n]*\);','',s)
s=s.replace('uint32_t cf_rng=0,cf_pre=0,cf_delta=0,cf_sine=0;','').replace('const uint64_t cf_caller=c->x[30];','')
for name in ['cf_rng','cf_pre','cf_delta','cf_sine']:s=re.sub(r'\b'+name+r'=[^;\n]*;','',s)
assert not re.search(r'\bcf_(?:rng|pre|delta|sine|caller)\b',s)
(O/'fixture-qa-stripped.cpp').write_text(s);cc=json.loads((R/'Source/build-manifest.json').read_text())['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(O),'-I'+str(F)]
p=subprocess.run([cxx,*flags,'-std=c++20',str(O/'fixture-qa-stripped.cpp'),str(O/'storage.obj'),str(O/'publisher.obj'),'-o',str(O/'qa-independent.exe')],cwd=O,capture_output=True,text=True);(O/'qa-independent-compile.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2200:]
p=subprocess.run([str(O/'qa-independent.exe')],cwd=O,capture_output=True,text=True);(O/'qa-independent-run.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-2200:];result=json.loads(p.stdout.splitlines()[-1]);result['scope']='All CF192 calls/locals stripped from actual callbacks; native C implementation real/enabled. Other current hooks retained.';(O/'qa-independent-result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
