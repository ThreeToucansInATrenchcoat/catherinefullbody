from pathlib import Path
import shutil,subprocess,json,sys
D=Path(__file__).resolve().parent
mutants={
'missing_begin':('runtime/700006ecd0.c','catherine_native_gauge_needle_begin(c,x19,(uint32_t)x8);','(void)0;'),
'missing_normal':('runtime/700006ecd0.c','catherine_native_gauge_capture_normal(c,x19,VS32(0));','(void)0;'),
'missing_impulse':('runtime/700006ecd0.c','catherine_native_gauge_capture_impulse(c,x19,VS32(1));','(void)0;'),
'missing_commit':('runtime/700006ecd0.c','catherine_native_gauge_needle_commit(c,x19);','(void)0;'),
'missing_B0_operand':('runtime/70002e8af0.c','ST128(ea, catherine_native_gauge_rotation_bits(c,x0,c->v[0]));','ST128(ea, c->v[0]);'),
'missing_root_upper':('gauge_needle_policy.h','if(c->x[29]!=c->sp+16||LD64(c->sp+24)!=0x7000088bfcull)return original;','/* missing Rootupper */'),
'missing_aux_upper':('gauge_needle_policy.h','if(c->x[29]!=c->sp+16||LD64(c->sp+24)!=0x7000070670ull)return original;','/* missing auxupper */'),
'missing_wrapper_bound':('gauge_needle_policy.h','||wrapper!=c->sp+0x150ull',''),
}
results=[]
for name,(file,old,new)in mutants.items():
 O=D/'five-negatives'/name;O.mkdir(parents=True,exist_ok=True)
 for p in D.iterdir():
  if p.is_file()and p.suffix in ['.c','.cpp','.h','.py','.json']and p.name!='negative_five.py':shutil.copyfile(p,O/p.name)
 shutil.copytree(D/'runtime',O/'runtime',dirs_exist_ok=True)
 p=O/file;s=p.read_text();assert s.count(old)==1,(name,s.count(old));p.write_text(s.replace(old,new,1))
 r=subprocess.run([sys.executable,str(O/'build_full.py')],capture_output=True,text=True);(O/'negative.log').write_text(r.stdout+r.stderr);assert(O/'full.exe').exists()and(O/'full-run.log').exists(),(name,'compilefailure',r.stderr[-1000:]);log=(O/'full-run.log').read_text();assert r.returncode!=0 and any(x in log for x in ['Assertion failed','NOTFRESH','unqualified read']),(name,'survived',log[-800:]);results.append({'name':name,'compiled':True,'rejected':True,'tail':log[-500:]})
(D/'five-negative-result.json').write_text(json.dumps({'passed':True,'mutants':results},indent=2));print('PASS eight compiled actual5/SDKhook/caller/wrapper mutants')
