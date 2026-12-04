"""Owned hidden-game checks for ultrawide layout, tutorials and live aspect changes.

python Source/tools/ultrawide_game_check.py --tag resize-check --resize
python Source/tools/ultrawide_game_check.py --tag tutorial-wide --aspect 21:9 --tutorial
The executable/map are snapshotted. Game assets are shared; saves/settings stay private.
"""
from pathlib import Path
import argparse,ctypes as C,hashlib,json,math,os,re,shutil,struct,subprocess,time
from ctypes import wintypes as W
from PIL import Image
R=Path(__file__).resolve().parents[2];B=R/'Build'
k=C.WinDLL('kernel32',use_last_error=True);u=C.WinDLL('user32',use_last_error=True)
k.OpenProcess.argtypes=[W.DWORD,W.BOOL,W.DWORD];k.OpenProcess.restype=W.HANDLE
k.ReadProcessMemory.argtypes=[W.HANDLE,C.c_void_p,C.c_void_p,C.c_size_t,C.POINTER(C.c_size_t)]
k.K32EnumProcessModules.argtypes=[W.HANDLE,C.POINTER(C.c_void_p),W.DWORD,C.POINTER(W.DWORD)]
k.CloseHandle.argtypes=[W.HANDLE]
k.OpenFileMappingW.argtypes=[W.DWORD,W.BOOL,W.LPCWSTR];k.OpenFileMappingW.restype=W.HANDLE
k.MapViewOfFile.argtypes=[W.HANDLE,W.DWORD,W.DWORD,W.DWORD,C.c_size_t];k.MapViewOfFile.restype=C.c_void_p
k.UnmapViewOfFile.argtypes=[C.c_void_p]
u.SendMessageW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM];u.SendMessageW.restype=C.c_ssize_t
u.GetWindowThreadProcessId.argtypes=[W.HWND,C.POINTER(W.DWORD)]
u.GetClassNameW.argtypes=[W.HWND,W.LPWSTR,C.c_int]
u.GetClientRect.argtypes=[W.HWND,C.POINTER(W.RECT)];u.GetWindowRect.argtypes=[W.HWND,C.POINTER(W.RECT)]
u.IsWindowVisible.argtypes=[W.HWND]
u.SetWindowPos.argtypes=[W.HWND,W.HWND,C.c_int,C.c_int,C.c_int,C.c_int,W.UINT]
u.SetThreadDpiAwarenessContext.argtypes=[C.c_void_p];u.SetThreadDpiAwarenessContext.restype=C.c_void_p
CALL=C.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM);u.EnumWindows.argtypes=[CALL,W.LPARAM]

def sha(p):
 with Path(p).open('rb')as f:return hashlib.file_digest(f,'sha256').hexdigest()

def hardlink(src,dst):
 if not Path(dst).exists():
  try:os.link(src,dst)
  except OSError as error:
   if getattr(error,'winerror',None)!=1142:raise
   # NTFS limits links per file. Preserve existing shared assets and copy only
   # this new private test destination when the link limit has been reached.
   shutil.copyfile(src,dst)
 return str(dst)

