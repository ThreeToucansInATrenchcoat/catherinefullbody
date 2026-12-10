"""Asset-free actual boss-camera neutral callback/publisher regression.
No game assets or Build backup is required. Finite-zero native-interval limits
are retained as reported limitations, not silently promoted to acceptance.
"""
from pathlib import Path
import argparse
a_parser=argparse.ArgumentParser();a_parser.add_argument("--scripted-preview",type=Path);a_parser.add_argument("--root",type=Path);a=a_parser.parse_args()
import hashlib,json,os,subprocess,re,time
ROOT=a.root or next(p for p in Path(__file__).resolve().parents if (p/'Source/build-manifest.json').exists())
FIX=ROOT/'Source/tests/fixtures'
OUT=ROOT/'Build'/('native-camera-neutral-test-'+str(time.time_ns()));OUT.mkdir()
manifest=json.loads((ROOT/'Source/build-manifest.json').read_text())
def local(value):
 value=str(value).replace('\\','/')
 if '/Source/' in value:return ROOT/'Source'/value.split('/Source/',1)[1]
 return Path(value) if Path(value).is_absolute() else ROOT/value
def effective(unit):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for c in n.get('contents',[]):visit(c)
 for i,a in enumerate(unit['command']):
  if a=='-ivfsoverlay':
   for n in json.loads(local(unit['command'][i+1]).read_text())['roots']:visit(n)
 name=unit['source'];seen=set()
 while name.replace('\\','/').lower() in aliases:
  k=name.replace('\\','/').lower();assert k not in seen;seen.add(k);name=aliases[k]
 return local(name)
def function(text,signature):
 a=text.index(signature);b=text.index('{',a);depth=1;i=b+1
 while depth:
  depth+=(text[i]=='{')-(text[i]=='}');i+=1
 return text[a:i]+'\n'
units=[u for u in manifest['units'] if any(str(x).replace('\\','/').endswith('/native-motion/native_camera_neutral.h') for x in u.get('dependencies',[]))];assert len(units)==1
source=effective(units[0]);text=source.read_text();callback=function(text,'void f_7000196850(Cpu *c) {').replace('void f_7000196850(', 'void f_candidate(',1)
if a.scripted_preview:
 preview=a.scripted_preview
 norm=lambda s:re.sub(r'\s+','',s)
 assert norm(function(text,'void f_7000196850(Cpu *c) {'))==norm((preview/'original.c').read_text())
 callback=(preview/'candidate.c').read_text().replace('void f_7000196850(', 'void f_candidate(',1)
