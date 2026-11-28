"""Audit every captured title-transition frame against its native title mask."""
from pathlib import Path
import argparse,json
import numpy as np
from PIL import Image,ImageFilter
p=argparse.ArgumentParser();p.add_argument('folder',type=Path);p.add_argument('--reference',required=True);a=p.parse_args()
ref=np.asarray(Image.open(a.folder/a.reference).convert('RGB')).astype(np.int16);h,w=ref.shape[:2];margin=(w-h*16//9)//2
pink=lambda rgb:(rgb[:,:,0]>18)&(rgb[:,:,1]*3<rgb[:,:,0])&(rgb[:,:,2]*5>rgb[:,:,0]*2)
region=np.zeros((h,w),bool);region[170:420,margin+590:margin+1130]=True
mask=pink(ref)&region
expanded=np.asarray(Image.fromarray(mask.astype(np.uint8)*255).filter(ImageFilter.MaxFilter(11)))>0
wrong=np.zeros_like(mask);wrong[:,margin:]=mask[:,:w-margin];wrong&=~expanded
rows=[]
for f in sorted((a.folder/'frames').glob('*.ppm'),key=lambda x:int(x.stem)):
 rgb=np.asarray(Image.open(f).convert('RGB')).astype(np.int16);detected=pink(rgb)
 central=float(detected[mask].mean());displaced=float(detected[wrong].mean())
 rows.append({'frame':f.name,'title_coverage':round(central,4),'displaced_coverage':round(displaced,4)})
active=[r for r in rows if r['title_coverage']>.30]
failures=[r for r in active if r['displaced_coverage']>.15]
result=dict(passed=bool(active) and not failures,frames=len(rows),title_frames=len(active),max_displaced=max((r['displaced_coverage']for r in active),default=0),failures=failures,samples=rows)
(a.folder/'title-audit.json').write_text(json.dumps(result,indent=2));print(json.dumps({k:v for k,v in result.items()if k!='samples'}))
