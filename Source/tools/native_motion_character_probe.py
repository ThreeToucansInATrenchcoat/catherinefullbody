"""Observe actual common puzzle characters, including idle/reaction clip clocks."""
from pathlib import Path
from types import SimpleNamespace
import argparse,collections,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-characters-{a.level}-{a.fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={a.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=a.level,settings_from=ini);p=None;samples=[]
 try:
  s.send('wait_ready',target=a.level);s.send('wait',seconds=2);p=NativeProbe(s)
  registry=p.q(0x7000ccadf0);players={p.q(registry),p.q(registry+8)}
  start=time.monotonic()
  while time.monotonic()-start<a.seconds:
   manager=p.value('qa_fall_manager');collection=p.q(manager+8)if manager else 0
   for kind in range(20):
    node=p.q(collection+8+kind*32)if collection else 0;seen=set()
    while node and node not in seen and len(seen)<4096:
     seen.add(node)
     try:
      actor=p.q(node+0x18);node=p.q(node+0x30);vt=p.q(actor)
      if actor in players or not 0x7000000000<=vt<0x7001000000 or p.q(vt+0x60)!=0x70001bf390:continue
      model=p.q(actor+0x20);clip=p.clip(model)
      if clip is None:continue
      samples.append(dict(t=time.monotonic()-start,actor=hex(actor),vtable=hex(vt),model=hex(model),kind=kind,
        state=struct.unpack('<I',p.read(actor+0x18c,4))[0]&0x7fffffff,steps=struct.unpack('<I',p.read(actor+0x240,4))[0],
        position=struct.unpack('<3f',p.read(model+0x5d0,12)),clip=clip))
     except OSError:break
   time.sleep(.004)
  s.cap('after');groups=collections.defaultdict(list)
  for r in samples:groups[r['actor'],r['model']].append(r)
  actors=[]
  for (actor,model),rows in groups.items():actors.append(dict(actor=actor,model=model,vtable=rows[0]['vtable'],states=sorted({r['state']for r in rows}),steps=sorted({r['steps']for r in rows}),
    positions=len({tuple(r['position'])for r in rows}),clip_times=len({(r['clip']['id'],r['clip']['elapsed'])for r in rows})))
  result=dict(level=a.level,fps=a.fps,qa=str(s.folder),actors=actors,samples=samples,status='live character discovery; individual state/action acceptance pending')
  (out/(tag+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k!='samples'}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--level',type=int,default=10202);p.add_argument('--fps',type=int,default=240);p.add_argument('--seconds',type=float,default=12);run(p.parse_args())
