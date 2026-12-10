from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from cf_post_test_support import strip_cf_post
"""Asset-free current-Source enabled confessional parameter-model regression."""
from pathlib import Path
import argparse,json,hashlib,subprocess,os,re,sys,shutil
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--header',type=Path);ap.add_argument('--post-header',type=Path);a=ap.parse_args();R=a.root.resolve();O=(a.output_root or R/'Build/native-confessional-model-test').resolve();assert not O.is_relative_to(R/'Source');O.mkdir(parents=True,exist_ok=True);F=R/'Source/tests/fixtures/native_confessional_model';B=O/'actual-source';B.mkdir(exist_ok=True)
sys.path.insert(0,str(R/'Source/tests'))
from bar_test_support import materialize_bar,copy_bar_header
from native_icon_test_support import materialize_native_icon
copy_bar_header(B);os.environ['ICON_PREVIEW_HEADER']=''
M=json.loads((R/'Source/build-manifest.json').read_text());META=json.loads((F/'materialization.json').read_text());HOOKS=json.loads((F/'native-hooks.json').read_text());HEADER=(a.header or R/'Source/native-motion/native_confessional_model_a.h').resolve();assert HEADER.is_file(),HEADER
def local(s):
 s=str(s).replace('\\','/');return R/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else R/s
