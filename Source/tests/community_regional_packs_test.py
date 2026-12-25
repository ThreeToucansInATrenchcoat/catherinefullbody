"""Validate all shipped community packs with both regional runtime profiles."""
from pathlib import Path
import json,os,subprocess,zipfile
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'Build/community-regional-packs-test'
out.mkdir(exist_ok=True)
windows=os.name=='nt'
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler'] if windows else os.environ.get('CC','clang')
cxx=compiler if windows else os.environ.get('CXX','clang++')
objects=[]
for name in ['miniz/miniz.c','miniz/miniz_tinfl.c','miniz/miniz_zip.c','zstd/zstddeclib.c']:
    source=ROOT/'Source/imports/base/third_party'/name
    obj=out/(source.stem+('.obj' if windows else '.o'))
    command=[compiler,'-O2','-DMINIZ_NO_ZLIB_APIS','-DMINIZ_NO_DEFLATE_APIS','-DMINIZ_NO_STDIO']
    if windows:command+=['-fms-runtime-lib=static']
    subprocess.run([*command,'-c',str(source),'-o',str(obj)],check=True)
    objects.append(str(obj))
exe=out/('test.exe' if windows else 'test')
flags=['-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-Wl,/opt:ref'] if windows else ['-pthread','-Wl,--gc-sections']
subprocess.run([cxx,'-std=c++20','-O2','-ffunction-sections',*flags,
                str(ROOT/'Source/tests/community_regional_packs_test.cpp'),*objects,'-o',str(exe)],check=True)
packs=out/'packs';packs.mkdir(exist_ok=True)
with zipfile.ZipFile(ROOT/'Source/resources/Catherine-Languages.zip') as archive:
    for name in archive.namelist():
        if name.endswith('.pak') and '/' not in name and '\\' not in name:
            (packs/name).write_bytes(archive.read(name))
subprocess.run([str(exe),str(packs)],check=True)
