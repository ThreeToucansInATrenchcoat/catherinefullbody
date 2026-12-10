from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from native_bar_test_support import native_bar_expected,native_bar_input
from bar_test_support import materialize_bar,copy_bar_header
"""Asset-free actual Q&A ornament callbacks, source-created vertices and completed QA.
Uses the current effective VFS callbacks after integration. --preview is Build review only:
it applies hash-qualified frozen candidate functions in memory, never writes Source.
"""
from pathlib import Path
from native_load_icon_qa_support import strip_load_icon
import argparse,json,hashlib,os,subprocess,re
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path);ap.add_argument('--preview',type=Path);args=ap.parse_args()
ROOT=(args.root or Path(__file__).resolve().parents[2]).resolve();FIX=Path(__file__).parent/'fixtures';OUT=Path(os.environ.get('BAR_SUITE_OUTPUT',ROOT/'Build/native-qa-ornament-test'));OUT.mkdir(parents=True,exist_ok=True);copy_bar_header(OUT)
manifest=json.loads((ROOT/'Source/build-manifest.json').read_text());meta=json.loads((FIX/'native_qa_callbacks.json').read_text())
def local(s):
 s=str(s).replace('\\','/');return ROOT/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else ROOT/s

def effective(unit):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for c in n.get('contents',[]):visit(c)
 for i,s in enumerate(unit['command']):
  if s=='-ivfsoverlay':
   for n in json.loads(local(unit['command'][i+1]).read_text())['roots']:visit(n)
 s=unit['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  k=s.replace('\\','/').lower();assert k not in seen,'VFS cycle';seen.add(k);s=aliases[k]
 return native_bar_input(local(s))
def function(text,n):
 start=text.index('void f_7000'+n+'(Cpu *c) {');end=text.find('\nvoid ',start+30);return materialize_bar(strip_load_icon(text[start:len(text)if end<0 else end])).strip()
def rename(text,n,new):return text.replace('void f_7000'+n+'(', 'void '+new+'(',1)
original=(FIX/'native_qa_original.c').read_text();candidate=(FIX/'native_qa_candidate.c').read_text();sources={i:effective(next(u for u in manifest['units']if u['id']==i))for i in[6,9,18]};texts={i:p.read_text()for i,p in sources.items()};current={}
for n,i in meta['locations'].items():
 reference=function(original,n)
 assert hashlib.sha256(reference.encode()).hexdigest()==meta['original'][n],('Unreviewed original fixture',n)
 f=native_bar_expected(function(texts[i],n));digest=hashlib.sha256(f.encode()).hexdigest()
 if args.preview:
  assert digest in(meta['original'][n],meta['candidate'][n]),'Unreviewed Source callback: '+n
  current[n]=function(candidate,n)if digest==meta['original'][n]else f
 else:assert digest==meta.get('native_candidate',meta['candidate'])[n],'Missing/current integration mismatch: '+n;current[n]=f
 # QA adds calls; every existing Source/native call must survive in order.
 call_names=lambda body:re.findall(r'\b(f_7000[0-9a-f]+|catherine_[A-Za-z0-9_]+)\s*\(',body)
 remaining=iter(call_names(current[n]))
 for call in call_names(reference):
  assert any(actual==call for actual in remaining),('Existing callback call removed or reordered',n,call)
headers=(args.preview or ROOT/'Source/native-motion').resolve()
for name in['native_qa_ornament.h','qa_completed.h']:(OUT/name).write_bytes((headers/name).read_bytes())
(OUT/'native_load_icon.h').write_bytes((ROOT/'Source/native-motion/native_load_icon.h').read_bytes())
for name in['qa_readonly_constants.h']:(OUT/name).write_bytes((FIX/name).read_bytes())
clock_units=[u for u in manifest['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')];assert len(clock_units)==1;(OUT/'publisher.c').write_bytes(effective(clock_units[0]).read_bytes())
cc=manifest['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');includes=['-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(ROOT/'Source/imports/base/guest-timing/include'),'-I'+str(OUT)];logs=[]
def run(cmd,label,negative=False,env=None):
 p=subprocess.run(list(map(str,cmd)),capture_output=True,text=True,env=env);(OUT/(label+'.log')).write_text(p.stdout+p.stderr);logs.append(dict(label=label,returncode=p.returncode));assert(p.returncode!=0)if negative else(p.returncode==0),(label,p.stderr[-1600:]);return p
run([cc,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',OUT/'publisher.c','-o',OUT/'publisher.obj'],'publisher')
# Keep the real NativeIcon implementation linked without changing the ornament
# fixture's independent presentation policy or sine-service comparison.
(OUT/'native-icon-disabled.c').write_text('''#include "cpu.h"
#include "simd.h"
#include <stdlib.h>
#define catherine_high_refresh_active fixture_icon_high
#define catherine_native_presentation_enabled fixture_icon_presentation
#define catherine_announcement_frame_clock fixture_icon_clock
#define f_70005c8010 fixture_icon_sine_forbidden
#define CATHERINE_NATIVE_LOAD_ICON_IMPLEMENTATION 1
#include "native_load_icon.h"
int fixture_icon_high(void){return 0;}
int fixture_icon_presentation(void){return 0;}
uint64_t fixture_icon_clock(void){return 0;}
void fixture_icon_sine_forbidden(Cpu*c){(void)c;abort();}
''')
run([cc,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3',*includes,'-c',OUT/'native-icon-disabled.c','-o',OUT/'native-icon-disabled.obj'],'native-icon-disabled-C')
def materialize(family):
 text=(FIX/('native_qa_'+('lifecycle'if family=='lifecycle_c'else family)+'_harness.'+('c'if family=='lifecycle_c'else'cpp'))).read_text()
 for n in meta['markers'][family]['shared']:
  label='actual_curve_body'if n=='1f17d0'and family!='lifecycle_c'else'f_7000'+n
  marker='/* QA_CALLBACK_'+n+' */';assert text.count(marker)==1
  body=rename(current[n],n,label)
  if family!='lifecycle_c':
   body=body.replace('catherine_native_qa_quad(c);','qa_before_quad(c);')
   for k in range(4):body=body.replace('catherine_native_qa_corner('+str(k)+',ea,(uint32_t)c->v['+str(k+2)+']);','qa_corner(c,'+str(k)+',ea);')
  text=text.replace(marker,body)
 if family=='lifecycle_c':
  for label,n in[('qa_original_construct','0e23f0'),('qa_candidate_construct','0e23f0'),('qa_original_bind','0f0ad0'),('qa_candidate_bind','0f0ad0')]:
   body=function(original,n)if'original'in label else current[n];text=text.replace('/* QA_LIFECYCLE_'+label+' */',rename(body,n,label))
 else:
  n=meta['markers'][family]['producer'];text=text.replace('/* QA_ORIGINAL_PRODUCER */',rename(function(original,n),n,'original_widget')).replace('/* QA_CANDIDATE_PRODUCER */',rename(current[n],n,'candidate_widget'))
 text=text.replace('#include "cpu.h"','#include "cpu.h"\nextern "C" void catherine_native_qa_colors(const Cpu*,uint64_t,uint64_t);\nextern "C" void catherine_native_load_icon_alloc(uint64_t,uint64_t);',1)if family!='lifecycle_c'else text
 assert'/* QA_CALLBACK_'not in text and'/* QA_LIFECYCLE_'not in text
 return text
(OUT/'bar-disabled.c').write_bytes((FIX/'native_bar_msgwindow_disabled.c').read_bytes());run([cc,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3',*includes,'-c',OUT/'bar-disabled.c','-o',OUT/'bar-disabled.obj'],'bar-disabled-C')
source=materialize('lifecycle_c');(OUT/'lifecycle.c').write_text(source);run([cc,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3',*includes,'-c',OUT/'lifecycle.c','-o',OUT/'lifecycle.obj'],'lifecycle-C')
common=[cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing',*includes,OUT/'native-icon-disabled.obj',OUT/'bar-disabled.obj']
code={};exes={}
for family in['map','widget','lifecycle']:
 text=compile_bridge(materialize(family));code[family]=text;p=OUT/(family+'.cpp');p.write_text(text);exe=OUT/(family+('.exe'if os.name=='nt'else''));exes[family]=exe;run(common+[p,OUT/'publisher.obj',*([OUT/'lifecycle.obj']if family=='lifecycle'else[]),'-o',exe],family+'-compile');run([exe],family+'-default')
for family in['map','widget']:
 for fps in[30,60,120,240,1000,0]:run([exes[family],'.2','.1','.8','0','0',fps],family+'-'+str(fps))
 for fpcr,mode in[(0x1000000,0),(0x2000000,0),(0x400000,0),(0,1),(0,2),(0,3)]:run([exes[family],'.2','.1','.8',fpcr,mode,120],family+'-flags-'+str(fpcr)+'-'+str(mode))
# Discriminating mutations keep original reference functions unchanged.
header=(OUT/'native_qa_ornament.h').read_text();needle='void catherine_native_qa_colors(const Cpu*c,uint64_t primitive,uint64_t caller){';assert needle in header
(OUT/'native_qa_ornament.h').write_text(header.replace(needle,needle+'return;',1));run(common+[OUT/'map.cpp',OUT/'publisher.obj','-o',OUT/'negative-bypass.exe'],'negative-bypass-compile');run([OUT/'negative-bypass.exe'],'negative-bypass',negative=True);(OUT/'native_qa_ornament.h').write_text(header)
source=source.replace('catherine_native_qa_construct(native_qa_entry);','(void)native_qa_entry;');(OUT/'negative-lifecycle.c').write_text(source);run([cc,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3',*includes,'-c',OUT/'negative-lifecycle.c','-o',OUT/'negative-lifecycle.obj'],'negative-fresh-C');run(common+[OUT/'lifecycle.cpp',OUT/'publisher.obj',OUT/'negative-lifecycle.obj','-o',OUT/'negative-fresh.exe'],'negative-fresh-compile');run([OUT/'negative-fresh.exe'],'negative-fresh',negative=True)
result=dict(passed=True,preview=bool(args.preview),scope='Actual callbacks/currentpublisher with bounded readonlyconstants and allocator/drawservice stubs; no assets/game/GPUclaim.',effective_sources={str(i):str(p)for i,p in sources.items()},header_sha256=hashlib.sha256((OUT/'native_qa_ornament.h').read_bytes()).hexdigest(),normalized_header_sha256=hashlib.sha256(header.encode()).hexdigest(),steps=logs);(OUT/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
