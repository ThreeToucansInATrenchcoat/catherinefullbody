from pathlib import Path
import sys,subprocess,json,os,re
D=Path(sys.argv[1]).resolve();R=Path(sys.argv[2]).resolve();obj=Path(sys.argv[3]).resolve();c=json.loads((R/'Source/build-manifest.json').read_bytes())['compiler']if os.name=='nt'else os.environ.get('CXX','clang++');inc=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')];base=(D/'candidate.c').read_text(encoding='utf-8');tail=re.search(r'if \(recurring_authored && !catherine_timing_tick\(\)\) goto (L_[0-9a-f]+);',base)[1];end=re.search(r'if \(\(uint32_t\)x1 != 0\) \{ goto (L_[0-9a-f]+); }',base)[1]
caller=re.search(r'recurring_caller == 0x[0-9a-f]+ull &&',base)[0];vt=re.search(r'LD64\(x19\) == 0x[0-9a-f]+ull &&',base)[0];kind=re.search(r'LD32\(x19 \+ 0x148ull\) == [0-9]+u &&',base)[0]
muts={'missing_tick_gate':('if (recurring_authored && !catherine_timing_tick())','if (0)'), 'old_elapsed_on_ticks':('!recurring_authored && ','') ,'y_elapsed_on_ticks':('!recurring_authored && ',''),'missing_policy':(' && catherine_native_presentation_enabled()',''),'missing_caller':(caller,'1 &&'),'missing_type':(vt,'1 &&'),'missing_kind':(kind,'1 &&'),'missing_RMode':('(c->fpcr & 0x00c00000u) == 0 &&','1 &&'),'missing_legacy':('!(LD8(0x7000d06360ull) & 1u)) {','1) {'),'missing_dt_domain':('recurring_dt <= 0x3dcccccdu','1'),'skip_common_tail':('goto '+tail+';','goto '+end+';')}
rows=[]
for name,(a,b)in muts.items():
 assert a in base,name
 q=D/'mutants'/name;q.mkdir(parents=True,exist_ok=True)
 for f in ['fixture.cpp','actual.c','constants.bin','7000197660.c']:(q/f).write_bytes((D/f).read_bytes())
 changed=base.replace(a,b)if name=='old_elapsed_on_ticks'else base.replace(a,b,1)
 if name=='y_elapsed_on_ticks':left,right=base.rsplit(a,1);changed=left+b+right
 if name=='skip_common_tail':changed=base.replace('if (recurring_authored && !catherine_timing_tick()) goto '+tail+';','if (recurring_authored && !catherine_timing_tick()) goto '+end+';')
 (q/'candidate.c').write_text(changed,encoding='utf-8')
 cmd=[c,'-std=c++20','-O2','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-D_CRT_SECURE_NO_WARNINGS',*inc,str(q/'fixture.cpp'),str(obj),'-o',str(q/'test.exe')];v=subprocess.run(cmd,capture_output=True,text=True);(q/'compile.log').write_text(v.stdout+v.stderr,encoding='utf-8');assert v.returncode==0,(name,v.stderr)
 v=subprocess.run([str(q/'test.exe'),str(q/'constants.bin')],capture_output=True,text=True);(q/'run.log').write_text(v.stdout+v.stderr,encoding='utf-8');assert v.returncode!=0,name;rows.append({'mutation':name,'rejected':True})
print(json.dumps({'passed':True,'mutants':rows}))
