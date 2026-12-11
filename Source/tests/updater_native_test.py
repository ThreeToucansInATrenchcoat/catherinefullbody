"""Run the real in-process updater on a private desktop and downgrade a disposable copy."""
from pathlib import Path
import argparse,ctypes as C,json,os,shutil,subprocess,sys,tempfile,time,traceback,hashlib
import psutil
from ctypes import wintypes as W
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'Source/tools'))
from test_asset_setup_clean_install import parent,windows,u
p=argparse.ArgumentParser();p.add_argument('--driver',action='store_true');p.add_argument('--out',type=Path);a=p.parse_args()
if a.driver:
 sys.excepthook=lambda t,v,tb:(a.out/'failure.txt').write_text(''.join(traceback.format_exception(t,v,tb)))
 env={k:v for k,v in os.environ.items()if not k.startswith(('CATHERINE_','NX_','RECOMPLAUNCHER_','DOTNET_'))}
 env.update(CATHERINE_UPDATER_TEST_RELEASE='v1.2.2',LOCALAPPDATA=str(a.out/'AppData'),TEMP=str(a.out/'Temp'),TMP=str(a.out/'Temp'));(a.out/'Temp').mkdir()
 exe=a.out/'Catherine.exe';shutil.copy2(ROOT/'Build/catherine1.exe',exe)
 for name in ['version.txt','assets-required.json','assets-required-jpn.json','assets-required-asian.json','assets-required-russian.json','assets-profiles.json']:
  shutil.copy2(ROOT/'Source/resources'/name,a.out/name)
 (a.out/'Russian.pak').write_bytes(b'optional translation sentinel')
 settings=b'[Catherine]\nTextLanguage=en\n';(a.out/'catherine-settings.ini').write_bytes(settings)
 (a.out/'save-sentinel.dat').write_bytes(b'preserve this save')
 processes=[];original_hash=hashlib.sha256(exe.read_bytes()).hexdigest()
 try:
  with(a.out/'updater.log').open('wb')as log:
   process=subprocess.Popen([str(exe)],cwd=a.out,env=env,stdout=log,stderr=subprocess.STDOUT);processes.append(psutil.Process(process.pid))
   deadline=time.monotonic()+30;hwnd=None
   while time.monotonic()<deadline:
    for w in windows():
     if w['pid']==process.pid and w['cls']=='CatherineNativeSetup':
      h=w['hwnd'];yes=u.GetDlgItem(h,400)
      if u.IsWindowVisible(yes):
       text=C.create_unicode_buffer(32);u.GetWindowTextW(yes,text,32)
       if text.value=='Yes':hwnd=h;break
    if hwnd:break
    assert process.poll()is None;time.sleep(.05)
   assert hwnd,'No update offer'
   # Decline must enter the normal installer without changing the executable.
   u.PostMessageW(hwnd,0x111,401,u.GetDlgItem(hwnd,401));time.sleep(.5)
   assert hashlib.sha256(exe.read_bytes()).hexdigest()==original_hash
   deadline=time.monotonic()+15;closed=False
   while time.monotonic()<deadline:
    for w in windows():
     if w['pid']==process.pid and w['cls']=='CatherineNativeSetup':
      text=C.create_unicode_buffer(32);u.GetWindowTextW(u.GetDlgItem(w['hwnd'],400),text,32)
      if text.value!='Yes':u.PostMessageW(w['hwnd'],0x10,0,0);closed=True;break
    if closed:break
    time.sleep(.05)
   assert closed,('Normal setup did not continue after No',process.poll(),windows())
   assert process.wait(timeout=15)==0
   process=subprocess.Popen([str(exe)],cwd=a.out,env=env,stdout=log,stderr=subprocess.STDOUT);processes.append(psutil.Process(process.pid))
   deadline=time.monotonic()+30;hwnd=None
   while time.monotonic()<deadline:
    for w in windows():
     if w['pid']==process.pid and w['cls']=='CatherineNativeSetup':
      text=C.create_unicode_buffer(32);u.GetWindowTextW(u.GetDlgItem(w['hwnd'],400),text,32)
      if text.value=='Yes':hwnd=w['hwnd'];break
    if hwnd:break
    assert process.poll()is None;time.sleep(.05)
   assert hwnd
   u.PostMessageW(hwnd,0x111,400,u.GetDlgItem(hwnd,400))
   children={};deadline=time.monotonic()+90
   while time.monotonic()<deadline:
    try:
     for child in psutil.Process(process.pid).children(recursive=True):children[child.pid]=child
    except psutil.NoSuchProcess:pass
    # The parent can exit between child creation and the next children() call.
    for child in psutil.process_iter(['pid','exe']):
     if child.pid!=process.pid and child.info['exe'] and Path(child.info['exe']).resolve()==exe.resolve():children[child.pid]=child
    if process.poll()is not None:break
    time.sleep(.02)
   assert process.wait(timeout=5)==0
   for child in psutil.process_iter(['pid','exe']):
    if child.pid!=process.pid and child.info['exe'] and Path(child.info['exe']).resolve()==exe.resolve():children[child.pid]=child
   # The restarted process remains our child even after its parent exits.
   processes.extend(children.values())
   restarted=[x for x in children.values()if x.is_running() and Path(x.exe()).resolve()==exe.resolve()]
   assert restarted,'The updated game was not restarted'
   digest=hashlib.sha256(exe.read_bytes()).hexdigest();assert digest!=original_hash
   reference=next(x for x in (ROOT/'Build/updater-tests').glob('apply-v1.2.2-*/Catherine.exe') if x.stat().st_size>1000000)
   assert digest==hashlib.sha256(reference.read_bytes()).hexdigest()
   assert(a.out/'version.txt').read_text().strip()=='1.2.2'
   assert(a.out/'Russian.pak').read_bytes()==b'optional translation sentinel'
   assert(a.out/'catherine-settings.ini').read_bytes()==settings
   assert(a.out/'save-sentinel.dat').read_bytes()==b'preserve this save'
   (a.out/'result.json').write_text(json.dumps(dict(passed=True,release='v1.2.2',decline_preserved_build=True,real_release_applied=True,restarted=True,preserved_optional_pack_settings_save=True,exe_sha256=digest),indent=2))
 finally:
  for process in processes[::-1]:
   try:
    for child in process.children(recursive=True):child.kill()
    if process.is_running():process.kill()
   except psutil.Error:pass
else:
 out=Path(tempfile.mkdtemp(prefix='native-updater-',dir=ROOT/'Build'))
 parent(False,[sys.executable,str(Path(__file__).resolve()),'--driver','--out',str(out)])
 print((out/'result.json').read_text());print('Isolated fixture:',out)
