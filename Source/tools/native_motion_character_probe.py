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
 s=ui.Session('en',level=a.level,settings_from=ini,renderer_env=['CATHERINE_QA_NATIVE_CHARACTER_MOTION=1']if getattr(a,'coherent',False)else []);p=None;samples=[];coherent=[];missed=0
 try:
  s.send('wait_ready',target=a.level);s.send('wait',seconds=2);p=NativeProbe(s)
  registry=p.q(0x7000ccadf0);players={p.q(registry),p.q(registry+8)}
  record_after=p.value('qa_native_player_motion_count')if getattr(a,'coherent',False)else 0
  player=p.q(registry);player_origin=struct.unpack('<3f',p.read(p.q(player+0x20)+0x5d0,12))
  if getattr(a,'autoplay',False):
   p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.7);p.input(buttons=2);time.sleep(.1);p.input()
  start=time.monotonic();resume_sent=0;release_at=None
  while time.monotonic()-start<a.seconds:
   now=time.monotonic()-start
   if release_at is not None and now>=release_at:p.input();release_at=None
   resume_at=getattr(a,'resume_at',None)
   if resume_at is not None and resume_sent<getattr(a,'resume_count',4) and release_at is None and now>=resume_at+.65*resume_sent:
    if getattr(a,'resume_key',None)is None:p.input(buttons=getattr(a,'resume_button',2));release_at=now+.08
    else:s.key(a.resume_key)
    resume_sent+=1
   if getattr(a,'coherent',False):
    from native_motion_player_records import read_player_records
    batch=read_player_records(p,record_after)
    if batch is not None:record_after=batch['after'];missed+=batch['missed'];coherent.extend(batch['records'])
   manager=p.value('qa_fall_manager');collection=p.q(manager+8)if manager else 0
   for kind in range(20):
    node=p.q(collection+8+kind*32)if collection else 0;seen=set()
    while node and node not in seen and len(seen)<4096:
     seen.add(node)
     try:
      actor=p.q(node+0x18);node=p.q(node+0x30);vt=p.q(actor)
      if actor in players or not 0x7000000000<=vt<0x7001000000 or p.q(vt+0x60)!=0x70001bf390:continue
      if struct.unpack('<I',p.read(actor+0x240,4))[0]!=1:continue
      model=p.q(actor+0x20);clip=p.clip(model)
      if clip is None:continue
      samples.append(dict(t=time.monotonic()-start,actor=hex(actor),vtable=hex(vt),model=hex(model),kind=kind,
        raw_state=struct.unpack('<I',p.read(actor+0x18c,4))[0],stage_flags=struct.unpack('<I',p.read(manager+0x30,4))[0],active_motion_slots=sum(bool(v)for v in struct.unpack('<20Q',p.read(actor+0x198,160))),state=struct.unpack('<I',p.read(actor+0x18c,4))[0]&0x7fffffff,steps=struct.unpack('<I',p.read(actor+0x240,4))[0],flags=struct.unpack('<I',p.read(actor+0x190,4))[0],action=struct.unpack('<I',p.read(actor+0x178,4))[0],age=struct.unpack('<I',p.read(actor+0x17c,4))[0],fall_step=struct.unpack('<f',p.read(actor+0x188,4))[0],velocity=struct.unpack('<3f',p.read(actor+0x160,12)),
        position=struct.unpack('<3f',p.read(model+0x5d0,12)),ids=struct.unpack('<4I',p.read(model+0x5a0,16)),clip=clip))
     except OSError:break
   time.sleep(.004)
  s.cap('after');groups=collections.defaultdict(list)
  for r in samples:groups[r['actor'],r['model']].append(r)
  actors=[]
  for (actor,model),rows in groups.items():actors.append(dict(actor=actor,model=model,vtable=rows[0]['vtable'],ids=rows[0]['ids'],states=sorted({r['state']for r in rows}),steps=sorted({r['steps']for r in rows}),
    positions=len({tuple(r['position'])for r in rows}),clip_times=len({(r['clip']['id'],r['clip']['elapsed'])for r in rows})))
  result=dict(level=a.level,fps=a.fps,qa=str(s.folder),autoplay_requested=getattr(a,'autoplay',False),resume_at=getattr(a,'resume_at',None),resume_inputs=resume_sent,resume_key=getattr(a,'resume_key',None),resume_button=getattr(a,'resume_button',2),player_origin=player_origin,player_final=struct.unpack('<3f',p.read(p.q(player+0x20)+0x5d0,12)),actors=actors,samples=samples,coherent=coherent,coherent_missed=missed,status='live character discovery; individual state/action acceptance pending')
  (out/(tag+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k not in('samples','coherent')}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--level',type=int,default=10202);p.add_argument('--fps',type=int,default=240);p.add_argument('--seconds',type=float,default=12);p.add_argument('--autoplay',action='store_true');p.add_argument('--coherent',action='store_true');p.add_argument('--resume-at',type=float);p.add_argument('--resume-key',type=int);p.add_argument('--resume-button',type=int,default=2);p.add_argument('--resume-count',type=int,default=4);run(p.parse_args())
