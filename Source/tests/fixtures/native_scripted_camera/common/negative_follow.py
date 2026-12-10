from pathlib import Path
import shutil,subprocess,json,sys
D=Path(__file__).parent;O=D/'follow-negatives';O.mkdir(exist_ok=True)
base=(D/'native_scripted_boss_camera.h').read_text()
start=base.index(' if(e&&((vt==0x7000ac2e20ull');end=base.index(' if(e&&(f->target&0xc000000000000000ull)',start);block=base[start:end]
source_flag='(LD32(f->owner+0x1a8ull)==1u||((f->target&0xff00ull)==0x400ull&&LD32(f->owner+0x1a8ull)==13u))'
assert block.count(source_flag)==1
retain=block.replace('memcpy(e->parameters,parameters,7*sizeof(uint32_t));','memcpy(e->parameters,parameters,13*sizeof(uint32_t));').replace('!memcmp(e->parameters+7,parameters+7,6*sizeof(uint32_t))','1')
mutants=[('missing-follow-policy',block,block.replace(' if(e&&',' if(0&&e&&',1)),('retain-gain-mode-change',block,retain),('missing-source-follow-flag',block,block.replace(source_flag,'1'))]

results=[];selected=sys.argv[1:]

for name,old,new in mutants:
 if selected and name not in selected:continue
 assert base.count(old)==1,(name,base.count(old));P=O/name;P.mkdir(exist_ok=True)
 for f in D.iterdir():
  if f.is_file()and f.suffix in ['.c','.cpp','.h','.py','.json']:shutil.copyfile(f,P/f.name)
 text=base.replace(old,new)
 (P/'native_scripted_boss_camera.h').write_text(text);(P/'common.exe').unlink(missing_ok=True)
 r=subprocess.run([sys.executable,str(P/'build_common.py')],cwd=P,capture_output=True,text=True);(P/'negative.log').write_text(r.stdout+r.stderr)
 assert(P/'common.exe').exists(),(name,'compile failure is not evidence',r.stderr[-1200:]);assert r.returncode!=0,(name,'survived')
 results.append({'name':name,'compiled':True,'rejected':True,'reason':(P/'run.log').read_text(errors='replace')[-1500:]});print(name,'REJECTED',flush=True)
(D/('follow-negative-'+('-'.join(selected)if selected else'all')+'.json')).write_text(json.dumps({'passed':True,'mutants':results},indent=2))
