from pathlib import Path
import json,subprocess
D=Path(__file__).resolve().parent;R=next(p for p in D.parents if(p/'Source/build-manifest.json').exists())
c=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
cmd=[c,'-std=c++20','-O2','-march=x86-64-v3','-fno-strict-aliasing','-ffp-contract=off','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(R/'Source/platform'),'-I'+str(R/'Source/native-motion'),str(D/'fixture.cpp'),str(D/'storage.obj'),str(D/'publisher.obj'),'-o',str(D/'fixture.exe')]
cc=[c,'-std=c11','-O2','-march=x86-64-v3','-ffp-contract=off','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/platform'),'-I'+str(R/'Source/native-motion'),'-c',str(D/'storage.c'),'-o',str(D/'storage.obj')]
r=subprocess.run(cc,capture_output=True,text=True);(D/'C-compile.log').write_text(r.stdout+r.stderr);assert r.returncode==0,r.stderr[-6000:]
pc=[c,'-std=c11','-O2','-c',str(D/'publisher.c'),'-o',str(D/'publisher.obj')]
r=subprocess.run(pc,capture_output=True,text=True);(D/'publisher-compile.log').write_text(r.stdout+r.stderr);assert r.returncode==0,r.stderr
r=subprocess.run(cmd,capture_output=True,text=True);(D/'compile.log').write_text(r.stdout+r.stderr);assert r.returncode==0,r.stderr[-6000:]
r=subprocess.run([str(D/'fixture.exe'),str(D/'numeric-constants.bin')],capture_output=True,text=True,timeout=30,cwd=D);(D/'run.log').write_text(r.stdout+r.stderr);assert r.returncode==0,(r.returncode,r.stdout,r.stderr);print(r.stdout)

rc=[c,'-std=c++20','-O2','-march=x86-64-v3','-fno-strict-aliasing','-ffp-contract=off','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/platform'),str(D/'renderer.cpp'),'-o',str(D/'renderer.exe')]
r=subprocess.run(rc,capture_output=True,text=True);(D/'renderer-compile.log').write_text(r.stdout+r.stderr);assert not r.returncode,r.stderr[-4000:]
r=subprocess.run([str(D/'renderer.exe'),str(D/'packets.bin')],capture_output=True,text=True,timeout=15);(D/'renderer-run.log').write_text(r.stdout+r.stderr);assert not r.returncode,(r.returncode,r.stdout,r.stderr);print(r.stdout)
