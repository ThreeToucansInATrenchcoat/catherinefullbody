from pathlib import Path
import json,subprocess,re,time
O=Path(__file__).resolve().parent;cfg=json.loads((O/'portable-config.json').read_text());R=Path(cfg['root']);compiler=cfg['cxx'];base=(O/'1a1d80.candidate.c').read_text();original=(O/'1a1d80.actual.c').read_text().replace('void original_job(','void candidate_job(')
a=base.index('L_70001a25b0:');b=base.index('L_70001a25f0:');part=base[a:b]
def region(p):return base[:a]+p+base[b:]
mods={
 'missing-event-gate':original,
 'native-subtract-on-tick':region(part.replace('    { uint64_t ea = x21 + 0x0ull; c->v[1]', '    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u)) c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,LD32(0x70031cc1e8ull));\n    { uint64_t ea = x21 + 0x0ull; c->v[1]',1)),
 'whole-callback-gate':base.replace('    FN_ENTER(0x70001a2430ull);','    FN_ENTER(0x70001a2430ull);\n    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick()){c->x[0]=0;return;}',1),
 'skip-conditional-tail':region(part.replace('goto L_catherine_1a2430_periodic_tail','goto L_70001a24e4',1)),
 'force-conditional-tail':region(part.replace('goto L_catherine_1a2430_periodic_tail','goto L_70001a26e8',1)),
 'later-phase-gate':base.replace('L_70001a24fc:;','L_70001a24fc:;\n    if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u) && !catherine_timing_tick() && LD32(x19+0x58)==3)goto L_70001a24e4;',1),
 'missing-legacy-fence':region(part.replace('if(catherine_high_refresh_active() && !(LD8(0x7000d06360ull)&1u)) {','if(catherine_high_refresh_active()) {',1)),
 'freeze-invalid-instead-of-fallback':region(part.replace('c->v[0]=catherine_app_elapsed_step(VS32(0),0x3d088889u,interval_framework_bits);','c->v[0]=0;',1)),
}
D=O/('negative-run-'+str(time.time_ns()));D.mkdir();results=[]
for name,text in mods.items():
 assert text!=base,name
 d=D/name;d.mkdir();(d/'1a1d80.candidate.c').write_text(text);(d/'fixture.cpp').write_bytes((O/'fixture.cpp').read_bytes());cmd=[compiler,'-std=c++20','-O2','-march=x86-64-v3','-fno-strict-aliasing','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS','-I'+str(O),'-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(d/'fixture.cpp'),str(O/'publisher.obj'),'-o',str(d/'fixture.exe')];q=subprocess.run(cmd,capture_output=True,text=True);(d/'compile.log').write_text(q.stdout+q.stderr);assert not q.returncode,(name,q.stderr[-3000:]);q=subprocess.run([str(d/'fixture.exe'),str(O/'constants.bin')],capture_output=True,text=True,timeout=20);(d/'run.log').write_text(q.stdout+q.stderr);assert q.returncode!=0,name;assert 'assert' in q.stderr.lower()or'BAD_COMMON_TAIL_GRID'in q.stderr,(name,q.stderr);results.append(dict(name=name,rejected=True,returncode=q.returncode,stderr=q.stderr[-1000:]))
out=dict(passed=True,controls=len(results),results=results);(D/'result.json').write_text(json.dumps(out,indent=2));print(json.dumps(dict(passed=True,controls=len(results),path=str(D/'result.json'))))
