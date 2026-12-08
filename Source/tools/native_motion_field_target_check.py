"""Compare the real field NPC component response with controlled private targets."""
from pathlib import Path
from types import SimpleNamespace
import argparse,ctypes as C,json,math,struct,time
import test_localized_ui as ui
import ultrawide_game_check as q
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2];ROW=struct.Struct('<5Q4I7fI')
def run(a,fps):
 out=ROOT/'Build/native-motion';tag=f'beta-field-target-{a.level}-{fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=a.level,settings_from=ini,renderer_env=['CATHERINE_NATIVE_FIELD=1','CATHERINE_QA_NATIVE_FIELDS=1']);p=None;rows=[]
 try:
  s.send('wait_ready',target=a.level);s.send('wait',seconds=3);p=NativeProbe(s)
  count=p.value('qa_native_field_count','<I');owner=model=0
  for fields in ROW.iter_unpack(p.read(p.symbol('qa_native_field_roster'),count*ROW.size)):
   if fields[5]!=2 and fields[4]>1:owner,model=fields[0],fields[2];break
  assert owner and model,'No initialized NPC component found'
  origin=list(struct.unpack('<3f',p.read(owner+0x30,12)));yaw=struct.unpack('<f',p.read(owner+0xb0,4))[0]
  target=[origin[0]+100,origin[1],origin[2]];target_yaw=(yaw+90)%360
  def write(address,data):
   buf=C.create_string_buffer(data);n=C.c_size_t();assert q.k.WriteProcessMemory(p.writer,address,buf,len(data),C.byref(n))and n.value==len(data)
  # Change only this private NPC's authored response parameters/target. Its
  # existing manager, native component and model setters perform every update.
  write(owner+0xa0,struct.pack('<3f',20,20,20));write(owner+0xbc,struct.pack('<2f',10,5));write(owner+0x50,struct.pack('<3f',*target));write(owner+0xb4,struct.pack('<f',target_yaw))
  start=time.monotonic()
  while time.monotonic()-start<3:
   rows.append(dict(t=time.monotonic()-start,position=struct.unpack('<3f',p.read(owner+0x30,12)),target=struct.unpack('<3f',p.read(owner+0x50,12)),
    published=struct.unpack('<3f',p.read(model+0x5d0,12)),yaw=struct.unpack('<f',p.read(owner+0xb0,4))[0],clip=p.clip(model)))
   time.sleep(.003)
  s.cap('after');assert all(math.dist(r['target'],target)<.001 for r in rows),'The story script replaced the test target'
  error=max(math.dist(r['position'],r['published'])for r in rows)
  assert math.dist(rows[-1]['position'],origin)>95
  assert abs(math.remainder(rows[-1]['yaw']-target_yaw,360))<.1
  result=dict(fps=fps,level=a.level,qa=str(s.folder),owner=hex(owner),model=hex(model),origin=origin,target=target,start_yaw=yaw,target_yaw=target_yaw,samples=rows,
   distinct_positions=len({tuple(r['published'])for r in rows}),distinct_yaw=len({r['yaw']for r in rows}),max_async_publish_error=error)
  return result
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--level',type=int,default=5100);p.add_argument('--output',type=Path,required=True);a=p.parse_args();results=[]
 for fps in (30,240):
  results.append(run(a,fps));a.output.write_text(json.dumps(dict(results=results),indent=2));print(json.dumps({k:v for k,v in results[-1].items()if k!='samples'}),flush=True)
 ref,native=results
 assert native['distinct_positions']>ref['distinct_positions']*2
 for t in (.5,1,2):
  r=min(ref['samples'],key=lambda r:abs(r['t']-t));n=min(native['samples'],key=lambda r:abs(r['t']-t))
  assert math.dist(r['position'],n['position'])<5,(t,r,n)
  assert abs(math.remainder(r['yaw']-n['yaw'],360))<5,(t,r,n)
 a.output.write_text(json.dumps(dict(passed=True,results=results,note='Controlled private component targets; natural story paths remain separate.'),indent=2));print('PASS: live NPC position/yaw response matches authored timing and publishes fresh native values.')
