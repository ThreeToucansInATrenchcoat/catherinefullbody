"""Check the graphics tab and three mode choices through private native input."""
from pathlib import Path
from types import SimpleNamespace
import argparse,json
from PIL import Image
import test_localized_ui as ui

p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
s=ui.Session('en');rows=[]
def tab(label,expected):
    s.send('state');actual=s.state.get('config',{}).get('tab');rows.append(dict(label=label,tab=actual));assert actual==expected,(label,expected,s.state)
try:
    s.send('skip_startup');s.tab(1);s.cap('display-mode-windowed')
    for expected,label in [('Borderless','borderless'),('Exclusive Fullscreen','exclusive'),('Windowed','windowed')]:
        s.point(800,315,True);s.send('wait',seconds=.3);s.send('state')
        assert s.state['config']['pc_text'].get('3')==expected,(expected,s.state)
        if label=='exclusive':s.cap('exclusive-mode-choice')
    s.point(900,100,True);s.send('wait',seconds=.9);tab('after-display',3)
    assert s.state['config']['pc_text'].get('79')=='Adv. Graphics',s.state
    s.cap('advanced-display-empty')
    assert s.state['config']['pc_text']['0']=='Anisotropic Filtering',s.state
    for key in [40,38,37,39]:
        s.key(key);tab('empty-key-'+str(key),3)
        assert s.state['config']['selected_tab']==4 and s.state['config']['native_row']==0,s.state
    s.point(650,450,True);assert not s.state['bindings_ui'][0]
    s.key(69);tab('keyboard-next-control',2);s.cap('control-heading-centred')
    s.key(81);tab('keyboard-back-advanced',3)
    s.send('pad',buttons=1<<7);tab('controller-next-control',2)
    s.send('pad',buttons=1<<6);tab('controller-back-advanced',3)
    s.key(32);assert s.state.get('question'),s.state;s.answer(False);tab('save-no-stays-advanced',3)
    s.point(430,100,True);s.send('wait',seconds=.9);tab('mouse-back-display',1);s.cap('display-heading-centred')
    def heading_bounds(name):
        im=Image.open(s.folder/(name+'.png')).convert('RGB')
        points=[(x,y)for y in range(30,130)for x in range(320,820)
                if (lambda p:p[0]>150 and p[1]>150 and p[2]<100)(im.getpixel((x,y)))]
        assert points,name
        return [min(x for x,y in points),min(y for x,y in points),max(x for x,y in points),max(y for x,y in points)]
    advanced=heading_bounds('advanced-display-empty');display=heading_bounds('display-heading-centred')
    assert abs((advanced[0]+advanced[2]-display[0]-display[2])/2)<=8,(advanced,display)
    assert abs((advanced[3]-advanced[1])-(display[3]-display[1]))<=6,(advanced,display)
    assert abs(advanced[1]-display[1])<=4 and advanced[3]<90 and advanced[2]<650,(advanced,display)
    rows.append(dict(label='heading-size-and-centring',advanced=advanced,display=display))
    s.key(16);s.answer(True)
    assert not(s.folder/'catherine-error.log').exists(),s.folder
    (s.folder/'advanced-display-result.json').write_text(json.dumps(dict(passed=True,checks=rows,captures=s.rows),indent=2))
finally:s.close()
