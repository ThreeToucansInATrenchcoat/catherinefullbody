from pathlib import Path
import subprocess,shutil,json,sys,time
D=Path(__file__).resolve().parent;H='native_boss_block_color.candidate.h';runroot=D/('color-negative-'+str(time.time_ns()));runroot.mkdir();rows=[]
mutants=[('missing-gain','70001aab80.candidate.c','c->v[12]=fixture_bf_color_gain(c,native_color_owner,native_caller,VS32(12));',''),('zero-drifts',H,'double step=fmin((double)dt*30.,1.);','double step=db?fmin((double)dt*30.,1.):1.;'),('legacy',H,'||(LD8(0x7000d06360ULL)&1u)',''),('rounding',H,'||(c->fpcr&0xc00000u)',''),('epoch0',H,'!(frame>>32)||',''),('owner-type',H,'||LD64(owner)!=LD64(0x7000ccb200ULL)+16',''),('world-type',H,'if(!world||LD64(world)!=vt)return original;','if(!world)return original;'),('task-type',H,'||LD64(task)!=LD64(0x7000ccb638ULL)+16','')]
for name,file,old,new in mutants:
 out=runroot/name;out.mkdir()
 for f in D.iterdir():
  if f.is_file()and(f.suffix!='.bin'or f.name=='numeric-constants.bin')and(f.suffix in('.h','.c','.cpp','.inc','.json','.bin')or f.name=='build.py')and f.name!='packets.bin':shutil.copy2(f,out/f.name)
 p=out/file;s=p.read_text();assert old in s,(name,file);p.write_text(s.replace(old,new));r=subprocess.run([sys.executable,str(out/'build.py')],capture_output=True,text=True,timeout=45);(out/'negative.log').write_text(r.stdout+r.stderr);assert(out/'fixture.exe').exists()and r.returncode,(name,r.stdout,r.stderr);rows.append({'name':name,'compiled':True,'rejected':True});print(name,'REJECTED',flush=True)
(D/'color-negative-result.json').write_text(json.dumps({'passed':True,'controls':rows},indent=2));print('PASS',len(rows))
