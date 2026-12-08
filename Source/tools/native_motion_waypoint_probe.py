"""Exercise the real puzzle-camera waypoint request in a private stage."""
from pathlib import Path
from types import SimpleNamespace
import argparse,ctypes as C,json,struct,time
import test_localized_ui as ui
import ultrawide_game_check as q
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]

def run(a,fps):
 out=ROOT/'Build/native-motion';tag=f'waypoint-camera-{fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak);s=ui.Session('en',level=a.level,settings_from=ini);p=None
 try:
  s.send('wait_ready',target=a.level);s.send('wait',seconds=2);p=NativeProbe(s)
  observed_follow=p.value('native_camera_owner');layout=p.value('native_camera_layout','<I')
  # f_700012e8d0 resolves this manager before calling the request setter.
  owner=p.q(p.q(0x7000ccaca0));assert owner,'No initialized camera manager'
  vt=p.q(owner);assert 0x7000000000<=vt<0x7001000000
  flags=struct.unpack('<I',p.read(owner+0x10,4))[0];assert not flags&0x800,'A natural waypoint request is already running'
  s.cap('before')
  def write(address,value):
   raw=struct.pack('<I',value);data=C.create_string_buffer(raw);n=C.c_size_t();assert q.k.WriteProcessMemory(p.writer,address,data,4,C.byref(n))and n.value==4
  # These are exactly the two fields written by the existing camera request
  # API f_7000133770. The normal camera callback constructs and follows the path.
  p.input(rx=32767);s.send('wait',seconds=1);p.input()
  before=struct.unpack('<2f',p.read(owner+0x1b0,8))
  write(owner+0x270,0);write(owner+0x10,flags|0x800)
  rows=[];start=time.monotonic();finished=None
  while time.monotonic()-start<a.seconds:
   assert p.q(owner)==vt,'Camera owner changed during the test'
   flags=struct.unpack('<I',p.read(owner+0x10,4))[0];index,count,distance,phase,state=struct.unpack('<IIffI',p.read(owner+0x260,20))
   rows.append(dict(t=time.monotonic()-start,flags=flags,index=index,count=count,distance=distance,phase=phase,state=state,position=struct.unpack('<2f',p.read(owner+0x1b0,8))))
   if not flags&0x800:finished=time.monotonic()-start;break
   time.sleep(.002)
  s.cap('after')
  result=dict(level=a.level,initial_offset=before,observed_follow_owner=hex(observed_follow),fps=fps,qa=str(s.folder),owner=hex(owner),vtable=hex(vt),layout=layout,completed=finished is not None,duration=finished,
   distinct_positions=len({tuple(r['position'])for r in rows}),samples=rows,coverage='Controlled real camera request; naturally scripted requests remain separate.')
  if finished is not None:
   assert any(r['state']==1 for r in rows),'Request never entered traversal'
   assert len({tuple(r['position'])for r in rows})>2,'No real camera path observed'
  a.output.with_name(a.output.stem+f'-{fps}.json').write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k!='samples'}),flush=True)
  assert finished is not None,'The requested camera path did not complete'
  return result
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--level',type=int,default=22001);p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe');p.add_argument('--fps',default='30,240');p.add_argument('--seconds',type=float,default=15);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=[]
 for fps in map(int,a.fps.split(',')):rows.append(run(a,fps))
 if len(rows)==2:
  ref,native=rows;assert abs(ref['duration']-native['duration'])<1/30+.02,(ref['duration'],native['duration']);assert native['distinct_positions']>ref['distinct_positions']*2
 a.output.write_text(json.dumps(dict(passed=True,results=rows),indent=2))
