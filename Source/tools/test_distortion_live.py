"""Use the game's own window-setting protocol on a private live landing."""
from pathlib import Path
import argparse,json,re,struct,time
import test_localized_ui as ui
import ultrawide_game_check as q
from graphics_settings_probe import GraphicsProbe,prepare_layout
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('--exe',default='catherine2.exe');a=p.parse_args();ui.a=a
s=ui.Session('en',level=5001);probe=None;report=dict(passed=False)
def images():
    # MSVC's map/weak_ptr layout is checked against its sentinel and live counts.
    text=(s.folder/'Catherine.map').read_text();mapped=lambda line:int(re.match(r'\s*\S+\s+\S+\s+(\w+)',line)[1],16)
    line=next(l for l in text.splitlines()if ' ?g_live_images@'in l)
    runtime=next(l for l in text.splitlines()if ' ?state@?1??runtime@'in l and 'RuntimeSettings'in l)
    head=probe.q(mapped(line)+probe.runtime-mapped(runtime));assert probe.read(head+25,1)[0]==1
    found=[];stack=[probe.q(head+8)];seen=set()
    while stack:
        node=stack.pop()
        if node==head or node in seen:continue
        seen.add(node);assert len(seen)<10000;stack += [probe.q(node),probe.q(node+16)]
        f,w,h=struct.unpack('<3I',probe.read(node+40,12))
        if w!=256 or h!=256 or f not in (0x44,0x48):continue
        image=probe.q(node+80);control=probe.q(node+88)
        if not image or not control or struct.unpack('<i',probe.read(control+8,4))[0]<=0:continue
        if not probe.read(image+64,1)[0]:continue
        source=probe.q(image+72);assert source,'Live toggles require original texture bytes'
        levels=probe.q(source);begin=probe.q(levels);end=probe.q(levels+8);assert end-begin>=65536
        data=probe.read(begin,65536);fingerprint=14695981039346656037
        for b in data:fingerprint=((fingerprint^b)*1099511628211)&((1<<64)-1)
        assert fingerprint==0xff287616207049c3,hex(fingerprint)
        found.append(dict(image=hex(image),enabled=bool(probe.read(image+63,1)[0]),source=hex(source),fingerprint=hex(fingerprint)))
    return found
try:
    s.send('wait_ready',target=5001,seconds=45);s.send('wait',seconds=3)
    probe=GraphicsProbe(s,prepare_layout());hwnd=q.hidden_window(s.state['pid'])
    message=lambda field,change=0:int(q.u.SendMessageW(hwnd,0x8000+101,field,change))
    original=images();assert original and all(i['enabled']for i in original),original;s.cap('distortion-on')
    before=(s.folder/'catherine-settings.ini').read_bytes();version=probe.snapshot()['version']
    assert message(41,1) and message(134,1) # Begin Config, toggle distortion draft.
    assert probe.snapshot()['active']['distortion_filter'] and probe.snapshot()['version']==version
    assert message(38,1) # Same Apply path used by the native Config page.
    for unused in range(80):
        if message(33)==2:break
        s.send('wait',seconds=.2)
    assert message(33)==2
    s.send('wait',seconds=2);disabled=images();assert disabled and all(not i['enabled']for i in disabled),disabled;s.cap('distortion-off-live')
    assert (s.folder/'catherine-settings.ini').read_bytes()==before
    assert message(35,1) # Revert the preview, including the original GPU bytes.
    s.send('wait',seconds=2);restored=images();assert restored and all(i['enabled']for i in restored),restored;s.cap('distortion-restored-live')
    assert message(43,1) and (s.folder/'catherine-settings.ini').read_bytes()==before
    assert not(s.folder/'catherine-error.log').exists(),s.folder
    report.update(passed=True,original=original,disabled=disabled,restored=restored,captures=s.rows)
finally:
    if probe:probe.close()
    (s.folder/'distortion-live-result.json').write_text(json.dumps(report,indent=2));s.close()
