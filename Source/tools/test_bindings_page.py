"""Native binding-page actions in a private hidden game; preserves user data."""
from pathlib import Path
from types import SimpleNamespace
import argparse, configparser, hashlib, json
import test_localized_ui as ui
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
fixture=ui.B/'bindings-page'/('settings-'+a.prefix+'.ini')
fixture.write_text('[Catherine]\nVersion=7\nTextLanguage=en\nFps=60\nWindowHeight=720\nFullscreen=false\nVSync=false\nInternalUpscaling=0\nP1Device=auto\nP2Device=none\n')
s=ui.Session('en',settings_from=fixture);report=dict(passed=False)
def opened():return bool(s.state.get('bindings_ui',[0])[0])
def config():return s.state.get('config',{}).get('pc_text',{})
def settings():
 c=configparser.ConfigParser();c.read(s.folder/'catherine-settings.ini',encoding='utf-8');return c
def open_bindings():
 s.tab(2);s.point(400,822,True);s.send('wait',seconds=.5);assert opened(),s.state
def question():assert s.state.get('question',{}).get('phase')==4,s.state
def assign_key(key):
 s.point(400,350,True);assert s.state['bindings_ui'][1]==1,s.state
 s.key(key);s.send('wait',seconds=.3);assert not s.state['bindings_ui'][1],s.state
try:
 s.send('skip_startup');open_bindings();s.cap('bindings-keyboard')
 assert config()['57']=='[Esc] Confirm' and config()['54']=='[Backspace] Discard',config()
 assert s.state['bindings_footer']['left'][2]==s.state['bindings_footer']['right'][2]==0
 assign_key(ord('F'));s.key(16);assert opened() and not s.state['bindings_ui'][3],s.state
 s.key(27);question();s.answer(True);assert not opened(),s.state
 assert settings()['Player1.Keyboard']['Grab']=='F'
 open_bindings();s.point(950,820,True);s.point(400,790,True);s.send('wait',seconds=.4);s.cap('keyboard-reset')
 s.point(950,260,True);s.point(400,250);s.send('wait',seconds=.3)
 assert config()['23']=='Space',config()
 s.key(8);question();s.answer(True);assert not opened();assert settings()['Player1.Keyboard']['Grab']=='F'
 open_bindings();s.point(1100,280,True)
 s.point(1100,350,True);assert s.state['bindings_ui'][1]==1
 s.send('pad',buttons=1<<10);assert opened() and not s.state['bindings_ui'][3],s.state
 s.send('wait',seconds=.4);s.cap('start-assigned-as-a-binding')
 for layout,button in [(1,'Menu'),(2,'Options'),(3,'+'),(4,'Options')]:
  s.send('pad',buttons=1<<4,layout=layout)
  assert config()['57']=='['+button+'] Confirm',config()
  s.cap('footer-device-'+str(layout))
 s.send('pad',buttons=1<<10);question();s.answer(False);assert opened()
 s.send('pad',buttons=1);assert opened() and not s.state['bindings_ui'][3],s.state
 s.send('pad',buttons=1<<11);question();s.answer(True);assert not opened()
 open_bindings();s.point(1100,280,True);s.send('pad',buttons=1<<10);question();s.answer(True);assert not opened()
 assert settings()['Catherine'].getboolean('SwapSticks')
 open_bindings();s.point(1810,820,True);s.point(1100,790,True);s.send('wait',seconds=.4);s.cap('controller-reset')
 s.send('pad',buttons=1<<10);question();s.answer(True)
 assert not settings()['Catherine'].getboolean('SwapSticks')
 # Mouse footer still supports clicking the actual visible captions.
 open_bindings();f=s.state['bindings_footer'];s.point(round((f['left'][1]+f['right'][1])/2),1000,True);question();s.answer(False)
 s.send('resize',width=2560,height=720);s.cap('bindings-32-by-9');f=s.state['bindings_footer']
 s.point(round((f['left'][0]+f['right'][0])/2),1000,True)
 if opened():question();s.answer(True)
 assert not opened()
 report.update(passed=True,exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),keyboard_save=True,keyboard_discard=True,controller_save=True,controller_discard=True,start_bindable=True,default_footer_removed=True,reset_rows=True,device_hints=True)
finally:
 report['last_state']=s.state;report['captures']=s.rows;(s.folder/'bindings-page-result.json').write_text(json.dumps(report,indent=2));s.close()
