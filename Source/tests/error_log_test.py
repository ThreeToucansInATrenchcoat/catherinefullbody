"""Test the actual logger on disposable subprocesses, including real Windows faults."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,sys

R=Path(__file__).resolve().parents[2];D=R/'Build/error-log-tests';D.mkdir(exist_ok=True)
sys.path.insert(0,str(R/'Source/tools'))
from embed_error_symbols import embed
manifest=json.loads((R/'Source/build-manifest.json').read_text())
exe=D/'probe.exe';map_file=D/'probe.map'
command=[manifest['linker'],'--target=x86_64-pc-windows-msvc','-std=c++20','-O0','-g0','-fms-runtime-lib=static',str(R/'Source/tests/error_log_probe.cpp'),'-o',str(exe),'-Wl,/map:'+str(map_file)]
p=subprocess.run(command,cwd=D,capture_output=True,text=True);(D/'compile.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr
metadata=embed(exe,map_file);first=hashlib.sha256(exe.read_bytes()).hexdigest();embed(exe,map_file);assert hashlib.sha256(exe.read_bytes()).hexdigest()==first,'Overlay must be idempotent'
rows=[]
for mode in ['quiet','handled-av','asset','error','cpu-error','fatal','av','worker-av','contended-crash','overflow','abort','terminate','cpp-exception','rotation','existing-quiet','fallback']:
    folder=D/mode;folder.mkdir(exist_ok=True)
    # The environment pins each test's writable data directory; the executable
    # and its symbol overlay stay immutable in the parent folder.
    log=folder/'catherine-error.log';prior=folder/'catherine-error.previous.log'
    for path in [log,prior]:path.unlink(missing_ok=True)
    if mode=='rotation':log.write_bytes(b'x'*(1024*1024))
    if mode=='existing-quiet':log.write_text('preserve this previous report')
    before=log.read_bytes()if log.exists()else None
    env={k:v for k,v in os.environ.items()if not k.startswith(('NX_','CATHERINE_'))};env['RECOMPLAUNCHER_DATA']=str(folder)
    if mode=='fallback':
        invalid=folder/'not-a-directory';invalid.write_text('fixture')
        env.update(RECOMPLAUNCHER_DATA=str(invalid),LOCALAPPDATA=str(folder))
        log=folder/'Catherine Full Body/catherine-error.log';log.unlink(missing_ok=True);actual='error'
    actual='error'if mode in ['rotation','fallback']else'quiet'if mode=='existing-quiet'else mode
    p=subprocess.run([str(exe),actual],cwd=folder,env=env,capture_output=True,timeout=20)
    if mode in ['quiet','handled-av','asset']:assert not log.exists(),mode
    elif mode=='existing-quiet':assert log.read_bytes()==before
    else:
        text=log.read_text(encoding='utf-8');assert all(x in text for x in ['OS: Windows','CPU:','RAM:','driver 123.45','fixture guest routine','Embedded function index:','End of error report.']),mode
        assert all(field in text for field in ['Location:', 'native stage=', 'floor=', 'Skinning:', 'Display selection:', 'Render extent: 1280x720', 'swapchain extent: 1920x1080', 'Active graphics:', 'VSync=', 'ShadowResolution=', 'TextLanguage=']),mode
        if mode=='cpu-error':assert 'Skinning: CPU Skinning' in text and 'AntiAliasing=MSAA 8x;' in text
        else:assert 'Skinning: CPU Skinning' in text and 'AntiAliasing=SMAA;' in text
        assert 'NativeGpuSkinning=' not in text and 'GPU Skinning' not in text
        assert 'assets:'not in text and 'assets.pak'not in text
        if mode in ['error','rotation']:assert text.count('Deliberate diagnostic error')==1,'Repeated errors must be deduplicated'
        if mode in ['av','worker-av']:assert '0xc0000005'in text and 'error_log_probe_fault'in text and 'Memory access: write'in text
        if mode=='contended-crash':assert '0xc0000005'in text and 'error_log_probe_fault'in text
        if mode=='overflow':assert '0xc00000fd'in text
        if mode=='abort':assert 'abort()'in text
        if mode=='terminate':assert 'std::terminate'in text
        if mode=='cpp-exception':assert 'Unhandled C++ exception'in text and '0xe06d7363'in text
        if mode=='rotation':assert prior.read_bytes()==before
        assert p.stderr==log.read_bytes(),f'{mode}: launcher output differs from report'
    if mode in ['quiet','handled-av','existing-quiet']:assert not p.stderr
    if mode in ['av','worker-av','contended-crash','overflow','abort','terminate','cpp-exception']:assert p.returncode!=0
    rows.append(dict(mode=mode,returncode=p.returncode,passed=True,log_created=log.exists()))
    print('PASS',mode,flush=True)
(D/'result.json').write_text(json.dumps(dict(passed=True,embedded_symbols=metadata,checks=rows),indent=2))
