"""Manual native timing checks across optional 3D floors, with real controller inputs."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json
import native_motion_compare as qa
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 rows=[];a.output.parent.mkdir(parents=True,exist_ok=True)
 for level in map(int,a.levels.split(',')):
  results=[];attempts=[];direction=a.direction
  try:
   directions=('up','left','right','down')if a.direction=='auto'else(a.direction,)
   for direction in directions:
    case=SimpleNamespace(exe=a.exe,assets_pak=a.assets_pak,level=level,player=a.player,direction=direction)
    try:
     reference=qa.run(case,30)
     break
    except AssertionError as error:
     attempts.append(dict(direction=direction,error=repr(error)))
   else:raise AssertionError(('No usable reference direction',attempts))
   results=[reference,qa.run(case,240)]
   qa.validate(results);row=dict(level=level,player=a.player,direction=direction,reference_attempts=attempts,passed=True,results=results)
  except Exception as error:row=dict(level=level,player=a.player,direction=direction,reference_attempts=attempts,passed=False,error=repr(error),results=results)
  rows.append(row);a.output.write_text(json.dumps(rows,indent=2))
  print(json.dumps({k:v for k,v in row.items()if k!='results'}),flush=True)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe');p.add_argument('--levels',required=True);p.add_argument('--player',type=int,choices=(1,2),default=1);p.add_argument('--direction',choices=('left','right','up','down','auto'),default='left');p.add_argument('--output',type=Path,required=True);run(p.parse_args())
