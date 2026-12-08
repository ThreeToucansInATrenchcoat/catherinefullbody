"""Discover live scalar visual callback owners without assuming their content type."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json,math,struct,time
import test_localized_ui as ui
from native_motion_probe import NativeProbe
ROOT=Path(__file__).resolve().parents[2]
def run(a):
 out=ROOT/'Build/native-motion';tag=f'beta-scalar-{time.time_ns()}';ini=out/(tag+'.ini')
 ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\nFps=240\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
 levels=list(map(int,a.levels.split(',')));ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
 s=ui.Session('en',level=levels[0],settings_from=ini,renderer_env=['CATHERINE_NATIVE_VISUALS=1']);p=None;cases=[]
 try:
  p=NativeProbe(s)
  for index,level in enumerate(levels):
   if index:s.send('load',target=level,delay=1,ready=True)
   else:s.send('wait_ready',target=level)
   before=p.value('native_scalar_updates');last=before;start=time.monotonic();samples=[]
   while time.monotonic()-start<a.seconds:
    count=p.value('native_scalar_updates');owner=p.value('native_scalar_owner')
    if count!=last and owner:
     try:
      raw=p.read(owner,0x40);vt=struct.unpack_from('<Q',raw)[0];age=struct.unpack_from('<I',raw,0x10)[0];value,initial,duration=struct.unpack_from('<2fI',raw,0x30)
      if 0x7000000000<=vt<0x7001000000 and math.isfinite(value)and math.isfinite(initial):samples.append(dict(t=time.monotonic()-start,owner=hex(owner),vtable=hex(vt),age=age,value=value,initial=initial,duration=duration,count=count))
     except OSError:pass
     last=count
    time.sleep(.003)
   s.cap(str(level));row=dict(level=level,native_updates=p.value('native_scalar_updates')-before,samples=samples,status='live owner observed; timing/lifecycle comparison pending'if samples else 'no owner observed; follow-up required');cases.append(row)
   (out/(tag+'.json')).write_text(json.dumps(dict(qa=str(s.folder),cases=cases),indent=2));print(json.dumps({k:v for k,v in row.items()if k!='samples'}),flush=True)
 finally:
  if p:p.close()
  s.close()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--assets-pak',type=Path,required=True);p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine2.exe');p.add_argument('--levels',default='10202,10705,5100,100001011');p.add_argument('--seconds',type=float,default=15);run(p.parse_args())
