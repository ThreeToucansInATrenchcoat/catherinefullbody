"""Click the actually rendered confirmation button across its visible area."""
from pathlib import Path
import argparse,ctypes as C,struct,re,json,time
import numpy as np,cv2
from PIL import Image
import ultrawide_game_check as q
ap=argparse.ArgumentParser();ap.add_argument('folder',type=Path);ap.add_argument('--pid',type=int,required=True);ap.add_argument('--label',default='button-clicks');ap.add_argument('--yes',action='store_true');a=ap.parse_args()
q.hidden_window(a.pid);probe=q.Probe(a.pid,a.folder/'Catherine.map');pad=q.Pad(a.pid);t=(a.folder/'Catherine.map').read_text();mods=(C.c_void_p*64)();n=q.W.DWORD();q.k.K32EnumProcessModules(probe.handle,mods,C.sizeof(mods),C.byref(n));pref=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',t)[1],16);l=next(l for l in t.splitlines()if ' catherine_puzzle_pause_owner ' in l);owner=probe.q(mods[0]+int(l.split()[2],16)-pref);assert owner and probe.read(owner+0x340,1)[0]==1
serial,click=struct.unpack('<II',C.string_at(pad.data+88,8));rows=[]
def root():return struct.unpack('<I',probe.read(probe.q(probe.q(0x7000d02610)+16)+4,4))[0]
def capture(label):
 files=a.folder/'frames';prior={p:p.stat().st_mtime_ns for p in files.glob('*.ppm')};(a.folder/'dump_frames').write_text('1 1\n');end=time.monotonic()+12
 while time.monotonic()<end:
  for f in files.glob('*.ppm'):
   if prior.get(f)==f.stat().st_mtime_ns:continue
   try:im=Image.open(f).convert('RGB');im.load()
   except OSError:continue
   name=a.folder/(label+'.png');im.save(name);f.replace(a.folder/(label+'.ppm'));return np.asarray(im),str(name)
  time.sleep(.02)
 raise TimeoutError('capture')
try:
 trials=[(-.4,-.2),(0,-.2),(.4,-.2),(-.4,0),(0,0),(.4,0),(-.4,.2),(0,.2),(.4,.2)] if not a.yes else [(.4,-.2)]
 for i,(fx,fy) in enumerate(trials):
  if a.yes:pad.key(87);time.sleep(.7)
  assert struct.unpack('<I',probe.read(owner+0x344,4))[0]==(0 if a.yes else 1)
  rgb,img=capture(a.label+'-'+str(i));h,w=rgb.shape[:2];r,g,b=rgb[:,:,0].astype(int),rgb[:,:,1].astype(int),rgb[:,:,2].astype(int);mask=(r>140)&(r>g*1.8)&(b>g*1.2)&(b>80);mask[:int(h*.40)]=False;mask[int(h*.72):]=False;mask[:,:int(w*.30)]=False;mask[:,int(w*.70):]=False
  num,labs,stats,centers=cv2.connectedComponentsWithStats(mask.astype('uint8'));idx=1+np.argmax(stats[1:,4]);x,y,bw,bh,area=stats[idx];assert area>40
  px=round(x+bw*(.5+fx));py=round(y+bh*(.5+fy));color=rgb[py,px].tolist();margin=(w-h*16/9)/2;cx=round((px-margin)*1080/h);cy=round(py*1080/h)
  serial+=1;click+=1;C.memmove(pad.data+80,struct.pack('<iiIII',cx,cy,serial,click,1),20);time.sleep(.8)
  sub=probe.read(owner+0x340,1)[0];state=root()
  if a.yes:
   end=time.monotonic()+12
   while state!=2 and time.monotonic()<end:time.sleep(.1);state=root()
  passed=state==2 if a.yes else sub==0
  rows.append(dict(fx=fx,fy=fy,point=[cx,cy],pixel_rgb=color,submenu=sub,root=state,passed=passed,image=img));print(json.dumps(rows[-1]),flush=True)
  if not passed:break
  if not a.yes:
   pad.key(32);time.sleep(.8);assert probe.read(owner+0x340,1)[0]==1
 result=dict(passed=len(rows)==len(trials) and all(r['passed']for r in rows),exe_sha256=q.sha(a.folder/'Catherine.exe'),button='Yes'if a.yes else'No',samples=rows)
 (a.folder/(a.label+'.json')).write_text(json.dumps(result,indent=2))
finally:pad.close();probe.close()
