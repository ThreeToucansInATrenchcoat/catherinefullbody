"""A hidden window must reject exclusive ownership and restore its prior mode."""
from pathlib import Path
from types import SimpleNamespace
import argparse, configparser, json
import test_localized_ui as ui

p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
s=ui.Session('en')
try:
    s.send('skip_startup');s.tab(1)
    for label in ['Borderless','Exclusive Fullscreen']:
        s.point(800,315,True);s.send('wait',seconds=.3)
        assert s.state['config']['pc_text']['3']==label,s.state
    s.key(32)
    for unused in range(30):
        s.send('wait',seconds=.3)
        if s.state['config']['pc_text'].get('3')=='Windowed' and not s.state['bindings_ui'][3]:break
    assert s.state['config']['pc_text']['3']=='Windowed',s.state
    assert not s.state['bindings_ui'][3] and not s.state.get('question'),s.state
    s.cap('exclusive-rejected-and-reverted')
    log=(s.folder/'catherine-error.log').read_text(encoding='utf-8')
    assert 'Exclusive fullscreen unavailable' in log and 'GPU/driver:'in log and 'Native stack ('in log,log
    c=configparser.ConfigParser();c.read(s.folder/'catherine-settings.ini');assert not c['Catherine'].getboolean('ExclusiveFullscreen')
    assert not c['Catherine'].getboolean('Fullscreen')
    s.key(16);s.answer(True)
    (s.folder/'exclusive-fallback-result.json').write_text(json.dumps(dict(passed=True,restored_windowed=True,persisted_exclusive=False,error_logged=True,captures=s.rows),indent=2))
finally:s.close()
