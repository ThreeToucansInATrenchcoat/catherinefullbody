from pathlib import Path
import shutil,subprocess,sys,json
D=Path(__file__).parent
mutants=[('no-action4-follow','native_scripted_boss_camera.h','(4ull<<8)|(LD32(f->owner+0x1a8ull))','(9ull<<8)|(LD32(f->owner+0x1a8ull))'),('missing-phase13-fence','native_scripted_boss_camera.h','if(phase<(kind==8?3u:4u)||phase>(kind==8?4u:5u))return 0;','if(0)return 0;'),('missing-mode0-reset','189880.candidate.c','catherine_scripted_boss_camera_reset(x19);','/* removed reset */')]
out=[]
for name,f,old,new in mutants:
 dest=D/'negative-action4'/name;dest.mkdir(parents=True,exist_ok=True)
 for p in D.iterdir():
  if p.is_file()and p.suffix in ['.py','.cpp','.c','.h','.json']:shutil.copy2(p,dest/p.name)
 p=dest/f;s=p.read_text();assert s.count(old)==1,(f,s.count(old));p.write_text(s.replace(old,new))
 r=subprocess.run([sys.executable,'build_common.py'],cwd=dest,capture_output=True,text=True);(dest/'negative.log').write_text(r.stdout+r.stderr)
 assert (dest/'common.exe').exists()and (dest/'run.log').exists(),name
 log=(dest/'run.log').read_text();assert r.returncode!=0 and 'Assertion' in log and 'failed' in log,(name,r.returncode,log)
 out.append({'name':name,'compiled':True,'rejected':True,'runtime_tail':log[-500:]})
(D/'negative-action4-result.json').write_text(json.dumps(out,indent=2));print(json.dumps(out,indent=2))
