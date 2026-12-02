"""Real private bar/puzzle sessions, including automatic CPU fallback on bad output."""
from pathlib import Path
from types import SimpleNamespace
import argparse, hashlib, json, os, re, struct, subprocess, time
from PIL import Image, ImageStat
import test_localized_ui as ui
import ultrawide_game_check as q

p=argparse.ArgumentParser();p.add_argument('--exe',default='catherine2.exe');p.add_argument('--prefix',required=True);p.add_argument('--cases');a=p.parse_args()
rows=[]
protected={n:q.sha(q.B/n) for n in ('save.dat','catherine-settings.ini')}
report=q.B/'skin-health-checks'/(a.prefix+'.json');report.parent.mkdir(exist_ok=True)
def save_report(complete=False):
    unchanged={n:q.sha(q.B/n) for n in protected}==protected
    assert unchanged
    report.write_text(json.dumps(dict(passed=True,complete=complete,user_data_unchanged=unchanged,
                                     exe_sha256=q.sha(q.B/a.exe),checks=rows),indent=2))
def counters(pid,folder):
    probe=q.Probe(pid,folder/'Catherine.map')
    try:
        lines=(folder/'Catherine.map').read_text().splitlines()
        def mapped(fragment):
            found=[line for line in lines if fragment in line];assert len(found)==1,(fragment,found)
            return int(re.match(r'\s*\S+\s+\S+\s+(\w+)',found[0])[1],16)
        bias=probe.loader-mapped('CatherineDevLoadStatus')
        return {name:struct.unpack('<Q',probe.read(mapped(fragment)+bias,8))[0] for name,fragment in
                [('gpu','?g_native_done@'),('cpu','?g_skin_done@')]}
    finally:probe.close()

for name,level,environment in [
    ('healthy-landing',5001,[]),('healthy-bar',5100,[]),('healthy-puzzle',10501,[]),
    ('failed-startup',10501,['CATHERINE_TEST_SKIN_FAILURE=startup','NX_CPU_SKIN=0']),
    ('failed-live',5100,['CATHERINE_TEST_SKIN_FAILURE=live']),
    ('failed-baseline',10501,['CATHERINE_TEST_SKIN_FAILURE=startup','CATHERINE_TEST_CPU_SKIN_BASELINE=1','NX_CPU_SKIN=0']),
    ('missing-feature',10501,['NX_DESCRIPTOR_BUFFER=0']),
]:
    if a.cases and name not in a.cases.split(','):continue
    ui.a=SimpleNamespace(prefix=a.prefix+'-'+name,exe=a.exe)
    s=ui.Session('en',level=level,renderer_env=environment)
    try:
        s.send('wait_ready',target=level,seconds=60);s.send('wait',seconds=2);s.cap(name)
        assert s.state['loader']['phase']==6 and s.state['loader']['error']==0,s.state
        counts=counters(s.state['pid'],s.folder)
        cache=s.folder/'catherine-skinning.cache';log=s.folder/'catherine-error.log'
        if environment:
            text=log.read_text(encoding='utf-8');assert text.count('GPU skinning disabled;')==1,text
            expected='initial character skinning test mismatch' if name=='failed-live' else 'buffer device addressing unavailable' if name=='missing-feature' else 'startup skinning test mismatch'
            assert expected in text and 'GPU/driver:' in text,text
            assert cache.exists() and expected in cache.read_text()
            assert counts['gpu']==0 and counts['cpu']>0,counts
        else:
            assert counts['gpu']>0,counts
            assert not log.exists() and not cache.exists(),s.folder
        picture=Image.open(s.rows[-1]['image']).convert('RGB');variation=sum(ImageStat.Stat(picture).stddev);assert variation>20,(name,variation)
        rows.append(dict(name=name,level=level,counts=counts,image=s.rows[-1]['image'],image_variation=variation,passed=True))
        save_report()
    finally:s.close()
    if name=='failed-startup':
        # Cold restart the same private executable/data, with the injected fault
        # removed. The cached GPU/driver result must still force CPU skinning.
        env={k:v for k,v in os.environ.items() if not k.startswith(('NX_','CATHERINE_'))}
        env.update(NX_HEADLESS='1',NX_MUTE='1',CATHERINE_PERF_BACKGROUND='1',TEMP=str(s.folder),TMP=str(s.folder))
        out=(s.folder/'cold-restart.log').open('wb');probe=None;child=None
        try:
            child=subprocess.Popen([str(s.folder/'Catherine.exe'),'--assets-pak',str(q.B/'assets.pak'),'--dev-level',str(level)],cwd=s.folder,env=env,stdout=out,stderr=out,creationflags=subprocess.CREATE_NO_WINDOW)
            probe=q.Probe(child.pid,s.folder/'Catherine.map');deadline=time.monotonic()+60
            while time.monotonic()<deadline:
                assert child.poll() is None,child.returncode
                state=probe.status()
                if state['phase']==6:break
                time.sleep(.2)
            assert state['phase']==6,state
            time.sleep(2);counts=counters(child.pid,s.folder)
            text=(s.folder/'catherine-error.log').read_text(encoding='utf-8')
            assert 'previous GPU/driver test failed: startup skinning test mismatch' in text,text
            assert counts['gpu']==0 and counts['cpu']>0,counts
            rows.append(dict(name='cached-cold-restart',counts=counts,passed=True))
            save_report()
        finally:
            if child and child.poll() is None:
                child.terminate();child.wait(timeout=20)
            if probe:probe.close()
            out.close()

assert {n:q.sha(q.B/n) for n in protected}==protected
save_report(complete=True)
print('PASS healthy GPU skinning, startup/live failure fallback, missing features and remembered failure:',report)
