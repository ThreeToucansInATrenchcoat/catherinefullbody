"""Read coherent common model publications in isolated authored story scenes."""
from pathlib import Path
from types import SimpleNamespace
import argparse,collections,gzip,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]
ROW=struct.Struct('<5Q4I7fI2fQ');CAPACITY=8192
assert ROW.size==104

def read_records(p,after):
 for _ in range(4):
  sequence=p.value('qa_native_model_sequence')
  if sequence&1:continue
  end=p.value('qa_native_model_count');assert end>=after
  start=max(after,end-CAPACITY);at=start;raw=[]
  while at<end:
   count=min(end-at,CAPACITY-at%CAPACITY)
   raw.append(p.read(p.symbol('qa_native_model_records')+(at%CAPACITY)*ROW.size,count*ROW.size));at+=count
  if p.value('qa_native_model_sequence')!=sequence:continue
  rows=[]
  for index,v in enumerate(ROW.iter_unpack(b''.join(raw)),start+1):
   assert v[0]==index,('Incoherent common-model record',v[0],index)
   rows.append(dict(sequence=v[0],model=hex(v[1]),vtable=hex(v[2]),caller=hex(v[3]),frame=v[4],
    ids=v[5:9],position=v[9:12],rotation=v[12:16],clip=None if v[16]==0xffffffff else dict(id=v[16],elapsed=v[17]),
    delta=v[18],render_clock=v[19]))
  return dict(after=end,missed=start-after,records=rows)
 return None

def run(a,level,fps):
 out=ROOT/'Build/native-motion';tag=f'beta-models-{level}-{fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=level,settings_from=ini,renderer_env=['CATHERINE_QA_NATIVE_MODELS=1']+(['CATHERINE_NATIVE_STORY=0']if a.legacy_story else []));p=None;rows=[];timeline=[];missed=0
 try:
  s.send('wait_ready',target=level);p=NativeProbe(s);after=p.value('qa_native_model_count');start=time.monotonic();next_timeline=0
  while time.monotonic()-start<a.seconds:
   batch=read_records(p,after)
   if batch is not None:after=batch['after'];missed+=batch['missed'];rows.extend(batch['records'])
   now=time.monotonic()-start
   if now>=next_timeline:
    next_timeline=now+.1
    try:
     task=p.q(0x7000d000b8);timeline.append(dict(t=now,task=hex(task),state=struct.unpack('<5I',p.read(task+0xc,20))if task else None))
    except OSError:timeline.append(dict(t=now,task=None))
   time.sleep(.004)
  s.cap('after');groups=collections.defaultdict(list)
  for row in rows:groups[row['model'],tuple(row['ids'])].append(row)
  summary=[dict(model=model,ids=ids,publications=len(rs),frames=len({r['frame']for r in rs}),
    positions=len({tuple(r['position'])for r in rs}),rotations=len({tuple(r['rotation'])for r in rs}),
    clips=sorted({r['clip']['id']for r in rs if r['clip']}),clip_times=len({(r['clip']['id'],r['clip']['elapsed'])for r in rs if r['clip']}))for(model,ids),rs in groups.items()]
  if a.require_native_scene:
   assert rows and p.value('native_story_active','<I')==1,'The authored scene scope was not admitted'
   assert all(not(r['render_clock']&0x80000000)for r in rows),'Legacy pose/camera history remained eligible in the scene'
  if a.legacy_story and fps>30:
   assert not p.value('native_story_active','<I'),'Explicit legacy story override was ignored'
   assert rows and sum(bool(r['render_clock']&0x80000000)for r in rows)>len(rows)*.8,'Legacy comparison clock did not resume'
  result=dict(level=level,fps=fps,qa=str(s.folder),coherent_missed=missed,native_story_active=p.value('native_story_active','<I'),legacy_eligible_records=sum(bool(r['render_clock']&0x80000000)for r in rows),models=summary,samples=rows,timeline=timeline,
   status='Producer discovery only; each authored phase still needs timing/cadence comparison.')
  artifact=out/(tag+'.json.gz');artifact.write_bytes(gzip.compress(json.dumps(result,separators=(',',':')).encode(),compresslevel=1))
  summary=dict(level=level,fps=fps,qa=str(s.folder),artifact=str(artifact),coherent_missed=missed,models=summary,status=result['status'])
  print(json.dumps(dict(level=level,fps=fps,qa=str(s.folder),coherent_missed=missed,models=len(summary['models']),root_moving=sum(r['positions']>1 for r in summary['models']))),flush=True)
  return summary
 finally:
  if p:p.close()
  s.close()

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe');p.add_argument('--levels',default='100004030');p.add_argument('--fps',default='30,240');p.add_argument('--seconds',type=float,default=20);p.add_argument('--output',type=Path,required=True);p.add_argument('--require-native-scene',action='store_true');p.add_argument('--legacy-story',action='store_true');a=p.parse_args();assert not(a.legacy_story and a.require_native_scene);results=[]
 for level in map(int,a.levels.split(',')):
  for fps in map(int,a.fps.split(',')):
   results.append(run(a,level,fps));a.output.write_text(json.dumps(dict(results=results),indent=2))
