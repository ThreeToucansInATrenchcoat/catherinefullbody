"""Check prompt left/right selection, Confirm saving, and downward dropdowns."""
from pathlib import Path
from types import SimpleNamespace
import argparse,configparser,hashlib,json
import test_localized_ui as ui
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--remapped',action='store_true');a=p.parse_args();ui.a=a
fixture=None
if a.remapped:
 fixture=ui.B/'control-prompt-save/remapped-settings.ini'
 fixture.write_text('[Catherine]\nVersion=7\nTextLanguage=en\nFps=60\nWindowHeight=720\nFullscreen=false\nVSync=false\nInternalUpscaling=0\nP1Device=keyboard\nP2Device=none\n[Player1.Keyboard]\nGrab=G\n[Player1.Gamepad]\nGrab=West\nItem=South\n')
s=ui.Session('en',settings_from=fixture);report=dict(passed=False);confirm_key=ord('G') if a.remapped else 32;confirm_pad=8 if a.remapped else 2
def settings():
 c=configparser.ConfigParser();c.read(s.folder/'catherine-settings.ini',encoding='utf-8');return c
def save():s.point(1750,1000,True);s.answer(True)
def prompt_focus():s.tab(2);s.point(1190,638,True);assert s.state['config']['row']==2
def answer_save():
 assert s.state.get('question',{}).get('phase')==4 and not s.state['bindings_ui'][0],s.state
 s.answer(True);assert settings()['Catherine']['ButtonPrompts']=='3','Confirm changed Button Prompts'
try:
 s.send('skip_startup',key=confirm_key);prompt_focus();s.key(confirm_key)
 s.cap('keyboard-confirm-opens-save-question');answer_save()
 prompt_focus();s.key(13);answer_save()
 prompt_focus();s.send('pad',buttons=confirm_pad);s.cap('controller-confirm-opens-save-question');answer_save()
 s.tab(2);s.point(400,762);s.key(confirm_key);assert s.state['config']['device_open']==1,s.state
 s.cap('p1-dropdown-prompts-visible');s.key(38);s.key(confirm_key);assert not s.state['config']['device_open'],s.state
 assert s.state['config']['pc_text']['62']=='Auto',s.state
 s.point(1100,762);s.key(confirm_key);assert s.state['config']['device_open']==2;s.cap('p2-dropdown-prompts-visible')
 s.key(confirm_key);assert not s.state['config']['device_open']
 # A pointer-selected item follows the downward popup's rendered row geometry.
 s.point(400,762,True);assert s.state['config']['device_open']==1
 s.point(400,834,True);assert not s.state['config']['device_open'];assert s.state['config']['pc_text']['62']=='Auto',s.state
 # Confirm still enters the rebind editor.
 s.point(400,822);s.key(confirm_key);assert s.state['bindings_ui'][0];s.cap('bindings-still-open-with-confirm');s.key(8)
 s.point(1190,638,True);s.key(39);save();assert settings()['Catherine']['ButtonPrompts']=='4','Arrow did not change prompts'
 report.update(passed=True,exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),remapped=a.remapped,keyboard_confirm_key=confirm_key,controller_confirm_button=confirm_pad,keyboard_and_controller_confirm_open_save=True,alternate_confirm_opens_save=True,confirm_does_not_cycle=True,confirm_opens_and_selects_dropdown=True,confirm_opens_bindings=True,p1_p2_dropdown_captures=True,mouse_popup_selection=True,arrow_changes_prompts=True)
finally:
 report['captures']=s.rows;report['last_state']=s.state;(s.folder/'control-prompt-activation-result.json').write_text(json.dumps(report,indent=2));s.close()
