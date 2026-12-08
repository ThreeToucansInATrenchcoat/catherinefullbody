"""Observe actual Class9 environment publication in a private campaign run."""
from pathlib import Path
from types import SimpleNamespace
import argparse,ctypes as C,json,struct,time
import ultrawide_game_check as q
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-environment-{a.fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={a.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=10906,settings_from=ini,renderer_env=['CATHERINE_NATIVE_EFFECTS=1','CATHERINE_NATIVE_ENVIRONMENT=1','CATHERINE_QA_NATIVE_ACTORS=1']);p=None;rows=[]
 try:
  s.send('wait_ready',target=10906);s.send('wait',seconds=2);p=NativeProbe(s)
  p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.7);p.input(buttons=2);time.sleep(.1);p.input()
  count=p.value('qa_native_actor_count','<I');boss=0
  for i in range(count):
   actor,vt=struct.unpack('<2Q',p.read(p.symbol('qa_native_actor_roster')+i*64,16))
   if vt==0x7000ac2fd0:boss=actor;break
  if a.trigger_finale:
   assert boss and p.q(boss)==0x7000ac2fd0
   def write(address,data):
    buf=C.create_string_buffer(data);n=C.c_size_t();assert q.k.WriteProcessMemory(p.writer,address,buf,len(data),C.byref(n))and n.value==len(data)
   # Queue the native finale command through the existing pending-action
   # handoff. Its exit/init/update callbacks still run on the game thread.
   table=0x70007cb3b8;targets=[table+v for v in struct.unpack('<4i',p.read(table,16))]
   action=targets.index(0x700018bcfc)+2
   flags=struct.unpack('<I',p.read(boss+0x10,4))[0]
   write(boss+0x1a0,struct.pack('<I',action));write(boss+0x10,struct.pack('<I',flags|8))
  boss_methods={hex(offset):hex(p.q(p.q(boss)+offset))for offset in (0x128,0x130,0x138,0x140)}if boss else {}
  begin=time.monotonic()
  while time.monotonic()-begin<a.seconds:
   base=p.q(0x7000cc9498);fog=p.q(0x7000ccaf50);light=p.q(0x7000ccaf58)
   rows.append(dict(t=time.monotonic()-begin,rgb=struct.unpack('<3f',p.read(base+0x6490,12)),
    fog=struct.unpack('<3f',p.read(fog+8,12)),light=struct.unpack('<3f',p.read(light+8,12)),
    native_updates=p.value('native_environment_updates'),owner=hex(p.value('native_environment_owner')),boss_action=struct.unpack('<I',p.read(boss+0x19c,4))[0]if boss else None,boss_environment_phase=struct.unpack('<I',p.read(boss+0x5e0,4))[0]if boss else None))
   time.sleep(.004)
  s.cap('after');report=dict(boss_methods=boss_methods,triggered_finale=a.trigger_finale,fps=a.fps,qa=str(s.folder),samples=rows,native_updates=p.value('native_environment_updates'),
    class9_calls=p.value('qa_native_class9_calls'),class9_mode=p.value('qa_native_class9_mode','<I'),class9_vt=hex(p.value('qa_native_class9_vt')),class9_caller=hex(p.value('qa_native_class9_caller')),colours=len({tuple(r['rgb'])for r in rows}),fog_values=len({tuple(r['fog'])for r in rows}),light_values=len({tuple(r['light'])for r in rows}))
  (out/(tag+'.json')).write_text(json.dumps(report,indent=2));print(json.dumps({k:v for k,v in report.items()if k!='samples'}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe');p.add_argument('--fps',type=int,default=240);p.add_argument('--seconds',type=float,default=35);p.add_argument('--trigger-finale',action='store_true');run(p.parse_args())
