"""Exercise translated native Config pages at both ultrawide ratios, privately."""
from pathlib import Path
import argparse,concurrent.futures,configparser,contextlib,json,msvcrt,queue,subprocess,sys,threading,time
R=Path(__file__).resolve().parents[2];B=R/'Build'
a=None
startup_lock=threading.Lock()
@contextlib.contextmanager
def native_startup():
 with startup_lock:
  with (B/'ultrawide/qa-startup.lock').open('a+b')as lock:
   lock.write(b'0');lock.flush();lock.seek(0)
   while True:
    try:msvcrt.locking(lock.fileno(),msvcrt.LK_NBLCK,1);break
    except OSError:time.sleep(.1)
   try:yield
   finally:lock.seek(0);msvcrt.locking(lock.fileno(),msvcrt.LK_UNLCK,1)
catalog=json.loads((R/'Source/resources/pc-localization.json').read_text(encoding='utf-8'))['strings']
class Session:
 def __init__(self,language,level=None,p2=False,settings_from=None,tag_suffix="",renderer_env=(),fresh_save=False,save_from=None,version_from=None):
  self.language=language;self.tag=a.prefix+'-'+language+tag_suffix;self.folder=B/'ultrawide'/self.tag;self.rows=[];self.queue=queue.Queue()
  extras=[]
  if getattr(a,"russian_pak",None):extras += ["--optional-russian",str(a.russian_pak)]
  if getattr(a,"assets_pak",None):extras += ["--assets-pak",str(a.assets_pak)]
  if fresh_save:extras+=['--fresh-save']
  if save_from:extras+=['--save-from',str(save_from)]
  if level:extras+=['--level',str(level)]
  if p2:extras+=['--p2']
  if version_from:extras+=['--version-from',str(version_from)]
  if settings_from:extras+=['--settings-from',str(settings_from)]
  for value in renderer_env:extras += ["--renderer-env",value]
  with native_startup():
   self.child=subprocess.Popen([sys.executable,str(R/'Source/tools/ultrawide_session.py'),'--tag',self.tag,'--exe',a.exe,'--text-language',language,'--aspect','16:9','--fps','60']+extras,cwd=R,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,encoding='utf-8',bufsize=1,creationflags=subprocess.CREATE_NO_WINDOW)
   def reader():
    for line in self.child.stdout:
     try:self.queue.put(json.loads(line))
     except json.JSONDecodeError:pass
    self.queue.put({'eof':True})
   threading.Thread(target=reader,daemon=True).start()
   self.receive(80)
 def receive(self,timeout=100):
  v=self.queue.get(timeout=timeout);assert not v.get('eof'),('session closed',self.tag);assert 'error'not in v,(self.tag,v);self.state=v.get('state',v.get('capture',{}).get('state',{}));return v
 def send(self,op,**kw):
  self.child.stdin.write(json.dumps(dict(op=op,**kw))+'\n');self.child.stdin.flush();return self.receive()
 def point(self,x,y,click=False):return self.send('pointer',x=x,y=y,click=click)
 def key(self,key):return self.send('key',key=key,hold=.07,delay=.7)
 def cap(self,label):
  v=self.send('capture',label=label)['capture'];self.rows.append(v);print(self.language,label,flush=True);return v
 def translated(self,key):return key if self.language=='en' else catalog[key][self.language]
 def tab(self,target):
  self.send('state')
  if not self.state.get('config'):
   self.point(300,650,True);self.send('wait',seconds=1.5)
  for unused in range(8):
   if self.state.get('config',{}).get('tab')==target:return
   self.point(900,100,True);self.send('wait',seconds=.8)
  raise AssertionError(('tab',target,self.state))
 def answer(self,yes):
  for unused in range(15):
   self.send('state');q=self.state.get('question',{})
   if q.get('phase')==4 and q.get('age',15)>=15 and not q.get('confirmed',0):break
   self.send('wait',seconds=.2)
  assert q.get('phase')==4 and q.get('age',15)>=15 and not q.get('confirmed',0),('question not ready',self.state)
  self.point(965,round((191+q['base']+23*(0 if yes else 1)+19)*1.5),True);self.send('wait',seconds=1)
 def close(self):
  if self.child.poll()is None:
   self.child.stdin.write('{"op":"close"}\n');self.child.stdin.flush();self.child.wait(timeout=25)
  assert self.child.returncode==0
  assert json.loads((self.folder/'validation.json').read_text())['user_data_unchanged']
 def run(self):
  try:
   self.send('skip_startup')
   for aspect,width in [('21',1680),('32',2560)]:
    self.send('resize',width=width,height=720);self.cap('main'+aspect)
    self.point(300,800,True);self.send('wait',seconds=1);self.cap('exit-question'+aspect);self.answer(False)
    self.point(300,650,True);self.send('wait',seconds=1.5);assert self.state.get('config'),self.state
    for page in [1,2,3,4,0]:
     self.tab(page);v=self.cap('config'+str(page)+'-'+aspect)
     assert v['state'].get('config',{}).get('tab')==page
     if page==1:
      texts=v['state']['config']['pc_text'];assert texts['0']==self.translated('Frame-rate Limit'),texts
     if page==2:
      self.point(400,822,True);self.send('wait',seconds=.6)
      assert self.state.get('bindings_ui',[0])[0],self.state
      self.cap('bindings-top'+aspect)
      self.point(950,820,True);self.point(1810,820,True);self.cap('bindings-bottom'+aspect)
      self.key(16);assert not self.state.get('bindings_ui',[0])[0],self.state
     if page==4:
      texts=v['state']['config']['pc_text'];assert texts['60']==self.translated('Text Language'),texts
      for i in range(5):
       self.point(760+190*i,510,True);self.send('wait',seconds=.2)
       assert self.state.get('config',{}).get('row')==1,self.state
      original=['en','fr','de','it','es'].index(self.language);self.point(760+190*original,510,True)
      self.cap('audio-selected'+aspect)
      self.key(37);self.key(39);self.cap('audio-keyboard'+aspect)
      # Save through the native footer, then verify the actual written preference.
      self.point(1750,1000,True);self.send('wait',seconds=.8);self.cap('save-question'+aspect);self.answer(True)
      ini=configparser.ConfigParser();ini.read(self.folder/'catherine-settings.ini',encoding='utf-8');assert ini['Catherine']['TextLanguage']==self.language,dict(ini['Catherine'])
    self.key(16);self.send('wait',seconds=.7);self.answer(True);self.send('wait',seconds=1)
    assert not self.state.get('config'),self.state
   report=dict(passed=True,language=self.language,exe_sha256=__import__('hashlib').sha256((self.folder/'Catherine.exe').read_bytes()).hexdigest(),ratios=['21:9','32:9'],captures=len(self.rows),config_pages=[0,1,2,3,4],bindings_top_and_bottom=True,audio_mouse_all_choices=True,audio_keyboard=True,settings_saved=True)
   (self.folder/'localized-ui-result.json').write_text(json.dumps(report,indent=2));return report
  finally:self.close()
def run(language):
 time.sleep(['en','fr','de','it','es'].index(language)*.3)
 return Session(language).run()
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--languages',default='en,fr,de,it,es');p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--jobs',type=int,default=1);a=p.parse_args()
 with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs)as pool:results=list(pool.map(run,a.languages.split(',')))
 (B/'diff-language-support'/(a.prefix+'-result.json')).write_text(json.dumps(dict(passed=True,samples=results),indent=2));print('LOCALIZED UI INTERACTIONS PASSED',flush=True)
