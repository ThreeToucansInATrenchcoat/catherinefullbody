"""Exercise real player-to-player approach/contact in a private optional floor."""
from pathlib import Path
from types import SimpleNamespace
import argparse,collections,ctypes as C,json,math,struct,time
from ultrawide_game_check import sha
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]

def run(a,fps):
 out=ROOT/'Build/native-motion';tag=f'beta-pair-{a.level}-{fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\nP2Device=qa:controller-2\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 flags=(['CATHERINE_QA_NATIVE_PLAYER_MOTION=1']if getattr(a,'coherent',False)else [])
 if getattr(a,'legacy',False):flags += [name+'=0'for name in('CATHERINE_NATIVE_WALK','CATHERINE_NATIVE_CAMERA','CATHERINE_NATIVE_BLOCKS','CATHERINE_DIRECT_CHARACTERS','CATHERINE_DIRECT_PLAYER','CATHERINE_NATIVE_ALL_SCOPES')]
 s=ui.Session('en',level=a.level,p2=True,settings_from=ini,renderer_env=flags);p=None;rows=[];coherent=[];missed=0;flows={};types={}
 try:
  s.send('wait_ready',target=a.level);s.send('wait',seconds=2);s.cap('before');p=NativeProbe(s)
  registry=p.q(0x7000ccadf0);actors=[p.q(registry+i*8)for i in range(2)];models=[p.q(x+0x20)for x in actors]
  record_after=p.value('qa_native_player_motion_count')if getattr(a,'coherent',False)else 0
  def collect(label):
   nonlocal record_after,missed
   if not getattr(a,'coherent',False):return
   from native_motion_player_records import read_player_records
   batch=read_player_records(p,record_after)
   if batch is None:return
   record_after=batch['after'];missed+=batch['missed']
   coherent.extend(dict(label=label,**r)for r in batch['records'])
  def pad(player,buttons=0,lx=0,ly=0):
   at=p.pad.data+104*player;C.memset(at,0,40);C.memmove(at,struct.pack('<QiiiiII',buttons,lx,ly,0,0,2,int(player==1)),32)
  def sample(label,t):
   collect(label)
   players=[]
   for actor in actors:
    model=p.q(actor+0x20)
    state,flags=struct.unpack('<2I',p.read(actor+0x18c,8));action,age=struct.unpack('<2I',p.read(actor+0x178,8))
    players.append(dict(model=hex(model),state=state&0x7fffffff,flags=flags,action=action,age=age,
      position=struct.unpack('<3f',p.read(model+0x5d0,12)),clip=p.clip(model),
      grids=struct.unpack('<24i',p.read(actor+0xe8,96)),velocity=struct.unpack('<3f',p.read(actor+0x160,12)),
      steps=struct.unpack('<I',p.read(actor+0x240,4))[0],fall_step=struct.unpack('<f',p.read(actor+0x188,4))[0]))
   row=dict(label=label,t=time.monotonic()-t,run_t=time.monotonic()-start,frame=coherent[-1]['frame']if coherent else None,players=players)
   if getattr(a,'record_task',False):
    task=p.q(p.q(0x7000ccb640));row['task']=dict(owner=hex(task),bytes=p.read(task,512).hex())
    stage=p.q(p.q(p.q(0x7000cca5d8))+0x668);row['stage']=dict(owner=hex(stage),vtable=hex(p.q(stage)),counters=struct.unpack('<8i',p.read(stage+0x480,32)))
    controller=p.q(p.q(0x7000ccac80));objects={}
    for name,handle in [('scene',p.q(stage+0xf8)),('script',p.q(controller+0x108))]:
     chain=[];at=handle
     for depth in range(3):
      if not at:break
      try:
       raw=p.read(at,192);chain.append(dict(owner=hex(at),bytes=raw.hex()));at=struct.unpack_from('<Q',raw,16)[0]if depth==0 else 0
      except OSError as error:chain.append(dict(owner=hex(at),error=str(error)));break
     objects[name]=chain
    row['objects']=objects
    if objects['scene'] and len(objects['scene'])>1 and 'bytes'in objects['scene'][1]:
     scene=int(objects['scene'][1]['owner'],16);child=p.q(scene+0x6a28)
     row['scene_child']=dict(scene=hex(scene),phase=struct.unpack('<I',p.read(scene+0x68,4))[0],child=hex(child),bytes=p.read(child,256).hex()if child else '')
    io=p.q(p.q(0x7000ccb328));row['io']=dict(owner=hex(io),flags=struct.unpack('<4I',p.read(io+0x4c,16))if io else None)
    for chain in objects.values():
     for item in chain:
      if 'bytes'not in item:continue
      vt=struct.unpack_from('<Q',bytes.fromhex(item['bytes']))[0]
      if 0x7000900000<=vt<0x7000b00000 and hex(vt)not in types:types[hex(vt)]=[hex(x)for x in struct.unpack('<32Q',p.read(vt,256))]
    if row.get('scene_child',{}).get('bytes'):
     vt=struct.unpack_from('<Q',bytes.fromhex(row['scene_child']['bytes']))[0]
     if 0x7000900000<=vt<0x7000b00000 and hex(vt)not in types:types[hex(vt)]=[hex(x)for x in struct.unpack('<32Q',p.read(vt,256))]
    vm=p.q(0x7003195c88)
    if vm:
     name=p.read(vm,24).split(b'\0',1)[0].decode('ascii',errors='replace');pc=struct.unpack('<I',p.read(vm+0x18,4))[0];flow=p.q(vm+0x1d0);code=p.q(vm+0x1f0)
     if flow and code and pc<100000:
      row['vm']=dict(owner=hex(vm),name=name,pc=pc,root=struct.unpack('<I',p.read(vm+0x208,4))[0],pending=struct.unpack('<2I',p.read(vm+0x210,8)),instruction=hex(struct.unpack('<I',p.read(code+4*pc,4))[0]))
      if flow not in flows:
       declared=struct.unpack('<I',p.read(flow+4,4))[0];assert 208<=declared<2000000
       file=out/(tag+'-flow-'+hex(flow)+'.bf');file.write_bytes(p.read(flow,declared+240));flows[flow]=str(file)
   rows.append(row);return row
  pad(0);pad(1);start=time.monotonic();sample('origin',start)
  # The Colosseum start places both players on the same row, four cells apart.
  # Move P1 two cells toward P2, then approach P1 with P2 using ordinary input.
  sequence=[(int(player)-1,direction)for player,direction in(s.split(':')for s in a.sequence.split(','))]
  for number,(player,direction)in enumerate(sequence):
   label=f'{number}-p{player+1}-{direction}';begin=time.monotonic();released=False;moving=False;settled=None
   button,lx,ly={'right':(1<<14,32767,0),'left':(1<<12,-32767,0),'up':(1<<13,0,32767),'down':(1<<15,0,-32767)}[direction]
   pad(player,button,lx,ly)
   while time.monotonic()-begin<2:
    row=sample(label,begin);state=row['players'][player]['state']
    if state not in(0,0x10001):
     moving=True
     if not released:pad(player);released=True
    if moving and all(v['state']in(0,0x80)for v in row['players']):
     if settled is None:settled=time.monotonic()
     if time.monotonic()-settled>.15:break
    time.sleep(.002)
   pad(player);s.send('wait',seconds=.2)
  begin=time.monotonic()
  while time.monotonic()-begin<getattr(a,'settle_seconds',2):sample('settle',begin);time.sleep(.003)
  s.cap('after')
  result=dict(exe_sha256=sha(a.exe),level=a.level,fps=fps,legacy=getattr(a,'legacy',False),mortal=getattr(a,'mortal',False),settle_seconds=getattr(a,'settle_seconds',2),qa=str(s.folder),samples=rows,coherent=coherent,coherent_missed=missed,final=rows[-1]['players'],
   states=[dict(collections.Counter(hex(r['players'][i]['state'])for r in rows))for i in range(2)],
   flows=flows,types=types,note='Real controller approach/contact discovery; no actor state or position writes.')
  (out/(tag+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k not in('samples','coherent','types','flows')}),flush=True);return result
 except Exception as error:
  (out/(tag+'-failed.json')).write_text(json.dumps(dict(level=a.level,fps=fps,qa=str(s.folder),error=repr(error),samples=rows,coherent=coherent,coherent_missed=missed),indent=2))
  raise
 finally:
  if p:pad(0);pad(1);p.close()
  s.close()
  if 'result'in locals():
   result['validation']=json.loads((s.folder/'validation.json').read_text());assert result['validation']['user_data_unchanged']and result['validation']['snapshots_unchanged'];(out/(tag+'.json')).write_text(json.dumps(result,indent=2))

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe');p.add_argument('--level',type=int,default=21001);p.add_argument('--output',type=Path,required=True);p.add_argument('--fps',default='30,240');p.add_argument('--coherent',action='store_true');p.add_argument('--record-task',action='store_true');p.add_argument('--observe-only',action='store_true');p.add_argument('--mortal',action='store_true',help='Legacy diagnostic label only; no health override is applied');p.add_argument('--legacy',action='store_true',help='Restore the retained pre-native puzzle comparison path');p.add_argument('--settle-seconds',type=float,default=2);p.add_argument('--sequence',default='1:right,1:right,2:left,2:left');a=p.parse_args();assert 0<a.settle_seconds<=15;results=[]
 for fps in map(int,a.fps.split(',')):
  results.append(run(a,fps));a.output.write_text(json.dumps(dict(results=results),indent=2))
 if not a.observe_only and {r['fps']for r in results}>={30,240}:
  reference=next(r for r in results if r['fps']==30);native=next(r for r in results if r['fps']==240);comparisons=[]
  for label in dict.fromkeys(s['label']for s in reference['samples']):
   if label in('origin','settle'):continue
   ref=[s for s in reference['samples']if s['label']==label];cand=[s for s in native['samples']if s['label']==label]
   for player in(0,1):
    assert math.dist(ref[-1]['players'][player]['position'],cand[-1]['players'][player]['position'])<.01,(label,player,'endpoint')
    for state in {s['players'][player]['state']for s in ref}-{0,0x80}:
     arows=[s for s in ref if s['players'][player]['state']==state];brows=[s for s in cand if s['players'][player]['state']==state]
     assert brows,(label,player,hex(state),'missing action')
     def duration(allrows,phase):
      after=next((s for s in allrows if s['t']>phase[-1]['t']),None)
      assert after is not None,(label,player,hex(state),'phase did not finish in capture')
      return after['t']-phase[0]['t']
     rd,nd=duration(ref,arows),duration(cand,brows)
     assert abs(rd-nd)<1/30+.012,(label,player,hex(state),rd,nd)
     comparisons.append(dict(label=label,player=player+1,state=hex(state),reference_duration=rd,native_duration=nd))
  assert any(r['state']=='0x400001'for r in comparisons),'No struck-player contact reaction observed'
  a.output.write_text(json.dumps(dict(passed=True,comparisons=comparisons,results=results),indent=2));print('PASS: real pair contact/attack and preceding movement match authored timing and endpoints.',flush=True)
