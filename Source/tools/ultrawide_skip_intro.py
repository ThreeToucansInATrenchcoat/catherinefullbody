"""Advance the native Pause/Skip path in one owned menu QA session."""
from pathlib import Path
import ctypes as C,json,re,struct,time,argparse
import ultrawide_game_check as q
ap=argparse.ArgumentParser();ap.add_argument('--pid',type=int,required=True);ap.add_argument('folder',type=Path);a=ap.parse_args()
p=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid);text=(a.folder/'Catherine.map').read_text(errors='replace');preferred=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',text)[1],16);mods=(C.c_void_p*64)();needed=q.W.DWORD();q.k.K32EnumProcessModules(p.handle,mods,C.sizeof(mods),C.byref(needed));line=next(l for l in text.splitlines()if ' catherine_ui_canvas_owners.' in l);address=mods[0]+int(line.split()[2],16)-preferred
rows=[];end=time.monotonic()+65
try:
 while time.monotonic()<end:
  ui=struct.unpack('<I',p.read(address,4))[0]
  if ui&1:print('Selector ready',flush=True);break
  if ui&8:
   pad.key(27);time.sleep(.8);pad.key(17);time.sleep(3);rows.append(ui);print('Skipped intro section',len(rows),flush=True)
  else:time.sleep(.25)
finally:pad.close();p.close()
(a.folder/'skip-intro-audit.json').write_text(json.dumps(dict(sections=len(rows)),indent=2))
