"""Read the actual private game's version title in automatic/AVX modes."""
from types import SimpleNamespace
import argparse, ctypes, json, re, struct
import test_localized_ui as ui
import ultrawide_game_check as q

p=argparse.ArgumentParser();p.add_argument('--exe',default='Catherine.exe');p.add_argument('--prefix',required=True);p.add_argument('--cases');a=p.parse_args()
q.u.GetWindowTextW.argtypes=[q.W.HWND,q.W.LPWSTR,ctypes.c_int]
q.u.GetWindowTextW.restype=ctypes.c_int
rows=[]
for name,environment,cpu,skinning in [
    ('automatic',['CATHERINE_CPU_MODE=auto'],None,'CPU'),
    ('forced-avx',['CATHERINE_CPU_MODE=avx'],1,'CPU'),
]:
    if a.cases and name not in a.cases.split(','):continue
    ui.a=SimpleNamespace(prefix=a.prefix+'-'+name,exe=a.exe)
    s=ui.Session('en',level=10501,renderer_env=environment);probe=None
    try:
        s.send('wait_ready',target=10501,seconds=60);s.send('wait',seconds=2)
        probe=q.Probe(s.state['pid'],s.folder/'Catherine.map')
        lines=(s.folder/'Catherine.map').read_text().splitlines()
        def mapped(fragment):
            found=[line for line in lines if fragment in line];assert len(found)==1,(fragment,found)
            return int(re.match(r'\s*\S+\s+\S+\s+(\w+)',found[0])[1],16)
        bias=probe.loader-mapped('CatherineDevLoadStatus')
        selected=struct.unpack('<I',probe.read(mapped(' catherine_cpu_selected ')+bias,4))[0]
        assert selected in (1,2),selected
        if cpu is not None:assert selected==cpu,selected
        text=ctypes.create_unicode_buffer(512);hwnd=q.hidden_window(s.state['pid'])
        assert q.u.GetWindowTextW(hwnd,text,len(text))>0
        title=text.value
        assert ('[AVX2]' if selected==2 else '[AVX]') in title,title
        version_header=(q.R/'Source/platform/app_version.h').read_text()
        version=re.search(r'#define CATHERINE_APP_VERSION "([^"]+)"',version_header)[1]
        assert '[v'+version+']' in title,title
        assert '[CPU Skinning]'not in title and '[GPU Skinning]'not in title,title
        assert re.search(r'\d+\.\d FPS\s+-\s+Cap ',title),title
        assert 'Stage 5 / Floor 1' in title,title
        assert not (s.folder/'catherine-error.log').exists(),s.folder
        rows.append(dict(name=name,title=title,cpu_selected=selected,passed=True))
        print(name,title,flush=True)
    finally:
        if probe:probe.close()
        s.close()
report=q.B/'cpu-skin-checks'/(a.prefix+'.json')
report.parent.mkdir(exist_ok=True);report.write_text(json.dumps(dict(passed=True,checks=rows),indent=2))
print('PASS title matches selected CPU mode and application version:',report)
