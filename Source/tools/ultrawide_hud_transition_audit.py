"""Check each visible gameplay HUD group at its final edge position in every frame."""
from pathlib import Path
import argparse,json
import numpy as np
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('folder',type=Path);a=p.parse_args();files=sorted((a.folder/'frames').glob('*.ppm'),key=lambda p:int(p.stem));assert files
ref=np.asarray(Image.open(files[-1]).convert('RGB')).astype(np.int16);h,w=ref.shape[:2];margin=(w-h*16//9)//2
specs=[('autoplay',(45,25,135,115),margin,'yellow'),('minimap',(73,225,117,515),margin,'white'),('currency',(w-230,43,w-170,90),-margin,'coin'),('combo',(w-275,105,w-90,210),-margin,'combo')]
templates=[]
for name,(x0,y0,x1,y1),shift,kind in specs:
 rgb=ref[y0:y1,x0:x1];r,g,b=rgb[:,:,0],rgb[:,:,1],rgb[:,:,2]
 mask=((r>190)&(g>130)&(b<80))if kind=='yellow'else((rgb.min(2)>155)&(rgb.max(2)-rgb.min(2)<40))if kind=='white'else((rgb.min(2)>100)&(rgb.max(2)-rgb.min(2)<45))if kind=='combo'else((r>150)&(g>110)&(b>80)&(r>=g)&(g>=b))
 assert mask.sum()>30,(name,int(mask.sum()))
 templates.append((name,(x0,y0,x1,y1),shift,kind,mask))
rows=[];failures=[]
for f in files:
 rgb=np.asarray(Image.open(f).convert('RGB')).astype(np.int16);sample={'frame':f.name}
 for name,(x0,y0,x1,y1),shift,kind,mask in templates:
  def coverage(dx):
   part=rgb[y0:y1,x0+dx:x1+dx];r,g,b=part[:,:,0],part[:,:,1],part[:,:,2]
   match=((r>160)&(g>110)&(b<100))if kind=='yellow'else((part.min(2)>120)&(part.max(2)-part.min(2)<55))if kind=='white'else((part.min(2)>80)&(part.max(2)-part.min(2)<55))if kind=='combo'else((r>125)&(g>90)&(b>60)&(r>=g)&(g>=b))
   return round(float(match[mask].mean()),4)
  good,bad=coverage(0),coverage(shift);sample[name]={'edge':good,'inward':bad}
  if bad>.50 and good<.50:failures.append(dict(frame=f.name,group=name,edge=good,inward=bad))
 rows.append(sample)
active=[r for r in rows if r['autoplay']['edge']>.5 or r['autoplay']['inward']>.5]
result=dict(passed=bool(active)and not failures,frames=len(files),hud_frames=len(active),first_hud=active[0]if active else None,failures=failures,samples=rows)
(a.folder/'hud-transition-audit.json').write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k!='samples'}))
