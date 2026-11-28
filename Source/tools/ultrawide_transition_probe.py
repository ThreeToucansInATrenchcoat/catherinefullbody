"""Read-only transition telemetry and a native, every-frame capture burst."""
from pathlib import Path
import argparse,ctypes as C,json,re,struct,time
import ultrawide_game_check as q
p=argparse.ArgumentParser();p.add_argument('folder',type=Path);p.add_argument('--pid',type=int,required=True);p.add_argument('--seconds',type=float,default=25);p.add_argument('--frames',type=int,default=360);a=p.parse_args()
probe=q.Probe(a.pid,a.folder/'Catherine.map');text=(a.folder/'Catherine.map').read_text(errors='replace');pref=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',text)[1],16)
mods=(C.c_void_p*64)();needed=q.W.DWORD();assert q.k.K32EnumProcessModules(probe.handle,mods,C.sizeof(mods),C.byref(needed))
line=next(l for l in text.splitlines() if ' catherine_ui_canvas_owners.' in l);owners=mods[0]+int(line.split()[2],16)-pref
rows=[];armed=False;end=time.monotonic()+a.seconds
try:
 while time.monotonic()<end:
  try:
   task=probe.q(probe.q(0x7000ccb640));phase=struct.unpack('<I',probe.read(task+8,4))[0];ui=struct.unpack('<I',probe.read(owners,4))[0]
   row=dict(time=time.time(),phase=phase,ui=ui)
   if not rows or (phase,ui)!=(rows[-1]['phase'],rows[-1]['ui']):rows.append(row)
   if phase==9 and not armed:(a.folder/'dump_frames').write_text(f'{a.frames} 1\n');armed=True
  except OSError:pass
  time.sleep(.005)
finally:q.k.CloseHandle(probe.handle)
(a.folder/'transition-phases.json').write_text(json.dumps(dict(armed=armed,changes=rows),indent=2));print(json.dumps(dict(armed=armed,phases=[r for i,r in enumerate(rows)if i==0 or r['phase']!=rows[i-1]['phase']])))
