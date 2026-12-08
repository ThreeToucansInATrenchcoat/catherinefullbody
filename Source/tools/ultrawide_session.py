"""Isolated hidden-game session for ultrawide mode/menu QA; JSON commands on stdin."""
from pathlib import Path
import argparse,ctypes as C,json,os,queue,re,shutil,struct,subprocess,sys,threading,time
from PIL import Image
import ultrawide_game_check as q
B=q.B
ap=argparse.ArgumentParser();ap.add_argument('--tag',required=True);ap.add_argument('--aspect',default='21:9');ap.add_argument('--level',type=int);ap.add_argument('--p2',action='store_true');ap.add_argument('--black-bars',action='store_true');ap.add_argument('--aa',type=int,choices=[0,1,2,3,4,8,16],default=0);ap.add_argument('--exe',default='Catherine.exe');ap.add_argument('--save-from',type=Path);ap.add_argument('--trace-gradient',action='store_true');ap.add_argument('--height',type=int,choices=[720,1080,1440,2160],default=720);ap.add_argument('--renderer-env',action='append',default=[])
ap.add_argument("--fps",type=int,choices=[30,60,240],default=30);ap.add_argument("--auto-upscale",action="store_true");ap.add_argument("--auto-window",action="store_true");ap.add_argument("--picture-aspect",type=int,choices=range(4),default=0);ap.add_argument("--default-fullscreen",action="store_true");ap.add_argument("--text-language",choices=["en","fr","de","it","es","ja","zh-TW","ko","ru"],default="en");
ap.add_argument('--version-from',type=Path);ap.add_argument('--settings-from',type=Path);ap.add_argument('--assets-pak',type=Path);ap.add_argument('--fresh-save',action='store_true');a=ap.parse_args()
out=B/'ultrawide'/a.tag;out.mkdir(exist_ok=False);protected={n:q.sha(B/n)for n in ('save.dat','catherine-settings.ini')}
for n in ['assets-required.json','assets-required-jpn.json','assets-required-asian.json','assets-required-russian.json','assets-profiles.json','assets-verification.json','dev-checkpoints.pak','CatherineInterpolation.dll','open_svpflow.dll','svpflow1_vs.dll','svpflow2_vs.dll']:
 if(B/n).is_file():q.hardlink(B/n,out/n)
# Explicit shared package paths use package-specific receipts, including the
# ordinary Western package when it is outside this private game directory.
if not a.assets_pak and (B/'assets-verification.json').is_file():
 import hashlib
 pack=(B/'assets.pak').resolve();identity=hashlib.sha256(str(pack).upper().encode('utf8')).hexdigest()[:12]
 shutil.copy2(B/'assets-verification.json',out/('assets-verification-assets-'+identity+'.json'))
if a.assets_pak:
 for receipt in a.assets_pak.resolve().parent.glob('assets-verification-*.json'):shutil.copy2(receipt,out/receipt.name)
shutil.copytree(B/'CathAssets',out/'CathAssets',copy_function=q.hardlink)
# build.py moves prior exe/map names aside before linking. Immutable snapshots
# can share those file records; saves/settings always remain separate copies.
exe=out/'Catherine.exe'
for source,destination in ((B/a.exe,exe),((B/a.exe).with_suffix('.map'),exe.with_suffix('.map'))):
 try:os.link(source,destination)
 except OSError:shutil.copyfile(source,destination)
exe_snapshot_hash=q.sha(exe);map_snapshot_hash=q.sha(exe.with_suffix('.map'))
shutil.copyfile(a.version_from or B/'version.txt',out/'version.txt')
if not a.fresh_save:shutil.copyfile(a.save_from or B/'save.dat',out/'save.dat')
(out/'catherine-settings.ini').write_text(f'[Catherine]\nVersion=7\nTextLanguage={a.text_language}\ndevmenu=true\nFps={a.fps}\nWindowHeight={0 if a.auto_window else a.height}\nVSync=false\nTripleBuffering=false\nFullscreen=false\nInternalUpscaling={1 if a.auto_upscale else {720:0,1080:2,1440:3,2160:4}[a.height]}\nAntiAliasing={a.aa}\nBlackBarUltrawide={str(a.black_bars).lower()}\nAspectRatio={a.picture_aspect}\nMovieInterpolation=0\nP1Device=keyboard\nP2Device={"qa:controller-2" if a.p2 else "none"}\n[Game]\nPuzzleDifficulty=2\nPuzzleType=0\n')
if a.settings_from:shutil.copyfile(a.settings_from,out/'catherine-settings.ini')
if a.default_fullscreen:
 settings=out/'catherine-settings.ini';settings.write_text(settings.read_text().replace('Fullscreen=false\n',''))
