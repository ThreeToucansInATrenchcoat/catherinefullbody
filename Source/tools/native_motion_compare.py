"""Compare real manual puzzle movement against a 30 FPS reference, in private saves."""
from pathlib import Path
from types import SimpleNamespace
import argparse
import ctypes as C
import json
import math
import struct
import time
import test_localized_ui as ui
import ultrawide_game_check as q

ROOT = Path(__file__).resolve().parents[2]

def phases(row):
    samples=row['samples'];out={}
    for state,name in ((0x10001,'turn'),(0x2001,'move')):
        indices=[i for i,s in enumerate(samples)if s['state']==state]
        if indices:
            first,last=indices[0],indices[-1]
            out[name]=samples[min(last+1,len(samples)-1)]['t']-samples[first]['t']
    axis=max(range(3),key=lambda i:abs(row['end'][i]-row['origin'][i]))
    moving=[s for s in samples if .01<abs(s['position'][axis]-row['origin'][axis])<149.99]
    mt=sum(s['t']for s in moving)/len(moving)
    mp=sum(s['position'][axis]for s in moving)/len(moving)
    out['speed']=abs(sum((s['t']-mt)*(s['position'][axis]-mp)for s in moving)
                     /sum((s['t']-mt)**2 for s in moving))
    return out

def validate(results):
    reference=next(r for r in results if r['fps']==30)
    for row in results:
        row['phases']=phases(row)
    for row in results:
        # Compare authored actions separately. Submission latency is intentionally
        # not part of animation timing; each observed boundary can quantize by
        # one 30 Hz tick, plus the asynchronous sampler's small scheduling error.
        for name in ('turn','move'):
            assert abs(row['phases'][name]-reference['phases'][name])<1/30+.012,(name,row['phases'],reference['phases'])
        # The authored move is eased, so its interior fitted slope is not the
        # distance/duration average of 450. Use the observed reference curve.
        speed=reference['phases']['speed']
        assert abs(row['phases']['speed']-speed)<speed*.05,(row['phases'],reference['phases'])
        assert math.dist(row['end'],reference['end'])<.01
        if row['fps']>=120:
            assert row['distinct_moving_positions']>reference['distinct_moving_positions']*2

def run(args, fps):
    folder=ROOT/'Build/native-motion'
    folder.mkdir(parents=True, exist_ok=True)
    ini=folder/f'manual-{fps}.ini'
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
                   f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
                   'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    ui.a=SimpleNamespace(prefix=f'beta-native-manual-{fps}-{time.time_ns()}',
                         exe=str(args.exe), assets_pak=args.assets_pak)
    mode='0' if fps==30 else '1'
    flags=[f'{name}={mode}' for name in ('CATHERINE_NATIVE_WALK','CATHERINE_NATIVE_CAMERA',
            'CATHERINE_NATIVE_BLOCKS','CATHERINE_DIRECT_CHARACTERS','CATHERINE_DIRECT_PLAYER')]
    session=ui.Session('en', level=args.level, settings_from=ini, renderer_env=flags)
    probe=pad=None
    try:
        session.send('wait_ready',target=args.level)
        session.send('wait',seconds=2)
        session.cap('before')
        probe=q.Probe(session.state['pid'],session.folder/'Catherine.map')
        pad=q.Pad(session.state['pid'])
        actor=probe.q(probe.q(0x7000ccadf0));model=probe.q(actor+0x20)
        def state():return struct.unpack('<I',probe.read(actor+0x18c,4))[0]&0x7fffffff
        def position():return struct.unpack('<3f',probe.read(model+0x5d0,12))
        assert state()==0,('Player is not idle',state())
        origin=position();samples=[];start=time.monotonic();released=False;started=False;settled=None
        C.memmove(pad.data,struct.pack('<QiiiiII',1<<12,-32767,0,0,0,2,0),32)
        while time.monotonic()-start<3:
            now=time.monotonic();action=state();xyz=position()
            samples.append({'t':now-start,'state':action,'position':xyz})
            if action in (0x2001,0xc1,0x11,0x4081,0x8081):
                started=True
                if not released:C.memset(pad.data,0,40);released=True
            if started and action==0:
                if settled is None:settled=now
                if now-settled>.1:break
            time.sleep(.001)
        C.memset(pad.data,0,40)
        assert started and settled is not None,('Movement did not finish',samples[-1])
        end=position();distance=math.dist(origin,end)
        assert abs(distance-150)<.01,(fps,origin,end,distance)
        moving=[s for s in samples if math.dist(s['position'],origin)>.001 and math.dist(s['position'],end)>.001]
        turns=[s for s in samples if s['state']==0x10001]
        assert all(math.dist(s['position'],origin)<.001 for s in turns), 'Root moved during turning'
        session.cap('after')
        result={'fps':fps,'level':args.level,'qa':str(session.folder),'manual_input':True,
                'distance':distance,'duration':settled-start,
                'turn_duration':turns[-1]['t']-turns[0]['t'] if turns else 0,
                'distinct_moving_positions':len(set(tuple(s['position'])for s in moving)),
                'origin':origin,'end':end,'samples':samples}
        return result
    finally:
        if pad:pad.close()
        if probe:probe.close()
        session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe')
    parser.add_argument('--level',type=int,default=10202)
    parser.add_argument('--fps',default='30,60,120,240')
    args=parser.parse_args();results=[]
    out=ROOT/'Build/native-motion/manual-comparison.json'
    for fps in map(int,args.fps.split(',')):
        result=run(args,fps);results.append(result)
        out.write_text(json.dumps({'results':results},indent=2))
        print(json.dumps({k:v for k,v in result.items()if k!='samples'}),flush=True)
    validate(results)
    out.write_text(json.dumps({'passed':True,'results':results},indent=2))
    print('PASS: manual turn and movement timing, endpoints and fresh high-rate positions.')
