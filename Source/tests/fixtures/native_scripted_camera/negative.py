from pathlib import Path
import subprocess,shutil,json,hashlib,sys
D=Path(__file__).resolve().parent; O=D/'negative-results';O.mkdir(exist_ok=True)
mutants=[
('finish-stage-type','native_scripted_boss_camera.h',' if(!stage||LD64(stage)!=0x7000ad96e0ull)return 0;',''),
('finish-current-stage','native_scripted_boss_camera.h','||LD64(world+0x668)!=stage',''),
('class8-reentry','188fa0.candidate.c','    catherine_scripted_boss_camera_reset(x19);',''),
('class8-five-reentry','18a880.candidate.c','    catherine_scripted_boss_camera_reset(x19);',''),
('class9-three-reentry','18bd10.candidate.c','    catherine_scripted_boss_camera_reset(x19);',''),
('class9-five-reentry','18d1d0.candidate.c','    catherine_scripted_boss_camera_reset(x19);',''),
('kind-fence','native_scripted_boss_camera.h','||LD32(owner+0x148)!=kind',''),
('profile-floor-fence','native_scripted_boss_camera.h','||floor!=(kind==8?5u:6u)',''),
('profile-phase-fence','native_scripted_boss_camera.h','if(phase<(kind==8?1u:2u)||phase>3)return 0;',''),
('no-target-offset','native_scripted_boss_camera.h',' uint32_t kind=vt==',' (void)LD64(owner+0x6b8);uint32_t kind=vt=='),

('cold-owner','native_scripted_boss_camera.h',' if(!sc_thread||__atomic_load_n(&sc_owner_thread,__ATOMIC_ACQUIRE)!=sc_thread)return 0;',''),
('held-state','native_scripted_boss_camera.h','else for(unsigned i=0;i<7;++i)ST32','else if(0)for(unsigned i=0;i<7;++i)ST32'),
('completion-produce','candidate.c','if(!scripted_filter || scripted_frame.logical_update){','if(1){'),
('completion-consume','action8-candidate.c','if(catherine_scripted_boss_camera_hold_completion(c,x19))','if(0&&catherine_scripted_boss_camera_hold_completion(c,x19))'),
('mxcsr','native_scripted_boss_camera.h','__builtin_ia32_ldmxcsr(mx);','/* missing host restore */'),
('pure-policy','native_scripted_boss_camera.h','||!catherine_native_presentation_enabled()',''),
('epoch-zero','native_scripted_boss_camera.h','||!(frame>>32)',''),
('mode0-reset','action8-candidate.c','catherine_scripted_boss_camera_reset(x19);','/* reset missing */'),
('generation-tail','native_scripted_boss_camera.h','||catherine_scripted_boss_camera_generation()!=f->generation',''),
('model-type','native_scripted_boss_camera.h','if(!model||LD64(model)!=0x70009f5a10ull)','if(!model)'),
('native-tail','candidate.c','if(scripted_filter && scripted_frame.render_valid){','if(0 && scripted_filter && scripted_frame.render_valid){'),
]
results=[]
for name,file,old,new in mutants:
 p=O/name;p.mkdir(exist_ok=True)
 for f in D.iterdir():
  if f.is_file() and f.suffix in ('.py','.c','.cpp','.h','.json') and f.name not in ('negative.py',):shutil.copy2(f,p/f.name)
 (p/'actual.exe').unlink(missing_ok=True)
 s=(p/file).read_text();assert old in s,(name,old);(p/file).write_text(s.replace(old,new,1))
 r=subprocess.run([sys.executable,str(p/'build.py')],cwd=p,capture_output=True,text=True);(p/'negative.log').write_text(r.stdout+r.stderr)
 # Compile success is mandatory: only runtime rejection is evidence.
 assert (p/'actual.exe').exists(),(name,'did not compile',r.stderr[-1000:])
 assert r.returncode!=0,(name,'survived')
 results.append({'name':name,'rejected':True,'exit':r.returncode,'log':str(p/'negative.log')})
 print(name,'rejected',flush=True)
(D/'negative-result.json').write_text(json.dumps({'passed':True,'mutants':results},indent=2))
