"""Verify unchanged slot descriptions remain visible after a private save write."""
from pathlib import Path
import argparse,json
import numpy as np
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('folder',type=Path);a=p.parse_args();frames=[np.asarray(Image.open(a.folder/n).convert('RGB')).astype(np.int16)for n in ('save-text-initial.png','save-text-settled.png')];margin=(frames[0].shape[1]-1280)//2
rows=[]
for i,(x0,y0,x1,y1) in enumerate(((730,151,1120,186),(750,280,1120,316),(720,390,1115,430),(810,495,1170,537))):
 counts=[]
 for rgb in frames:
  roi=rgb[y0:y1,x0+margin:x1+margin];counts.append(int(((roi.min(2)>145)&(roi.max(2)-roi.min(2)<70)).sum()))
 rows.append(dict(slot=16+i,before=counts[0],after=counts[1],retained=round(counts[1]/max(1,counts[0]),3)))
result=dict(passed=all(r['retained']>.65 for r in rows),slots=rows);(a.folder/'save-text-audit.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
