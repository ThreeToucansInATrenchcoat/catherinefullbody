"""Inspect translated landing pause, registry and save/load lists without writing a slot."""
from types import SimpleNamespace
import argparse,hashlib,json
import test_localized_ui as ui

def run(case):
 language,mode=case
 s=ui.Session(language,level=5001,tag_suffix='-'+mode)
 try:
  s.send('wait_ready',target=5001);s.send('resize',width=1680,height=720)
  if mode=='save':
   s.key(27);s.cap('landing-pause21');s.send('resize',width=2560,height=720);s.cap('landing-pause32');s.key(27)
  s.key(32);s.send('wait',seconds=1);s.cap('registry')
  assert s.state.get('landing',{}).get('active_offset')=='0x1f0',s.state
  if mode=='load':s.key(83)
  s.key(32);s.send('wait',seconds=1)
  assert s.state.get('ui_canvas_owners',0)&2,s.state
  for suffix,width in [('21',1680),('32',2560)]:
   s.send('resize',width=width,height=720);s.cap(mode+suffix)
  r=dict(passed=True,language=language,mode=mode,ratios=['21:9','32:9'],exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),no_slot_written=True,fixtures=[str(s.folder)],captures=s.rows)
  (s.folder/'field-menus-result.json').write_text(json.dumps(r,indent=2));return r
 finally:s.close()

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--languages',default='en,fr,de,it,es');p.add_argument('--modes',default='save,load');a=p.parse_args();ui.a=SimpleNamespace(prefix=a.prefix,exe=a.exe)
 modes=a.modes.split(',');assert all(m in ['save','load']for m in modes)
 results=[run((l,m))for l in a.languages.split(',')for m in modes]
 (ui.B/'diff-language-support'/(a.prefix+'-result.json')).write_text(json.dumps(dict(passed=True,samples=results),indent=2));print('LOCALIZED FIELD MENUS PASSED',flush=True)
