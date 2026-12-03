"""Verify all nine rows, choices and help in every supported asset profile."""
from pathlib import Path
from types import SimpleNamespace
import argparse,concurrent.futures,json,subprocess,sys
import test_localized_ui as ui
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');p.add_argument('--languages',default='en,fr,de,it,es,ja,zh-TW,ko');p.add_argument('--jobs',type=int,default=2);a=p.parse_args()
languages=a.languages.split(',')
if len(languages)>1:
    def run(language):
        command=[sys.executable,__file__,'--prefix',a.prefix,'--exe',a.exe,'--languages',language]
        subprocess.run(command,cwd=ui.R,check=True);return language
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs)as pool:checked=list(pool.map(run,languages))
    (ui.B/'graphics-settings/languages-result.json').write_text(json.dumps(dict(passed=True,languages=checked),indent=2));raise SystemExit(0)
language=languages[0];regional=language in ['ja','zh-TW','ko']
pak=ui.B/'Japanese/assets-jpn.pak'if language=='ja'else ui.B/'Asian/assets-asian.pak'if regional else None
ui.a=SimpleNamespace(prefix=a.prefix+'-'+language,exe=a.exe,assets_pak=pak)
ini=ui.B/'graphics-settings'/('language-'+language+'.ini');ini.write_text('[Catherine]\nVersion=7\nTextLanguage='+language+'\nFps=60\nFullscreen=0\nWindowHeight=720\nInternalUpscaling=0\nP1Device=keyboard\n')
s=ui.Session('en'if regional else language,settings_from=ini)
translated=lambda text:text if language=='en'else ui.catalog[text][language]
try:
    s.send('skip_startup');s.tab(1);assert s.state['config']['pc_text']['6']==translated('VSync'),s.state
    s.cap('display-vsync-'+language);s.tab(3)
    labels=['Anisotropic Filtering','Anti-aliasing','Depth of Field Quality','Distortion Filter','FMV Interpolation','Internal Resolution','Shadow Filtering','Shadow Resolution','Supersampling']
    assert [s.state['config']['pc_text'][str(2*i)]for i in range(9)]==[translated(x)for x in labels],s.state
    assert s.state['config']['pc_text']['79']==('Adv. Graphics' if regional else translated('Adv. Graphics')),s.state
    assert s.state['config']['pc_text']['71']==translated('Confirm to apply changes, then choose whether to keep them.'),s.state
    s.cap('advanced-nine-'+language)
    s.point(1100,796);s.key(40)
    assert s.state['config']['pc_text']['70']==translated('Renders twice the width and height, then downsamples.'),s.state
    s.cap('advanced-bottom-help-'+language)
    assert not(s.folder/'catherine-error.log').exists(),s.folder
    (s.folder/'graphics-language-result.json').write_text(json.dumps(dict(passed=True,language=language,labels=[translated(x)for x in labels],captures=s.rows),ensure_ascii=False,indent=2),encoding='utf-8')
finally:s.close()
