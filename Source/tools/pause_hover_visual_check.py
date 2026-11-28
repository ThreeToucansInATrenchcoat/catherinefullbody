"""Compare native confirmation hover with the actual rendered button location."""
from pathlib import Path
import argparse,ctypes as C,struct,re,json,time
import numpy as np,cv2
from PIL import Image
import ultrawide_game_check as q
ap=argparse.ArgumentParser();ap.add_argument('folder',type=Path);ap.add_argument('--pid',type=int,required=True);ap.add_argument('--image',required=True);ap.add_argument('--label',default='visual-hover');a=ap.parse_args()
deadline=time.monotonic()+20
while not (a.folder/a.image).is_file() and time.monotonic()<deadline:time.sleep(.1)
q.hidden_window(a.pid);probe=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid);t=(a.folder/'Catherine.map').read_text();mods=(C.c_void_p*64)();n=q.W.DWORD();q.k.K32EnumProcessModules(probe.handle,mods,C.sizeof(mods),C.byref(n));pref=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',t)[1],16);l=next(l for l in t.splitlines()if ' catherine_puzzle_pause_owner ' in l);owner=probe.q(mods[0]+int(l.split()[2],16)-pref);assert owner and probe.read(owner+0x340,1)[0]==1
while True:
 try:
  rgb=np.asarray(Image.open(a.folder/a.image).convert('RGB'));break
 except (OSError,ValueError):
  if time.monotonic()>deadline:raise
  time.sleep(.1)
h,w=rgb.shape[:2];r,g,b=rgb[:,:,0].astype(int),rgb[:,:,1].astype(int),rgb[:,:,2].astype(int);mask=((r>140)&(r>g*1.8)&(b>g*1.2)&(b>80));mask[:int(h*.45)]=False;mask[int(h*.7):]=False;mask[:,:int(w*.30)]=False;mask[:,int(w*.70):]=False
num,labs,stats,centers=cv2.connectedComponentsWithStats(mask.astype('uint8'));index=1+np.argmax(stats[1:,4]);x,y,bw,bh,area=stats[index];assert area>40
canvas=h*16/9;margin=(w-canvas)/2;scale=1080/h;cx=(x+bw/2-margin)*scale;ny=(y+bh/2)*scale;yes_y=ny-51
serial,click_serial=struct.unpack('<II',C.string_at(pad.data+88,8));rows=[]
def point(x,y):
 global serial
 serial+=1;C.memmove(pad.data+80,struct.pack('<iiIII',round(x),round(y),serial,click_serial,1),20);time.sleep(.55)
def choice():return struct.unpack('<I',probe.read(owner+0x344,4))[0]
try:
 for dx in [-180,-10,0,10,180]:
  point(cx,ny);reset=choice();point(cx-5+dx,yes_y);rows.append(dict(dx=dx,x=round(cx-5+dx),y=round(yes_y),reset=reset,selected=choice(),expected=0 if abs(dx)<=10 else 1))
 result=dict(passed=all(r['reset']==1 and r['selected']==r['expected']for r in rows),exe_sha256=q.sha(a.folder/'Catherine.exe'),image=a.image,native_button_box=[int(x),int(y),int(bw),int(bh)],authored_button_center=[cx,ny],samples=rows)
 (a.folder/(a.label+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps(result))
finally:pad.close();probe.close()
