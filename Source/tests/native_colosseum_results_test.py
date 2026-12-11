"""Real round-result callback/float wait; external resource/widget services stubbed."""
from pathlib import Path
import hashlib,json,re,subprocess
R=Path(__file__).resolve().parents[2];F=R/'Source/tests/fixtures';O=R/'Build/native-colosseum-results-test';O.mkdir(parents=True,exist_ok=True)
m=json.loads((R/'Source/build-manifest.json').read_text());u=next(u for u in m['units'] if str(u['source']).endswith('/main14-gameovernative60.c'));source=Path(u['source']);s=source.read_text()
def fn(s,name):
 i=s.index('void f_7000'+name+'(Cpu *c) {');j=s.find('\nvoid ',i+35);return s[i:j if j>=0 else len(s)].strip()
original=(F/'native_colosseum_results_original.c').read_text().strip();candidate=fn(s,'204890')
prefix='    const int colosseum_results_authored=catherine_colosseum_results_authored(c->x[0]);\n'
gate='    if (colosseum_results_authored && !catherine_timing_tick()) goto L_7000205690;\n'
assert candidate.count(prefix)==1 and candidate.count(gate)==1
assert candidate.replace(prefix,'').replace(gate,'').replace('if (!colosseum_results_authored && catherine_high_refresh_active()', 'if (catherine_high_refresh_active()')==original
header=R/'Source/native-motion/native_colosseum_results_clock.h';assert header.resolve() in {Path(v).resolve() for v in u['dependencies']};(O/header.name).write_bytes(header.read_bytes())
app=R/'Source/imports/base/guest-timing/include/app_elapsed.h';(O/app.name).write_bytes(app.read_bytes())
names=sorted(set(re.findall(r'\b(f_7000[0-9a-f]+)\(c\)',candidate)))
bodies={'f_700009c1a0':'c->x[0]=(uintptr_t)app;','f_70001f1620':'++outros;ST8(c->x[0],LD8(c->x[0])|3);','f_700008e520':'++resource_polls;c->x[0]=0;'}
stubs='\n'.join('void '+n+'(Cpu*c){'+bodies.get(n,'c->x[0]=0;')+'}' for n in sorted(set(names)|{'f_700008e520'}))
base=(F/'native_colosseum_results_harness.cpp').read_text().replace('/* STUBS */',stubs).replace('/* RESOURCE */',fn(s,'20a020')).replace('/* ORIGINAL */',original.replace('f_7000204890(', 'original_204890(',1))
def run(name,body,ok=True):
 p=O/(name+'.cpp');p.write_text(base.replace('/* CANDIDATE */',body.replace('f_7000204890(', 'candidate_204890(',1)));exe=O/(name+'.exe');b=subprocess.run([m['compiler'],'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(p),'-o',str(exe)],capture_output=True,text=True);(O/(name+'-compile.log')).write_text(b.stdout+b.stderr);assert b.returncode==0,b.stderr[-4000:];v=subprocess.run([str(exe)],capture_output=True,text=True);(O/(name+'-run.log')).write_text(v.stdout+v.stderr);assert (v.returncode==0)==ok,(name,v.returncode,v.stdout,v.stderr);return v
accepted=run('accepted',candidate);negative=[]
for name,body in [('ungated_logical_visit',candidate.replace(gate,'')),('render_delta_in_authored_wait',candidate.replace('!colosseum_results_authored && ',''))]:run(name,body,False);negative.append(name)
report=dict(passed=True,accepted=json.loads(accepted.stdout),negative_controls=negative,hashes={str(p.resolve().relative_to(R)):hashlib.sha256(p.read_bytes()).hexdigest() for p in [source,header,F/'native_colosseum_results_original.c',F/'native_colosseum_results_harness.cpp',app]},scope='Actual complete f204890, actual f20a020 resource callback and app elapsed helper. Resource readiness and external widget services are bounded stubs; no complete round/live renderer claim.')
(O/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2))
