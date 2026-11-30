"""Exercise the Control page's keyboard and controller focus route privately."""
from pathlib import Path
from types import SimpleNamespace
import argparse,configparser,hashlib,json
import test_localized_ui as ui
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
s=ui.Session('en');rows=[];report=dict(passed=False)
def focus(label,expected):
 s.send('state');c=s.state['config'];actual=(c['selected_tab'],c['row'] if c['selected_tab'] else c['native_row'],c['player']);rows.append(dict(label=label,focus=actual));assert actual==expected,(label,actual,expected,s.state)
def key(k,label,expected):s.key(k);focus(label,expected)
def pad(b,label,expected):s.send('pad',buttons=1<<b);focus(label,expected)
try:
 s.send('skip_startup');s.tab(2);s.point(400,250);focus('native-top',(0,0,0))
 for i,expected in enumerate([(0,1,0),(0,2,0),(3,2,0)]):key(40,'key-down-'+str(i),expected)
 s.cap('keyboard-prompts-focused');key(40,'devices-down',(3,0,0))
 devices=[s.state['config']['pc_text'].get(str(i))for i in (62,63)]
 key(39,'device-right',(3,0,1));key(39,'device-right-edge',(3,0,1));key(37,'device-left',(3,0,0))
 assert devices==[s.state['config']['pc_text'].get(str(i))for i in (62,63)],'Navigation changed assigned devices'
 key(40,'bindings-down',(3,1,0));key(39,'bindings-right',(3,1,1));key(37,'bindings-left',(3,1,0))
 key(40,'wrap-from-bindings',(0,0,0));key(38,'wrap-to-bindings',(3,1,0));key(38,'devices-up',(3,0,0));key(38,'prompts-up',(3,2,0))
 key(38,'native-bottom-up',(0,2,0));key(38,'native-middle-up',(0,1,0));key(38,'native-top-up',(0,0,0))
 for i,expected in enumerate([(0,1,0),(0,2,0),(3,2,0)]):pad(15,'pad-down-'+str(i),expected)
 s.cap('controller-prompts-focused');pad(15,'pad-devices-down',(3,0,0))
 pad(14,'pad-device-right',(3,0,1));pad(12,'pad-device-left',(3,0,0))
 assert devices==[s.state['config']['pc_text'].get(str(i))for i in (62,63)]
 pad(15,'pad-bindings-down',(3,1,0));pad(14,'pad-bindings-right',(3,1,1))
 pad(15,'pad-wrap-from-bindings',(0,0,1));pad(13,'pad-wrap-to-bindings',(3,1,1));pad(12,'pad-bindings-left',(3,1,0))
 # Confirm opens the selected player's device list; horizontal navigation did not change it.
 pad(13,'pad-device-up',(3,0,0));s.key(32);s.cap('device-list-open');s.key(16);s.send('wait',seconds=.3)
 focus('device-list-closed',(3,0,0))
 key(40,'bindings-again',(3,1,0));key(39,'p2-bindings',(3,1,1));s.key(32);assert s.state['bindings_ui'][0],s.state
 s.cap('p2-bindings-open');s.key(8);assert not s.state['bindings_ui'][0]
 s.key(16);s.answer(True)
 report.update(passed=True,exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),keyboard_arrows=True,dpad=True,all_vertical_rows=True,device_values_unchanged=True,player_columns=True,dropdown_and_rebind_confirm=True)
finally:
 report['focus_checks']=rows;report['captures']=s.rows;report['last_state']=s.state;(s.folder/'control-navigation-result.json').write_text(json.dumps(report,indent=2));s.close()
