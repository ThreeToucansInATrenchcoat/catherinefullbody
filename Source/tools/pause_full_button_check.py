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
def point(x,y,click=False,delay=.35):
 global serial,click_serial
 serial+=1;click_serial+=int(click);C.memmove(pad.data+80,struct.pack('<iiIII',round(x),round(y),serial,click_serial,1),20);time.sleep(delay)
def choice():return struct.unpack('<I',probe.read(owner+0x344,4))[0]
def root():return struct.unpack('<I',probe.read(probe.q(probe.q(0x7000d02610)+16)+4,4))[0]
try:
 width=bw*scale;height=bh*scale
 for target in [0,1]:
  for fx,fy in [(-.40,-.20),(0,-.20),(.40,-.20),(-.40,0),(0,0),(.40,0),(-.40,.20),(0,.20),(.40,.20)]:
   point(cx-5 if target==1 else cx,yes_y if target==1 else ny);reset=choice()
   x=cx-(5 if target==0 else 0)+fx*width;y=(yes_y if target==0 else ny)+fy*height
   point(x,y);selected=choice();rows.append(dict(target=target,fx=fx,fy=fy,x=round(x),y=round(y),reset=reset,selected=selected,passed=reset==1-target and selected==target))
 # Click the visible No button near both horizontal edges, then reopen the native question.
 click_rows=[]
 for fx in [-.40,.40]:
  point(cx+fx*width,ny,click=True,delay=.8);sub=probe.read(owner+0x340,1)[0];click_rows.append(dict(target='No',fx=fx,submenu_after=sub,passed=sub==0));assert sub==0
  pad.key(32);time.sleep(.8);assert probe.read(owner+0x340,1)[0]==1
 result=dict(passed=all(r['passed']for r in rows+click_rows),exe_sha256=q.sha(a.folder/'Catherine.exe'),image=a.image,native_button_box=[int(x)for x in [stats[index][0],stats[index][1],bw,bh]],authored_button_center=[cx,ny],hover_samples=rows,click_samples=click_rows)
 (a.folder/(a.label+'.json')).write_text(json.dumps(result,indent=2));print(json.dumps(result))
finally:pad.close();probe.close()
