from pathlib import Path
import json,subprocess,re,time
O=Path(__file__).resolve().parent;cfg=json.loads((O/'portable-config.json').read_text());R=Path(cfg['root']);compiler=cfg['cxx'];base=(O/'1a1d80.candidate.c').read_text();original=(O/'1a1d80.actual.c').read_text().replace('void original_job(','void candidate_job(')
a=base.index('L_70001a4d4c:');b=base.index('L_70001a4de4:');part=base[a:b]
def region(p):return base[:a]+p+base[b:]
mods={
 'missing-event-correction':original,
 'missing-rearm-gate':base.replace('(x8==1u || x8==2u || x8==3u)','(x8==2u || x8==3u)',1),
 'native-subtraction-on-authored-tick':region(part.replace('if (periodic_abs>0x3dcccccdu || ((periodic_bits&0x80000000u)&&periodic_abs))','if (1)')),
 'missing-callee-SP-publication':base.replace('        c->sp=sp_; // Earlier original App/grid calls normally publish this callee frame.','        /* missing SP publication */',1),
 'whole-callback-gate':base.replace('    FN_ENTER(0x70001a4bc0ull);','    FN_ENTER(0x70001a4bc0ull);\n    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick()){c->x[0]=0;return;}',1),
 'skip-actual-native-tail':base.replace('goto L_70001a5018;','goto L_70001a502c;',1),
 'missing-legacy-fence':base.replace('!(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick()', '!catherine_timing_tick()',1),
 'gate-initial-state0':base.replace('(x8==1u || x8==2u || x8==3u)','(x8==0u || x8==1u || x8==2u || x8==3u)',1),
 'freeze-invalid-instead-of-original-fallback':region(part.replace('c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,periodic_bits);','c->v[0]=0;')),
}
D=O/('negative-run-'+str(time.time_ns()));D.mkdir();results=[]
for name,text in mods.items():
 assert text!=base,name
 d=D/name;d.mkdir();(d/'1a1d80.candidate.c').write_text(text);(d/'fixture.cpp').write_bytes((O/'fixture.cpp').read_bytes());cmd=[compiler,'-std=c++20','-O2','-march=x86-64-v3','-fno-strict-aliasing','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS','-I'+str(O),'-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(d/'fixture.cpp'),str(O/'publisher.obj'),'-o',str(d/'fixture.exe')];q=subprocess.run(cmd,capture_output=True,text=True);(d/'compile.log').write_text(q.stdout+q.stderr);assert not q.returncode,(name,q.stderr[-3000:]);q=subprocess.run([str(d/'fixture.exe'),str(O/'constants.bin')],capture_output=True,text=True,timeout=20);(d/'run.log').write_text(q.stdout+q.stderr);assert q.returncode!=0,name;assert 'assert' in q.stderr.lower()or'TAIL_FRAME_OR_OWNER_TRIPWIRE'in q.stderr,(name,q.stderr);results.append(dict(name=name,rejected=True,returncode=q.returncode,stderr=q.stderr[-1000:]))
out=dict(passed=True,controls=len(results),results=results);(D/'result.json').write_text(json.dumps(out,indent=2));print(json.dumps(dict(passed=True,controls=len(results),path=str(D/'result.json'))))
