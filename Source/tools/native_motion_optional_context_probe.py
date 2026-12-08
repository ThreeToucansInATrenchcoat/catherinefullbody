"""Discover actual optional-mode identities; loading is not motion acceptance."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]

def run(a):
 out=ROOT/'Build/native-motion';tag=f'optional-context-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\nFps=30\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 levels=list(map(int,a.levels.split(',')));ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=levels[0],settings_from=ini);p=None;rows=[]
 try:
  p=NativeProbe(s)
  for i,level in enumerate(levels):
   if i:s.send('load',target=level,delay=1,ready=True)
   else:s.send('wait_ready',target=level)
   s.send('wait',seconds=1)
   actor=p.q(p.q(0x7000ccadf0));model=p.q(actor+0x20)
   manager=p.q(p.q(0x7000cca5d8));stage=p.q(manager+0x668);vt=p.q(actor)
   row=dict(level=level,actor=hex(actor),model=hex(model),vtable=hex(vt),getter=hex(p.q(vt+0x60)),update=hex(p.q(vt+0x140)),
    stage=struct.unpack('<2I',p.read(stage+0x18,8)),mode=p.read(stage+0x28,1)[0],steps=struct.unpack('<I',p.read(actor+0x240,4))[0],
    native_scope=p.value('native_walk_active','<I'))
   rows.append(row);a.output.write_text(json.dumps(dict(qa=str(s.folder),observations=rows,status='Identity discovery only; manual actions remain separate'),indent=2));print(json.dumps(row),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--levels',required=True);p.add_argument('--output',type=Path,required=True);run(p.parse_args())
