"""Spawn campaign pickups and check their live block attachment through motion and drops."""
from pathlib import Path
from types import SimpleNamespace
import sys,ctypes as C,struct,time,json,math,re,collections,argparse
from functools import lru_cache
R=Path(__file__).resolve().parents[2];E=R/'Build/native-motion/pickup-regressions';E.mkdir(parents=True,exist_ok=True)
sys.path.insert(0,str(R/'Source/tools'));import test_localized_ui as ui;import ultrawide_game_check as q
a=argparse.ArgumentParser();a.add_argument('--ids',default='1,2,3,4,5,6,7,8,9,21,22,23,24,25,26,27');a.add_argument('--check-exit',action='store_true');a.add_argument('--fall-capture',action='store_true');a.add_argument('--legacy',action='store_true');a.add_argument('--baseline',action='store_true');a.add_argument('--collect',action='store_true');a.add_argument('--drop',action='store_true');a.add_argument('--fps',type=int,default=0);a.add_argument('--exe',type=Path,default=R/'Build/Catherine.exe');a.add_argument('--assets-pak',type=Path,required=True);args=a.parse_args();assert args.assets_pak.is_file(),args.assets_pak
ui.a=SimpleNamespace(prefix='direct-pickups-'+str(time.time_ns()),exe=str(args.exe),assets_pak=args.assets_pak)
ini=E/'pickup-test.ini';ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\nFps='+str(args.fps)+'\nWindowHeight=720\nInternalUpscaling=0\nAntiAliasing=0\nVSync=false\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=2\nPuzzleType=0\n')
s=ui.Session('en',level=10202,settings_from=ini,renderer_env=['CATHERINE_PERF_CAPTURE=1','CATHERINE_NATIVE_WALK='+str(int(not args.legacy)),'CATHERINE_NATIVE_CAMERA='+str(int(not args.legacy)),'CATHERINE_NATIVE_BLOCKS='+str(int(not args.legacy)),'CATHERINE_DIRECT_CHARACTERS='+str(int(not args.legacy)),'CATHERINE_DIRECT_PLAYER='+str(int(not args.legacy))]);pad=None;probe=None;handle=None;records=[]
try:
 s.send('wait_ready',target=10202);s.send('wait',seconds=5);s.cap('before');pid=s.state['pid'];probe=q.Probe(pid,s.folder/'Catherine.map');pad=q.Pad(pid)
 text=(s.folder/'Catherine.map').read_text();preferred=int(re.search(r'Preferred load address is ([0-9A-Fa-f]+)',text).group(1),16)
 mods=(C.c_void_p*1024)();needed=C.c_ulong();q.k.K32EnumProcessModules(probe.handle,mods,C.sizeof(mods),C.byref(needed));base=mods[0]
 @lru_cache(None)
 def symbol(name):return base+int(next(l for l in text.splitlines()if ' '+name+' 'in l).split()[2],16)-preferred
 handle=q.k.OpenProcess(0x438,False,pid);assert handle
 q.k.WriteProcessMemory.argtypes=[C.c_void_p,C.c_void_p,C.c_void_p,C.c_size_t,C.POINTER(C.c_size_t)]
 def write(address,data):
  buf=C.create_string_buffer(data);n=C.c_size_t();assert q.k.WriteProcessMemory(handle,address,buf,len(data),C.byref(n))and n.value==len(data)
 def put(name,value,fmt='<Q'):write(symbol(name),struct.pack(fmt,value))
 def xyz(model):return struct.unpack('<3f',probe.read(model+0x5d0,12))
 actor=probe.q(probe.q(0x7000ccadf0));model=probe.q(actor+0x20)
 def state():return struct.unpack('<I',probe.read(actor+0x18c,4))[0]&0x7fffffff
 def input(direction=None,grab=False):
  x,y={'left':(-32767,0),'right':(32767,0),'up':(0,32767),'down':(0,-32767),None:(0,0)}[direction]
  b=(2 if grab else 0)|({'left':1<<12,'up':1<<13,'right':1<<14,'down':1<<15}.get(direction,0))
  C.memmove(pad.data,struct.pack('<QiiiiII',b,x,y,0,0,2,0),32)
 def move(direction):
  input(direction);deadline=time.monotonic()+2;started=False
  while time.monotonic()<deadline:
   if state()in(0x2001,0xc1,0x11,0x4081,0x8081):started=True;break
   time.sleep(.002)
  input();assert started,('move failed',direction,state(),xyz(model))
  deadline=time.monotonic()+2
  while state()!=0 and time.monotonic()<deadline:time.sleep(.005)
  time.sleep(.15)
 for d in ['left']+['up']*3+['right']*5:move(d)
 assert xyz(model)==(750.,2175.,1650.),xyz(model)
 grid=probe.q(probe.q(probe.q(0x7000ccac90))+0x78260)
 cell=grid+0x38+15*0x2800+11*0x280+4*0x28;block=probe.q(cell+0x18);assert probe.q(block)==0x7000ac0c40
 bm=probe.q(block+0x20);item=probe.q(block+0x180);assert probe.q(item)==0x7000ac0b28
 put('qa_pickup_follow',0 if args.baseline else 1,'<I');seq=0
 def spawn(id):
  global seq
  seq+=1;put('qa_pickup_block',block);put('qa_pickup_id',id,'<I');put('qa_pickup_request',seq)
  deadline=time.monotonic()+3
  while probe.q(symbol('qa_pickup_done'))!=seq and time.monotonic()<deadline:time.sleep(.002)
  assert probe.q(symbol('qa_pickup_done'))==seq,'spawn mailbox timeout'
  mo=probe.q(item+0x20)
  if not args.collect and id<256:assert bool(mo)==bool(id),(id,'spawn failed')
  time.sleep(.15);return mo
 def sample(label,id,mo):
  bp=xyz(bm);ip=xyz(mo);bp2=xyz(bm)
  return dict(t=time.monotonic(),label=label,id=id,b=bp,i=ip,consistent=bp==bp2,flags=struct.unpack('<I',probe.read(block+0xec,4))[0],axyz=xyz(model),state=state())
 def interaction(direction,id,mo):
  input(None,True);time.sleep(.18);input(direction,True);t=time.monotonic();rows=[]
  if args.fall_capture and args.drop and direction=='right'and xyz(bm)[0]<650:(s.folder/'dump_frames').write_text('100 1\n')
  while time.monotonic()-t<1.05:
   if time.monotonic()-t>.09:input()
   rows.append(sample(direction,id,mo));time.sleep(.001)
  input();return rows
 results=[]
 if args.collect:
  mo=spawn(21);interaction('left',21,mo);move('right');time.sleep(1)
  for id in map(int,args.ids.split(',')):
   mo=spawn(id);time.sleep(1)
   collected=probe.q(item+0x20)==0 or bool(probe.read(item+0x110,1)[0]);print('COLLECT',id,collected,xyz(model),flush=True)
   s.cap('collect-'+str(id));results.append(dict(id=id,collected=collected,model=probe.q(item+0x20),flag=probe.read(item+0x110,1)[0]))
   (E/'pickup-collection.json').write_text(json.dumps(dict(results=results,qa=str(s.folder)),indent=2));(s.folder/'pickup-collection.json').write_text(json.dumps(dict(results=results,qa=str(s.folder)),indent=2))
  spawn(0);sys.exit(0)
 for id in map(int,args.ids.split(',')):
  print('SPAWN',id,flush=True)
  mo=spawn(id)
  begin=probe.q(symbol('qa_pickup_count'))
  s.cap('item-'+str(id))
  if xyz(model)==(900.,2175.,1650.):move('right')
  assert xyz(model)==(750.,2175.,1650.),xyz(model)
  pull=interaction('left',id,mo);records+=pull
  assert xyz(bm)==(750.,2250.,1650.),('pull',id,xyz(bm))
  collected=None
  if args.collect:
   move('right');time.sleep(1.0);collected=probe.q(item+0x20)==0 or bool(probe.read(item+0x110,1)[0])
   print('COLLECT',id,collected,xyz(model),flush=True)
   s.cap('collect-'+str(id));move('left')
   input('right');deadline=time.monotonic()+.3
   while state()!=0x10001 and time.monotonic()<deadline:time.sleep(.001)
   input();time.sleep(.2)
   mo=spawn(id)
  push=interaction('right',id,mo);records+=push
  assert xyz(bm)==(600.,2250.,1650.),('push',id,xyz(bm))
  fall=[]
  if args.drop:
   move('right');fall=interaction('right',id,mo);records+=fall
   if xyz(bm)[1]==2250.:
    move('right');more=interaction('right',id,mo);records+=more;fall+=more
   print('DROP',id,xyz(bm),'live item model',hex(probe.q(item+0x20)),flush=True);s.cap('drop-'+str(id))
  end=probe.q(symbol('qa_pickup_count'));telemetry=[]
  for seq in range(max(begin,end-4096),end):
   raw=probe.read(symbol('qa_pickup_samples')+(seq%4096)*40,40)
   n,kind,flags,*coords=struct.unpack('<QII6f',raw)
   if n==seq and kind==id and flags&0xa2:telemetry.append(dict(sequence=n,flags=flags,b=coords[:3],i=coords[3:]))
  valid=telemetry
  errors=[max(abs(r['i'][j]-r['b'][j]-(2 if j==1 else 0))for j in range(3))for r in valid]
  result=dict(id=id,collected=collected,samples=len(valid),max_error=max(errors,default=None),block_positions=len(set(tuple(r['b'])for r in valid)),item_positions=len(set(tuple(r['i'])for r in valid)))
  if args.drop:result['drop']=dict(final_block=xyz(bm),fall_samples=sum(bool(r['flags']&0xa0)for r in telemetry),native_item_removed=probe.q(item+0x20)==0)
  (E/('pickup-native-'+('baseline-'if args.baseline else '')+str(id)+'.json')).write_text(json.dumps(telemetry))
  results.append(result);print(result,flush=True)
  suffix=('drop-legacy'if args.legacy and args.drop else 'drop'if args.drop else 'baseline'if args.baseline else str(args.fps))
  (E/('pickup-results-'+suffix+'.json')).write_text(json.dumps(dict(results=results,qa=str(s.folder),baseline=args.baseline),indent=2));(s.folder/'pickup-results.json').write_text(json.dumps(dict(results=results,qa=str(s.folder),baseline=args.baseline),indent=2))
  if args.check_exit and args.drop:
   exit_rows=[];deadline=time.monotonic()+5
   while time.monotonic()<deadline:
    try:entry=dict(t=time.monotonic(),vt=probe.q(block),block_model=probe.q(block+0x20),item_model=probe.q(item+0x20),xyz=xyz(bm))
    except OSError:break
    exit_rows.append(entry)
    if not entry['block_model'] or entry['vt']!=0x7000ac0c40:break
    time.sleep(.02)
   (s.folder/'field-exit.json').write_text(json.dumps(exit_rows));print('FIELD EXIT',exit_rows[-1]if exit_rows else None,flush=True)
   break
  if args.drop:
   # Return to the same known arrangement using native Undo, then resolve live
   # objects again; never reuse a pointer across a level/undo rebuild.
   for undo in range(3):pad.key(9);time.sleep(.65)
   block=probe.q(cell+0x18);assert probe.q(block)==0x7000ac0c40
   bm=probe.q(block+0x20);item=probe.q(block+0x180)
   print('UNDO',xyz(model),xyz(bm),state(),flush=True)
   assert xyz(bm)==(600.,2250.,1650.),('undo block',xyz(bm))
   assert xyz(model)==(750.,2175.,1650.),('undo actor',xyz(model))
 spawn(0);s.cap('after');print('QA',s.folder,flush=True)
finally:
 (E/('pickup-samples-baseline.json'if args.baseline else 'pickup-samples.json')).write_text(json.dumps(records))
 if handle:q.k.CloseHandle(handle)
 if pad:pad.close()
 if probe:probe.close()
 s.close()

if not args.baseline and not args.legacy:
 assert len(results)==len(list(map(int,args.ids.split(',')))) or args.check_exit
 for row in results:
  assert row['samples']>0 and row['max_error']<.002,row
  assert row['item_positions']>=row['block_positions']-2,row
  if args.drop:assert not row['drop']['native_item_removed'],row
 report=dict(passed=True,pickup_ids=[r['id']for r in results],fps=args.fps,drop=args.drop,
  maximum_attachment_error=max(r['max_error']for r in results),qa=str(s.folder))
 (E/'validation.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)
