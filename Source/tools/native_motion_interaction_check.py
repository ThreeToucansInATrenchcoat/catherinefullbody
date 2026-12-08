"""Manual block interaction regression with clip, grid and movement evidence."""
from pathlib import Path
from types import SimpleNamespace
import sys,ctypes as C,struct,time,json,collections,math,os
R=Path(__file__).resolve().parents[2];E=R/'Build/native-motion/precise-interactions';E.mkdir(parents=True,exist_ok=True)
sys.path.insert(0,str(R/'Source/tools'));import test_localized_ui as ui;import ultrawide_game_check as q
import argparse
parser=argparse.ArgumentParser(description='Manual push/pull and early-next-move regression, without autoplay.')
parser.add_argument('--fps',type=int,default=240)
parser.add_argument('--exe',type=Path,default=R/'Build/Catherine.exe')
parser.add_argument('--assets-pak',type=Path,required=True)
args=parser.parse_args();assert args.assets_pak.is_file(),args.assets_pak;mode='1';target=10202;fps=args.fps
ui.a=SimpleNamespace(prefix='direct-speed-regressions-'+str(time.time_ns()),exe=str(args.exe),assets_pak=args.assets_pak)
ini=E/f'regressions-{fps}.ini';ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\nFps='+str(fps)+'\nWindowHeight=720\nInternalUpscaling=0\nAntiAliasing=0\nVSync=false\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=2\nPuzzleType=0\n')
s=ui.Session('en',level=target,settings_from=ini,renderer_env=['CATHERINE_PERF_CAPTURE=1','CATHERINE_NATIVE_WALK=1','CATHERINE_NATIVE_CAMERA=1','CATHERINE_NATIVE_BLOCKS='+mode,'CATHERINE_DIRECT_CHARACTERS=1']);pad=None;probe=None
try:
 s.send('wait_ready',target=target);s.send('wait',seconds=5);s.cap('before');pid=s.state['pid'];probe=q.Probe(pid,s.folder/'Catherine.map');pad=q.Pad(pid);registry=probe.q(0x7000ccadf0);actor=probe.q(registry);model=probe.q(actor+0x20);rows=[];seen=set()
 # Resolve exported camera telemetry in this process, respecting ASLR.
 import re
 text=(s.folder/'Catherine.map').read_text();preferred=int(re.search(r'Preferred load address is ([0-9A-Fa-f]+)',text).group(1),16)
 mods=(C.c_void_p*1024)();needed=C.c_ulong();q.k.K32EnumProcessModules(probe.handle,mods,C.sizeof(mods),C.byref(needed));base=mods[0]
 from functools import lru_cache
 @lru_cache(None)
 def symbol(name):
  line=next(l for l in text.splitlines()if ' '+name+' ' in l);return base+int(line.split()[2],16)-preferred
 addr=symbol('native_block_last');nativephase=symbol('native_block_last_phase')
 def cliptime():
  try:
   ctrl=probe.q(probe.q(model+0x468)+0x70);slot=struct.unpack('<H',probe.read(ctrl+0x66,2))[0];idx=struct.unpack('<H',probe.read(ctrl+0x24+slot*16,2))[0];arr=probe.q(ctrl+8);return struct.unpack('<8f',probe.read(arr+idx*32,32))
  except OSError:return None
 for label,lx,ly,buttons,seconds in [('left1', -32767, 0, 0, 1), ('up1', 0, 32767, 0, 1), ('up2', 0, 32767, 0, 1), ('up3', 0, 32767, 0, 1), ('right1', 32767, 0, 0, 1), ('right2', 32767, 0, 0, 1), ('right3', 32767, 0, 0, 1), ('right4', 32767, 0, 0, 1), ('right5', 32767, 0, 0, 1), ('grabright', 0, 0, 2, 0.2), ('pullleft', -32767, 0, 2, 0.1), ('settlepull', 0, 0, 0, 0.9), ('regrabright', 0, 0, 2, 0.2), ('pushright', 32767, 0, 2, 0.1), ('request_next_move', 32767, 0, 0, 0.65), ('settlepush', 0, 0, 0, 1)]:
  buttons|=(1<<12 if lx<0 else 1<<14 if lx>0 else 1<<13 if ly>0 else 1<<15 if ly<0 else 0)
  C.memmove(pad.data,struct.pack('<QiiiiII',buttons,lx,ly,0,0,2,0),32);until=time.monotonic()+seconds
  origin=struct.unpack('<3f',probe.read(model+0x5d0,12));released=False
  while time.monotonic()<until:
   block=probe.q(actor+0x700)or probe.q(addr)
   row={'t':time.monotonic(),'label':label,'block':block,'actor_state':struct.unpack('<I',probe.read(actor+0x18c,4))[0]}
   row.update(actor_flags=struct.unpack('<I',probe.read(actor+0x190,4))[0],action=struct.unpack('<I',probe.read(actor+0x178,4))[0],age=struct.unpack('<I',probe.read(actor+0x17c,4))[0],turn=struct.unpack('<II',probe.read(actor+0x87c,8)),axyz=struct.unpack('<3f',probe.read(model+0x5d0,12)))
   if block:seen.add(block)
   bb=[]
   for block in seen:
    try:
     bm=probe.q(block+0x20);bb.append(dict(block=block,flags=struct.unpack('<I',probe.read(block+0xec,4))[0],grid=struct.unpack('<3i',probe.read(block+0x108,12)),delta=struct.unpack('<3i',probe.read(block+0x138,12)),counter=struct.unpack('<I',probe.read(block+0x1d0,4))[0],xyz=struct.unpack('<3f',probe.read(bm+0x5d0,12))))
    except OSError:pass
   row['blocks']=bb;row['interaction']=probe.q(actor+0x700);row['clip']=cliptime()
   gridbase=probe.q(probe.q(probe.q(0x7000ccac90))+0x78260);row['cells']=[probe.read(gridbase+0x38+15*0x2800+11*0x280+x*0x28,40).hex()for x in (4,5)];row['actor_grid']=probe.read(actor+0xe8,0x60).hex()
   try:
    ctrl=probe.q(probe.q(model+0x468)+0x70);ci=struct.unpack('<I',probe.read(ctrl+0x20,4))[0];row['clip_length']=struct.unpack('<f',probe.read(probe.q(actor+0xd8)+ci*4,4))[0]
   except OSError:row['clip_length']=None
   if label.startswith(('left','up','right')) and not released and (row['actor_state']&0x7fffffff) in (0x2001,0xc1,0x11,0x4081,0x8081):
    C.memset(pad.data,0,40);released=True
   rows.append(row);time.sleep(.005)
  C.memset(pad.data,0,40)
  print(label,rows[-1]['axyz'],flush=True)
 C.memset(pad.data,0,40)
 print('calls',probe.q(symbol('native_block_calls')));print('phase_updates',probe.q(symbol('native_block_phase_updates')),'fall_updates',probe.q(symbol('native_block_fall_updates')),flush=True)
 s.cap('after');(E/f'interaction-{fps}.json').write_text(json.dumps(rows));print('rows',len(rows),'blocks',len(seen),'states',collections.Counter(hex(r['actor_state'])for r in rows),'nonfinite',sum(not all(math.isfinite(v)for v in b['xyz'])for r in rows for b in r['blocks']));print(s.folder)

