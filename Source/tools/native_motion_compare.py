"""Compare real manual puzzle movement against a 30 FPS reference, in private saves."""
from pathlib import Path
from types import SimpleNamespace
import argparse
import ctypes as C
import json
import math
import struct
import statistics
import time
import test_localized_ui as ui
from native_motion_probe import NativeProbe

ROOT = Path(__file__).resolve().parents[2]

def phases(row):
    samples=row['samples'];out={}
    for state,name in ((0x10001,'turn'),(0x2001,'move'),(0xc1,'climb'),(0x11,'step'),(0x4081,'hang_left'),(0x8081,'hang_right'),(1,'edge'),(0x21,'edge_down'),(0x101,'edge_turn'),(0x1001,'ice')):
        indices=[i for i,s in enumerate(samples)if s['state']==state]
        if indices:
            first,last=indices[0],indices[-1]
            out[name]=samples[min(last+1,len(samples)-1)]['t']-samples[first]['t']
    axis=max(range(3),key=lambda i:abs(row['end'][i]-row['origin'][i]))
    moving=[s for s in samples if .01<abs(s['position'][axis]-row['origin'][axis])<abs(row['end'][axis]-row['origin'][axis])-.01]
    if not moving:
        out['speed']=None
        return out
    # A 30 Hz pose is held for many Python polls. Weight each distinct
    # position once, using the middle of its observation window, then use
    # long-interval slopes to suppress asynchronous read/scheduler outliers.
    groups={}
    for sample in moving:groups.setdefault(sample['position'][axis],[]).append(sample['t'])
    positions=[(statistics.median(times),position)for position,times in groups.items()]
    extent=abs(row['end'][axis]-row['origin'][axis])
    slopes=[abs((b[1]-a[1])/(b[0]-a[0]))for a in positions for b in positions
            if b[0]-a[0]>.1 and abs(b[1]-a[1])>extent/3]
    assert slopes,('Insufficient moving observations for a speed comparison',row['fps'])
    out['speed']=statistics.median(slopes)
    return out

def validate_reference_quality(row):
    # A stalled 30 FPS process consumes one authored step per render. It cannot
    # serve as a wall-time speed reference for an elapsed-time producer.
    frames={sample['frame']:sample for sample in row['samples']if 'frame'in sample}
    if not frames:return  # Older captures retain their original assertions.
    deltas=[sample['delta']for sample in frames.values()]
    row['timing_quality']=dict(observed_frames=len(frames),median_delta=statistics.median(deltas),max_delta=max(deltas))
    assert row['fps']==30
    assert max(deltas)<.05,('Stalled 30 FPS reference; recapture before judging native timing',row['timing_quality'])
    assert .030<statistics.median(deltas)<.037,('Reference did not sustain 30 FPS',row['timing_quality'])

def validate_native_quality(row):
    frames={sample['frame']:sample for sample in row['samples']if 'frame'in sample}
    if not frames:return
    deltas=[sample['delta']for sample in frames.values()]
    row['timing_quality']=dict(observed_frames=len(frames),median_delta=statistics.median(deltas),max_delta=max(deltas))
    assert max(deltas)<.05,('Stalled native capture; recapture before judging action timing',row['timing_quality'])


def validate(results):
    reference=next(r for r in results if r['fps']==30)
    validate_reference_quality(reference)
    for row in results:
        if row['fps']!=30:validate_native_quality(row)
        row['phases']=phases(row)
    for row in results:
        # Compare authored actions separately. Submission latency is intentionally
        # not part of animation timing; each observed boundary can quantize by
        # one 30 Hz tick, plus the asynchronous sampler's small scheduling error.
        for name in reference['phases'].keys()-{'speed'}:
            assert name in row['phases'],(name,row['phases'])
            assert abs(row['phases'][name]-reference['phases'][name])<1/30+.012,(name,row['phases'],reference['phases'])
        # The authored move is eased, so its interior fitted slope is not the
        # distance/duration average of 450. Use the observed reference curve.
        speed=reference['phases']['speed']
        if speed is not None:
            assert row['phases']['speed'] is not None
            assert abs(row['phases']['speed']-speed)<speed*.05,(row['phases'],reference['phases'])
        else:
            assert row['phases']['speed'] is None
        assert math.dist(row['end'],reference['end'])<.01
        if row['fps']>=120:
            if 'native_scope'in row:assert row['native_scope']==1,('Native scope rejected this scene',row['context'])
            if reference['distinct_moving_positions']:
                assert row['distinct_moving_positions']>reference['distinct_moving_positions']*2
            else:
                assert row['distinct_clip_times']>reference['distinct_clip_times']*2,(row['distinct_clip_times'],reference['distinct_clip_times'])

