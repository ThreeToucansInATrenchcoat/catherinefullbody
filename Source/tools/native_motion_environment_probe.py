"""Observe actual Class9 environment publication in a private campaign run."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-environment-{a.fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={a.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty={a.difficulty}\nPuzzleType=0\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=10906,settings_from=ini,renderer_env=['CATHERINE_NATIVE_EFFECTS=1','CATHERINE_NATIVE_ENVIRONMENT=1','CATHERINE_QA_NATIVE_ACTORS=1','CATHERINE_QA_NATIVE_BOSS_EVENTS=1',f'CATHERINE_DEV_INFINITE_HEALTH={0 if a.mortal else 1}']);p=None;rows=[]
 try:
  s.send('wait_ready',target=10906);s.send('wait',seconds=2);p=NativeProbe(s)
  if not a.no_autoplay:
   p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.7);p.input(buttons=2);time.sleep(.1);p.input()
  count=p.value('qa_native_actor_count','<I');boss=0
  for i in range(count):
   actor,vt=struct.unpack('<2Q',p.read(p.symbol('qa_native_actor_roster')+i*64,16))
   if vt==0x7000ac2fd0:boss=actor;break
  initial_boss_state=struct.unpack('<5I',p.read(boss+0x190,20))if boss else None
  boss_methods={hex(offset):hex(p.q(p.q(boss)+offset))for offset in (0x128,0x130,0x138,0x140)}if boss else {}
  phase_table=[hex(0x70007cb3f8+v)for v in struct.unpack('<4i',p.read(0x70007cb3f8,16))]
  begin=time.monotonic();goal_detected=None;goal_confirm=None;goal_input_phase=0;goal_question_seen=False
  while time.monotonic()-begin<a.seconds:
   now=time.monotonic()-begin
   if a.finish_stage:
    registry=p.q(0x7000ccadf0);player=p.q(registry)if registry else 0
    model=p.q(player+0x20)if player else 0
    if model:
     xyz=struct.unpack('<3f',p.read(model+0x5d0,12));clip=p.clip(model)
     if goal_detected is None and xyz[1]>15000 and clip and clip['id']==200:goal_detected=now
     question=p.value('catherine_pc_question_mouse_owner')
     question_ready=bool(question and struct.unpack('<I',p.read(question+8,4))[0]==4 and struct.unpack('<I',p.read(question+0xe8,4))[0]>=15 and not struct.unpack('<I',p.read(question+0xf0,4))[0])
     if goal_detected is not None and question_ready:goal_question_seen=True
     if goal_confirm is None and goal_detected is not None and now-goal_detected>1 and question_ready:
      goal_confirm=now;goal_input_phase=1;p.input(buttons=2)
     if goal_confirm is not None:
      elapsed=now-goal_confirm
      if goal_input_phase==1 and elapsed>.2:p.input();goal_input_phase=2
      if goal_input_phase==2 and elapsed>1.5:p.input(buttons=1<<13,ly=32767);goal_input_phase=3
      if goal_input_phase==3 and elapsed>2.2:p.input();goal_input_phase=4
      if goal_input_phase==4 and elapsed>2.7:p.input(buttons=2);goal_input_phase=5
      if goal_input_phase==5 and elapsed>2.9:p.input();goal_input_phase=6
   base=p.q(0x7000cc9498);fog=p.q(0x7000ccaf50);light=p.q(0x7000ccaf58)
   rows.append(dict(t=time.monotonic()-begin,rgb=struct.unpack('<3f',p.read(base+0x6490,12)),
    fog=struct.unpack('<3f',p.read(fog+8,12)),light=struct.unpack('<3f',p.read(light+8,12)),
    native_updates=p.value('native_environment_updates'),owner=hex(p.value('native_environment_owner')),boss_action=struct.unpack('<I',p.read(boss+0x19c,4))[0]if boss else None,boss_environment_phase=struct.unpack('<I',p.read(boss+0x5e0,4))[0]if boss else None))
   time.sleep(.004)
  s.cap('after')
  event_count=min(256,p.value('qa_native_boss_event_count','<I'));events=[]
  for values in struct.iter_unpack('<2Q10I',p.read(p.symbol('qa_native_boss_events'),event_count*56)):
   events.append(dict(owner=hex(values[0]),caller=hex(values[1]),mode=values[2],event=values[3],state=values[4:9],phase=values[9],timer=struct.unpack('<f',struct.pack('<I',values[10]))[0],flags=hex(values[11])))
  report=dict(difficulty=a.difficulty,mortal=a.mortal,autoplay=not a.no_autoplay,finish_stage=a.finish_stage,goal_detected_time=goal_detected,goal_question_seen=goal_question_seen,goal_confirm_time=goal_confirm,events=events,event_count=event_count,phase_table=phase_table,initial_boss_state=initial_boss_state,boss_methods=boss_methods,fps=a.fps,qa=str(s.folder),samples=rows,native_updates=p.value('native_environment_updates'),
    class9_calls=p.value('qa_native_class9_calls'),class9_mode=p.value('qa_native_class9_mode','<I'),class9_vt=hex(p.value('qa_native_class9_vt')),class9_caller=hex(p.value('qa_native_class9_caller')),colours=len({tuple(r['rgb'])for r in rows}),fog_values=len({tuple(r['fog'])for r in rows}),light_values=len({tuple(r['light'])for r in rows}))
  (out/(tag+'.json')).write_text(json.dumps(report,indent=2));print(json.dumps({k:v for k,v in report.items()if k not in('samples','events')}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe');p.add_argument('--fps',type=int,default=240);p.add_argument('--seconds',type=float,default=35);p.add_argument('--finish-stage',action='store_true');p.add_argument('--difficulty',type=int,default=0);p.add_argument('--mortal',action='store_true');p.add_argument('--no-autoplay',action='store_true');run(p.parse_args())
