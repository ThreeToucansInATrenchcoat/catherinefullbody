from pathlib import Path
import argparse,json,re,subprocess,hashlib
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path);a=ap.parse_args();R=(a.root or Path(__file__).resolve().parents[2]).resolve();F=R/'Source/tests/fixtures';O=R/'Build/native-colosseum-terminal-test';O.mkdir(parents=True,exist_ok=True)
d=json.loads((R/'Source/build-manifest.json').read_text());unit=next(u for u in d['units']if str(u['source']).replace('\\','/').endswith('/main15-pausedof.c'));source=Path(unit['source']);s=source.read_text()
def fn(s):
 i=s.index('void f_70002309a0(Cpu *c) {');j=s.find('\nvoid ',i+30);return s[i:j if j>=0 else len(s)].strip()
candidate=fn(s);original=(F/'native_colosseum_terminal_original.c').read_text().strip();header=R/'Source/native-motion/native_colosseum_terminal.h';h=header.read_text();(O/header.name).write_text(h)
new='''    { const int colosseum_death_hold=catherine_hold_colosseum_death_counter(x19);
    x9 = (uint32_t)((uint32_t)x8 + !colosseum_death_hold);
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    { uint64_t ea = x19 + 0x48cull; ST32(ea, (uint32_t)x9); }
    if (colosseum_death_hold) { goto L_70002315f8; }
    if (fc_sub32(&F, CC_LT)) { goto L_70002315f8; }
    }'''
old='''    x9 = (uint32_t)((uint32_t)x8 + 0x1ull);
    (void)(fsub32(&F, (uint32_t)x8, 0x5ull));
    { uint64_t ea = x19 + 0x48cull; ST32(ea, (uint32_t)x9); }
    if (fc_sub32(&F, CC_LT)) { goto L_70002315f8; }'''
assert candidate.count(new)==1 and candidate.replace(new,old)==original
assert header.resolve() in {Path(v).resolve() for v in unit['dependencies']}
names=sorted(set(re.findall(r'\b(f_7000[0-9a-f]+)\(c\)',candidate)))
bodies={'f_7000154c30':'c->x[0]=(uintptr_t)actors[c->x[0]&1];','f_70001af1e0':'c->x[0]=1;','f_70001af280':'c->x[0]=c->x[0]==501;','f_700022a050':'c->x[0]=death;','f_7000249ca0':'++services;c->x[0]=0;','f_70001e12e0':'++rounds;c->x[0]=0;'}
stubs='\n'.join('void '+n+'(Cpu*c){'+bodies.get(n,'c->x[0]=0;')+'}'for n in names)
base=(F/'native_colosseum_terminal_harness.cpp').read_text().replace('/* STUBS */',stubs).replace('/* ORIGINAL */',original.replace('f_70002309a0(', 'original_2309a0(',1))
def run(name,body,pass_expected=True):
 code=base.replace('/* CANDIDATE */',body.replace('f_70002309a0(', 'candidate_2309a0(',1));p=O/(name+'.cpp');p.write_text(code);exe=O/(name+'.exe');command=[d['compiler'],'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(p),'-o',str(exe)];b=subprocess.run(command,capture_output=True,text=True);(O/(name+'-compile.log')).write_text(b.stdout+b.stderr);assert b.returncode==0,b.stderr[-3000:];v=subprocess.run([str(exe)],capture_output=True,text=True);(O/(name+'-run.log')).write_text(v.stdout+v.stderr);assert(v.returncode==0)==pass_expected,(name,v.returncode,v.stdout,v.stderr);return v
accepted=run('accepted',candidate);neg=[]
for name,body in [('missing_increment_gate',candidate.replace('(uint32_t)x8 + !colosseum_death_hold','(uint32_t)x8 + 1')),('missing_expiry_gate',candidate.replace('    if (colosseum_death_hold) { goto L_70002315f8; }\n',''))]:assert body!=candidate;run(name,body,False);neg.append(name)
report=dict(passed=True,accepted=json.loads(accepted.stdout),negative_controls=neg,hashes={str(p.resolve().relative_to(R)):hashlib.sha256(p.read_bytes()).hexdigest()for p in(source,header,F/'native_colosseum_terminal_original.c',F/'native_colosseum_terminal_harness.cpp')},scope='Actual f2309a0 callback and frozen authored original. Stubbed external services/actors; no GPU, VM or complete-round timing claim.')
(O/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2))
