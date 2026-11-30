"""Check that healthy private game sessions cache GPU details but write no error log."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,re
import test_localized_ui as ui
import ultrawide_game_check as q

parser=argparse.ArgumentParser();parser.add_argument('--prefix',required=True);parser.add_argument('--exe',default='catherine2.exe');a=parser.parse_args();ui.a=a
rows=[]
for name,level in [('menu',None),('bar',5100),('puzzle',10101)]:
    ui.a=SimpleNamespace(prefix=a.prefix+'-'+name,exe=a.exe)
    s=ui.Session('en',level=level)
    probe=None
    try:
        if level:s.send('wait_ready',target=level,seconds=45)
        else:s.send('skip_startup')
        s.send('wait',seconds=2);s.cap(name)
        probe=q.Probe(s.state['pid'],s.folder/'Catherine.map')
        text=(s.folder/'Catherine.map').read_text(errors='replace')
        def mapped(fragment):
            lines=[line for line in text.splitlines()if fragment in line];assert len(lines)==1,(fragment,lines)
            return int(re.match(r'\s*\S+\s+\S+\s+(\w+)',lines[0])[1],16)
        bias=probe.loader-mapped('CatherineDevLoadStatus')
        gpu=probe.read(mapped('gpu_info@catherine_errors')+bias,2048).split(b'\0')[0].decode('utf-8')
        assert 'Vulkan'in gpu and 'driver'in gpu and 'not initialized'not in gpu,gpu
        assert not(s.folder/'catherine-error.log').exists(),(name,(s.folder/'catherine-error.log').read_text(errors='replace'))
        assert not(s.folder/'catherine-runtime.log').exists()
        assert not(s.folder/'catherine-startup.log').exists()
        rows.append(dict(name=name,level=level,gpu_context=gpu,capture=s.rows[-1],no_error_log=True))
    finally:
        if probe:probe.close()
        s.close()
out=q.B/'error-log'/('native-'+a.prefix+'.json');out.write_text(json.dumps(dict(passed=True,checks=rows),indent=2));print(out)
