"""Open earned phone photos through normal controls and record both slide directions."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
from ultrawide_game_check import sha
ROOT=Path(__file__).resolve().parents[2]

def run(a,fps):
 tag=f'phone-photo-{fps}-{time.time_ns()}';out=ROOT/'Build/native-motion';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={fps}\nWindowHeight=720\nFullscreen=false\nVSync=false\nAntiAliasing=0\nInternalUpscaling=0\nP1Device=qa:controller-1\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=str(a.assets_pak))
 s=ui.Session('en',settings_from=ini);p=None;result=dict(passed=False,fps=fps,exe_sha256=sha(a.exe),qa=str(s.folder),curves=[],scope='Natural photo slide phases and pointer handoffs; asynchronous samples, not coherent draw submissions.')
 try:
  s.send('skip_startup');s.send('wait',seconds=2);p=NativeProbe(s)
  def tap(button,wait=.8):p.input(buttons=button);time.sleep(.12);p.input();s.send('wait',seconds=wait)
  def phone_page(page):
   deadline=time.monotonic()+5;actual=None
   while time.monotonic()<deadline:
    owner=p.value('catherine_phone_mouse');actual=p.read(owner+0x10,1)[0]if owner else None
    if actual==page:return owner
    time.sleep(.03)
   s.cap('wrong-page');raise AssertionError(('Wrong phone page',page,actual,hex(owner)))
  # Use the existing earned save outside the toilet. No position, privacy
  # flag, message index or phone page is injected.
  tap(2,2);tap(2,3)
  assert 'save'in s.state,'Expected Load Game menu'
  assert 0<=s.state['save']['row']<20
  for _ in range(s.state['save']['row']):tap(8192,.4)
  tap(2,3);tap(8192,.4);tap(2,5);tap(2,10);s.cap('outside-toilet')
  p.input(ly=32767);time.sleep(.4);p.input();s.send('wait',seconds=1);tap(2,6);s.cap('inside-stall')
  assert s.state.get('field',{}).get('stack')==[19],'Expected the occupied stall'
  tap(4,3);phone_page(5);tap(2,1.2);phone_page(6);tap(2,1.2);phone_page(7)
  # This earned save has seven messages; its third is the party attachment.
  for _ in range(2):tap(16384,.7);phone_page(7)
  tap(4,2);owner=phone_page(8);photo=owner+0x342f28
  assert struct.unpack('<I',p.read(photo,4))[0]==3,'Photo resources did not become ready'
  s.cap('photo-ready')
  def read(now):
   assert phone_page(8)==owner,'Photo owner changed during a live curve'
   state=struct.unpack('<I',p.read(photo,4))[0];position,velocity=struct.unpack('<2f',p.read(photo+0x430,8))
   return dict(t=now,state=state,position=position,velocity=velocity,resources=[hex(p.q(photo+o))for o in(0x418,0x420,0x428)])
  for name,button in [('left',4096),('right',16384)]:
   before=read(0);assert before['state']==3
   rows=[before];start=time.monotonic();p.input(buttons=button);released=False
   while time.monotonic()-start<1.5:
    elapsed=time.monotonic()-start
    if elapsed>.12 and not released:p.input();released=True
    rows.append(read(elapsed));time.sleep(.002)
   p.input();after=read(time.monotonic()-start);rows.append(after)
   moving=[r for r in rows if r['state']in(4,5)];assert moving,(name,'No real slide observed')
   state=moving[0]['state'];assert all(r['state']==state for r in moving)
   assert after['state']==3 and after['position']==0,(name,after)
   original=before['resources'];expected=([original[2],original[0],original[1]]if state==4 else [original[1],original[2],original[0]])
   assert after['resources']==expected,(name,original,after)
   first=next(i for i,r in enumerate(rows)if r['state']==state);last=max(i for i,r in enumerate(rows)if r['state']==state)
   assert last+1<len(rows) and rows[last+1]['state']==3
   interval=[rows[last]['t']-rows[first]['t'],rows[last+1]['t']-rows[first-1]['t']]
   curve=dict(direction=name,state=state,rows=rows,duration_interval=interval,distinct_positions=len({r['position']for r in moving}),before=before,after=after)
   result['curves'].append(curve);s.cap('photo-'+name)
   print(json.dumps({k:v for k,v in curve.items()if k not in ('rows','before','after')}),flush=True)
  result['passed']=True
 except Exception as error:
  result['error']=repr(error);raise
 finally:
  try:
   if p:p.close()
   s.close();validation=json.loads((s.folder/'validation.json').read_text());assert validation['user_data_unchanged']and validation['snapshots_unchanged'];result['validation']=validation
  except Exception as error:result.update(passed=False,cleanup_error=repr(error));raise
  finally:
   artifact=out/(tag+'.json');artifact.write_text(json.dumps(result,indent=2));print(json.dumps(dict(artifact=str(artifact),passed=result['passed'],fps=fps,exe_sha256=result['exe_sha256'])),flush=True)
 return result

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',type=Path,required=True);p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--fps',default='30,240');p.add_argument('--output',type=Path,required=True);a=p.parse_args();a.exe=a.exe.resolve();a.assets_pak=a.assets_pak.resolve();results=[]
 for fps in map(int,a.fps.split(',')):
  assert fps in (30,60,120,240);results.append(run(a,fps));a.output.write_text(json.dumps(dict(cases=results),indent=2))
