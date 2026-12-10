from pathlib import Path
import hashlib,json,shutil,subprocess,re
P=Path(__file__).resolve().parent;cfg=json.loads((P/'portable-config.json').read_text());R=Path(cfg['root']);c=cfg['cxx'];inc=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(P)]
base=(P/'188fa0.candidate.c').read_text();variants={
'missing_grid_gate':('!catherine_timing_tick()','0'),
'hold_entire_callback':('&&!catherine_timing_tick())goto L_70001894e8;','&&!catherine_timing_tick())goto L_7000189048;'),
'missing_published_policy':(' && catherine_native_presentation_enabled() &&',' && 1 &&'),
'missing_caller':('native_grid_caller==0x7000188f6cull','1'),
'missing_vtable':('LD64(x19)==0x7000ac2e20ull','1'),
'missing_kind':('LD32(x19+0x148ull)==8u','1'),
'missing_rmode':('!(c->fpcr&0xc00000u)','1'),
'missing_legacy':('!(LD8(0x7000d06360ull)&1u)','1'),
'pause_falls_back_to_discrete_source':('dt>=0.f','dt>0.f'),
'inverted_tick':('!catherine_timing_tick()','catherine_timing_tick()')}
out=[]
for name,(a,b) in [('baseline',(None,None)),*variants.items()]:
 assert a is None or base.count(a)==1,(name,base.count(a));O=P/'compiled-mutants'/name;O.mkdir(parents=True,exist_ok=True)
 for f in P.iterdir():
  if f.is_file() and f.suffix in ['.c','.cpp','.bin','.obj']:shutil.copy2(f,O/f.name)
 (O/'188fa0.candidate.c').write_text(base if a is None else base.replace(a,b))
 # Guard mutants must reject semantic fallback, not just omitted diagnostic read-count assertions.
 fixture=(O/'fixture.cpp').read_text();fixture=re.sub(r'assert\(count_read\(b\.access,.*?;', '', fixture);(O/'fixture.cpp').write_text(fixture)
 cmd=[c,'-std=c++20','-O2','-march=x86-64-v3','-fno-strict-aliasing','-ffp-contract=off',*inc,str(O/'fixture.cpp'),str(P/'publisher.obj'),str(P/'scripted-storage.obj'),'-o',str(O/'mutant.exe')];r=subprocess.run(cmd,capture_output=True,text=True);(O/'compile.log').write_text(r.stdout+r.stderr);assert r.returncode==0,r.stderr[-2500:]
 r=subprocess.run([str(O/'mutant.exe'),str(O/'constants.bin')],capture_output=True,text=True);(O/'run.log').write_text(r.stdout+r.stderr);assert (r.returncode==0) if a is None else (r.returncode!=0),name;out.append({'mutant':name,'compiled':True,'rejected':a is not None,'exit_code':r.returncode,'reason':r.stderr.splitlines()[0] if r.stderr else ('baseline-pass' if a is None else 'nonzero')})
(P/'negative-result.json').write_text(json.dumps({'passed':True,'mutants':out},indent=2)+'\n');print(json.dumps(out,indent=2))
