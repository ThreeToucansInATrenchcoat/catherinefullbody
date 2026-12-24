"""Actual Linux helper protocol with disposable bad inputs and a mock OS picker."""
from pathlib import Path
import os,subprocess,tempfile,queue,threading,sys
root=Path(__file__).resolve().parents[2]
exe=Path(sys.argv[1]) if len(sys.argv)>1 else root/'Build/asset-setup-linux/embedded/CatherineAssetSetup'
with tempfile.TemporaryDirectory(prefix='linux-desktop-') as folder:
 d=Path(folder);tools=d/'tools';tools.mkdir();bad=d/'bad.keys';bad.write_text('not a key file')
 empty=d/'empty';empty.mkdir();picker=tools/'kdialog'
 picker.write_text('#!/bin/sh\ncase "$*" in *getopenfilename*) echo "$BAD_KEYS";; *getexistingdirectory*) echo "$EMPTY_FOLDER";; esac\n');picker.chmod(0o755)
 env=dict(os.environ,PATH=str(tools)+os.pathsep+os.environ['PATH'],DISPLAY=':99',BAD_KEYS=str(bad),EMPTY_FOLDER=str(empty))
 log=(d/'stderr.log').open('w')
 p=subprocess.Popen([str(exe),'--root',str(d),'--native-progress'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=log,text=True,env=env)
 lines=queue.Queue()
 def reader():
  for line in p.stdout:lines.put(line.rstrip('\n'))
 threading.Thread(target=reader,daemon=True).start()
 def view(page):
  for _ in range(200):
   line=lines.get(timeout=15)
   if line.startswith('V\t'+str(page)+'\t'):return line.split('\t')
  raise AssertionError('Expected page '+str(page))
 def send(s):p.stdin.write(s+'\n');p.stdin.flush()
 try:
  view(0);send('containers');assert view(1)[2]=='3' # A .nup needs no keys.
  send('browse0');assert view(1)[2]=='3' # Invalid keys keep the update/install locked.
  send('browse1');v=view(1);assert v[2]=='3' and 'key file' in v[3] # Keys are checked again for other files.
  send('back');view(0);send('folders');view(2)
  send('select');view(4);assert (d/'assets-setup-report.txt').is_file()
  send('back');view(0)
  p.stdin.close();assert p.wait(timeout=10)==2
  print('PASS Linux desktop: choice, invalid keys gating, folder error/report, Back and clean close')
 finally:
  if p.poll() is None:p.terminate();p.wait(timeout=10)
  log.close()