env={k:v for k,v in os.environ.items()if not k.startswith(('NX_','CATHERINE_'))};env.update(NX_HEADLESS='1',NX_MUTE='1',CATHERINE_PERF_BACKGROUND='1',CATHERINE_DEV_INFINITE_HEALTH='1',CATHERINE_RENDER_ASPECT=a.aspect,TEMP=str(out),TMP=str(out))
for setting in a.renderer_env:
 name,value=setting.split('=',1);assert name.startswith(('NX_','CATHERINE_'));env[name]=value
if a.trace_gradient:env.update(NX_TRACE_DRAWS='1',NX_TRACE_FS_HASH='8b7d1022ca3c42ff',NX_TRACE_COUNT='5000',NX_TRACE_VERTS='1',NX_TRACE_VS_C3='1')
proc=probe=pad=None;captures=[];serial=click_serial=0;maptext=exe.with_suffix('.map').read_text(errors='replace');preferred=int(re.search(r'Preferred load address is\s+([0-9a-fA-F]+)',maptext)[1],16)
def emit(data):
 with(out/'events.jsonl').open('a')as f:f.write(json.dumps(data)+'\n')
 print(json.dumps(data),flush=True)
def symbol(fragment):
 lines=[l for l in maptext.splitlines()if fragment in l]
 if len(lines)!=1:raise ValueError((fragment,len(lines)))
 modules=(C.c_void_p*64)();needed=q.W.DWORD();assert q.k.K32EnumProcessModules(probe.handle,modules,C.sizeof(modules),C.byref(needed))
 return modules[0]+int(re.match(r'\s*\S+\s+\S+\s+([0-9a-fA-F]+)',lines[0])[1],16)-preferred
symbols={}
def sym(fragment):
 if fragment not in symbols:symbols[fragment]=symbol(fragment)
 return symbols[fragment]
