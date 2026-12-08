"""Inventory actual stage actor updates, including bosses outside sheep lists."""
from pathlib import Path
from types import SimpleNamespace
import argparse
import collections
import json
import math
import struct
import time
import test_localized_ui as ui
from native_motion_probe import NativeProbe

ROOT=Path(__file__).resolve().parents[2]
ROW=struct.Struct('<5Q2I3fI')

def run(args):
    out=ROOT/'Build/native-motion';out.mkdir(parents=True,exist_ok=True)
    tag=f'beta-actors-{args.level}-{args.fps}-{time.time_ns()}'
    ini=out/(tag+'.ini')
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
        f'Fps={args.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
        'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    ui.a=SimpleNamespace(prefix=tag,exe=str(args.exe),assets_pak=args.assets_pak)
    session=ui.Session('en',level=args.level,settings_from=ini,
        renderer_env=['CATHERINE_QA_NATIVE_ACTORS=1','CATHERINE_QA_NATIVE_EFFECTS=1','CATHERINE_NATIVE_EFFECTS=1','CATHERINE_QA_NATIVE_BOSS_EVENTS=1'])
    p=None;samples=[];player_samples=[];next_player_sample=0
    try:
        session.send('wait_ready',target=args.level);session.send('wait',seconds=2)
        p=NativeProbe(session)
        if args.autoplay:
            p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.7)
            p.input(buttons=2);time.sleep(.1);p.input()
        start=time.monotonic();seen_updates={};confirm_count=0;release_at=None;last_motion=0;last_position=None;restarts=0;restart_at=None;restart_phase=0;next_progress=10
        while time.monotonic()-start<args.seconds:
            now=time.monotonic()-start
            if now>=next_progress:
                next_progress=now+10
                progress=dict(level=args.level,fps=args.fps,qa=str(session.folder),elapsed=now,player=player_samples[-1]if player_samples else None,
                 autoplay_restarts=restarts,class9_calls=p.value('qa_native_class9_calls'),native_environment_updates=p.value('native_environment_updates'))
                (out/(tag+'-progress.json')).write_text(json.dumps(progress,indent=2));print(json.dumps(progress),flush=True)
            if release_at is not None and now>=release_at:p.input();release_at=None
            if getattr(args,'confirm_every',None)and now>=5+confirm_count*args.confirm_every:
                p.input(buttons=2);release_at=now+.08;confirm_count+=1
            if now>=next_player_sample:
                next_player_sample=now+.1
                registry=p.q(0x7000ccadf0);actor=p.q(registry)if registry else 0
                if actor:
                    model=p.q(actor+0x20)
                    if model:
                        xyz=struct.unpack('<3f',p.read(model+0x5d0,12));state=struct.unpack('<2I',p.read(actor+0x18c,8))
                        player_samples.append(dict(t=now,actor=hex(actor),model=hex(model),position=xyz,state=state,clip=p.clip(model)))
                        if last_position is None or math.dist(xyz,last_position)>.01 or state[0]!=0:last_motion=now
                        last_position=xyz
                        if getattr(args,'restart_autoplay_idle',None)and restart_at is None and now-last_motion>args.restart_autoplay_idle:
                            restart_at=now;restart_phase=0;restarts+=1;p.input(buttons=128)
            if restart_at is not None:
                elapsed=now-restart_at
                if restart_phase==0 and elapsed>.12:p.input();restart_phase=1
                if restart_phase==1 and elapsed>.85:p.input(buttons=2);restart_phase=2
                if restart_phase==2 and elapsed>1:p.input();restart_phase=3
                if elapsed>2:restart_at=None;last_motion=now
            version=p.value('qa_native_actor_sequence')
            if version&1:time.sleep(.001);continue
            count=p.value('qa_native_actor_count','<I');assert count<=256
            blob=p.read(p.symbol('qa_native_actor_roster'),count*ROW.size)
            if p.value('qa_native_actor_sequence')!=version:continue
            for fields in ROW.iter_unpack(blob):
                actor,vt,model,frame,updates,category,subtype,x,y,z,pad=fields
                key=(actor,vt,model)
                if seen_updates.get(key)==updates:continue
                seen_updates[key]=updates
                category,subtype=struct.unpack('<2I',p.read(actor+0xe0,8))
                clip=None
                try:
                    ctrl=p.q(p.q(model+0x468)+0x70)
                    slot=struct.unpack('<H',p.read(ctrl+0x66,2))[0]
                    if slot<4:
                        index=struct.unpack('<H',p.read(ctrl+0x24+slot*16,2))[0]
                        if index<4096:
                            elapsed=struct.unpack('<f',p.read(p.q(ctrl+8)+index*32+4,4))[0]
                            if math.isfinite(elapsed)and 0<=elapsed<3600:
                                clip=dict(id=struct.unpack('<I',p.read(ctrl+0x20,4))[0],elapsed=elapsed)
                except OSError:pass
                samples.append(dict(t=time.monotonic()-start,actor=hex(actor),vtable=hex(vt),model=hex(model),
                    frame=frame,updates=updates,category=category,subtype=subtype,position=[x,y,z],clip=clip))
            time.sleep(.005)
        session.cap('after')
        groups=collections.defaultdict(list)
        for row in samples:groups[(row['actor'],row['model'])].append(row)
        actors=[]
        for (actor,model),rows in groups.items():
            actors.append(dict(actor=actor,model=model,vtable=rows[0]['vtable'],category=rows[-1]['category'],subtype=rows[-1]['subtype'],
                updates=rows[-1]['updates']-rows[0]['updates'],positions=len({tuple(r['position'])for r in rows}),
                clip_times=len({(r['clip']['id'],r['clip']['elapsed'])for r in rows if r['clip']})))
        report=dict(level=args.level,fps=args.fps,autoplay=args.autoplay,qa=str(session.folder),actors=actors,samples=samples,player_samples=player_samples,
            effect_updates=p.value('qa_effect_job_updates'),native_effect_updates=p.value('native_effect_updates'),
            confirm_inputs=confirm_count,autoplay_restarts=restarts,class9_calls=p.value('qa_native_class9_calls'),boss_event_count=p.value('qa_native_boss_event_count','<I'),
            status='actor discovery only; action/phase timing requires comparison'if actors else 'no actor updates observed; follow-up required')
        (out/(tag+'.json')).write_text(json.dumps(report,indent=2))
        print(json.dumps({k:v for k,v in report.items()if k not in('samples','player_samples')}),flush=True)
        return report
    finally:
        if p:p.close()
        session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe');parser.add_argument('--level',type=int,default=10705)
    parser.add_argument('--fps',type=int,default=240);parser.add_argument('--seconds',type=float,default=30)
    parser.add_argument('--autoplay',action='store_true');parser.add_argument('--confirm-every',type=float);parser.add_argument('--restart-autoplay-idle',type=float);run(parser.parse_args())
