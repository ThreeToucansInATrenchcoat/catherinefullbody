"""Compile Catherine's Windows FMV adapter from the source in this checkout."""
from pathlib import Path
import hashlib,json,os,subprocess,tempfile

def build(root,compiler,out_dir=None):
    root=Path(root).resolve();out=Path(out_dir) if out_dir else root/'Build'
    out.mkdir(parents=True,exist_ok=True)
    source=root/'Source/interpolation/catherine_interpolation.cpp'
    header=root/'Source/third_party/open-svpflow/include/open_svpflow.h'
    target=out/'CatherineInterpolation.dll';stamp=out/'interpolation-build.json'
    compiler=Path(compiler)
    flags=['--target=x86_64-pc-windows-msvc','-std=c++20','-O2','-march=x86-64-v2',
           '-fms-runtime-lib=static','-D_CRT_SECURE_NO_WARNINGS','-shared']
    key=hashlib.sha256(json.dumps([str(compiler),compiler.stat().st_mtime_ns,flags,
        *[hashlib.sha256(p.read_bytes()).hexdigest() for p in (source,header,Path(__file__))]]).encode()).hexdigest()
    if target.exists() and stamp.exists():
        try:old=json.loads(stamp.read_text())
        except (OSError,ValueError):old={}
        if old.get('source_signature')==key and old.get('sha256')==hashlib.sha256(target.read_bytes()).hexdigest():return target
    with tempfile.TemporaryDirectory(prefix='interpolation-',dir=out) as folder:
        dll=Path(folder)/target.name
        subprocess.run([str(compiler),*flags,str(source),'-o',str(dll)],check=True,
                       creationflags=subprocess.CREATE_NO_WINDOW if os.name=='nt' else 0)
        # Replace the filename, never overwrite a hard-linked archived DLL.
        os.replace(dll,target)
    stamp.write_text(json.dumps({'source_signature':key,'sha256':hashlib.sha256(target.read_bytes()).hexdigest(),
        'source':source.relative_to(root).as_posix(),'compiler':str(compiler)},indent=2))
    print('Built from source:',target,flush=True)
    return target

if __name__=='__main__':
    import argparse
    root=Path(__file__).resolve().parents[2];p=argparse.ArgumentParser()
    p.add_argument('--compiler');p.add_argument('--out-dir',type=Path);a=p.parse_args()
    compiler=a.compiler or json.loads((root/'Source/build-manifest.json').read_text())['linker']
    build(root,compiler,a.out_dir)
