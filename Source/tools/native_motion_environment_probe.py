"""Observe actual Class9 environment publication in a private campaign run."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
from ultrawide_game_check import sha
ROOT=Path(__file__).resolve().parents[2]
def difficulty(p):
 holder=p.q(0x7000cc9f60);config=p.q(holder);assert config
 alternate=p.read(config+0xce5c,1)[0];assert alternate in (0,1)
 value=struct.unpack('<h',p.read(config+(0xce60 if alternate else 0x9b58),2))[0]
 assert 0<=value<=3 and p.q(holder)==config
 return dict(config=hex(config),alternate=alternate,value=value,label=('Hard','Normal','Easy','Safety')[value])

def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-environment-{a.fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={a.fps}\nWindowHeight=720\nFullscreen=false\nVSync=false\nInternalUpscaling=0\nSupersampling=0\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=10906,settings_from=ini,renderer_env=['CATHERINE_NATIVE_EFFECTS=1','CATHERINE_NATIVE_ENVIRONMENT=1','CATHERINE_QA_NATIVE_ACTORS=1','CATHERINE_QA_NATIVE_BOSS_EVENTS=1']);p=None;rows=[];players=[]
 report=dict(passed=False,qa=str(s.folder),fps=a.fps,exe_sha256=sha(a.exe),probe_sha256=sha(Path(__file__)),samples=rows,player_samples=players,health_override_supported=False)
 commands=[];command_after=0;command_release=None;command_poll=0
 report['controller_commands']=commands
 try:
  s.send('wait_ready',target=10906);s.send('wait',seconds=2);p=NativeProbe(s)
  saved_difficulty=difficulty(p)
  if a.difficulty>=0:
   before=p.status()['request']
   s.send('load',target=10906,difficulty=a.difficulty,capture_override=True,ready=True)
   assert p.status()['request']>before,'Difficulty override did not queue a new developer load'
  actual_difficulty=difficulty(p)
  if a.difficulty>=0:assert actual_difficulty['value']==a.difficulty,('Developer difficulty did not apply',actual_difficulty)
  if a.start_with_move:
   p.input(buttons=1<<14,lx=32767);time.sleep(.18);p.input();time.sleep(.8)
   p.input(buttons=1<<12,lx=-32767);time.sleep(.18);p.input();time.sleep(.8)
  print(json.dumps(dict(qa=str(s.folder),saved_difficulty=saved_difficulty,actual_difficulty=actual_difficulty,mortal=a.mortal)),flush=True)
  if not a.no_autoplay:
   p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.7);p.input(buttons=2);time.sleep(.1);p.input()
  count=p.value('qa_native_actor_count','<I');assert count<=256;boss=0;candidates=[]
  for i in range(count):
   actor,vt,model,frame,updates=struct.unpack('<5Q',p.read(p.symbol('qa_native_actor_roster')+i*64,40))
   if vt==0x7000ac2fd0 and p.q(actor)==vt and p.q(actor+0x20)==model:candidates.append((frame,actor))
  assert candidates,'No typed Class9 owner was observed'
  latest=max(frame for frame,actor in candidates);current=[actor for frame,actor in candidates if frame==latest]
  assert len(current)==1,('Ambiguous current Class9 owner',current);boss=current[0];boss_model=p.q(boss+0x20)
  strategy=p.q(boss+0x480);strategy_vt=p.q(strategy)
  assert strategy_vt==0x7000ac3868 and p.q(strategy_vt+0x40)==0x700019a920 and p.q(strategy_vt+0x88)==0x700019a9f0,'Unexpected Class9 response strategy layout'
  trigger_identity=dict(boss=hex(boss),candidates=[dict(frame=f,actor=hex(v))for f,v in candidates],strategy=hex(strategy),strategy_vtable=hex(strategy_vt),strategy_methods={hex(v):hex(p.q(strategy_vt+v))for v in range(0,0xa0,8)},strategy_data=p.read(strategy,0x170).hex(),boss_trigger_data=p.read(boss+0xf0,0x90).hex())
  report['trigger_identity']=trigger_identity
  initial_boss_state=struct.unpack('<5I',p.read(boss+0x190,20))if boss else None
  boss_methods={hex(offset):hex(p.q(p.q(boss)+offset))for offset in (0x128,0x130,0x138,0x140)}if boss else {}
  phase_table=[hex(0x70007cb3f8+v)for v in struct.unpack('<4i',p.read(0x70007cb3f8,16))]
  begin=time.monotonic();high_idle_detected=None;next_player=0;next_progress=10;call_start=p.value('qa_native_class9_calls');goal_handled=False;resume_at=None;resume_phase=0;goal_polls=0;goal_prompts=[];autoplay_stopped=False
  report['goal_prompts']=goal_prompts
  while time.monotonic()-begin<a.seconds:
   now=time.monotonic()-begin
   if p.q(boss)!=0x7000ac2fd0 or p.q(boss+0x20)!=boss_model:
    report['owner_lifetime_ended_at']=now
    break
   if command_release is not None and now>=command_release:
    p.input();command_release=None
   if a.commands and now>=command_poll:
    command_poll=now+.05
    lines=a.commands.read_text().splitlines(keepends=True)if a.commands.exists()else []
    if command_release is None and command_after<len(lines)and lines[command_after].endswith('\n'):
     command=json.loads(lines[command_after]);command_after+=1
     assert set(command)<={'buttons','lx','ly','rx','ry','hold','capture'}
     commands.append(dict(t=now,command=command))
     if 'capture'in command:
      assert command['capture'].isalnum()
      s.cap(command['capture'])
     else:
      hold=command.get('hold',.1);assert 0<hold<=2
      axes=[command.get(v,0)for v in ('lx','ly','rx','ry')]
      assert all(type(v)is int and -32767<=v<=32767 for v in axes)
      buttons=command.get('buttons',0);assert type(buttons)is int and 0<=buttons<65536
      p.input(buttons,*axes);command_release=time.monotonic()-begin+hold
   if now>=next_progress:
    next_progress=now+10
    print(json.dumps(dict(elapsed=now,player=players[-1]if players else None,boss_action=rows[-1]['boss_action']if rows else None,class9_calls=p.value('qa_native_class9_calls'),trigger_progress=struct.unpack('<I',p.read(strategy+8,4))[0])),flush=True)
   if now>=next_player:
    next_player=now+.1
    try:
     registry=p.q(0x7000ccadf0);player=p.q(registry);model=p.q(player+0x20);task=p.q(p.q(0x7000ccb640))
     stage=p.q(p.q(p.q(0x7000cca5d8))+0x668)
     players.append(dict(t=now,actor=hex(player),state=struct.unpack('<2I',p.read(player+0x18c,8)),position=struct.unpack('<3f',p.read(model+0x5d0,12)),clip=p.clip(model),puzzle_phase=struct.unpack('<I',p.read(task+8,4))[0],stage_floor=struct.unpack('<2I',p.read(stage+0x18,8))))
    except OSError:players.append(dict(t=now,actor=None))
   if a.stop_autoplay_at_progress and not autoplay_stopped and struct.unpack('<I',p.read(strategy+8,4))[0]>=a.stop_autoplay_at_progress:
    report['autoplay_stop']=dict(t=now,progress=struct.unpack('<I',p.read(strategy+8,4))[0],request_flags=hex(struct.unpack('<I',p.read(boss+0x14c,4))[0]))
    p.input(buttons=1024);command_release=time.monotonic()-begin+.2;autoplay_stopped=True;resume_at=None
   if autoplay_stopped and 'autoplay_stop_confirmed'not in report and now>=report['autoplay_stop']['t']+.5:
    question=p.value('catherine_pc_question_mouse_owner')
    if question and struct.unpack('<I',p.read(question+8,4))[0]==4:
     kind=struct.unpack('<I',p.read(question+12,4))[0];age=struct.unpack('<I',p.read(question+0xe8,4))[0]
     if kind==26 and age>=15:
      p.input();command_release=None
      s.send('state');assert s.state['question']['type']==26
      s.cap('stopautoplay');s.answer(True)
      report['autoplay_stop_confirmed']=dict(t=time.monotonic()-begin,question_type=kind,request_flags=hex(struct.unpack('<I',p.read(boss+0x14c,4))[0]))
    assert now<report['autoplay_stop']['t']+10 or 'autoplay_stop_confirmed'in report,'The expected stop-autoplay confirmation did not complete'
   if a.resume_autoplay and not autoplay_stopped and now>=goal_polls:
    goal_polls=now+.1
    question=p.value('catherine_pc_question_mouse_owner')
    active=question and struct.unpack('<I',p.read(question+8,4))[0]==4
    if not active:goal_handled=False
    if active and not goal_handled:
     kind=struct.unpack('<I',p.read(question+12,4))[0];age=struct.unpack('<I',p.read(question+0xe8,4))[0]
     if kind==84 and age>=15:
      goal_prompts.append(dict(t=now,owner=hex(question),type=kind,age=age,player=players[-1]))
      s.cap('autoplaygoal'+str(len(goal_prompts)))
      p.input(buttons=2);pulse_start=time.monotonic()-begin;command_release=pulse_start+.15;resume_at=pulse_start+.5;resume_phase=0;goal_handled=True
   if resume_at is not None and now>=resume_at:
    if resume_phase==0 and players and players[-1].get('puzzle_phase')==32:
     assert tuple(players[-1]['stage_floor'])==(9,6),'Autoplay continuation left the requested floor'
     p.input(buttons=128);command_release=now+.12;resume_phase=1;resume_at=now+.85
    elif resume_phase==1:
     p.input(buttons=2);command_release=now+.12;resume_at=None
   if a.stop_at_high_idle:
    registry=p.q(0x7000ccadf0);player=p.q(registry)if registry else 0
    model=p.q(player+0x20)if player else 0
    if model:
     xyz=struct.unpack('<3f',p.read(model+0x5d0,12));clip=p.clip(model)
     # Clip 200 is ordinary idle. Height 15000 does NOT establish the goal.
     # Observe the formerly misidentified location without answering menus.
     if high_idle_detected is None and xyz[1]>15000 and clip and clip['id']==200:high_idle_detected=now
     if high_idle_detected is not None and now-high_idle_detected>=5:
      p.input();s.cap('high-idle-before-input');break
   base=p.q(0x7000cc9498);fog=p.q(0x7000ccaf50);light=p.q(0x7000ccaf58)
   rows.append(dict(t=time.monotonic()-begin,rgb=struct.unpack('<3f',p.read(base+0x6490,12)),
    fog=struct.unpack('<3f',p.read(fog+8,12)),light=struct.unpack('<3f',p.read(light+8,12)),
    native_updates=p.value('native_environment_updates'),owner=hex(p.value('native_environment_owner')),boss_action=struct.unpack('<I',p.read(boss+0x19c,4))[0]if boss else None,boss_environment_phase=struct.unpack('<I',p.read(boss+0x5e0,4))[0]if boss else None,boss_flags=hex(struct.unpack('<I',p.read(boss+0x14c,4))[0]),strategy_vtable=hex(p.q(p.q(boss+0x480))),trigger_progress=struct.unpack('<I',p.read(strategy+8,4))[0],trigger_counters=struct.unpack('<9I',p.read(strategy+0xc,36)),boss_logical=struct.unpack('<3i',p.read(boss+0x118,12))))
   time.sleep(.004)
  s.cap('after')
  event_count=min(256,p.value('qa_native_boss_event_count','<I'));events=[]
  for values in struct.iter_unpack('<2Q10I',p.read(p.symbol('qa_native_boss_events'),event_count*56)):
   events.append(dict(owner=hex(values[0]),caller=hex(values[1]),mode=values[2],event=values[3],state=values[4:9],phase=values[9],timer=struct.unpack('<f',struct.pack('<I',values[10]))[0],flags=hex(values[11])))
  report.update(passed=True,difficulty=a.difficulty,saved_difficulty=saved_difficulty,actual_difficulty=actual_difficulty,start_with_move=a.start_with_move,class9_calls_after_ready=p.value('qa_native_class9_calls')-call_start,mortal=a.mortal,autoplay=not a.no_autoplay,stop_at_high_idle=a.stop_at_high_idle,high_idle_detected_time=high_idle_detected,confirmed_goal=False,events=events,event_count=event_count,phase_table=phase_table,initial_boss_state=initial_boss_state,boss_methods=boss_methods,native_updates=p.value('native_environment_updates'),
    class9_calls=p.value('qa_native_class9_calls'),class9_mode=p.value('qa_native_class9_mode','<I'),class9_vt=hex(p.value('qa_native_class9_vt')),class9_caller=hex(p.value('qa_native_class9_caller')),colours=len({tuple(r['rgb'])for r in rows}),fog_values=len({tuple(r['fog'])for r in rows}),light_values=len({tuple(r['light'])for r in rows}))
 except Exception as error:
  report.update(passed=False,error=repr(error))
  raise
 finally:
  close_error=None
  try:
   if p:p.close()
   s.close()
   validation=json.loads((s.folder/'validation.json').read_text())
   assert validation['exe_sha256']==report['exe_sha256'] and validation['user_data_unchanged'] and validation['snapshots_unchanged']
   report['validation']=validation
  except Exception as error:
   close_error=error;report.update(passed=False,cleanup_error=repr(error))
  temporary=out/(tag+'.partial.json')
  with temporary.open('x',encoding='utf-8')as stream:json.dump(report,stream,indent=2)
  temporary.replace(out/(tag+'.json'))
  print(json.dumps(dict(artifact=str(out/(tag+'.json')),**{k:v for k,v in report.items()if k not in('samples','events','player_samples','validation')})),flush=True)
  if close_error:raise close_error
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe');p.add_argument('--fps',type=int,default=240);p.add_argument('--seconds',type=float,default=35);p.add_argument('--stop-at-high-idle',action='store_true',help='Observe idle above height 15000; this is not proof of reaching the goal');p.add_argument('--finish-stage',action='store_true',help=argparse.SUPPRESS);p.add_argument('--difficulty',type=int,choices=(-1,0,1,2,3),default=-1,help='Developer override: -1 keep checkpoint, 0 Hard, 1 Normal, 2 Easy, 3 Safety');p.add_argument('--start-with-move',action='store_true');p.add_argument('--mortal',action='store_true',help='Legacy report label only; actual mortality is governed by the verified native difficulty');p.add_argument('--no-autoplay',action='store_true');p.add_argument('--resume-autoplay',action='store_true',help='Confirm only the observed type-84 end-of-autoplay notice, then resume using ordinary buttons on the same floor');p.add_argument('--stop-autoplay-at-progress',type=int,default=0,help='Stop using its normal controller button after the observed progress threshold, allowing the ordinary boss AI');p.add_argument('--commands',type=Path,help='Private append-only JSONL of ordinary controller pulses or captures; never guest state writes');args=p.parse_args()
 assert 2<=args.seconds<=600 and args.fps in (0,30,60,120,240) and 0<=args.stop_autoplay_at_progress<=1000
 if args.commands:assert args.commands.resolve().is_relative_to(ROOT/'Build/native-motion')
 if args.finish_stage:p.error('The old height/clip-200 heuristic identified ordinary idle, not a verified goal; automatic menu answers were removed. Use --stop-at-high-idle to observe it.')
 run(args)
