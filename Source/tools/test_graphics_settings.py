"""Exercise the real graphics draft/apply/keep/revert transactions privately."""
from pathlib import Path
import argparse,configparser,json
import test_localized_ui as ui
from graphics_settings_probe import GraphicsProbe,prepare_layout

p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
layout=prepare_layout();s=ui.Session('en');probe=None;report=dict(passed=False,checks=[])
labels=['Anisotropic Filtering','Anti-aliasing','Depth of Field Quality','Distortion Filter','FMV Interpolation','Internal Resolution','Shadow Filtering','Shadow Resolution','Supersampling']
assert labels==sorted(labels,key=str.casefold)
def state():s.send('state');return s.state['config']['pc_text']
def snapshot(label):
    row=dict(label=label,**probe.snapshot());report['checks'].append(row);return row
def select_graphics(row,click=True):
    s.tab(3);s.point(1100,235)
    while s.state['config']['row']!=row:
        s.key(40 if s.state['config']['row']<row else 38)
    s.point(1100,round(236.5+93*(row-s.state['config']['scroll'])),click)

def edit_all():
    for row in range(9):select_graphics(row)
    s.tab(1);s.point(800,515,True);s.tab(3)
def applied_question():
    s.key(32)
    for unused in range(70):
        if s.state.get('question',{}).get('phase')==4:return
        s.send('wait',seconds=.3)
    raise AssertionError(('preview never ready',s.state,probe.snapshot()))
def read_ini():
    c=configparser.ConfigParser();c.read(s.folder/'catherine-settings.ini');return c['Catherine']
try:
    s.send('skip_startup');s.tab(1);assert state()['6']=='VSync',s.state;s.cap('display-with-vsync')
    s.tab(3);assert [state()[str(2*i)]for i in range(6)]==labels[:6],s.state;s.cap('advanced-scrollable')
    probe=GraphicsProbe(s,layout);baseline=snapshot('initial');before=(s.folder/'catherine-settings.ini').read_bytes()
    edit_all();pending=snapshot('pending-all-nine-and-vsync');s.cap('pending-all-settings')
    assert pending['active']==baseline['active'] and pending['version']==baseline['version'],pending
    assert pending['draft']!=pending['active'] and (s.folder/'catherine-settings.ini').read_bytes()==before,pending
    applied_question();preview=snapshot('preview-active');s.cap('graphics-preview-question')
    assert preview['active']==pending['draft'] and preview['version']>baseline['version'],preview
    s.answer(False);s.send('wait',seconds=2);reverted=snapshot('preview-declined')
    assert reverted['active']==baseline['active'] and (s.folder/'catherine-settings.ini').read_bytes()==before,reverted
    edit_all();desired=snapshot('pending-again')['draft'];applied_question();s.answer(True);s.send('wait',seconds=1)
    saved=snapshot('kept-and-saved');assert saved['active']==desired,saved
    ini=read_ini();assert ini.getboolean('VSync')==desired['vsync'] and ini.getint('ShadowResolution')==desired['shadow_resolution']
    assert ini.getboolean('Supersampling')==desired['supersampling'] and ini.getint('MovieInterpolation')==desired['movie_interpolation']
    persisted=(s.folder/'catherine-settings.ini').read_bytes()
    s.tab(3);s.cap('saved-graphics-page');select_graphics(8)
    assert snapshot('new-unsaved-edit')['active']==desired
    s.key(16);s.answer(True);assert (s.folder/'catherine-settings.ini').read_bytes()==persisted
    assert snapshot('discarded-draft')['active']==desired
    s.tab(3);select_graphics(0);applied_question();s.send('wait',seconds=17)
    timed_out=snapshot('preview-timed-out');assert timed_out['active']==desired and (s.folder/'catherine-settings.ini').read_bytes()==persisted,timed_out
    # Applying from another page must use the same preview transaction.
    for page in [2,0]:
        s.tab(3);select_graphics(8);s.tab(page)
        if page==2:s.point(760,633,True)
        applied_question();assert probe.snapshot()['active']!=desired
        s.answer(False);s.send('wait',seconds=1)
        assert probe.snapshot()['active']==desired and (s.folder/'catherine-settings.ini').read_bytes()==persisted
    assert not(s.folder/'catherine-error.log').exists(),(s.folder/'catherine-error.log').read_text(errors='replace')
    report.update(passed=True,labels=labels,captures=s.rows)
finally:
    if probe:probe.close()
    (s.folder/'graphics-settings-result.json').write_text(json.dumps(report,indent=2));s.close()