finally:
 if pad:pad.close()
 if probe:probe.close()
 s.close()


# This assertion set checks actual native actions and the paired occupancy cells,
# including a movement request submitted before the block has finished sliding.
target=next(b['block']for r in rows if r['label']in('pullleft','settlepull')for b in r['blocks']if tuple(b['grid'])==(4,15,11)and b['flags']&2 and r['interaction']==b['block'])
def paired(row):return next(b for b in row['blocks']if b['block']==target)
moving=[]
for row in rows:
 if row['label']not in('pullleft','settlepull','pushright','request_next_move','settlepush'):continue
 try:block=paired(row)
 except StopIteration:continue
 assert abs(block['xyz'][1]-2250)<.001 and abs(block['xyz'][2]-1650)<.001
 assert not block['flags']&0xa0
 if block['flags']&2:
  assert row['actor_state']&0x7fffffff in(5,0xb),(fps,row['label'],row['actor_state'])
  moving.append(row)
 if row['label']=='request_next_move':
  assert abs(row['axyz'][1]-2175)<.001 and row['actor_state']&0x7fffffff not in(0x11,0x801,0x1001)
  cells=[struct.unpack('<10I',bytes.fromhex(h))for h in row['cells']]
  owners=[cell[6]+(cell[7]<<32)for cell in cells]
  if row['actor_state']&0x7fffffff in(0,0x2001):assert owners[0]==target and owners[1]!=target
end=rows[-1]
assert tuple(end['axyz'])==(750.,2175.,1650.)
assert tuple(paired(end)['xyz'])==(600.,2250.,1650.) and tuple(paired(end)['grid'])==(4,15,11)
assert any((r['actor_state']&0x7fffffff)==5 for r in rows)
assert any((r['actor_state']&0x7fffffff)==0xb for r in rows)
report=dict(passed=True,fps=fps,manual=True,autoplay=False,samples=len(rows),busy_slide_samples=len(moving),
 slide_positions=len({tuple(paired(r)['xyz'])for r in moving}),final_player=end['axyz'],final_block=paired(end)['xyz'],qa=str(s.folder))
(E/f'interaction-{fps}-validation.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report),flush=True)
