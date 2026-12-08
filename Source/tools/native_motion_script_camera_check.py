"""Exercise real authored camera tables in an isolated bar QA session."""
from pathlib import Path
from types import SimpleNamespace
import argparse,ctypes as C,json,struct,time
import test_localized_ui as ui
import ultrawide_game_check as q
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-script-camera-{a.mode}-{a.fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={a.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=5100,settings_from=ini,renderer_env=['CATHERINE_NATIVE_FIELD=1','CATHERINE_NATIVE_SCRIPT_CAMERAS=1','CATHERINE_QA_NATIVE_CAMERA=1']);p=None;rows=[]
 try:
  s.send('wait_ready',target=5100);s.send('wait',seconds=3);p=NativeProbe(s)
  owner=p.value('qa_native_script_camera_owner');assert owner
  count=struct.unpack('<I',p.read(0x70007b4814+a.mode*4,4))[0];table=p.q(0x70009f84e8+a.mode*8)
  assert table and 1<count<1048576,(table,count)
  def write(address,data):
   buf=C.create_string_buffer(data);n=C.c_size_t();assert q.k.WriteProcessMemory(p.writer,address,buf,len(data),C.byref(n))and n.value==len(data)
  # These are existing script fields in this private process; no user save or
  # game process is touched. Drive real authored rows instead of synthetic poses.
  write(owner+0x44,struct.pack('<3I',0,a.mode,0))
  keys=[struct.unpack('<11f',p.read(table+i*44,44))for i in range(count)]
  begin=time.monotonic();pause_sent=resume_sent=False;release_at=None
  while time.monotonic()-begin<a.seconds:
   now=time.monotonic()-begin
   if release_at is not None and now>=release_at:p.input();release_at=None
   if a.pause_at is not None and not pause_sent and now>=a.pause_at:
    p.input(buttons=1024);release_at=now+.1;pause_sent=True
   if a.pause_at is not None and not resume_sent and now>=a.pause_at+a.pause_seconds:
    p.input(buttons=1024);release_at=now+.1;resume_sent=True
   ramp,mode,frame=struct.unpack('<3I',p.read(owner+0x44,12))
   rows.append(dict(t=time.monotonic()-begin,mode=mode,frame=frame,
    eye=struct.unpack('<3f',p.read(owner+0x10,12)),target=struct.unpack('<3f',p.read(owner+0x30,12)),
    native_updates=p.value('native_script_camera_updates'),native_phase=p.value('native_script_camera_phase','<f'),native_mode=p.value('native_script_camera_mode','<I'),native_owner=hex(p.value('native_script_camera_owner'))))
   time.sleep(.003)
  s.cap('after');active=[r for r in rows if r['mode']==a.mode]
  assert len(active)>len(rows)*.9,('script replaced by normal bar logic',len(active),len(rows))
  result=dict(pause_at=a.pause_at,pause_seconds=a.pause_seconds,pause_sent=pause_sent,resume_sent=resume_sent,table_counts=[struct.unpack('<I',p.read(0x70007b4814+i*4,4))[0]for i in range(27)],authored_keys=keys,owner=hex(owner),fps=a.fps,mode=a.mode,count=count,qa=str(s.folder),samples=rows,
   native_updates=p.value('native_script_camera_updates'),frames=len({r['frame']for r in active}),
   eye_positions=len({tuple(r['eye'])for r in active}),target_positions=len({tuple(r['target'])for r in active}),
   status='real authored-table exercise; natural story interruption acceptance pending')
  (out/(tag+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k not in ('samples','authored_keys')}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe');p.add_argument('--fps',type=int,default=240);p.add_argument('--mode',type=int,default=25);p.add_argument('--seconds',type=float,default=4);p.add_argument('--pause-at',type=float);p.add_argument('--pause-seconds',type=float,default=2);run(p.parse_args())