scripted_header=(a.scripted_preview/'native_scripted_boss_camera.h')if a.scripted_preview else ROOT/'Source/native-motion/native_scripted_boss_camera.h'
(OUT/'native_scripted_boss_camera.h').write_bytes(scripted_header.read_bytes())
helper=function(text,'static uint32_t catherine_campaign_view_filter_weight(')
clock=effective(next(u for u in manifest['units'] if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')))
header=ROOT/'Source/native-motion/native_camera_neutral.h'
(OUT/'candidate.h').write_bytes(header.read_bytes());(OUT/'publisher.c').write_bytes(clock.read_bytes())
(OUT/'neutral_constants.h').write_bytes((FIX/'neutral_constants.h').read_bytes())
prefix=(FIX/'neutral_prefix.cpp').read_text()
prefix=prefix.replace('unsigned catherine_timing_tick(void){','extern "C" unsigned catherine_timing_tick(void){').replace('int catherine_high_refresh_active(void){','extern "C" int catherine_high_refresh_active(void){')
prefix+='\nextern "C" int catherine_native_presentation_enabled(void){return native_on;}\nextern "C" unsigned char* scripted_fixture_mem(uint64_t p){return mem(p); }\n'

load='static void load_constants(){for(auto &k:test_constants)memcpy(rodata+k.address-0x7000710000ull,k.bytes,16); }\n'
base=prefix+'\n#include "candidate.h"\n#include "native_scripted_boss_camera.h"\nextern "C" uint64_t catherine_scripted_boss_camera_generation(void){return catherine_boss_camera_generation();}\n'+helper+(FIX/'neutral_original.c').read_text()+'\n'+callback+'\n'+load
compiler=manifest['compiler'] if os.name=='nt' else os.environ.get('CC','clang');cxx=compiler if os.name=='nt' else os.environ.get('CXX','clang++')
def run(cmd,name,required=True):
 p=subprocess.run(cmd,capture_output=True,text=True);(OUT/(name+'.log')).write_text(p.stdout+p.stderr)
 if required:assert p.returncode==0,(name,p.returncode,p.stderr[-4000:])
 return p
run([compiler,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(OUT/'publisher.c'),'-o',str(OUT/'publisher.obj')],'publisher-compile')
(OUT/'scripted-storage.c').write_text('#include "cpu.h"\n#include "simd.h"\nextern unsigned char* scripted_fixture_mem(uint64_t);\n#undef LD8\n#undef LD32\n#undef LD64\n#undef ST32\n#define LD8(p) (*(uint8_t*)scripted_fixture_mem(p))\n#define LD32(p) (*(uint32_t*)scripted_fixture_mem(p))\n#define LD64(p) (*(uint64_t*)scripted_fixture_mem(p))\n#define ST32(p,v) (*(uint32_t*)scripted_fixture_mem(p)=(uint32_t)(v))\n#define CATHERINE_SCRIPTED_BOSS_CAMERA_IMPLEMENTATION\n#include "native_scripted_boss_camera.h"\n\n')
run([compiler,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3','-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),'-c',str(OUT/'scripted-storage.c'),'-o',str(OUT/'scripted-storage.obj')],'scripted-storage-compile')
command=[cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing']
for x in ['Source/imports/base/dev-start/runtime-nofn','Source/imports/base/guest-timing/include','Source/native-motion','Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800']:command+=['-I'+str(ROOT/x)]
def execute(name,code):
 (OUT/(name+'.cpp')).write_text(code);run(command+[str(OUT/(name+'.cpp')),str(OUT/'publisher.obj'),str(OUT/'scripted-storage.obj'),'-o',str(OUT/(name+'.exe'))],name+'-compile');return run([str(OUT/(name+'.exe'))],name+'-run',False)
results={}
for name in ['matrix','edges']:
 p=execute(name,base+(FIX/('neutral_'+name+'.cpp')).read_text());assert p.returncode==0,p.stderr;results[name]=dict(passed=True,stdout=p.stdout,stderr=p.stderr)
h=header.read_text();edgebody=base+(FIX/'neutral_edges.cpp').read_text();variants={}
variants['absolute-origin-negative-overshoot']=(h.replace(' if(p<0.f && dt<1.f/30.f)return candidate;','').replace(' if(p<0.f){float fold;memcpy(&fold,&candidate,4);if(value>fold)value=fold;}',''),edgebody)
variants['missing-event-reserve']=(h.replace('q->reserve=fmax(0.,(double)(1.f/30.f)-(double)dt)','q->reserve=0.'),edgebody)
variants['missing-same-epoch-dedup']=(h.replace(' else if(epoch==q->epoch)return previous; /* Once per current producer frame. */',''),edgebody)
needle=' if(dt==0.f)return previous;';a=h.rfind(needle);assert a>=0
variants['zero-dt-erases-reserve']=(h[:a]+h[a:].replace(needle,' if(dt==0.f){q->reserve=0.;return previous;}',1),edgebody)
variants['missing-active-interrupt']=(h,'\n'.join(l for l in edgebody.splitlines()if 'if(!native_camera||native_camera_layout==0||!camera_'not in l))
variants['missing-gap-reset']=(h.replace(' if(q->interrupted){q->reserve=0.;q->interrupted=0;}',''),edgebody)
variants['wrong-epoch-wrap-gap']=(h.replace(' && !(q->epoch==0xffffffffu&&epoch==1u)',''),edgebody)
variants['missing-mismatched-clock-guard']=(h.replace('||(uint32_t)frame!=delta_bits',''),edgebody)
neg=[]
for name,(changed,code) in variants.items():
 assert changed!=h or code!=edgebody,name
 (OUT/(name+'.h')).write_text(changed);p=execute(name,code.replace('#include "candidate.h"','#include "'+name+'.h"'));assert p.returncode!=0,name
 neg.append(dict(name=name,rejected=True,returncode=p.returncode,assertion=p.stderr))
report=dict(passed=True,results=results,negative_controls=neg,inputs={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest()for p in [source,clock,header]},fixtures={p.name:hashlib.sha256(p.read_bytes()).hexdigest()for p in [FIX/name for name in ('neutral_constants.h','neutral_edges.cpp','neutral_matrix.cpp','neutral_original.c','neutral_prefix.cpp')]},limitations=['Controlled external input/resource/render services; no game/GPU or scheduler coverage.','Current native_response and filter helper actual Source; frozen pre-neutral callback is the authored/fallback and old-tail negative reference.','Finite-zero differences beyond one native interval are reported, not accepted or hidden with epsilon.','Mode10 fixture intentionally bypasses unrelated dispatch table; tested callback remains actual Source.'])
(OUT/'result.json').write_text(json.dumps(report,indent=2));print(OUT/'result.json')
