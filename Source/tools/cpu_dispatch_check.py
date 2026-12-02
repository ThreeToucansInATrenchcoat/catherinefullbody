"""Exercise automatic and forced AVX kernels without assets or user saves."""
from pathlib import Path
import json, os, subprocess, sys
ROOT = Path(__file__).resolve().parents[2]
source = ROOT/'Source/native-renderer'
output = ROOT/'Build/cpu-dispatch-checks'
output.mkdir(parents=True, exist_ok=True)
manifest = json.loads((ROOT/'Source/build-manifest.json').read_text())
windows=sys.platform=='win32'
compiler = manifest['linker'] if windows else os.environ.get('CXX','clang++')
flags = ['-std=c++20', '-O2',
         '-march=x86-64-v2', '-mavx', '-mno-avx2', '-mno-fma',
         '-D_CRT_SECURE_NO_WARNINGS', '-fno-strict-aliasing', '-ffp-contract=off',
         '-DCATHERINE_COMPAT_CPU=1', '-DCATHERINE_CPU_DISPATCH=1']
if windows:flags+=['--target=x86_64-pc-windows-msvc','-fms-runtime-lib=static']
objects = []
for name, filename, extra in [('dispatcher','cpu_dispatch.cpp',[]),
                             ('avx','cpu_kernels.cpp',['-DCPU_VARIANT=0']),
                             ('avx2','cpu_kernels.cpp',['-DCPU_VARIANT=1','-mavx2'])]:
    obj = output/(name+('.obj' if windows else '.o'))
    subprocess.run([compiler,*flags,*extra,'-c',str(source/filename),'-o',str(obj)],check=True)
    objects.append(str(obj))
exe=output/('validate_cpu_dispatch.exe' if windows else 'validate_cpu_dispatch')
subprocess.run([compiler,*flags,'-I'+str(source),
                str(ROOT/'Source/tests/native-renderer/validate_cpu_dispatch.cpp'),
                *objects,'-o',str(exe)],check=True)
rows=[]
for mode in ['auto','avx']:
    environment=dict(os.environ,CATHERINE_CPU_MODE=mode,CATHERINE_CPU_DIAGNOSTICS='1')
    result=subprocess.run([str(exe)],env=environment,capture_output=True,text=True,check=True)
    print(mode,result.stdout,flush=True)
    rows.append(dict(mode=mode,passed=True,output=result.stdout))
(output/'result.json').write_text(json.dumps(dict(passed=True,checks=rows),indent=2))
