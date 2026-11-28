"""Actual old-vs-new transport oracle; each configuration runs in a fresh process."""
from pathlib import Path
import json,os,subprocess
r=Path(__file__).resolve().parents[2]
out=r/'Build/root9-transport-check';out.mkdir(exist_ok=True)
m=json.loads((r/'Source/build-manifest.json').read_text(encoding='utf-8'))
includes=[a for a in next(u['command'] for u in m['units'] if u['id']==244)if a.startswith('-I')]
exe=out/'check.exe'
subprocess.run([m['linker'],'-std=c++20','-O2','-march=x86-64-v3','-fms-runtime-lib=static','-DNOMINMAX','-D_CRT_SECURE_NO_WARNINGS','-I'+str(r/'Source/native-renderer'),*includes,'-ivfsoverlay',str(r/'Source/native-renderer/selected-vfs.json'),str(r/'Source/tests/native-renderer/validate_root9_transport.cpp'),'-o',str(exe)],cwd=r,check=True)
for single,cpu,tls,sparse in [('0','0','0','1'),('1','0','0','1'),('0','2','0','1'),('0','0','1','1'),('2','2','1','1'),('2','2','1','0')]:
 env={**os.environ,'CATHERINE_NATIVE_UNOWNED_PENDING':single,'CATHERINE_NATIVE_CPU_TAG_FILTER':cpu,'CATHERINE_NATIVE_TRANSPORT_TLS_FLAGS':tls,'CATHERINE_NATIVE_EMPTY_UPLOAD':sparse}
 print('CONFIG',single,cpu,tls,sparse,flush=True);subprocess.run([str(exe)],cwd=r,env=env,check=True,timeout=120)
