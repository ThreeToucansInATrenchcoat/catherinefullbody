"""Probe pause confirmation hover using authored pointer coordinates in one owned hidden fixture."""
from pathlib import Path
import ctypes as C,struct,re,json,time,argparse
import ultrawide_game_check as q
ap=argparse.ArgumentParser();ap.add_argument('folder',type=Path);ap.add_argument('--pid',type=int,required=True);ap.add_argument('--label',default='hover-grid');ap.add_argument('--y',type=int,default=543);ap.add_argument('--no-y',type=int,default=596);a=ap.parse_args()
q.hidden_window(a.pid);p=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid);t=(a.folder/'Catherine.map').read_text();mods=(C.c_void_p*64)();n=q.W.DWORD();q.k.K32EnumProcessModules(p.handle,mods,C.sizeof(mods),C.byref(n));pref=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',t)[1],16);l=next(l for l in t.splitlines()if ' catherine_puzzle_pause_owner ' in l);owner=p.q(mods[0]+int(l.split()[2],16)-pref);assert owner and p.read(owner+0x340,1)[0]==1
serial,click_serial=struct.unpack('<II',C.string_at(pad.data+88,8));rows=[]
def point(x,y):
 global serial
 serial+=1;C.memmove(pad.data+80,struct.pack('<iiIII',x,y,serial,click_serial,1),20);time.sleep(.075)
def choice():return struct.unpack('<I',p.read(owner+0x344,4))[0]
try:
 for y in [a.y-10,a.y,a.y+10]:
  for x in range(760,1061,20):
   point(900,a.no_y);reset=choice();point(x,y);rows.append(dict(x=x,y=y,reset=reset,selected=choice()))
 result=dict(exe_sha256=q.sha(a.folder/'Catherine.exe'),dimensions=p.dimensions(),samples=rows)
 (a.folder/(a.label+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps({str(y):[r['x']for r in rows if r['y']==y and r['reset']==1 and r['selected']==0]for y in [a.y-10,a.y,a.y+10]}))
finally:pad.close();p.close()
