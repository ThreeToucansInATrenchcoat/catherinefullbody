"""Advance a confirmed private booth vote up to, and never past, the stage-map phase."""
from pathlib import Path
import argparse,json,struct,time
import ultrawide_game_check as q
p=argparse.ArgumentParser();p.add_argument('folder',type=Path);p.add_argument('--pid',type=int,required=True);a=p.parse_args()
probe=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid);n=0;phase=None;end=time.monotonic()+90
try:
 while time.monotonic()<end:
  try:
   task=probe.q(probe.q(0x7000ccb640));phase=struct.unpack('<I',probe.read(task+8,4))[0]
   if phase==8:break
  except OSError:pass
  pad.key(32);n+=1;time.sleep(.9)
finally:pad.close();q.k.CloseHandle(probe.handle)
result=dict(phase=phase,presses=n);print(json.dumps(result));assert phase==8
