"""Build and exercise the actual resolution transaction with deterministic allocator pressure."""
from pathlib import Path
import json,os,subprocess
R=Path(__file__).resolve().parents[2];B=R/'Build/ultrawide/checks';B.mkdir(parents=True,exist_ok=True)
m=json.loads((R/'Source/build-manifest.json').read_text());u=next(u for u in m['units'] if u['source'].endswith('/catherine_resolution_live.cpp'))
cmd=u['command'];includes=[x for x in cmd if x.startswith('-I')]
exe=B/'validate-layout-resolution.exe'
subprocess.run([cmd[0],'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS','-fms-runtime-lib=static','-I'+str(R/'Source/native-renderer'),'-I'+str(R/'Source/imports/graphics/src'),*includes,str(R/'Source/tests/ultrawide/validate_layout_resolution.cpp'),u['source'],'-o',str(exe)],cwd=R,check=True)
env={k:v for k,v in os.environ.items() if not k.startswith(('CATHERINE_','NX_'))}
subprocess.run([str(exe)],cwd=B,env=env,check=True,timeout=10)

ui=B/'validate-ui-batches.exe'
subprocess.run([cmd[0],'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS','-fms-runtime-lib=static','-I'+str(R/'Source/native-renderer'),str(R/'Source/tests/ultrawide/validate_ui_batches.cpp'),'-o',str(ui)],cwd=R,check=True)
subprocess.run([str(ui)],cwd=B,env=env,check=True,timeout=10)

gradient=B/'validate-gradient.exe'
subprocess.run([cmd[0],'-std=c++20','-O2','-fms-runtime-lib=static','-I'+str(R/'Source/native-renderer'),str(R/'Source/tests/ultrawide/validate_gradient.cpp'),'-o',str(gradient)],cwd=R,check=True)
subprocess.run([str(gradient)],cwd=B,env=env,check=True,timeout=10)

world=B/'validate-world-ready.exe'
subprocess.run([cmd[0],'-std=c++20','-O2','-fms-runtime-lib=static','-I'+str(R/'Source/imports/base/dev-start/generated/include'),str(R/'Source/tests/ultrawide/validate_world_ready.cpp'),'-o',str(world)],cwd=R,check=True)
subprocess.run([str(world)],cwd=B,env=env,check=True,timeout=10)

camera=B/'validate-window-camera.exe'
subprocess.run([cmd[0],'-std=c++20','-O2','-fms-runtime-lib=static',*includes,'-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(R/'Source/tests/ultrawide/validate_window_camera.cpp'),'-o',str(camera)],cwd=R,check=True)
subprocess.run([str(camera)],cwd=B,env=env,check=True,timeout=10)
