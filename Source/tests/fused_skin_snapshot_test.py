from pathlib import Path
import json,subprocess,os
e=Path(__file__).resolve().parents[2];d=e/'Build/fused-skin-snapshot-tests';d.mkdir(exist_ok=True);header=(e/'Source/native-renderer/interpolated-skin-output.h').read_text();(d/'fused_snapshot_reference.h').write_text(header.replace('VerifiedSkinOutputs','OriginalVerifiedSkinOutputs').replace('InterpolatedSkinOutputs','OriginalInterpolatedSkinOutputs'))
m=json.loads((e/'Source/build-manifest.json').read_text())
for profile,flags in [('avx',['-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma']),('avx2',['-march=x86-64-v3'])]:
 exe=d/(profile+'-check.exe');subprocess.run([m['linker'],'-std=c++20','-O2','-I'+str(d),*flags,'-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-DCATHERINE_COMPAT_CPU=1','-DNOMINMAX','-I'+str(e/'Source/native-renderer'),'-I'+str(e/'Source/imports/graphics/src/nvn'),'-ivfsoverlay',str(e/'Source/native-renderer/selected-vfs.json'),str(e/'Source/tests/native-renderer/validate_fused_skin_snapshot.cpp'),'-o',str(exe)],check=True)
 results=[]
 for inplace,memo,pages,copy in [('0','0','0','1'),('1','0','1','1'),('0','1','1','1'),('1','1','1','1'),('0','2','2','2'),('1','2','2','2')]:
  p=subprocess.run([str(exe)],capture_output=True,text=True,timeout=30,env={**os.environ,'CATHERINE_PARALLEL141':inplace,'CATHERINE_PARALLEL105':memo,'CATHERINE_PROVENANCE_PAGES':pages,'CATHERINE_NATIVE_XYZ_COPY':copy});print(profile,inplace,memo,pages,copy,p.stdout,p.stderr,flush=True);assert p.returncode==0,p.returncode;results.append(dict(inplace=inplace,memo=memo,pages=pages,copy=copy,result=p.stdout))
 (d/(profile+'-results.json')).write_text(json.dumps(results,indent=2))
