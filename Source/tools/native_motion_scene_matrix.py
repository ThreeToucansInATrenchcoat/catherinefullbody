"""Observe actor families and native activity across every campaign puzzle floor.

This is a coverage-discovery pass, not a claim that loading/observing a floor
validates every action, boss phase or its timing.
"""
from pathlib import Path
from types import SimpleNamespace
from functools import lru_cache
import argparse
import collections
import ctypes as C
import json
import re
import struct
import time
import test_localized_ui as ui
import ultrawide_game_check as q

ROOT=Path(__file__).resolve().parents[2]

def observe(args,fps,targets):
    out=ROOT/'Build/native-motion';out.mkdir(parents=True,exist_ok=True)
    ini=out/f'scenes-{fps}.ini'
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
                   f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
                   'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    mode='0' if fps==30 else '1'
    flags=[f'{name}={mode}' for name in ('CATHERINE_NATIVE_WALK','CATHERINE_NATIVE_CAMERA',
            'CATHERINE_NATIVE_BLOCKS','CATHERINE_DIRECT_CHARACTERS','CATHERINE_DIRECT_PLAYER')]
    ui.a=SimpleNamespace(prefix=f'beta-scenes-{fps}-{time.time_ns()}',exe=str(args.exe),assets_pak=args.assets_pak)
    session=ui.Session('en',level=targets[0]['id'],settings_from=ini,renderer_env=flags)
    probe=pad=None;results=[]
    try:
        session.send('wait_ready',target=targets[0]['id'])
        probe=q.Probe(session.state['pid'],session.folder/'Catherine.map');pad=q.Pad(session.state['pid'])
        text=(session.folder/'Catherine.map').read_text()
        preferred=int(re.search(r'Preferred load address is ([0-9A-Fa-f]+)',text)[1],16)
        modules=(C.c_void_p*1024)();needed=C.c_ulong()
        assert q.k.K32EnumProcessModules(probe.handle,modules,C.sizeof(modules),C.byref(needed))
        base=modules[0]
        @lru_cache(None)
        def symbol(name):return base+int(next(l for l in text.splitlines()if ' '+name+' 'in l).split()[2],16)-preferred
        counters=('native_walk_updates','native_camera_updates','native_block_phase_updates',
                  'native_block_fall_updates','direct_character_updates')
        def values():return {name:probe.q(symbol(name))for name in counters}
        def inventory():
            found=collections.Counter();manager=probe.q(symbol('qa_fall_manager'))
            if not manager:return found
            collection=probe.q(manager+8)
            for kind in range(20):
                node=probe.q(collection+8+kind*32);seen=set()
                while node and node not in seen and len(seen)<4096:
                    seen.add(node)
                    try:
                        actor=probe.q(node+0x18);vt=probe.q(actor)
                        if 0x7000000000<=vt<0x7001000000:found[(kind,hex(vt))]+=1
                        node=probe.q(node+0x30)
                    except OSError:break
            return found
        for index,target in enumerate(targets):
            row={'id':target['id'],'label':target['label'],'fps':fps,'status':'pending'}
            try:
                if index:session.send('load',target=target['id'],delay=1,ready=True)
                session.send('wait',seconds=2)
                before=values();families=inventory();start=time.monotonic()
                player=probe.q(probe.q(0x7000ccadf0));model=probe.q(player+0x20)
                origin=struct.unpack('<3f',probe.read(model+0x5d0,12))
                states=set();positions=set();last_confirm=0
                C.memmove(pad.data,struct.pack('<QiiiiII',128,0,0,0,0,2,0),32)
                time.sleep(.1);C.memset(pad.data,0,40)
                # Accept the native Start Autoplay question, then advance any
                # tutorial dialogue encountered during this discovery window.
                time.sleep(.3)
                C.memmove(pad.data,struct.pack('<QiiiiII',2,0,0,0,0,2,0),32)
                time.sleep(.08);C.memset(pad.data,0,40)
                while time.monotonic()-start<args.seconds:
                    if time.monotonic()-last_confirm>1.5:
                        C.memmove(pad.data,struct.pack('<QiiiiII',2,0,0,0,0,2,0),32)
                        time.sleep(.04);C.memset(pad.data,0,40);last_confirm=time.monotonic()
                    states.add(struct.unpack('<I',probe.read(player+0x18c,4))[0]&0x7fffffff)
                    positions.add(struct.unpack('<3f',probe.read(model+0x5d0,12)))
                    time.sleep(.04)
                    families |= inventory()
                C.memset(pad.data,0,40)
                after=values();session.cap(str(target['id']))
                moved=len(positions)>1
                row.update(status='active observation; action/phase timing still pending' if moved else 'no player movement observed; follow-up required',
                    seconds=time.monotonic()-start,
                    player_origin=origin,player_positions=len(positions),player_states=sorted(states),
                    counters={name:after[name]-before[name]for name in counters},
                    actor_families=[{'kind':k,'vtable':vt,'maximum_count':n}for (k,vt),n in sorted(families.items())])
            except Exception as error:
                C.memset(pad.data,0,40);row.update(status='observation failed',error=repr(error))
            results.append(row)
            (out/f'scene-matrix-{fps}.json').write_text(json.dumps({'qa':str(session.folder),'results':results},indent=2))
            print(json.dumps(row),flush=True)
        return results
    finally:
        if pad:pad.close()
        if probe:probe.close()
        session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe')
    parser.add_argument('--fps',default='30,240')
    parser.add_argument('--levels',default='all')
    parser.add_argument('--seconds',type=float,default=10)
    args=parser.parse_args()
    from native_motion_inventory import inventory
    targets=[r for r in inventory()['destinations']if r['kind']==1]
    if args.levels!='all':
        requested=set(map(int,args.levels.split(',')));targets=[r for r in targets if r['id']in requested]
    assert targets
    for fps in map(int,args.fps.split(',')):observe(args,fps,targets)
