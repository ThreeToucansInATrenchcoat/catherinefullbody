"""Verify the real game owns setup, opens no child helper and creates no setup cache."""
from pathlib import Path
import argparse,ctypes as C,json,os,subprocess,sys,tempfile,time,traceback
from ctypes import wintypes as W
import psutil
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'Source/tools'))
from test_asset_setup_clean_install import parent,windows,u
parser=argparse.ArgumentParser();parser.add_argument('--exe',type=Path,default=ROOT/'Build/catherine1.exe');parser.add_argument('--driver',action='store_true');parser.add_argument('--out',type=Path);args=parser.parse_args()
if args.driver:
 sys.excepthook=lambda t,v,tb:(args.out/'failure.txt').write_text(''.join(traceback.format_exception(t,v,tb)))
 env={k:v for k,v in os.environ.items()if not k.startswith(('CATHERINE_','NX_','RECOMPLAUNCHER_','DOTNET_'))}
 env["CATHERINE_SKIP_UPDATE_CHECK"]="1"
 env.update(RECOMPLAUNCHER_DATA=str(args.out),LOCALAPPDATA=str(args.out/'LocalAppData'),TEMP=str(args.out/'Temp'),TMP=str(args.out/'Temp'));(args.out/'Temp').mkdir()
 with (args.out/'game.log').open('wb')as log:
  p=subprocess.Popen([str(args.exe)],cwd=args.out,env=env,stdout=log,stderr=subprocess.STDOUT);process=psutil.Process(p.pid);children=set()
  try:
   until=time.monotonic()+20
   while time.monotonic()<until:
    assert p.poll()is None,(args.out/'game.log').read_text(errors='replace')[-1000:]
    children.update((c.pid,c.name())for c in process.children(recursive=True))
    found=[w for w in windows()if w['pid']==p.pid and w['cls']=='CatherineNativeSetup'and w['visible']]
    if found:break
    time.sleep(.05)
   else:raise AssertionError('No setup window in game process')
   hwnd=found[0]['hwnd'];first=u.GetDlgItem(hwnd,100);second=u.GetDlgItem(hwnd,101);assert first and second
   u.SendMessageW(second,0x201,1,0x00320032);u.SendMessageW(second,0x202,0,0x00320032);time.sleep(.5)
   assert any(c['text']=='Open Folder'and c['visible']for c in windows(hwnd))
   u.PostMessageW(hwnd,0x111,401,u.GetDlgItem(hwnd,401));time.sleep(.1);u.SendMessageW(first,0x201,1,0x00320032);u.SendMessageW(first,0x202,0,0x00320032);time.sleep(.5)
   assert u.IsWindowEnabled(u.GetDlgItem(hwnd,300))and not u.IsWindowEnabled(u.GetDlgItem(hwnd,301))and not u.IsWindowEnabled(u.GetDlgItem(hwnd,302))
   assert not u.IsWindowVisible(u.GetDlgItem(hwnd,202)) and not u.IsWindowVisible(u.GetDlgItem(hwnd,302))
   children.update((c.pid,c.name())for c in process.children(recursive=True));u.PostMessageW(hwnd,0x10,0,0);assert p.wait(timeout=15)==0
   assert not children,children
   assert not any(x.is_dir()and x.name.lower()in ['cache','assettools','catherineassettools','dotnet-bundle']for x in args.out.rglob('*'))
   assert not any(x.suffix.lower()in ['.exe','.dll']for x in args.out.rglob('*'))
   (args.out/'result.json').write_text(json.dumps(dict(passed=True,same_process=True,child_processes=0,setup_cache_created=False,navigation=True,phased_inputs=True,quiet_close=True),indent=2))
  finally:
   if p.poll()is None:p.terminate();p.wait()
else:
 out=Path(tempfile.mkdtemp(prefix='native-process-',dir=ROOT/'Build/asset-setup'))
 parent(False,[sys.executable,str(Path(__file__).resolve()),'--driver','--exe',str(args.exe.resolve()),'--out',str(out)])
 print((out/'result.json').read_text())
