from pathlib import Path
import subprocess,json,sys,os
D=Path(__file__).parent;cfg=json.loads((D/'build-config.json').read_text());R=Path(cfg['root']);cc=cfg['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
def run(cmd,n):
 r=subprocess.run(cmd,cwd=D,capture_output=True,text=True);(D/(n+'.log')).write_text(r.stdout+r.stderr);assert r.returncode==0,(n,r.stderr[-2000:]);return r
run([sys.executable,str(D/'prepare.py')],'prepare')
inc=['-I'+str(D)]+['-I'+str(R/p)for p in ['Source/imports/base/dev-start/runtime-nofn','Source/imports/base/guest-timing/include','Source/native-motion','Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800']]
run([cc,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(D/'publisher.c'),'-o',str(D/'publisher.obj')],'publisher')
run([cc,'-std=c11','-O2',*inc,'-Dcatherine_scripted_boss_camera_finish=scripted_real_finish','-c',str(D/'storage.c'),'-o',str(D/'storage.obj')],'storage')
run([cc,'-std=c11','-O2','-D_POSIX_C_SOURCE=200809L',*inc,'-c',str(D/'sdk-storage.c'),'-o',str(D/'sdk-storage.obj')],'sdk-storage')
run([cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing',*inc,str(D/'common.cpp'),str(D/'publisher.obj'),str(D/'storage.obj'),str(D/'sdk-storage.obj'),'-o',str(D/'common.exe')],'compile')
os.environ.update({k:'0'for k in ['CATHERINE_QA_NATIVE_ACTORS','CATHERINE_QA_NATIVE_BOSS_EVENTS','CATHERINE_NATIVE_ENVIRONMENT']})
print(run([str(D/'common.exe')],'run').stdout)
