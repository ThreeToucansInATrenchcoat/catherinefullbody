"""Check that language drafts apply only after confirmed Save Settings."""
from types import SimpleNamespace
import argparse,configparser,hashlib,json
import test_localized_ui as u

def main():
 p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--languages',default='fr,de,it,es,en');a=p.parse_args();u.a=SimpleNamespace(prefix=a.prefix,exe=a.exe)
 s=u.Session('en');active='en'
 def label(language):return 'Text Language'if language in ('en','inu')else u.catalog['Text Language'][language]
 def saved():
  ini=configparser.ConfigParser();ini.read(s.folder/'catherine-settings.ini',encoding='utf-8');return ini['Catherine']['TextLanguage']
 try:
  s.send('skip_startup')
  for target in a.languages.split(','):
   s.tab(4);index=['en','fr','de','it','es','inu'].index(target);s.point(760+160*index,510,True);s.send('wait',seconds=.5)
   for suffix,width in [('21',1680),('32',2560)]:
    s.send('resize',width=width,height=720);c=s.cap(target+'-pending'+suffix)
    assert c['state']['config']['pc_text']['60']==label(active),c['state']
    assert saved()==active
    assert all(c['state']['config']['pc_text'][str(67+i)]=='/'for i in range(4))
    s.key(32);s.cap(target+'-confirmation-before-apply'+suffix)
    assert s.state['config']['pc_text']['60']==label(active),s.state
    s.answer(False);assert s.state['config']['pc_text']['60']==label(active),s.state
    assert saved()==active
   s.key(32);s.answer(True);s.send('wait',seconds=1);s.cap(target+'-piano-after-apply32');active=target
   assert saved()==target
   for suffix,width in [('32',2560),('21',1680)]:
    s.send('resize',width=width,height=720);s.tab(4);c=s.cap(target+'-applied'+suffix)
    assert c['state']['config']['pc_text']['60']==label(target),c['state']
  s.point(760+160*((['en','fr','de','it','es','inu'].index(active)+1)%5),510,True)
  s.key(16);s.answer(True);s.tab(4);c=s.cap('discarded-pending-language')
  assert c['state']['config']['pc_text']['60']==label(active) and saved()==active,c['state']
  result=dict(passed=True,exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest(),captures=s.rows,languages=a.languages.split(','),ratios=['21:9','32:9'],selection_is_pending=True,rejected_confirmation_does_not_apply=True,confirmed_save_applies_without_restart=True,discard_does_not_apply=True,separators=True)
  (u.B/'apply-language'/(a.prefix+'-result.json')).write_text(json.dumps(result,indent=2))
 finally:s.close()
if __name__=='__main__':main()