def u32(address):return struct.unpack('<I',probe.read(address,4))[0]
def snap():
 result={'pid':proc.pid,'loader':probe.status()}
 try:
  address=sym(' catherine_config_pc ');menu=probe.q(address)
  if menu:result['config']={'menu':hex(menu),'mode':u32(menu+4),'tab':u32(menu+8),'phase':u32(menu+12),'native_row':u32(menu+16),'selected_tab':u32(address+12),'row':u32(address+16),'scroll':u32(address+20),'player':u32(address+48),'device_open':u32(address+52),'device_row':u32(address+56)}
 except Exception:pass
 try:
  address=sym(' catherine_bindings_ui ')
  result['bindings_ui']=list(struct.unpack('<4I',probe.read(address,16)))
 except Exception:pass
 try:
  result['bindings_footer']={'left':[struct.unpack('<f',probe.read(sym(' pc_bindings_footer_left.'+str(i)+' '),4))[0]for i in range(2)]+[0.0],'right':[struct.unpack('<f',probe.read(sym(' pc_bindings_footer_right.'+str(i)+' '),4))[0]for i in range(2)]+[0.0]}
 except Exception:pass
 try:
  if result.get('config'):
   address=sym(' pc_text ');raw=probe.read(address,80*136)
   result['config']['pc_text']={str(i):raw[i*136+8:(i+1)*136].decode('utf-16-le').split('\0')[0] for i in range(80) if struct.unpack_from('<Q',raw,i*136)[0]}
 except Exception:pass
 try:
  owner=probe.q(sym(' catherine_pc_question_mouse_owner'))
  if owner:result['question']={'owner':hex(owner),'phase':u32(owner+8),'type':u32(owner+12),'age':u32(owner+0xe8),'confirmed':u32(owner+0xf0),'selected':u32(owner+0xec),'base':struct.unpack('<f',probe.read(owner+0x5c,4))[0]}
 except Exception:pass
 try:
  old=q.u.SetThreadDpiAwarenessContext(C.c_void_p(-4));rect=q.W.RECT();assert q.u.GetClientRect(hwnd,C.byref(rect))
  result['window']={'width':rect.right-rect.left,'height':rect.bottom-rect.top,'visible':bool(q.u.IsWindowVisible(hwnd))}
  assert not result['window']['visible']
  if old:q.u.SetThreadDpiAwarenessContext(old)
 except Exception as e:result['window_error']=str(e)
 try:result['root']=u32(probe.q(probe.q(0x7000d02610)+16)+4)
 except Exception:pass
 try:
  holder=probe.q(0x7000ccb640);task=probe.q(holder);result['puzzle_task']={'object':hex(task),'phase':u32(task+8)}
 except Exception:pass
 try:
  res=sym('?s@?1??state@?A0xF9EE91BE@@');raw=probe.read(res+80,48)
  issued,desired,completed,dh,dw,ah,aw,status=struct.unpack_from('<3Q5I',raw)
  result['resolution']={'issued':issued,'desired_generation':desired,'completed':completed,'desired_width':dw,'desired_height':dh,'applied_width':aw,'applied_height':ah,'status':status}
 except Exception:pass
 try:result['render']=probe.dimensions()
 except Exception:pass
 try:
  scenes=probe.q(0x7000cced98);scene=probe.q(scenes+0x38);camera=probe.q(scene+0x10)
  if camera:
   near,far,fov,aspect=struct.unpack('<4f',probe.read(camera+0x190,16))
   result['screen_camera']={'camera':hex(camera),'near':near,'far':far,'fov':fov,'aspect':aspect}
 except Exception:pass
 try:
  address=sym(' catherine_piano_mouse.0 ');menu=probe.q(address);page=u32(sym(' catherine_piano_mouse.5 '));result['piano']={'menu':hex(menu),'page':page}
  if menu:result['piano']['rows']=list(struct.unpack('<7h',probe.read(menu+0xb0,14)))
 except Exception as e:result['piano_error']=str(e)
 try:
  holder=probe.q(0x7000cca2c8);field=probe.q(holder);owner=field+0x80;first=probe.q(owner+0x588);end=probe.q(owner+0x590);active=probe.q(owner+0x5a0)
  result['field']={'object':hex(field),'stack':list(struct.unpack('<'+'I'*min(8,(end-first)//4),probe.read(first,min(8,(end-first)//4)*4)))if first and end>=first else [],'active_offset':hex(active-owner),'active_state':u32(active+8)if active else None}
 except Exception:pass
 try:
  registry=probe.q(0x7000ccadf0);actors=[]
  for i in range(2):
   actor=probe.q(registry+i*8)
   if not actor:continue
   model=probe.q(actor+0x20);row={'player':i+1,'actor':hex(actor),'model':hex(model)}
   if model:row.update(ids=list(struct.unpack('<4I',probe.read(model+0x5a0,16))),xyz=list(struct.unpack('<3f',probe.read(model+0x5d0,12))))
   actors.append(row)
  result['actors']=actors
 except Exception:pass
 try:
  owner=probe.q(sym(' catherine_puzzle_pause_owner '))
  if owner:result['pause']={'owner':hex(owner),'selected':probe.read(owner+0x18,1)[0],'state':list(probe.read(owner+0x340,16))}
 except Exception:pass
 try:
  menu=probe.q(sym(' catherine_save_mouse.0 '))
  widget=menu+0xad0 if menu else 0
  if menu:result['save']={'menu':hex(menu),'row':probe.read(menu+0xa0c,1)[0],'first_slot':probe.read(menu+0xb74,1)[0],'widget':hex(widget),'choice':probe.read(widget+0x50,1)[0]}
 except Exception:pass
 try:result['ui_canvas_owners']=u32(sym(' catherine_ui_canvas_owners.'))
 except Exception:pass
 try:
  holder=probe.q(0x7000cca408);field=probe.q(holder);actor=field+0x30;active=probe.q(actor+0x878)
  result['landing']={'object':hex(field),'active_offset':hex(active-actor),'xyz':list(struct.unpack('<3f',probe.read(actor+0x40,12)))}
 except Exception:pass
 try:
  menu=probe.q(sym(' catherine_landing_mouse_owner'))
  if menu:result['field_menu']={'object':hex(menu),'state':u32(menu+8),'main_active':u32(menu+0x290),'main_row':u32(menu+0x298),'question_active':u32(menu+0x320),'question_row':u32(menu+0x328),'question_brush':list(struct.unpack('<6I',probe.read(menu+0x334,24)))}
 except Exception:pass
 try:result['movie']=bool(probe.q(0x7000d063a8)and u32(0x7000d0637c)<=6)
 except Exception:pass
 return result
def wait_ready(target=None,seconds=45):
 end=time.monotonic()+seconds
 while time.monotonic()<end:
  assert proc.poll()is None,'Owned game exited while loading'
  status=probe.status()
  if status['phase']==7:raise RuntimeError(status)
  if status['phase']==6 and not status['busy'] and (target is None or status['target']==target):return
  time.sleep(.1)
 raise TimeoutError(('Native destination readiness',probe.status()))

def key(value,hold=.15):
 C.memset(pad.data,0,40);C.memmove(pad.data+28,struct.pack('<I',value),4);time.sleep(min(2,float(hold)));C.memset(pad.data,0,40)
def message_key(value):q.u.SendMessageW(hwnd,0x100,value,1);q.u.SendMessageW(hwnd,0x101,value,1)
def capture(label):
 before={f:f.stat().st_mtime_ns for f in(out/'frames').glob('*.ppm') if not f.name.startswith('00000_')};(out/'dump_frames').write_text('1 1\n');deadline=time.monotonic()+15
 while time.monotonic()<deadline:
  assert proc.poll()is None
  for f in(out/'frames').glob('*.ppm'):
   if f.name.startswith('00000_'):continue
   if before.get(f)==f.stat().st_mtime_ns:continue
   try:im=Image.open(f);im.load()
   except OSError:continue
   im.save(out/(label+'.png'));preview=im.copy();preview.thumbnail((2560,1440));preview.save(out/(label+'-preview.png'));f.replace(out/(label+'.ppm'))
   sample=dict(label=label,image=str(out/(label+'.png')),size=list(im.size),state=snap());captures.append(sample);return sample
  time.sleep(.1)
 raise TimeoutError('Capture '+label)
log=(out/'game.log').open('wb')
try:
 command=[str(exe),'--assets-pak',str(a.assets_pak.resolve() if a.assets_pak else B/'assets.pak')]
 if a.level:command+=['--dev-level',str(a.level)]
 proc=subprocess.Popen(command,cwd=out,env=env,stdout=log,stderr=log,creationflags=subprocess.CREATE_NO_WINDOW)
 probe=q.Probe(proc.pid,exe.with_suffix('.map'));pad=q.Pad(proc.pid)
 if a.p2:C.memmove(pad.data+104,struct.pack('<QiiiiII',0,0,0,0,0,1,1),32)
 hwnd=q.hidden_window(proc.pid);time.sleep(2);emit({'session':str(out),'exe_sha256':q.sha(exe),'state':snap()})
 commands=queue.Queue()
 def reader():
  for line in sys.stdin:commands.put(line)
  commands.put('{"op":"close"}')
 threading.Thread(target=reader,daemon=True).start();deadline=time.monotonic()+1800
 while proc.poll()is None and time.monotonic()<deadline:
  try:line=commands.get(timeout=.2)
  except queue.Empty:continue
  try:
   request=json.loads(line);op=request['op']
   if op=='close':break
   if op=='wait_ready':wait_ready(request.get('target'),min(45,request.get('seconds',45)))
   elif op=='wait':time.sleep(min(30,float(request.get('seconds',1))))
   elif op=='key':key(int(request['key']),request.get('hold',.15));time.sleep(request.get('delay',.5))
   elif op=='keys':
    for value in request['keys']:key(int(value));time.sleep(request.get('delay',.4))
   elif op=='skip_startup':
    end=time.monotonic()+100
    while time.monotonic()<end and not probe.q(sym(' catherine_piano_mouse.0 ')):
     key(int(request.get('key',32)),.08);time.sleep(.15)
    time.sleep(2)
    if u32(sym(' catherine_piano_mouse.5 '))==0xb2:key(16);time.sleep(1)
   elif op=='capture':emit({'capture':capture(request['label'])});continue
   elif op=='wait_resolution':
    until=time.monotonic()+min(45,request.get('seconds',40))
    while time.monotonic()<until and snap().get('resolution',{}).get('status') in (1,2):time.sleep(.1)
   elif op=='window_key':
    message_key(int(request['key']));time.sleep(request.get('delay',5));assert not q.u.IsWindowVisible(hwnd)
   elif op=='resize':
    q.resize_owned_hidden(hwnd,int(request['width']),int(request['height']));time.sleep(request.get('delay',3))
   elif op=='resize_burst':
    q.u.SendMessageW(hwnd,0x231,0,0)
    for width,height in request['sizes']:
     q.resize_owned_hidden(hwnd,int(width),int(height));time.sleep(.01)
    q.u.SendMessageW(hwnd,0x232,0,0);time.sleep(request.get('delay',5))
   elif op=='pointer':
    serial+=1;click_serial+=int(request.get('click',False));C.memmove(pad.data+80,struct.pack('<iiIII',request['x'],request['y'],serial,click_serial,1),20);time.sleep(.5)
   elif op=='pad':
    C.memmove(pad.data,struct.pack('<QiiiiII',request.get('buttons',0),request.get('lx',0),request.get('ly',0),request.get('rx',0),request.get('ry',0),request.get('layout',1),0),32);time.sleep(min(2,float(request.get('hold',.15))));C.memset(pad.data,0,40);time.sleep(.4)
   elif op=='pause':
    key(27);time.sleep(1);emit({'capture':capture(request.get('label','pause'))});continue
   elif op=='second':
    C.memmove(pad.data+104,struct.pack('<QiiiiII',request.get('buttons',0),request.get('lx',0),request.get('ly',0),0,0,1,1),32);time.sleep(request.get('hold',.15));C.memmove(pad.data+104,struct.pack('<QiiiiII',0,0,0,0,0,1,1),32);time.sleep(.4)
   elif op=='load':
    message_key(119);time.sleep(.3)
    serial+=1;click_serial+=1
    tab=620 if 30000<=request['target']<=30599 or request['target']==40001 or request['target']>=100000000 else 420
    C.memmove(pad.data+80,struct.pack('<iiIII',tab,106,serial,click_serial,1),20);time.sleep(.25)
    for unused in range(80):q.u.SendMessageW(hwnd,0x102,8,1)
    for char in str(request['target']):q.u.SendMessageW(hwnd,0x102,ord(char),1)
    time.sleep(.3)
    if request.get('difficulty',-1)>=0:
     difficulty=int(request['difficulty']);assert 0<=difficulty<=3
     # Existing developer dropdown: Keep earned, Hard, Normal, Easy, Safety.
     # Its five-row popup opens above the box at y=501 on the 1080px canvas.
     for x,y in ((950,826),(950,501+10+55*(difficulty+1)+27)):
      serial+=1;click_serial+=1
      C.memmove(pad.data+80,struct.pack('<iiIII',x,y,serial,click_serial,1),20);time.sleep(.25)
     if request.get('capture_override'):capture('dev-difficulty-override')
    message_key(13);time.sleep(request.get('delay',5))
    if request.get('ready'):wait_ready(request['target'])
   elif op!='state':raise ValueError(op)
   emit({'state':snap()})
  except Exception as e:emit({'error':repr(e)})
finally:
 if pad:pad.close()
 if probe:probe.close()
 if proc and proc.poll()is None:proc.terminate();proc.wait(15)
 log.close();unchanged=all(q.sha(B/n)==digest for n,digest in protected.items());assert unchanged
 final_exe_hash=q.sha(exe);final_map_hash=q.sha(exe.with_suffix('.map'));assert final_exe_hash==exe_snapshot_hash and final_map_hash==map_snapshot_hash,'Owned executable/map snapshot changed'
 result=dict(exe_sha256=final_exe_hash,map_sha256=final_map_hash,snapshots_unchanged=True,user_data_unchanged=unchanged,captures=captures);(out/'validation.json').write_text(json.dumps(result,indent=2));emit({'closed':True,'user_data_unchanged':unchanged})
