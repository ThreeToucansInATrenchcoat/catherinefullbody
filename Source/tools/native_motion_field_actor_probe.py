"""Inventory live field component/model motion, including owners beyond P1."""
from pathlib import Path
from types import SimpleNamespace
import argparse,collections,json,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2];ROW=struct.Struct('<5Q4I7fI')
def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-field-actors-{a.fps}-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'+f'Fps={a.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 levels=list(map(int,a.levels.split(',')));ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=levels[0],settings_from=ini,renderer_env=['CATHERINE_NATIVE_FIELD=1','CATHERINE_QA_NATIVE_FIELDS=1']);p=None;cases=[]
 try:
  p=NativeProbe(s)
  for index,level in enumerate(levels):
   if index:s.send('load',target=level,delay=1,ready=True)
   else:s.send('wait_ready',target=level)
   s.send('wait',seconds=2)
   cell=p.q(0x7000cca2c8);pub=p.q(cell)if cell else 0
   is_pub=bool(pub and p.q(pub+0x80)==0x70009f74b0)
   if is_pub:p.input(buttons=1);time.sleep(.12);p.input();s.send('wait',seconds=5)
   begin=time.monotonic();seen={};samples=[];released=False
   p.input(lx=32767)
   while time.monotonic()-begin<a.seconds:
    now=time.monotonic()-begin
    if now>1 and not released:p.input();released=True
    version=p.value('qa_native_field_sequence')
    if version&1:continue
    count=p.value('qa_native_field_count','<I');assert count<=256
    raw=p.read(p.symbol('qa_native_field_roster'),count*ROW.size)
    if p.value('qa_native_field_sequence')!=version:continue
    for values in ROW.iter_unpack(raw):
     owner,vt,model,frame,updates,*fields=values;key=(owner,vt,model)
     if key not in seen:
      seen[key]=updates;continue
     if seen[key]==updates:continue
     seen[key]=updates
     samples.append(dict(t=now,owner=hex(owner),vtable=hex(vt),model=hex(model),frame=frame,updates=updates,
       field_scope=fields[11],ids=fields[:4],position=fields[4:7],target=fields[7:10],yaw=fields[10],clip=p.clip(model)))
    time.sleep(.004)
   p.input();s.cap(str(level));groups=collections.defaultdict(list)
   for r in samples:groups[(r['owner'],r['model'])].append(r)
   owners=[]
   for (owner,model),rows in groups.items():owners.append(dict(owner=owner,model=model,vtable=rows[-1]['vtable'],ids=rows[-1]['ids'],field_scope=rows[-1]['field_scope'],
     updates=rows[-1]['updates']-rows[0]['updates'],positions=len({tuple(r['position'])for r in rows}),
     clip_times=len({(r['clip']['id'],r['clip']['elapsed'])for r in rows if r['clip']})))
   row=dict(level=level,fps=a.fps,owners=owners,samples=samples,status='live component discovery; individual action timing remains separate')
   cases.append(row);(out/(tag+'.json')).write_text(json.dumps(dict(qa=str(s.folder),cases=cases),indent=2));print(json.dumps({k:v for k,v in row.items()if k!='samples'}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--fps',type=int,default=240);p.add_argument('--levels',default='5100,5001');p.add_argument('--seconds',type=float,default=10);run(p.parse_args())