class Probe:
 def __init__(self,pid,map_path):
  self.handle=k.OpenProcess(0x410,False,pid);assert self.handle
  modules=(C.c_void_p*64)();needed=W.DWORD()
  deadline=time.monotonic()+5
  while time.monotonic()<deadline:
   if k.K32EnumProcessModules(self.handle,modules,C.sizeof(modules),C.byref(needed))and modules[0]:break
   time.sleep(.05)
  assert modules[0],'Owned process module did not become available'
  text=map_path.read_text(errors='replace');preferred=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',text)[1],16)
  lines=[line for line in text.splitlines()if '?state@'in line and 'CatherineDevLoadStatus'in line];assert len(lines)==1
  self.loader=modules[0]+int(re.match(r'\s*\S+\s+\S+\s+([0-9a-fA-F]+)',lines[0])[1],16)-preferred
 def read(self,address,size):
  data=C.create_string_buffer(size);count=C.c_size_t()
  if not k.ReadProcessMemory(self.handle,address,data,size,C.byref(count))or count.value!=size:raise OSError('Owned test memory unavailable')
  return data.raw
 def q(self,address):return struct.unpack('<Q',self.read(address,8))[0]
 def status(self):
  raw=self.read(self.loader,280);values=struct.unpack_from('<5Ii',raw)
  return dict(zip(('version','phase','busy','request','target','error'),values),message=raw[24:].split(b'\0')[0].decode(errors='replace'))
 def dimensions(self):
  root=self.q(0x7000cc9498);width,height=struct.unpack('<2I',self.read(root+0x6480,8))
  matrix=struct.unpack('<16f',self.read(root+0x5cf0,64))
  horizontal=math.sqrt(sum(matrix[i]**2 for i in (0,4,8)));vertical=math.sqrt(sum(matrix[i]**2 for i in (1,5,9)))
  return dict(width=width,height=height,camera_aspect=vertical/horizontal if horizontal else 0,vertical_scale=vertical)
 def close(self):k.CloseHandle(self.handle)

class Pad:
 def __init__(self,pid):
  deadline=time.monotonic()+30;self.handle=None
  while not self.handle and time.monotonic()<deadline:
   self.handle=k.OpenFileMappingW(2,False,f'Local\\CatherineBenchPad-{pid}')
   if not self.handle:time.sleep(.1)
  assert self.handle;self.data=k.MapViewOfFile(self.handle,2,0,0,0);assert self.data
 def key(self,key):
  C.memset(self.data,0,40);C.memmove(self.data+28,struct.pack('<I',key),4);time.sleep(.1);C.memset(self.data,0,40)
 def close(self):k.UnmapViewOfFile(self.data);k.CloseHandle(self.handle)

def hidden_window(pid):
 found=[]
 @CALL
 def collect(hwnd,_):
  owner=W.DWORD();u.GetWindowThreadProcessId(hwnd,C.byref(owner))
  if owner.value==pid:
   name=C.create_unicode_buffer(256);u.GetClassNameW(hwnd,name,len(name))
   if name.value.endswith('Recomp'):found.append(hwnd)
  return True
 u.EnumWindows(collect,0);assert len(found)==1,found
 assert not u.IsWindowVisible(found[0]),'The regression window must remain hidden'
 return found[0]

def resize_owned_hidden(hwnd,width,height):
 # This is the fixture's invisible window, never an existing user game/window.
 previous=u.SetThreadDpiAwarenessContext(C.c_void_p(-4))
 try:
  client=W.RECT();outer=W.RECT();assert u.GetClientRect(hwnd,C.byref(client))and u.GetWindowRect(hwnd,C.byref(outer))
  border_x=outer.right-outer.left-(client.right-client.left);border_y=outer.bottom-outer.top-(client.bottom-client.top)
  assert u.SetWindowPos(hwnd,None,0,0,width+border_x,height+border_y,0x16)
 finally:
  if previous:u.SetThreadDpiAwarenessContext(previous)

