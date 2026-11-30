"""Exercise Chinese/Korean native menus and live switching using private game data."""
from pathlib import Path
from types import SimpleNamespace
import argparse,configparser,hashlib,json,concurrent.futures
import test_localized_ui as u
R=u.R;D=u.B/'asian-compatibility';NativeSession=u.Session

def start(language,suffix='',**kwargs):
 ini=D/(a.prefix+'-'+language+'.ini')
 ini.write_text('[Catherine]\nVersion=7\nTextLanguage='+language+'\nFps=60\nWindowHeight=720\nFullscreen=0\nInternalUpscaling=0\nAntiAliasing=0\ndevmenu=true\nP1Device=keyboard\nMovieInterpolation=0\n',encoding='utf-8')
 return NativeSession('en',settings_from=ini,tag_suffix='-'+language+suffix+kwargs.pop('tag_suffix',''),**kwargs)

def text(s,key):return s.state['config']['pc_text'][str(key)]
def saved(s):
 c=configparser.ConfigParser();c.read(s.folder/'catherine-settings.ini',encoding='utf-8');return c['Catherine']['TextLanguage']
def expected(language,key):return u.catalog[key][language]
def save(s):
 s.point(1750,1000,True);s.send('wait',seconds=.8);s.answer(True);s.send('wait',seconds=1)
def select(s,language):s.point(760+(420 if language=='ko'else 0),510,True);s.send('wait',seconds=.3)
def report(s,**extra):return dict(passed=True,exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),fixtures=[str(s.folder)],captures=s.rows,**extra)

def ui():
 s=start('zh-TW');active='zh-TW'
 try:
  s.send('skip_startup')
  for language in ['zh-TW','ko','zh-TW']:
   s.tab(4)
   if language!=active:
    select(s,language)
    assert text(s,60)==expected(active,'Text Language') and saved(s)==active
    s.cap(language+'-pending');s.point(1750,1000,True);s.send('wait',seconds=.8);s.cap(language+'-confirmation');s.answer(False)
    assert text(s,60)==expected(active,'Text Language') and saved(s)==active
    save(s);active=language;s.tab(4)
    assert text(s,60)==expected(active,'Text Language') and saved(s)==active
   for aspect,width in [('16',1280),('21',1680),('32',2560)]:
    s.send('resize',width=width,height=720)
    for page in [1,2,3,4,0]:
     s.tab(page);s.cap(language+'-config'+str(page)+'-'+aspect)
     if page==1:assert text(s,0)==expected(active,'Frame-rate Limit')
     if page==2:
      s.point(400,822,True);s.send('wait',seconds=.6);assert s.state.get('bindings_ui',[0])[0]
      s.cap(language+'-bindings-top'+aspect);s.point(950,820,True);s.point(1810,820,True);s.cap(language+'-bindings-bottom'+aspect);s.key(16)
     if page==4:assert text(s,60)==expected(active,'Text Language')
    s.key(16);s.send('wait',seconds=.6);s.answer(True);s.send('wait',seconds=1);s.cap(language+'-piano'+aspect)
   if language=='ko':
    # Copy exactly the settings written by the native Save confirmation.
    cold=D/(a.prefix+'-saved-korean.ini');cold.write_bytes((s.folder/'catherine-settings.ini').read_bytes())
  s.tab(4);select(s,'ko');s.key(16);s.answer(True);s.tab(4)
  assert text(s,60)==expected('zh-TW','Text Language') and saved(s)=='zh-TW';s.cap('discarded-korean')
  r=report(s,kind='ui',native_save_applies_without_restart=True,rejected_save_does_not_apply=True,discard_does_not_apply=True,ratios=['16:9','21:9','32:9'],cold_settings=str(cold))
 finally:s.close()
 cold_s=u.Session('en',settings_from=cold,tag_suffix='-cold-ko')
 try:
  cold_s.send('skip_startup');cold_s.tab(4);cold_s.cap('korean-cold-audio');assert text(cold_s,60)==expected('ko','Text Language') and saved(cold_s)=='ko'
  r['cold_boot']=report(cold_s,kind='cold-boot')
 finally:cold_s.close()
 return r

def world(language,kind):
 # The existing world workflow uses fresh processes for each landing dialogue.
 import test_localized_world as w
 original=u.Session
 def regional(_language,**kwargs):return start(language,'-'+kind,**kwargs)
 u.Session=regional
 try:
  result=w.run(('en',kind));result['language']=language;return result
 finally:u.Session=original

def puzzle_switch():
 s=start('zh-TW','-puzzle-switch',level=10503)
 try:
  s.send('wait_ready',target=10503);s.send('resize',width=2560,height=720);s.cap('chinese-gameplay32');s.send('pause',label='chinese-pause32')
  # Native Config is the third pause row.
  s.key(83);s.key(83);s.key(32);s.send('wait',seconds=1);assert s.state.get('config'),s.state
  s.tab(4);s.cap('chinese-pause-audio32');select(s,'ko');save(s);s.send('wait',seconds=2);s.cap('korean-pause32')
  assert saved(s)=='ko'
  s.key(27);s.cap('korean-gameplay32');s.send('pause',label='korean-reopened-pause32');s.key(27)
  return report(s,kind='resident-puzzle-switch',saved_language='ko')
 finally:s.close()

def main():
 global a
 p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--kind',choices=['ui','puzzle-switch','puzzle','landing','tutorial'],required=True);p.add_argument('--language',choices=['zh-TW','ko'],default='zh-TW');a=p.parse_args()
 u.a=SimpleNamespace(prefix=a.prefix,exe=a.exe,assets_pak=D/'install/assets-asian.pak')
 if a.kind=='ui':r=ui()
 elif a.kind=='puzzle-switch':r=puzzle_switch()
 else:r=world(a.language,a.kind)
 (D/(a.prefix+'-result.json')).write_text(json.dumps(r,ensure_ascii=False,indent=2),encoding='utf-8');print('ASIAN NATIVE CHECK PASSED',a.kind,flush=True)
if __name__=='__main__':main()
