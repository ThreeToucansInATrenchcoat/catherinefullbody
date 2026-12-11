"""Build the installer and SPIRV-Tools as static code linked into Catherine.exe."""
from pathlib import Path
import json,os,subprocess

SPIRV_TOOLS='262bdab48146c937467f826699a40da0fdfc0f1a'
SPIRV_HEADERS='b824a462d4256d720bebb40e78b9eb8f78bbb305'
RUNTIME_VERSION='10.0.14'

def build(root,dotnet,compiler,jobs=4):
    root=Path(root);build=root/'Build';logs=build/'asset-setup-native';logs.mkdir(exist_ok=True)
    def run(args,name,cwd=root):
        result=subprocess.run([str(a)for a in args],cwd=cwd,capture_output=True,text=True)
        (logs/(name+'.log')).write_text(result.stdout+result.stderr,encoding='utf-8')
        if result.returncode:raise RuntimeError(f'Native setup {name} failed: {logs/(name+".log")}\n'+(result.stdout+result.stderr)[-2000:])
        return result.stdout
    source=build/'spirv-tools-source'
    def checkout(path,url,commit):
        if not (path/'.git').exists():
            run(['git','clone','--filter=blob:none','--no-checkout',url,path],'fetch-'+path.name)
        current=run(['git','rev-parse','HEAD'],'revision-'+path.name,path).strip() if (path/'.git/HEAD').exists() else ''
        if current!=commit:
            run(['git','fetch','--depth','1','origin',commit],'fetch-revision-'+path.name,path)
            run(['git','checkout','--detach',commit],'checkout-'+path.name,path)
    checkout(source,'https://github.com/KhronosGroup/SPIRV-Tools.git',SPIRV_TOOLS)
    checkout(source/'external/spirv-headers','https://github.com/KhronosGroup/SPIRV-Headers.git',SPIRV_HEADERS)
    native=build/'spirv-tools-native'
    vswhere=Path(os.environ.get('ProgramFiles(x86)','C:/Program Files (x86)'))/'Microsoft Visual Studio/Installer/vswhere.exe'
    major=int(run([vswhere,'-latest','-products','*','-property','installationVersion'],'visual-studio').strip().split('.')[0])
    generator='Visual Studio 18 2026' if major>=18 else 'Visual Studio 17 2022'
    run(['cmake','-S',source,'-B',native,'-G',generator,'-A','x64','-DSPIRV_SKIP_EXECUTABLES=ON','-DSPIRV_SKIP_TESTS=ON','-DSPIRV_TOOLS_BUILD_STATIC=ON','-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded'],'spirv-configure')
    run(['cmake','--build',native,'--config','Release','--target','SPIRV-Tools-static','-j',str(jobs)],'spirv-build')
    run([dotnet,'publish',root/'Source/asset_setup_native/CatherineSetupNative.csproj','-c','Release','-o',logs,'--nologo','-v','quiet'],'publish')
    bridge=logs/'spirv-bridge.obj';source_bridge=root/'Source/asset_setup_native/spirv_bridge.cpp'
    if not bridge.exists()or bridge.stat().st_mtime<source_bridge.stat().st_mtime:
        run([compiler,'--target=x86_64-pc-windows-msvc','-std=c++20','-O2','-fms-runtime-lib=static','-I'+str(source/'include'),'-c',source_bridge,'-o',bridge],'spirv-bridge')
    assets=json.loads((root/'Source/asset_setup_native/obj/project.assets.json').read_text())
    runtime=next(Path(p)/'microsoft.netcore.app.runtime.nativeaot.win-x64'/RUNTIME_VERSION/'runtimes/win-x64/native'for p in assets['packageFolders']if (Path(p)/'microsoft.netcore.app.runtime.nativeaot.win-x64'/RUNTIME_VERSION).is_dir())
    libraries=['bootstrapperdll.obj','Runtime.WorkstationGC.lib','eventpipe-disabled.lib','Runtime.VxsortDisabled.lib','standalonegc-disabled.lib','aotminipal.lib','zlibstatic.lib','brotlicommon.lib','brotlienc.lib','brotlidec.lib','System.Globalization.Native.Aot.lib','System.IO.Compression.Native.Aot.lib']
    paths=[logs/'CatherineSetupNative.lib',bridge,native/'source/Release/SPIRV-Tools.lib',*[runtime/n for n in libraries]]
    flags=['"'+p.as_posix()+'"'for p in paths]
    flags+=['-Wl,/nodefaultlib:libucrt.lib','-Wl,/defaultlib:ucrt.lib']
    flags+=['-l'+name for name in ['advapi32','bcrypt','crypt32','iphlpapi','mswsock','ncrypt','normaliz','ntdll','ole32','oleaut32','secur32','userenv','version','ws2_32','gdiplus','comctl32','comdlg32','shell32','user32','gdi32','uuid']]
    return '\n'.join(flags)+'\n'