def run(args, fps):
    folder=ROOT/'Build/native-motion'
    folder.mkdir(parents=True, exist_ok=True)
    ini=folder/f'manual-{args.level}-p{getattr(args,"player",1)}-{fps}-{time.time_ns()}.ini'
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
                   f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
                   'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    ui.a=SimpleNamespace(prefix=f'beta-native-manual-{fps}-{time.time_ns()}',
                         exe=str(args.exe), assets_pak=args.assets_pak)
    pair=(20101<=args.level<=20104)or(21001<=args.level<=21011)
    if pair:
        text=ini.read_text().replace('P1Device=qa:controller-1\n','P1Device=qa:controller-1\nP2Device=qa:controller-2\n');ini.write_text(text)
    mode='0' if fps==30 else '1'
    flags=[f'{name}={mode}' for name in ('CATHERINE_NATIVE_WALK','CATHERINE_NATIVE_CAMERA',
            'CATHERINE_NATIVE_BLOCKS','CATHERINE_DIRECT_CHARACTERS','CATHERINE_DIRECT_PLAYER')]
    session=getattr(args,'session',None);owns_session=session is None
    if owns_session:session=ui.Session('en', level=args.level, p2=pair, settings_from=ini, renderer_env=flags)
    else:session.send('load',target=args.level,delay=1,ready=True)
    probe=pad=None
    try:
        session.send('wait_ready',target=args.level)
        session.send('wait',seconds=2)
        if getattr(args,'captures',True):session.cap('before')
        probe=NativeProbe(session)
        pad=probe.pad
        clock_name=next(line.split()[1]for line in probe.text.splitlines()if len(line.split())>2 and line.split()[1].startswith('announcement_frame_clock.'))
        clock_address=probe.symbol(clock_name)
        player_number=getattr(args,'player',1);pad_data=pad.data+(104 if player_number==2 else 0)
        def neutral():
            C.memset(pad_data,0,40)
            if player_number==2:C.memmove(pad_data,struct.pack('<QiiiiII',0,0,0,0,0,2,1),32)
        actor=probe.q(probe.q(0x7000ccadf0)+(player_number-1)*8);assert actor,'Selected player is not present';model=probe.q(actor+0x20)
        def state():return struct.unpack('<I',probe.read(actor+0x18c,4))[0]&0x7fffffff
        def position():return struct.unpack('<3f',probe.read(model+0x5d0,12))
        assert state()==0,('Player is not idle',state())
        def clip():
            try:
                ctrl=probe.q(probe.q(model+0x468)+0x70)
                slot=struct.unpack('<H',probe.read(ctrl+0x66,2))[0]
                if slot>=4:return None
                index=struct.unpack('<H',probe.read(ctrl+0x24+slot*16,2))[0]
                if index>=4096:return None
                return struct.unpack('<f',probe.read(probe.q(ctrl+8)+index*32+4,4))[0]
            except OSError:return None
        holder=probe.q(0x7000cca5d8);manager=probe.q(holder);stage=probe.q(manager+0x668);vt=probe.q(actor)
        context=dict(vtable=hex(vt),getter=hex(probe.q(vt+0x60)),update=hex(probe.q(vt+0x140)),stage=struct.unpack('<2I',probe.read(stage+0x18,8)))
        origin=position();samples=[];start=time.monotonic();released=False;started=False;settled=None
        turn_only=getattr(args,'turn_only',False)
        direction=getattr(args,'direction','left')
        buttons,lx,ly={'left':(1<<12,-32767,0),'right':(1<<14,32767,0),
                       'up':(1<<13,0,32767),'down':(1<<15,0,-32767)}[direction]
        C.memmove(pad_data,struct.pack('<QiiiiII',buttons,lx,ly,0,0,2,int(player_number==2)),32)
        while time.monotonic()-start<3:
            now=time.monotonic();action=state();xyz=position()
            clock=struct.unpack('<Q',probe.read(clock_address,8))[0]
            samples.append({'t':now-start,'state':action,'position':xyz,'clip':clip(),
                            'frame':clock>>32,'delta':struct.unpack('<f',struct.pack('<I',clock&0xffffffff))[0],
                            'turn_counter':struct.unpack('<I',probe.read(actor+0x87c,4))[0],
                            'turn_length':struct.unpack('<I',probe.read(actor+0x880,4))[0],
                            'turn_angle':struct.unpack('<f',probe.read(actor+0x118,4))[0]})
            if (turn_only and action==0x10001) or (not turn_only and action in (1,5,0xb,0x11,0x21,0xc1,0x101,0x281,0x401,0x801,0x1001,0x2001,0x4081,0x8081,0x010000c1)):
                started=True
                if not released:neutral();released=True
            if started and action in (0,0x80):
                if settled is None:settled=now
                if now-settled>.1:break
            time.sleep(.001)
        neutral()
        if not started or settled is None:session.cap('failed-movement')
        assert started and settled is not None,('Movement did not finish',samples[-1])
        end=position();distance=math.dist(origin,end)
        assert ((turn_only and distance<.001)or distance>1 or state()==0x80)and distance<301,(fps,origin,end,distance,state())
        moving=[s for s in samples if math.dist(s['position'],origin)>.001 and math.dist(s['position'],end)>.001]
        turns=[s for s in samples if s['state']==0x10001]
        assert all(math.dist(s['position'],origin)<.001 for s in turns), 'Root moved during turning'
        if getattr(args,'captures',True):session.cap('after')
        result={'player':player_number,'fps':fps,'level':args.level,'context':context,'native_scope':probe.value('native_walk_active','<I'),'qa':str(session.folder),'manual_input':True,'action_kind':'turn'if turn_only else 'movement',
                'distance':distance,'stationary_anchor':distance<=1,'duration':settled-start,'final_state':state(),
                'turn_duration':turns[-1]['t']-turns[0]['t'] if turns else 0,
                'distinct_moving_positions':len(set(tuple(s['position'])for s in moving)),
                'origin':origin,'end':end,'distinct_clip_times':len({s['clip']for s in samples if s['state']not in ((0,)if turn_only else (0,0x10001)) and s['clip']is not None}),'samples':samples}
        return result
    finally:
        if probe:probe.close()
        if owns_session:session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe')
    parser.add_argument('--level',type=int,default=10202)
    parser.add_argument('--fps',default='30,60,120,240')
    parser.add_argument('--player',type=int,choices=(1,2),default=1)
    parser.add_argument('--turn-only',action='store_true')
    parser.add_argument('--direction',choices=['left','right','up','down'],default='left')
    parser.add_argument('--output',type=Path,default=ROOT/'Build/native-motion/manual-comparison.json')
    args=parser.parse_args();results=[]
    out=args.output;out.parent.mkdir(parents=True,exist_ok=True)
    for fps in map(int,args.fps.split(',')):
        result=run(args,fps);results.append(result)
        out.write_text(json.dumps({'results':results},indent=2))
        print(json.dumps({k:v for k,v in result.items()if k!='samples'}),flush=True)
    if not any(r['fps']==30 for r in results):
        print('Observation only: no 30 FPS reference was requested.');raise SystemExit(0)
    validate(results)
    out.write_text(json.dumps({'passed':True,'results':results},indent=2))
    print('PASS: manual turn and movement timing, endpoints and fresh high-rate positions.')
