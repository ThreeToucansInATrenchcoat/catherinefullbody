"""Check navigation and live graphics replacement from a paused puzzle stage."""
from pathlib import Path
import argparse,json
import test_localized_ui as ui
from graphics_settings_probe import GraphicsProbe,prepare_layout
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
s=ui.Session('en',level=10101,renderer_env=['CATHERINE_RESOLUTION_TRACE=1']);probe=None;report=dict(passed=False)
def row(expected):
    s.send('state');assert s.state['config']['selected_tab']==4 and s.state['config']['row']==expected,s.state
try:
    s.send('wait_ready',target=10101,seconds=45);s.cap('puzzle-original')
    s.send('pause');s.key(83);s.key(83);s.cap('pause-config-selected');s.key(32);s.send('wait',seconds=1)
    assert s.state.get('config'),s.state;s.tab(3);s.cap('puzzle-advanced-page')
    probe=GraphicsProbe(s,prepare_layout());original=probe.snapshot();row(0)
    for i in range(1,9):s.key(40);row(i)
    s.key(40);row(8)
    for i in range(7,-1,-1):s.key(38);row(i)
    for i in range(1,9):s.send('pad',buttons=1<<15);row(i)
    for i in range(7,-1,-1):s.send('pad',buttons=1<<13);row(i)
    s.send('pad',buttons=1<<14);assert probe.snapshot()['draft']!=original['draft']
    s.send('pad',buttons=1<<12);assert probe.snapshot()['draft']==original['draft']
    for i in range(9):s.point(1100,round(236.5+70*i),True)
    pending=probe.snapshot();assert pending['active']==original['active'] and pending['version']==original['version']
    s.key(32)
    for unused in range(70):
        if s.state.get('question',{}).get('phase')==4:break
        s.send('wait',seconds=.3)
    assert s.state.get('question',{}).get('phase')==4,s.state;s.cap('puzzle-graphics-preview');s.answer(True)
    applied=probe.snapshot();assert applied['active']==pending['draft'],applied
    report.update(original=original,pending=pending,applied=applied)
    s.key(16)
    if s.state.get('config') and s.state.get('question',{}).get('phase')==4:s.answer(True)
    s.key(27);s.key(32);s.send('wait',seconds=3);s.cap('puzzle-after-live-apply')
    report['resumed']=probe.snapshot();assert report['resumed']['active']==pending['draft'],report
    assert not(s.folder/'catherine-error.log').exists(),(s.folder/'catherine-error.log').read_text(errors='replace')
    log=(s.folder/'game.log').read_text(errors='replace')
    assert '2048' in log and '1440' in log,log[-3000:]
    report['distortion_texture_present']='nightmare distortion texture neutralized'in log
    report.update(passed=True,original=original,pending=pending,applied=applied,keyboard_all_rows=True,controller_all_rows=True,captures=s.rows)
finally:
    if probe:probe.close()
    (s.folder/'graphics-puzzle-result.json').write_text(json.dumps(report,indent=2));s.close()
