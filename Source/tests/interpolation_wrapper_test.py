"""Exercise the source-built DLL against a controlled backend, without a GPU."""
from pathlib import Path
import ctypes as C
import io,json,os,subprocess,sys,zipfile

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'Source/tools'))
from build_interpolation import build
from release_package_layout import WINDOWS_FILES,copy_windows_video_libraries

def load(folder):
    d=C.CDLL(str(folder/'CatherineInterpolation.dll'))
    d.catherine_interpolation_open.restype=C.c_void_p
    d.catherine_interpolation_begin_nv12.argtypes=[C.c_void_p,C.c_void_p,C.c_void_p,C.c_uint32,C.c_uint32,C.c_uint]
    d.catherine_interpolation_begin_nv12.restype=C.c_int
    d.catherine_interpolation_frame_nv12.argtypes=[C.c_void_p,C.c_uint,C.c_void_p]
    d.catherine_interpolation_frame_nv12.restype=C.c_int
    d.catherine_interpolation_close.argtypes=[C.c_void_p]
    return d

def child(folder,missing=False):
    d=load(folder)
    if missing:
        assert not d.catherine_interpolation_open()
        print('PASS missing backend or missing export fails cleanly');return
    backend=C.CDLL(str(folder/'open_svpflow.dll'))
    backend.fixture_stat.argtypes=[C.c_int];backend.fixture_fail.argtypes=[C.c_int]
    w,h=32,18;size=w*h*3//2
    left=bytes((i*7+11)%220 for i in range(w*h))+bytes([71,163])*(w*h//4)
    right=bytes((i*3+27)%220 for i in range(w*h))+bytes([111,193])*(w*h//4)
    a=C.create_string_buffer(left);b=C.create_string_buffer(right);out=C.create_string_buffer(size+32)
    c=d.catherine_interpolation_open();assert c
    assert d.catherine_interpolation_frame_nv12(c,1,out)==0
    for intervals in (2,3,4,8,16):
        a.raw=left+b'\0';b.raw=right+b'\0'
        assert d.catherine_interpolation_begin_nv12(c,a,b,w,h,intervals)==1
        # The caller may reuse decoded buffers once Begin returns.
        a.raw=bytes(len(a));b.raw=bytes(len(b))
        for phase in range(1,intervals):
            out.raw=bytes([0xa5])*len(out)
            assert d.catherine_interpolation_frame_nv12(c,phase,out)==1
            expected=bytes((x*(intervals-phase)+y*phase+intervals//2)//intervals for x,y in zip(left,right))
            assert out.raw[:size]==expected
            assert out.raw[size:]==bytes([0xa5])*32
            assert backend.fixture_stat(2)==0
        assert not d.catherine_interpolation_frame_nv12(c,0,out)
        assert not d.catherine_interpolation_frame_nv12(c,intervals,out)
    assert backend.fixture_stat(3)==1 and backend.fixture_stat(4)==5
    for width,height,intervals in [(0,h,2),(w,0,2),(31,h,2),(w,17,2),(4098,h,2),(w,2306,2),(w,h,1),(w,h,17)]:
        assert not d.catherine_interpolation_begin_nv12(c,a,b,width,height,intervals)
        assert not d.catherine_interpolation_frame_nv12(c,1,out)
        assert backend.fixture_stat(1)==0
    assert not d.catherine_interpolation_begin_nv12(c,None,b,w,h,2)
    assert not d.catherine_interpolation_begin_nv12(None,a,b,w,h,2)
    assert not d.catherine_interpolation_frame_nv12(None,1,out)
    for failure in range(1,7):
        backend.fixture_fail(failure)
        begun=d.catherine_interpolation_begin_nv12(c,a,b,w,h,2)
        if failure<=2:assert not begun
        else:assert begun
        out.raw=bytes([0xa5])*len(out)
        assert not d.catherine_interpolation_frame_nv12(c,1,out)
        assert out.raw==bytes([0xa5])*len(out)
        assert backend.fixture_stat(2)==0
    backend.fixture_fail(0)
    assert not d.catherine_interpolation_begin_nv12(c,a,b,0,h,2)
    backend.fixture_fail(7)
    a.raw=left+b'\0';b.raw=right+b'\0'
    assert d.catherine_interpolation_begin_nv12(c,a,b,w,h,2)
    a.raw=bytes(len(a));b.raw=bytes(len(b))
    assert d.catherine_interpolation_begin_nv12(c,a,b,w,h,2)
    # Retired backend jobs still read their own immutable pair, not the new one.
    assert backend.fixture_retired_sample()==left[0]|(71<<8)|(163<<16)
    d.catherine_interpolation_close(c);d.catherine_interpolation_close(None)
    assert all(backend.fixture_stat(n)==0 for n in range(3))
    print('PASS NV12 data/strides, copied inputs, phases, GPU fallback, invalid inputs, backend errors and deferred callback lifetime')

def main():
    assert os.name=='nt','The interpolation adapter is a Windows component'
    compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['linker']
    out=ROOT/'Build/interpolation-wrapper-test';out.mkdir(exist_ok=True)
    for name in ('runtime','missing','partial'):
        folder=out/name;folder.mkdir(exist_ok=True)
        build(ROOT,compiler,folder)
        if name!='missing':
            flags=['-DFAKE_OMIT_FRAME_FREE'] if name=='partial' else []
            subprocess.run([compiler,'--target=x86_64-pc-windows-msvc','-std=c++20','-O2','-fms-runtime-lib=static','-shared',
                '-D_CRT_SECURE_NO_WARNINGS','-Wno-dll-attribute-on-redeclaration',*flags,
                str(ROOT/'Source/tests/fixtures/interpolation_backend.cpp'),'-o',str(folder/'open_svpflow.dll')],check=True)
        subprocess.run([sys.executable,__file__,'--child',str(folder),*(['--missing'] if name!='runtime' else [])],check=True)
    stage=out/'stage';stage.mkdir(exist_ok=True)
    archive=io.BytesIO()
    with zipfile.ZipFile(archive,'w') as z:
        for name in WINDOWS_FILES:z.writestr(name,b'old release binary')
    with zipfile.ZipFile(archive) as z:copy_windows_video_libraries(out/'runtime',stage,z)
    assert (stage/'CatherineInterpolation.dll').read_bytes()==(out/'runtime/CatherineInterpolation.dll').read_bytes()
    assert (stage/'open_svpflow.dll').read_bytes()==b'old release binary'
    assert not (stage/'Catherine.exe').exists()
    try:
        with zipfile.ZipFile(archive) as z:copy_windows_video_libraries(out/'missing-build-output',stage,z)
    except FileNotFoundError:pass
    else:raise AssertionError('Packaging silently reused a stale adapter')
    print('PASS packaging uses the compiled adapter and refuses to fall back to the old binary')

if __name__=='__main__':
    if len(sys.argv)>1 and sys.argv[1]=='--child':child(Path(sys.argv[2]),'--missing' in sys.argv)
    else:main()
