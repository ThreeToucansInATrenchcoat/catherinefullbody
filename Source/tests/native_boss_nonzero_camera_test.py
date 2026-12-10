"""Asset-free actual17nonzero-site stage for the composed scripted-camera driver.

Imports do not compile or launch anything. run_stage consumes the master driver's
fresh actual callbacks/core/one-reset parent/publisher/SDK materialization.
"""
from pathlib import Path
import hashlib,json,os,re,shutil,subprocess,sys
FIX=Path(__file__).parent/'fixtures/native_boss_nonzero_camera'

def run_stage(root,materialized_shared0,output_dir,fn,negatives=False):
 root,shared,out=(Path(p).resolve()for p in(root,materialized_shared0,output_dir));out.mkdir(parents=True,exist_ok=False)
 proof={};hook='    catherine_scripted_boss_camera_reset(x19);\n'
 pins=json.loads((FIX/'source-pins.json').read_text())
 for short,digest in pins.items():
  body=fn('7000'+short.zfill(6)).strip().replace('\r\n','\n')
  if short in ['196010','189880','18c190']:
   assert body.count(hook)==1,('actual missing/duplicate reset',short)
   authored=body.replace(hook,'')
   assert hashlib.sha256(authored.encode()).hexdigest()==digest,('actual inverse source drift',short)
   if short=='196010':
    assert body==(shared/'196010.source.c').read_text().strip()
    assert authored==(shared/'196010.authored.c').read_text().strip()
    (out/'196010.authored.c').write_text(authored+'\n')
    (out/'196010.source.c').write_text(body+'\n')
   else:
    (out/(short+'.candidate.c')).write_text(body+'\n')
    (out/(short+'.source.c')).write_text(authored+'\n')
  else:
   assert hashlib.sha256(body.encode()).hexdigest()==digest,('actual nonzero source drift',short)
   (out/(short+'.source.c')).write_text(body+'\n')
  proof[short]=hashlib.sha256(body.encode()).hexdigest()
 for n in ['native_scripted_boss_camera.h','native_camera_neutral.h','four_cases.cpp','edge_oracle.cpp','storage.c','sdk-storage.c','publisher.c','qa_sdk10604.h','build-config.json']:
  shutil.copyfile(shared/n,out/n)
 shutil.copyfile(shared/'base.cpp',out/'base.cpp')
 for n in ['prepare.py','common_services.cpp','generic_cases.cpp','common_cases.cpp','action4_cases.cpp','neutral_constants.h']:
  shutil.copyfile(FIX/n,out/n)
 cfg=json.loads((out/'build-config.json').read_text());assert Path(cfg['root']).resolve()==root
 cc=cfg['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
 inc=['-I'+str(out)]+['-I'+str(root/p)for p in['Source/imports/base/dev-start/runtime-nofn','Source/imports/base/guest-timing/include','Source/native-motion','Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800']]
 env=os.environ.copy();env.update({k:'0'for k in['CATHERINE_QA_NATIVE_ACTORS','CATHERINE_QA_NATIVE_BOSS_EVENTS','CATHERINE_NATIVE_ENVIRONMENT']})
 def run(cmd,label):
  r=subprocess.run(cmd,cwd=out,capture_output=True,text=True,env=env);(out/(label+'.log')).write_text(r.stdout+r.stderr);assert r.returncode==0,(label,r.stderr[-2200:]);return r.stdout
 run([sys.executable,str(out/'prepare.py')],'prepare')
 parent=(out/'196010.source.c').read_text().strip();cpp=(out/'common.cpp').read_text();assert parent.replace('f_7000196010','common_trial',1)in cpp,'generator did not compile actual parent'
 run([cc,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(out/'publisher.c'),'-o',str(out/'publisher.obj')],'publisher')
 storage=[cc,'-std=c11','-O2',*inc,'-Dcatherine_scripted_boss_camera_finish=scripted_real_finish','-c',str(out/'storage.c'),'-o',str(out/'storage.obj')]
 run(storage,'storage')
 run([cc,'-std=c11','-O2','-D_POSIX_C_SOURCE=200809L',*inc,'-c',str(out/'sdk-storage.c'),'-o',str(out/'sdk-storage.obj')],'sdk-storage')
 run([cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing',*inc,'-c',str(out/'common.cpp'),'-o',str(out/'common.obj')],'compile')
 link=[cxx,str(out/'common.obj'),str(out/'publisher.obj'),str(out/'storage.obj'),str(out/'sdk-storage.obj'),'-o',str(out/'common.exe')]
 run(link,'link');result=run([str(out/'common.exe')],'run')
 for word in ['LEGACY actualcommon idlecarry4 PASS','NZ unchangedlegacykeys9 PASS','NZ fullSourcefallback16 PASS','NZ ordered Source8788 admitted8121 freshSDK5368 PASS','NZ dt0 actualproducer48 resume/gain/carry36 PASS']:
  assert word in result,('missing nonzero evidence',word)
 assert ' authored0 PASS' in result,'authored parent unexpectedly selected by positive actual route'
 sites=re.findall(r'sites(\d+) needed(\d+)',result);assert len(sites)==12 and all(a==b for a,b in sites)and sum(int(a)for a,b in sites)==17
 mutants=[]
 if negatives:
  hp=out/'native_scripted_boss_camera.h';baseline=hp.read_text()
  edits=[('remove-nonzero','return sc_nonzero_key(owner,vt,night,floor,action,key);','return 0;'),('wrong-kind','if(LD32(owner+0x148)!=kind)return 0;','if(0)return 0;'),('wrong-floor','(floor!=expected_floor&&!(kind==6&&floor==2u))','0'),('unbounded-action','if(action<2u||action>maximum)return 0;','if(0)return 0;'),('wrong-branch','if(!allowed)return 0;','if(0)return 0;'),('omit-floor-key','((uint64_t)floor<<24)|((uint64_t)action<<8)|branch','((uint64_t)0<<24)|((uint64_t)action<<8)|branch'),('generic-before-legacy','if(sc_legacy_key(owner,vt,night,floor,action,key))return 1;','if(sc_nonzero_key(owner,vt,night,floor,action,key))return 1;\n if(sc_legacy_key(owner,vt,night,floor,action,key))return 1;')]
  try:
   for name,old,new in edits:
    assert baseline.count(old)==1,(name,baseline.count(old));hp.write_text(baseline.replace(old,new));run(storage,name+'-storage');run(link,name+'-link')
    r=subprocess.run([str(out/'common.exe')],cwd=out,capture_output=True,text=True,env=env);log=r.stdout+r.stderr;(out/(name+'-run.log')).write_text(log)
    assert r.returncode!=0 and any(s in log for s in ['Assertion failed','Assertion','NZ fallback mismatch','NZ refuse']),(name,'survived or unexplained failure',log[-1000:])
    mutants.append({'name':name,'compiled':True,'rejected':True})
  finally:hp.write_text(baseline)
  run(storage,'restore-storage');run(link,'restore-link');run([str(out/'common.exe')],'restored-run')
  source=(out/'common.cpp').read_text();old='if(use_authored_parent){++nz_authored_parent_dispatches;';assert source.count(old)==1
  bad=out/'authored-default.cpp';bad.write_text(source.replace(old,'if(!use_authored_parent){++nz_authored_parent_dispatches;',1))
  run([cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing',*inc,'-c',str(bad),'-o',str(out/'authored-default.obj')],'authored-default-compile')
  bad_link=[cxx,str(out/'authored-default.obj'),str(out/'publisher.obj'),str(out/'storage.obj'),str(out/'sdk-storage.obj'),'-o',str(out/'authored-default.exe')];run(bad_link,'authored-default-link')
  r=subprocess.run([str(out/'authored-default.exe')],cwd=out,capture_output=True,text=True,env=env);log=r.stdout+r.stderr;(out/'authored-default-run.log').write_text(log)
  assert r.returncode!=0 and 'nz_actual_parent_dispatches>0&&nz_authored_parent_dispatches==0' in log,('authored-default mutation survived or wrong failure',log[-1000:])
  mutants.append({'name':'authored-parent-default','compiled':True,'rejected':True})
 receipt={'passed':True,'actual_source':proof,'actual_parent_sha256':hashlib.sha256(parent.encode()).hexdigest(),'header_sha256':hashlib.sha256((out/'native_scripted_boss_camera.h').read_bytes()).hexdigest(),'producer_callbacks':12,'nonzero_store_sites':17,'source_comparisons':8788,'native_admitted':8121,'fresh_held_sdk_matrices':5368,'dt0_frames':48,'resume_gain_carry_edges':36,'legacy_keys_unchanged':9,'full_source_fallbacks':16,'mutants':mutants,'limits':['bounded clip completion/transport and side-service/config/RNG premises documented in fixture README','no game assets/private Build dependency/output history','no whole-attack/backend/GPU acceptance']}
 (out/'result.json').write_text(json.dumps(receipt,indent=2)+'\n');return receipt