def effective(u):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for c in n.get('contents',[]):visit(c)
 for i,a in enumerate(u['command']):
  if a=='-ivfsoverlay':
   for n in json.loads(local(u['command'][i+1]).read_text())['roots']:visit(n)
 s=u['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  k=s.replace('\\','/').lower();assert k not in seen;seen.add(k);s=aliases[k]
 return legacy_path(local(s))
def function(text,n):
 a=text.index('void f_'+n+'(Cpu *c) {');b=text.index('\n}',a)+2;return text[a:b]

def strip_model(text,n):
 if n not in HOOKS:return text
 h=HOOKS[n];digest=hashlib.sha256(text.encode()).hexdigest()
 if digest==h['before_lf_sha256']:return text
 assert digest==h['candidate_lf_sha256'],('Unreviewed nativeCF callback',n,digest)
 positions=[];shift=0
 for offset,extra in h['insertions']:positions.append((offset+shift,extra));shift+=len(extra)
 for offset,extra in reversed(positions):assert text[offset:offset+len(extra)]==extra;text=text[:offset]+text[offset+len(extra):]
 assert hashlib.sha256(text.encode()).hexdigest()==h['before_lf_sha256'];return text
def original(n,physical):
 m=META['functions'][n];v=materialize_bar(materialize_native_icon(strip_model(physical,n)));digest=hashlib.sha256(v.encode()).hexdigest()
 if digest!=m['sha256']:
  edits=m.get('source_insertions',[]);assert edits,('Unreviewed Source callback',n,digest)
  positions=[];shift=0
  for offset,extra in edits:positions.append((offset+shift,extra));shift+=len(extra)
  for offset,extra in reversed(positions):assert v[offset:offset+len(extra)]==extra,(n,'unknown observer insertion');v=v[:offset]+v[offset+len(extra):]
  assert hashlib.sha256(v.encode()).hexdigest()==m['sha256'],('Unreviewed Source callback after exact observer strip',n)
 return v
current={};pins={};physicals={}
for n,m in META['functions'].items():
 p=effective(next(u for u in M['units']if u['id']==m['unit']));raw_physical=function(p.read_text(),n);physical=strip_cf_post(raw_physical);v=original(n,physical);physicals[n]=physical
 current[n]=v;pins[n]={'source':str(p.relative_to(R)),'physical_function_lf_sha256':hashlib.sha256(raw_physical.encode()).hexdigest(),'post_normalized_lf_sha256':hashlib.sha256(physical.encode()).hexdigest(),'original_materialized_lf_sha256':hashlib.sha256(v.encode()).hexdigest()}
normalization=[]
for n,h in HOOKS.items():
 before=strip_model(physicals[n],n);candidate=before
 for offset,extra in reversed(h['insertions']):candidate=candidate[:offset]+extra+candidate[offset:]
 assert strip_model(candidate,n)==before;normalization.append({'function':n,'known_additive_native_hooks_only':True})
 bad=candidate[:-1]+' cf_native_unknown();\n}'
 try:strip_model(bad,n)
 except AssertionError:normalization.append({'function':n,'unknown_hook_refused':True})
 else:raise AssertionError(('unknown hook admitted',n))
for call in ['catherine_native_stage_alpha_alloc(x19,x20);','catherine_native_load_icon_alloc(x19,x20);']:
 body=physicals['7000083fb0'];assert body.count(call)==1,call
 try:original('7000083fb0',body.replace(call,''))
 except AssertionError:normalization.append({'missing_original_hook_refused':call})
 else:raise AssertionError(('lost original allocator hook admitted',call))
(O/'normalization-result.json').write_text(json.dumps({'passed':True,'checks':normalization},indent=2))
text=(F/'base-harness.cpp').read_text()
for slot in META['slots']:
 n=slot['source'];v=current[n]
 for offset,extra in reversed(slot['edits']):assert 0<=offset<=len(v);v=v[:offset]+extra+v[offset:]
 v=v.replace('void f_'+n+'(','void '+slot['name']+'(',1)
 if slot['callee_prefix']:
  for t in ['70000d1530','70000d08d0','700007b8c0']:v=v.replace('f_'+t+'(c)',slot['callee_prefix']+'_'+t+'(c)')
 assert text.count(slot['marker'])==1;text=text.replace(slot['marker'],v)
(B/'fixture.cpp').write_text(compile_bridge(text))
for name in ['qa_stage_alpha.h','native_stage_alpha.h','qa_native_stage_alpha.h','qa_load_icon.h','qa_confessional.h','native_load_icon.h']:(B/name).write_bytes((R/'Source/native-motion'/name).read_bytes())
(B/'storage.c').write_bytes((F/'base-storage.c').read_bytes());clock=effective(next(u for u in M['units']if u['id']==3));(B/'publisher.c').write_bytes(clock.read_bytes())

post_before=strip_cf_post(physicals['700007b8c0'])
post_after=post_before.replace('const uint64_t model_caller=c->x[30];','const uint64_t model_caller=c->x[30]; uint64_t post_token=0;').replace('qa_cf_created(c,c->x[20],c->x[21],cf_caller);','post_token=qa_cf_post_begin(c->x[20],c->x[21],model_caller); qa_cf_created(c,c->x[20],c->x[21],cf_caller);').replace('cf_native_created(c,c->x[21],model_caller);','cf_native_created(c,c->x[21],model_caller); qa_cf_post_complete(c,c->x[20],c->x[21],model_caller,post_token);')
assert strip_cf_post(post_before)==post_before and strip_cf_post(post_after)==post_before
for bad in [post_after.replace('qa_cf_post_begin','qa_cf_post_unknown'),post_after.replace(' uint64_t post_token=0;',''),post_after.replace('cf_native_created(c,c->x[21],model_caller);',''),post_after.replace('cf_native_quad(model_caller,c->x[0]);','')]:
 try:strip_cf_post(bad)
 except AssertionError:pass
 else:raise AssertionError('unreviewed QA insertion/lost native hook admitted')
PF=Path(__file__).resolve().parent/'fixtures/native_confessional_post';POST=(a.post_header or R/'Source/native-motion/qa_confessional_post.h').resolve()
def run(cmd,label):
 p=subprocess.run(list(map(str,cmd)),cwd=O,capture_output=True,text=True);(O/(label+'.log')).write_text(p.stdout+p.stderr);assert p.returncode==0,(label,p.stderr[-2500:]);return p
E=O/'enabled-base'
run([sys.executable,PF/'prepare-enabled.py','--root',R,'--output-root',E,'--base',B,'--header',HEADER],'enabled-base')
run([sys.executable,PF/'prepare-post.py','--root',R,'--output-root',O/'post','--base',E,'--source-base',B,'--header',POST],'post')
P=O/'post'
for n in ('reader368.py','test_reader368.py','negatives.py'):shutil.copyfile(PF/n,P/n)
run([sys.executable,P/'test_reader368.py'],'reader')
run([sys.executable,P/'negatives.py','--root',R],'negative-controls')
for flag in ('','0','1x','true','01','1'):run([P/'post-fixture.exe','1',flag],'strict-'+(flag or 'empty'))
(O/'result.json').write_text(json.dumps({'passed':True,'source_inputs':pins,'core_sha256':hashlib.sha256(HEADER.read_bytes()).hexdigest(),'post_header_sha256':hashlib.sha256(POST.read_bytes()).hexdigest(),'publisher_sha256':hashlib.sha256(clock.read_bytes()).hexdigest(),'QA0':json.loads((P/'result-0.json').read_text()),'QA1':json.loads((P/'result-1.json').read_text()),'reader':json.loads((P/'reader-result.json').read_text()),'post_normalization_controls':6,'compiled_mutations':json.loads((P/'negative-result.json').read_text()),'scope':'Controlled actual callbacks, guest sine and C storage; no live/GPU/final-pack admission.'},indent=2));print(json.dumps({'passed':True,'output':str(O)}))
