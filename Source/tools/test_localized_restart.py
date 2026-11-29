"""Verify translated binding targets and immediate native language changes and saved cold-boot preferences."""
from types import SimpleNamespace
from pathlib import Path
import argparse,configparser,hashlib,json
import numpy as np
from PIL import Image
import test_localized_ui as ui

def bars(c):
 rgb=np.asarray(Image.open(c['image']).convert('RGB'));h,w=rgb.shape[:2];margin=(w-round(h*16/9))//2
 assert margin>0 and not rgb[:,:margin].any() and not rgb[:,w-margin:].any(),c['image']

def footer(language):
 s=ui.Session(language)
 try:
  s.send('skip_startup');s.send('resize',width=2560,height=720);bars(s.cap('main32'))
  s.tab(2);s.point(400,790,True);s.send('wait',seconds=.6)
  c=s.cap('bindings32');f=c['state']['bindings_footer'];left=f['left'];right=f['right']
  assert 0<left[2]<right[2]<left[0]<right[0]<left[1]<right[1]<1920,f
  for x in [left[1]+2,right[1]-2]:
   s.point(round(x),1000,True);s.send('wait',seconds=.5)
   assert s.state.get('question',{}).get('phase')==4,s.state
   s.answer(False);assert s.state['bindings_ui'][0],s.state
  s.point(round((left[2]+right[2])/2),1000,True);assert s.state['bindings_ui'][0],s.state
  s.cap('defaults-hover32')
  s.point(round(left[0]+2),1000,True);s.send('wait',seconds=.5)
  if s.state['bindings_ui'][0]:s.answer(True)
  assert not s.state['bindings_ui'][0],s.state
  report=dict(passed=True,language=language,footer=f,confirm_edges_clicked=True,defaults_clicked=True,discard_clicked=True,black_margins=True)
  (s.folder/'footer-result.json').write_text(json.dumps(report,indent=2));return report
 finally:s.close()

def restart():
 ui.a.prefix+='-save'
 s=ui.Session('en')
 try:
  s.send('skip_startup');s.tab(4);s.point(950,510,True)
  assert s.state['config']['pc_text']['60']=='Text Language',s.state
  s.point(1750,1000,True);s.send('wait',seconds=.6);s.answer(True)
  ini=configparser.ConfigParser();ini.read(s.folder/'catherine-settings.ini',encoding='utf-8');assert ini['Catherine']['TextLanguage']=='fr'
  saved=s.folder/'catherine-settings.ini';s.tab(4);c=s.cap('french-immediately')
  assert c['state']['config']['pc_text']['60']==ui.catalog['Text Language']['fr'],c['state']
 finally:s.close()
 # Also exercise the authored picture with the native MSAA 8x target.
 ini['Catherine']['AntiAliasing']='8';source=ui.B/'diff-language-support'/'restart-fr-msaa.ini'
 with source.open('w',encoding='utf-8')as out:ini.write(out)
 ui.a.prefix+='-cold'
 s=ui.Session('en',settings_from=source)
 try:
  s.send('skip_startup')
  for suffix,width in [('21',1680),('32',2560)]:
   s.send('resize',width=width,height=720);bars(s.cap('french-msaa-main'+suffix))
   s.tab(4);c=s.cap('french-msaa-audio'+suffix);bars(c)
   assert c['state']['config']['pc_text']['60']==ui.catalog['Text Language']['fr'],c['state']
   s.key(16);s.answer(True)
  report=dict(passed=True,saved_via_native_ui=True,immediate_language=True,restart_required=False,cold_boot_language='fr',msaa=8,black_margins_both_ratios=True,exe_sha256=hashlib.sha256((s.folder/'Catherine.exe').read_bytes()).hexdigest())
  (s.folder/'restart-result.json').write_text(json.dumps(report,indent=2));return report
 finally:s.close()

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--languages',default='en,fr,de,it,es');p.add_argument('--restart-only',action='store_true');a=p.parse_args();ui.a=SimpleNamespace(prefix=a.prefix,exe=a.exe)
 results=[]if a.restart_only else[footer(l)for l in a.languages.split(',')];r=restart()
 (ui.B/'diff-language-support'/(a.prefix+'-result.json')).write_text(json.dumps(dict(passed=True,footers=results,restart=r),indent=2));print('LOCALIZED FOOTERS AND COLD RESTART PASSED',flush=True)
