"""Verify CPU skinning and clean rendering in varied private game stages."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,re,struct
from PIL import Image,ImageStat
import test_localized_ui as ui
import ultrawide_game_check as q
p=argparse.ArgumentParser();p.add_argument('--exe',default='Catherine.exe');p.add_argument('--prefix',required=True);p.add_argument('--levels',default='5100,10201,10501,10906');a=p.parse_args()
rows=[]
for level in map(int,a.levels.split(',')):
 ui.a=SimpleNamespace(prefix=a.prefix+'-'+str(level),exe=a.exe)
 s=ui.Session('en',level=level);probe=None
 try:
  s.send('wait_ready',target=level,seconds=60);s.send('wait',seconds=1);s.cap('cpu-skin-'+str(level))
  assert s.state['loader']['phase']==6 and s.state['loader']['error']==0,s.state
  if level==5100:assert s.state['root']==22,s.state
  else:assert s.state.get('puzzle_task',{}).get('phase')==32,s.state
  probe=q.Probe(s.state['pid'],s.folder/'Catherine.map');lines=(s.folder/'Catherine.map').read_text().splitlines()
  def mapped(fragment):
   found=[line for line in lines if fragment in line];assert len(found)==1,(fragment,found)
   return int(re.match(r'\s*\S+\s+\S+\s+(\w+)',found[0])[1],16)
  bias=probe.loader-mapped('CatherineDevLoadStatus')
  calls=struct.unpack('<Q',probe.read(mapped('?g_skin_done@')+bias,8))[0];assert calls>0,(level,calls)
  assert not(s.folder/'catherine-error.log').exists(),s.folder
  picture=Image.open(s.rows[-1]['image']).convert('RGB');variation=sum(ImageStat.Stat(picture).stddev);assert variation>20,(level,variation)
  rows.append(dict(level=level,cpu_skin_calls=calls,image=s.rows[-1]['image'],image_variation=variation,passed=True))
 finally:
  if probe:probe.close()
  s.close()
out=ui.B/'cpu-skin-checks';out.mkdir(exist_ok=True)
(out/('stages-'+a.prefix+'.json')).write_text(json.dumps(dict(passed=True,checks=rows),indent=2))
print('PASS CPU skinning and clean rendering in',len(rows),'private stages')
