from pathlib import Path
import shutil,subprocess,sys,json
D=Path(__file__).resolve().parent
mutants={
 'missing_capture':('runtime/70000884f0.c','catherine_native_gauge_clip(c); ',''),
 'missing_later_context':('gauge_clip_policy.h','unsigned index=caller==0x7000087c20ull;','unsigned index=caller==0x7000087c20ull;if(index)return;'),
 'source_instead_native_base':('gauge_clip_policy.h','activeclip_evaluate(c,frame,quaternion,native,','activeclip_evaluate(c,frame,quaternion,source,'),
 'one_use_tag':('native_gauge_curve.h','u128 result=original;memcpy(&result,wanted,12);','t->valid=0;u128 result=original;memcpy(&result,wanted,12);'),
}
results=[]
for name,(file,old,new) in mutants.items():
 O=D/'clip-negatives'/name;O.mkdir(parents=True,exist_ok=True)
 for p in D.iterdir():
  if p.is_file()and p.suffix in ['.py','.cpp','.c','.h','.json']:shutil.copy2(p,O/p.name)
 shutil.copytree(D/'runtime',O/'runtime',dirs_exist_ok=True)
 p=O/file;s=p.read_text();assert s.count(old)==1,(name,s.count(old));p.write_text(s.replace(old,new,1))
 r=subprocess.run([sys.executable,'build_full.py'],cwd=O,capture_output=True,text=True);(O/'negative.log').write_text(r.stdout+r.stderr)
 assert(O/'full.exe').exists()and(O/'full-run.log').exists(),(name,'compilefailed',r.stderr[-1000:])
 log=(O/'full-run.log').read_text();assert r.returncode!=0 and 'Assertion failed' in log,(name,'survived',log)
 results.append({'name':name,'compiled':True,'rejected':True,'reason':log[-700:]})
(D/'clip-negative-result.json').write_text(json.dumps({'passed':True,'mutants':results},indent=2));print('PASS four compiled actualclip/later-context/retained-tag mutants')
