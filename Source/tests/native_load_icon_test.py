from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from native_bar_test_support import native_bar_expected,native_bar_input
from bar_test_support import materialize_bar,copy_bar_header

"""Asset-free enabled native loading-icon actual-callback regression."""
from pathlib import Path
import argparse,json,hashlib,re,subprocess,os,sys,shutil
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--header',type=Path);ap.add_argument('--decision-qa-header',type=Path);ap.add_argument('--lqa-header',type=Path);a=ap.parse_args();R=a.root.resolve();P=(a.output_root or R/'Build/native-load-icon-test').resolve();P.mkdir(parents=True,exist_ok=True);D=P/'fixture';D.mkdir(exist_ok=True);copy_bar_header(D);F=Path(__file__).parent/'fixtures';M=json.loads((R/'Source/build-manifest.json').read_text());META=json.loads((F/'native_load_icon_callbacks.json').read_text());os.environ['ICON_TEST_ROOT']=str(R);os.environ['ICON_ORACLE_SOURCE']=str(F/'native_load_icon_curve_oracle.cpp');sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()
def local(s):
 s=str(s).replace('\\','/');return R/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else R/s
aliases={}
def visit(n):
 if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
 for c in n.get('contents',[]):visit(c)
for u in M['units']:
 for i,k in enumerate(u['command']):
  if k=='-ivfsoverlay':
   for n in json.loads(local(u['command'][i+1]).read_text())['roots']:visit(n)
def effective(u):
 s=u['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  k=s.replace('\\','/').lower();assert k not in seen;seen.add(k);s=aliases[k]
 return native_bar_input(local(s))
def fn(s,n):
 start=s.index('void f_'+n+'(Cpu *c) {');depth=0
 for end in range(s.index('{',start),len(s)):
  depth+=(s[end]=='{')-(s[end]=='}')
  if not depth:return s[start:end+1]
 raise AssertionError(n)
def candidate(old,m):
 assert sha(old)==m['original'];lines=(old+'\n').splitlines(True)
 for op in reversed(m['operations']):lines[op['start']:op['end']]=[op['text']]
 body=''.join(lines);assert sha(body)==m['candidate'];return body
ref=(F/'native_load_icon_reference.c').read_text();old={};new={};source_pins={};texts={}
for n,m in META['callbacks'].items():
 if m['unit']not in texts:
  path=effective(next(u for u in M['units']if u['id']==m['unit']));texts[m['unit']]=path.read_text();source_pins[str(path)]=hashlib.sha256(path.read_bytes()).hexdigest()
 body=native_bar_expected(materialize_bar(fn(texts[m['unit']],'7000'+n)));original=fn(ref,'7000'+n);assert sha(original)==m['original']
 if (a.header or a.decision_qa_header)and sha(body)==m.get('core_candidate'):body=body.replace('catherine_native_load_icon_bits(','catherine_native_load_icon_bits_qa(')
 if a.header and sha(body)==m['original']:body=candidate(body,m)
 assert sha(body)in(m['candidate'],m.get('native_candidate')),('Unreviewed current callback',n);old[n]=original;new[n]=body
kernels={}
for n,m in META['kernels'].items():
 u=next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/'+m['source_suffix']));path=effective(u);body=fn(path.read_text(),n);assert sha(body)==m['sha256'];kernels[n]=body;source_pins[str(path)]=hashlib.sha256(path.read_bytes()).hexdigest()
a.decision_qa_header=a.decision_qa_header or R/'Source/native-motion/qa_native_load_icon.h';a.lqa_header=a.lqa_header or R/'Source/native-motion/qa_load_icon.h'
header=a.header or R/'Source/native-motion/native_load_icon.h'
(P/'native_load_icon.candidate.h').write_bytes(header.read_bytes());(P/'qa_native_load_icon.candidate.h').write_bytes(a.decision_qa_header.read_bytes())
for name in['native_stage_alpha.h','qa_native_stage_alpha.h','qa_stage_alpha.h']:(D/name).write_bytes((R/'Source/native-motion'/name).read_bytes())
(D/'qa_load_icon.candidate.h').write_bytes(a.lqa_header.read_bytes());(D/'native_load_icon.h').write_bytes(header.read_bytes());(D/'qa_native_load_icon.h').write_bytes(a.decision_qa_header.read_bytes())
common='\n'.join(old[n]for n in['07b270','0844d0','084450','084350','2fa4b0','2de7e0','2de6b0','2de4c0','2de360'])
parts=[]
for suffix,body in [('old',old),('new',new)]:
 for n,name in [('083fb0','alloc_'+suffix),('07b4b0','alpha_'+suffix),('07b490','texture_'+suffix),('0737d0','update_'+suffix),('084560','pack_'+suffix),('084720','draw_'+suffix)]:
  s=body[n].replace('void f_7000'+n+'(Cpu *c)','void '+name+'(Cpu *c)',1)
  for x,y in [('f_700007b490(c)','texture_'+suffix+'(c)'),('f_700007b4b0(c)','alpha_'+suffix+'(c)'),('f_7000083fb0(c)','alloc_'+suffix+'(c)'),('f_7000084560(c)','pack_'+suffix+'(c)')]:s=s.replace(x,y)
  parts.append(s)
code=(F/'native_load_icon_prefix.cpp').read_text()+'\n'+'\n'.join(kernels.values())+'\nvoid f_7005540140(Cpu*){abort();}\n'+common+'\n'+'\n'.join(parts)+'\n'+(F/'native_load_icon_tail.cpp').read_text()
(D/'fixture.cpp').write_text(compile_bridge(code));(D/'storage.c').write_bytes((F/'native_load_icon_storage.c').read_bytes());(D/'decision.c').write_bytes((F/'native_load_icon_decision_storage.c').read_bytes())
for n in['native_load_icon_checks.py','native_load_icon_oracle.py','native_load_icon_fp.py','native_load_icon_decision_reader.py','native_load_icon_decision_join.py','native_load_icon_decision_reader_checks.py','native_load_icon_decision_checks.py']:(P/n).write_bytes((F/n).read_bytes())
(P/'wire376.py').write_bytes((R/'Source/tests/fixtures/native_load_icon_qa_reader.py').read_bytes())
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D)]
def run(cmd,name,env=None):
 p=subprocess.run(cmd,cwd=D,env=env,capture_output=True,text=True);(P/(name+'.log')).write_text(p.stdout+p.stderr);assert p.returncode==0,(name,p.stdout,p.stderr[-2500:]);return p