def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--exe',default='catherine2.exe');ap.add_argument('--tag',required=True);ap.add_argument('--level',type=int,default=10101);ap.add_argument('--aspect');ap.add_argument('--tutorial',action='store_true');ap.add_argument('--resize',action='store_true');ap.add_argument('--trace-draws',action='store_true');ap.add_argument('--fmv',action='store_true');ap.add_argument('--interpolation',type=int,choices=[0,60,120],default=0);ap.add_argument('--height',type=int,choices=[720,1080,1440,2160],default=720);ap.add_argument('--levels',help='Additional destination IDs, comma separated');ap.add_argument('--p2',action='store_true');a=ap.parse_args()
 assert not(a.resize and a.aspect),'Live resize tests must use the actual window aspect'
 assert not a.resize or a.height==720,'Live resize fixture uses a 720px high client area'
 source=(B/a.exe).resolve();out=B/'ultrawide'/a.tag;out.mkdir(parents=True,exist_ok=False)
 protected={name:sha(B/name)for name in ('save.dat','catherine-settings.ini')}
 for name in ['assets-required.json','assets-verification.json','dev-checkpoints.pak','CatherineInterpolation.dll','open_svpflow.dll','svpflow1_vs.dll','svpflow2_vs.dll']:
  if(B/name).is_file():hardlink(B/name,out/name)
 shutil.copytree(B/'CathAssets',out/'CathAssets',copy_function=hardlink)
 exe=out/'Catherine.exe';shutil.copyfile(source,exe);shutil.copyfile(source.with_suffix('.map'),exe.with_suffix('.map'));shutil.copyfile(B/'save.dat',out/'save.dat')
 (out/'catherine-settings.ini').write_text(f'[Catherine]\nVersion=7\ndevmenu=true\nFps=30\nWindowHeight={a.height}\nVSync=false\nTripleBuffering=false\nFullscreen=false\nInternalUpscaling={ ({720:0,1080:2,1440:3,2160:4}[a.height]) }\nAntiAliasing=0\nMovieInterpolation={a.interpolation}\nP1Device=keyboard\nP2Device={"qa:controller-2" if a.p2 else "none"}\n[Game]\nPuzzleDifficulty=2\nPuzzleType=0\n')
 env={key:value for key,value in os.environ.items()if not key.startswith(('NX_','CATHERINE_'))};env.update(NX_HEADLESS='1',NX_MUTE='1',CATHERINE_PERF_BACKGROUND='1',CATHERINE_DEV_INFINITE_HEALTH='1',NX_RESOLUTION_TRACE='1',TEMP=str(out),TMP=str(out))
 if a.aspect:env['CATHERINE_RENDER_ASPECT']=a.aspect
 if a.trace_draws:env.update(NX_TRACE_DRAWS='0',NX_TRACE_COUNT='5000',NX_TRACE_VERTS='1',NX_TRACE_VS_BLOCKS='1')
 result=dict(exe_sha256=sha(exe),level=a.level,aspect=a.aspect,render_height=a.height,live_resize=a.resize,tutorial=a.tutorial,captures=[])
 proc=probe=pad=None
 with(out/'game.log').open('wb')as log:
  try:
   proc=subprocess.Popen([str(exe),'--assets-pak',str(B/'assets.pak'),'--dev-level',str(a.level)],cwd=out,env=env,stdout=log,stderr=log,creationflags=subprocess.CREATE_NO_WINDOW)
   probe=Probe(proc.pid,exe.with_suffix('.map'));deadline=time.monotonic()+120
   if a.p2:
    pad=Pad(proc.pid);C.memmove(pad.data+104,struct.pack('<QiiiiII',0,0,0,0,0,1,1),32)

   while time.monotonic()<deadline:
    assert proc.poll()is None,('Game exited',proc.returncode)
    status=probe.status()
    if status['phase']==6:break
    assert status['phase']!=7,status;time.sleep(.2)
   else:raise TimeoutError(status)
   print('Ready',status,flush=True);time.sleep(3)
   def capture(label):
    prior={p:p.stat().st_mtime_ns for p in(out/'frames').glob('*.ppm')};(out/'dump_frames').write_text('1 1\n');deadline=time.monotonic()+12
    while time.monotonic()<deadline:
     assert proc.poll()is None
     for p in(out/'frames').glob('*.ppm'):
      if prior.get(p)==p.stat().st_mtime_ns:continue
      try:
       im=Image.open(p);im.load()
      except OSError:continue
      assert im.size==(probe.dimensions()['width'],probe.dimensions()['height'])
      destination=out/(label+'.ppm');p.replace(destination);im.save(out/(label+'.png'));sample=dict(label=label,image=str(out/(label+'.png')),**probe.dimensions());result['captures'].append(sample);print(sample,flush=True);return sample
     time.sleep(.1)
    raise TimeoutError('No complete captured frame: '+label)
   if a.tutorial:
    pad=Pad(proc.pid);pad.key(69);deadline=time.monotonic()+70;next_press=time.monotonic()+8
    while time.monotonic()<deadline:
     assert proc.poll()is None
     text=(out/'game.log').read_text(errors='replace')
     if 'Tutorial input snapshot:'in text:break
     if time.monotonic()>next_press:pad.key(32);next_press=time.monotonic()+2
     time.sleep(.15)
    else:raise TimeoutError('The native tutorial did not appear')
    result['tutorial_snapshot']=text[text.rfind('Tutorial input snapshot:'):].splitlines()[0];time.sleep(4)
   initial=capture('initial')
   if a.levels:
    hwnd=hidden_window(proc.pid)
    def message_key(value):
     u.SendMessageW(hwnd,0x100,value,1);u.SendMessageW(hwnd,0x101,value,1)
    for target in map(int,a.levels.split(',')):
     before=probe.status()['request'];message_key(119);time.sleep(.3)
     for unused in range(80):u.SendMessageW(hwnd,0x102,8,1)
     for char in str(target):u.SendMessageW(hwnd,0x102,ord(char),1)
     time.sleep(.3);message_key(13);deadline=time.monotonic()+120
     while time.monotonic()<deadline:
      assert proc.poll()is None,('Game exited while loading',target,proc.returncode)
      status=probe.status()
      if status['request']>before and status['target']==target and status['phase']==6:break
      assert status['phase']!=7,status;time.sleep(.2)
     else:raise TimeoutError(('Destination did not load',target,status))
     print('Ready destination',target,status,flush=True);time.sleep(2)
     sample=capture('level-'+str(target));sample['target']=target
   if a.fmv:
    assert 30000<=a.level<40000
    im=Image.open(out/'initial.png').convert('RGB');w,h=im.size;margin=round((w-h*16/9)/2)
    assert margin>4,'Pillarbox regression must use an ultrawide frame'
    left=im.crop((0,0,margin-2,h));right=im.crop((w-margin+2,0,w,h))
    bar_max=max(hi for part in (left,right)for lo,hi in part.getextrema())
    assert bar_max<=2,('FMV side bars are not black',bar_max)
    assert max(hi for lo,hi in im.crop((margin+8,8,w-margin-8,h-8)).getextrema())>30,'Movie image must be visible'
    result['pillarbox']=dict(passed=True,margin_pixels=margin,side_bar_max_rgb=bar_max,interpolation=a.interpolation)
   if a.resize:
    hwnd=hidden_window(proc.pid)
    for width,label in [(1680,'wide'),(2560,'superwide'),(1280,'restored')]:
     resize_owned_hidden(hwnd,width,720);deadline=time.monotonic()+20
     while time.monotonic()<deadline:
      assert proc.poll()is None;dimensions=probe.dimensions()
      if(dimensions['width'],dimensions['height'])==(width,720):break
      time.sleep(.1)
     else:raise TimeoutError(('Native targets did not resize',label,dimensions))
     time.sleep(1);sample=capture(label)
     assert abs(sample['camera_aspect']-width/720)<.002,('Native camera did not follow target aspect',sample)
     assert abs(sample['vertical_scale']-initial['vertical_scale'])<.002,('Vertical field of view changed',initial,sample)
    text=(out/'game.log').read_text(errors='replace');assert text.count('heap=verified')>=2,'Both changes must verify all native backing allocations'
   result['passed']=True
  finally:
   if pad:pad.close()
   if probe:probe.close()
   if proc and proc.poll()is None:proc.terminate();proc.wait(15)
   result['user_data_unchanged']=all(sha(B/name)==digest for name,digest in protected.items());assert result['user_data_unchanged']
   (out/'validation.json').write_text(json.dumps(result,indent=2))
 print('PASS',out/'validation.json',flush=True)
if __name__=='__main__':main()
