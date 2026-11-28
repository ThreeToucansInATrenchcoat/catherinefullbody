"""Capture every presented frame through a native Resume transition in an owned hidden fixture."""
from pathlib import Path
import argparse,json,time
import ultrawide_game_check as q
p=argparse.ArgumentParser();p.add_argument('folder',type=Path);p.add_argument('--pid',type=int,required=True);p.add_argument('--key',type=int,default=32);p.add_argument('--frames',type=int,default=180);a=p.parse_args()
q.hidden_window(a.pid);probe=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid)
frames=a.folder/'frames';assert not list(frames.glob('*.ppm'))
try:
 (a.folder/'dump_frames').write_text(str(a.frames)+' 1\n');end=time.monotonic()+20
 while time.monotonic()<end and not list(frames.glob('*.ppm')):time.sleep(.01)
 assert list(frames.glob('*.ppm')),'Frame capture did not begin'
 pad.key(a.key);end=time.monotonic()+50
 while time.monotonic()<end and len(list(frames.glob('*.ppm')))<a.frames:time.sleep(.05)
 time.sleep(.2);count=len(list(frames.glob('*.ppm')));assert count==a.frames,(count,a.frames)
 result=dict(captured_frames=count,resume_key=a.key,dimensions=probe.dimensions(),exe_sha256=q.sha(a.folder/'Catherine.exe'))
 (a.folder/'resume-capture.json').write_text(json.dumps(result,indent=2));print(json.dumps(result),flush=True)
finally:pad.close();probe.close()
