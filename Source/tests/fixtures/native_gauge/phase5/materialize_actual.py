"""Compile the validated current candidates, with reversible test-only aliases."""
from pathlib import Path
import re,json,hashlib
RUNTIME=['700006ea10','700006ecd0','700006fe50','70000884f0','70002e8ad0','70002e8af0']
def validate_current_source(name,current,pins,preview=None):
 digest=lambda s:hashlib.sha256(s.replace('\r\n','\n').strip().encode()).hexdigest()
 if preview is not None:assert digest(current)in[pins['original'],pins['candidate']],('Unreviewed preview Source',name)
 candidate=current if preview is None else preview
 assert digest(candidate)==pins['candidate'],('Reviewed gauge hooks missing or changed',name)
 authored=re.sub(r'^    catherine_native_gauge_(?:reset|begin|curve|prepare|needle_begin|capture_normal|capture_impulse|needle_commit|D_prepare)\([^\n]*\);\n','',candidate,flags=re.M)
 authored=authored.replace(' catherine_native_gauge_clip(c); return;',' return;').replace('catherine_native_gauge_bits(c,x0,c->v[0])','c->v[0]').replace('catherine_native_gauge_rotation_bits(c,x0,c->v[0])','c->v[0]')
 assert digest(authored)==pins['original'],('Gauge inverse mismatch',name)
 return authored,candidate
def transformed(name,source,five):
 aliases=[]
 def sub(old,new):
  nonlocal source
  if old in source:source=source.replace(old,new);aliases.append((old,new))
 if name=='700006ecd0':
  sub('void f_700006ecd0(Cpu *c) {','void candidate_update(Cpu *c) {')
  sub('f_700006fe50(c)','candidate_render(c)')
  sub('catherine_native_gauge_begin(c,c->x[0]);','gauge_begin(c,c->x[0]);')
 if name=='700006fe50':
  sub('void f_700006fe50(Cpu *c) {','void candidate_render(Cpu *c) {')
  sub('catherine_native_gauge_prepare(c,x19,','gauge_prepare(c,x19,')
  if five:sub('catherine_native_gauge_D_prepare(c,x19,sp_+0x150ull);','gauge_D_prepare_adapter(c,x19,sp_+0x150ull);')
 if name=='70002e8ad0':sub('catherine_native_gauge_bits(c,x0,c->v[0])','gauge_sink(c,x0,c->v[0])')
 if five and name=='70002e8af0':sub('catherine_native_gauge_rotation_bits(c,x0,c->v[0])','rotation_trace(c,x0,c->v[0])')
 return source,aliases
def emit(O,names):
 O=Path(O);five=(O/'phase5-entry.h').exists();runtime={n:(O/'runtime'/(n+'.c')).read_text().strip()for n in RUNTIME}
 production={};proof={}
 for n,s in runtime.items():
  out,aliases=transformed(n,s,five);inverse=out
  for old,new in reversed(aliases):inverse=inverse.replace(new,old)
  assert inverse==s,('Candidate aliases are not byte-exact reversible',n)
  production[n]=out
  proof[n]={'candidate_sha256':hashlib.sha256(s.encode()).hexdigest(),'compiled_roundtrip_sha256':hashlib.sha256(inverse.encode()).hexdigest(),'exact':True,'aliases':aliases}
 helpers=[]
 for n in dict.fromkeys([*names,*RUNTIME]):
  if n in ['700006ecd0','700006fe50']:continue
  helpers.append(production[n]if n in production else(O/(n+'.c')).read_text())
 baseline='\n'.join((O/(n+'.c')).read_text()for n in ['700006ecd0','700006fe50'])
 bodies=baseline+'\n'+'\n'.join(helpers)
 candidate=production['700006ecd0']+'\n'+production['700006fe50']
 services=(O/'full-services.cpp').read_text()
 if five:services+='\nstatic void gauge_D_prepare_adapter(Cpu*c,uint64_t o,uint64_t w){catherine_native_gauge_D_prepare(c,o,bad_rotation_wrapper?0xdeadbeefull:w);debug_D(c,o,w);}\n'
 defined=set(re.findall(r'void\s+(f_[0-9a-f]+)\(Cpu',bodies+(O/'guest-math.cpp').read_text()+services))
 needed=set(re.findall(r'\b(f_[0-9a-f]+)\(c\)',bodies+candidate));missing=needed-defined
 stubs='\n'.join('void '+n+'(Cpu*){fputs("UNEXECUTED '+n+'\\n",stderr);abort();}'for n in sorted(missing))
 cfg=json.loads(next((p/'portable-config.json')for p in[O,*O.parents]if(p/'portable-config.json').is_file()).read_text())
 tail=(O/('disabled-test.cpp'if cfg.get('disabled')else'full-test.cpp')).read_text()
 (O/'full.cpp').write_text('#define ROTATION_SPARSE 1\n#include "full_prefix.cpp"\n#include <cassert>\n#include "full-prototypes.h"\nextern "C" void f_70005c8010(Cpu*);extern "C" void f_70005c8020(Cpu*);\n#include "guest-math.cpp"\nvoid candidate_render(Cpu*);\n'+services+'\n'+stubs+'\n'+bodies+'\n'+candidate+'\n'+tail)
 emitted=(O/'full.cpp').read_text()
 for n,expected in production.items():
  symbol={'700006ecd0':'candidate_update','700006fe50':'candidate_render'}.get(n,'f_'+n)
  at=emitted.index('void '+symbol+'(Cpu *c) {');start=emitted.index('{',at);depth=0
  for end in range(start,len(emitted)):
   depth+=(emitted[end]=='{')-(emitted[end]=='}')
   if not depth:break
  assert emitted[at:end+1].strip()==expected.strip(),('Actual emitted candidate drift',n)
  proof[n]['actual_compiled_body_exact']=True
 (O/'materialized-candidates.json').write_text(json.dumps({'passed':True,'all_six_actual_candidates':proof},indent=2))
