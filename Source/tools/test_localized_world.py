"""Check native localized gameplay, dialogue and tutorial layouts in private sessions."""
from pathlib import Path
from types import SimpleNamespace
import argparse,concurrent.futures,hashlib,json,re,time
import test_localized_ui as ui

def landing(language):
 rows=[];fixtures=[];digest=None
 for aspect,width in [('21',1680),('32',2560)]:
  s=ui.Session(language,level=5001,tag_suffix='-'+aspect)
  try:
   s.send('wait_ready',target=5001);s.send('wait',seconds=5);s.send('resize',width=width,height=720);s.cap('landing'+aspect)
   for k,h in [(65,.7),(65,.55),(68,.08),(32,.08)]:s.send('key',key=k,hold=h,delay=.3)
   s.send('wait',seconds=.7);s.cap('rin-dialogue'+aspect)
   assert s.state.get('ui_canvas_owners',0)&8,('Rin conversation did not start',s.state)
   s.key(32);s.cap('rin-dialogue-advance'+aspect)
   if s.state.get('ui_canvas_owners',0)&8:s.key(32);s.cap('rin-dialogue-long'+aspect)
   rows+=s.rows;fixtures.append(str(s.folder));digest=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest()
  finally:s.close()
 report=dict(passed=True,language=language,kind='landing',level=5001,ratios=['21:9','32:9'],exe_sha256=digest,captures=rows,fixtures=fixtures)
 (ui.B/'diff-language-support'/(ui.a.prefix+'-'+language+'-result.json')).write_text(json.dumps(report,indent=2));return report

def run(case):
 language,kind=case
 if kind=='landing':return landing(language)
 level={'puzzle':10503,'landing':5001,'tutorial':10101}[kind]
 # Prefix is fixed before workers start; each kind gets its own language suffix.
 s=ui.Session(language,level=level,renderer_env=["CATHERINE_TUTORIAL_TRACE=1"]if kind=="tutorial"else[])
 try:
  s.send('wait_ready',target=level)
  if kind=='tutorial':
   s.send('wait',seconds=3);s.send('key',key=69,hold=.15,delay=.7)
   end=time.monotonic()+75;next_press=time.monotonic()+8
   while time.monotonic()<end:
    text=(s.folder/'game.log').read_text(errors='replace')
    if re.search(r'Tutorial builder trace: d841 da61 (274[678abc]|274f|275[01])',text):break
    if time.monotonic()>next_press:s.key(32);next_press=time.monotonic()+2
    s.send('wait',seconds=.5)
   else:raise AssertionError('Native tutorial not active')
   s.send('wait',seconds=3)
  for aspect,width in [('21',1680),('32',2560)]:
   s.send('resize',width=width,height=720)
   c=s.cap(kind+aspect);assert c['size']==[width,720],c
   if kind=='puzzle':
    s.send('pause',label='pause'+aspect)
    assert s.state.get('pause'),s.state
    for unused in range(4):s.key(83)
    s.key(32);s.cap('question'+aspect)
    assert s.state['pause']['state'][0]==1 and s.state['pause']['state'][4]==1,s.state
    s.key(32);s.key(27)
  report=dict(passed=True,language=language,kind=kind,level=level,ratios=['21:9','32:9'],exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),captures=s.rows)
  (s.folder/'localized-world-result.json').write_text(json.dumps(report,indent=2));return report
 finally:s.close()

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--kind',choices=['puzzle','landing','tutorial'],required=True);p.add_argument('--languages',default='en,fr,de,it,es');p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--jobs',type=int,default=2);a=p.parse_args()
 ui.a=SimpleNamespace(prefix=a.prefix,exe=a.exe)
 with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs)as pool:results=list(pool.map(run,[(l,a.kind)for l in a.languages.split(',')]))
 (ui.B/'diff-language-support'/(a.prefix+'-result.json')).write_text(json.dumps(dict(passed=True,samples=results),indent=2));print('LOCALIZED WORLD CHECKS PASSED',a.kind,flush=True)