pub=effective(next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')))
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(pub),'-o',str(D/'publisher.obj')],'publisher')
run([cc,*flags,'-std=c11','-c',str(D/'storage.c'),'-o',str(D/'storage.obj')],'storage')
run([cc,*flags,'-std=c11','-c',str(D/'decision.c'),'-o',str(D/'decision.obj')],'decision-storage')
run([cxx,*flags,'-fms-extensions','-Wno-microsoft-goto','-std=c++20',str(D/'fixture.cpp'),str(D/'storage.obj'),str(D/'decision.obj'),str(D/'publisher.obj'),'-o',str(D/'fixture.exe')],'compile')
results=[]
for qa,decision in[('0','0'),('0','1'),('1','0'),('1','1')]:
 env=os.environ.copy();env.update(ICON_NATIVE='1',CATHERINE_QA_LOAD_ICON=qa,CATHERINE_QA_NATIVE_LOAD_ICON=decision,CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0');result=json.loads(run([str(D/'fixture.exe')],'run-'+qa+'-'+decision,env).stdout);assert not any(result[k]for k in['CPU','guest_memory','ledger','QAoff_added_read_mismatches']);results.append(result);shutil.copyfile(D/'icon-trace.bin',D/('icon-trace-'+qa+'-'+decision+'.bin'));shutil.copyfile(D/'records.bin',D/('records-'+qa+'-'+decision+'.bin'));shutil.copyfile(D/'decisions152.bin',D/('decisions-'+qa+'-'+decision+'.bin'))
shutil.copyfile(D/'icon-trace-0-0.bin',D/'icon-trace-0.bin');shutil.copyfile(D/'icon-trace-1-1.bin',D/'icon-trace-1.bin')
for script in['native_load_icon_oracle.py','native_load_icon_decision_join.py','native_load_icon_decision_reader_checks.py','native_load_icon_checks.py','native_load_icon_decision_checks.py']:run([sys.executable,str(P/script)],script)
report=dict(passed=True,actual_source_pins=source_pins,header_sha256=hashlib.sha256(header.read_bytes()).hexdigest(),results=results,oracle=json.loads((P/'oracle-result.json').read_text()),controls=json.loads((P/'checks-result.json').read_text()),decision_QA=json.loads((P/'qa-checks-result.json').read_text()),decision_join=json.loads((P/'join-result.json').read_text()),decision_reader=json.loads((P/'reader-result.json').read_text()),scope='Actual selected Source737d0/constructor/84560/84720 callbacks and guest sine, Cpublisher/Cstorage. Only final packed lowalpha permitted to differ; SourceRGBA/CPU/stack/RGB/UV/counters/cueledger exact. Explicit opaque external allocator/resource/reference/config services. No assets/game/GPU claim.')
(P/'portable-result.json').write_text(json.dumps(report,indent=2));print(json.dumps(dict(passed=True,cases=results[0]['cases'],applied=report['oracle']['applied'])))
