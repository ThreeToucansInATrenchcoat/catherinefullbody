"""Exercise native title-key hover, Config entry and Config header buttons in an owned fixture."""
from pathlib import Path
import argparse,ctypes as C,struct,re,json,time
import ultrawide_game_check as q
ap=argparse.ArgumentParser();ap.add_argument('folder',type=Path);ap.add_argument('--pid',type=int,required=True);a=ap.parse_args()
q.hidden_window(a.pid);probe=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid);t=(a.folder/'Catherine.map').read_text();mods=(C.c_void_p*64)();n=q.W.DWORD();q.k.K32EnumProcessModules(probe.handle,mods,C.sizeof(mods),C.byref(n));pref=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',t)[1],16)
def sym(s):
 l=next(l for l in t.splitlines()if s in l);return mods[0]+int(l.split()[2],16)-pref
serial=struct.unpack('<I',C.string_at(pad.data+88,4))[0];clicks=struct.unpack('<I',C.string_at(pad.data+92,4))[0];rows=[]
def point(x,y,click=False):
 global serial,clicks
 serial+=1;clicks+=int(click);C.memmove(pad.data+80,struct.pack('<iiIII',round(x),round(y),serial,clicks,1),20);time.sleep(.45)
try:
 deadline=time.monotonic()+25;menu=probe.q(sym(' catherine_piano_mouse.0 '))
 while not menu and time.monotonic()<deadline:time.sleep(.1);menu=probe.q(sym(' catherine_piano_mouse.0 '))
 assert menu
 keys=[[(64,278),(648,151),(709,248),(92,369)],[(92,369),(709,248),(769,350),(115,487)],[(115,487),(769,350),(827,455),(140,615)],[(140,615),(827,455),(895,590),(170,760)],[(170,760),(895,590),(961,737),(205,941)]]
 for row,quad in enumerate(keys):
  cx=sum(x for x,y in quad)/4;cy=sum(y for x,y in quad)/4
  for x,y in [(cx,cy),*((cx+(x-cx)*.8,cy+(y-cy)*.8)for x,y in quad)]:
   point(x,y);selected=struct.unpack('<H',probe.read(menu+0xb0,2))[0];rows.append(dict(menu='title',row=row,point=[round(x),round(y)],selected=selected,passed=selected==row))
 point(300,650,True);time.sleep(1)
 config=sym(' catherine_config_pc ');cm=probe.q(config);end=time.monotonic()+8
 while not cm and time.monotonic()<end:time.sleep(.1);cm=probe.q(config)
 (a.folder/'title-hover-samples.json').write_text(json.dumps(rows,indent=2))
 assert cm,'Mouse click did not open Config'
 old=struct.unpack('<I',probe.read(cm+8,4))[0]
 for x,y in [(748,66),(820,66),(820,140),(748,140)]:
  point(x,y,True);time.sleep(.3);new=struct.unpack('<I',probe.read(cm+8,4))[0];rows.append(dict(menu='config-next-tab',point=[x,y],before=old,after=new,passed=new!=old));old=new
 result=dict(passed=all(r['passed']for r in rows),exe_sha256=q.sha(a.folder/'Catherine.exe'),samples=rows)
 (a.folder/'menu-pointer-smoke.json').write_text(json.dumps(result,indent=2));print(json.dumps(dict(passed=result['passed'],samples=len(rows),failures=[r for r in rows if not r['passed']])))
finally:pad.close();probe.close()
