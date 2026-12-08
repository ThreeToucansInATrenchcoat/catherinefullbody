"""Manual native timing checks across optional 3D floors, with real controller inputs."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json
import native_motion_compare as qa
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 rows=[];a.output.parent.mkdir(parents=True,exist_ok=True)
 for level in map(int,a.levels.split(',')):
  results=[]
  try:
   case=SimpleNamespace(exe=a.exe,assets_pak=a.assets_pak,level=level,player=a.player,direction=a.direction)
   for fps in (30,240):results.append(qa.run(case,fps))
   qa.validate(results);row=dict(level=level,player=a.player,passed=True,results=results)
  except Exception as error:row=dict(level=level,player=a.player,passed=False,error=repr(error),results=results)
  rows.append(row);a.output.write_text(json.dumps(rows,indent=2))
  print(json.dumps({k:v for k,v in row.items()if k!='results'}),flush=True)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe');p.add_argument('--levels',required=True);p.add_argument('--player',type=int,choices=(1,2),default=1);p.add_argument('--direction',choices=('left','right','up','down'),default='left');p.add_argument('--output',type=Path,required=True);run(p.parse_args())
