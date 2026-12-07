"""Observe a real boss recursive-colour job and its live model property."""
from pathlib import Path
from types import SimpleNamespace
import argparse
import json
import struct
import time
import test_localized_ui as ui
from native_motion_probe import NativeProbe

ROOT=Path(__file__).resolve().parents[2]

def run(args):
    out=ROOT/'Build/native-motion';out.mkdir(parents=True,exist_ok=True)
    tag=f'beta-effects-{args.level}-{args.fps}-{time.time_ns()}'
    ini=out/(tag+'.ini')
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
        f'Fps={args.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
        'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    ui.a=SimpleNamespace(prefix=tag,exe=str(args.exe),assets_pak=args.assets_pak)
    session=ui.Session('en',level=args.level,settings_from=ini,
        renderer_env=['CATHERINE_NATIVE_EFFECTS=1','CATHERINE_QA_NATIVE_EFFECTS=1'])
    p=None;samples=[]
    try:
        p=NativeProbe(session);ready=False;last=0;start=time.monotonic();ready_time=None;autoplay_started=False
        while time.monotonic()-start<args.seconds+60:
            if not ready and p.status()['phase']==6:
                ready=True;ready_time=time.monotonic()
            if ready_time and not autoplay_started and time.monotonic()-ready_time>2:
                p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.7)
                p.input(buttons=2);time.sleep(.08);p.input()
                autoplay_started=True
            if ready_time and time.monotonic()-ready_time>=args.seconds:break
            count=p.value('qa_effect_job_updates');owner=p.value('qa_effect_job_owner')
            if count!=last and owner:
                raw=p.read(owner,0x70);vt=struct.unpack_from('<Q',raw)[0]
                model=struct.unpack_from('<Q',raw,0x68)[0]
                if vt==0x7000ac4010 and model:
                    elapsed,duration,delay=struct.unpack_from('<3f',raw,0x38)
                    samples.append(dict(t=time.monotonic()-start,count=count,owner=hex(owner),model=hex(model),
                        elapsed=elapsed,duration=duration,delay=delay,target=struct.unpack_from('<4f',raw,0x50),
                        colour=struct.unpack('<4f',p.read(model+0x628,16))))
                last=count
            time.sleep(.002)
        p.input();session.cap('after')
        report=dict(level=args.level,fps=args.fps,qa=str(session.folder),samples=samples,
            observed_updates=p.value('qa_effect_job_updates'),native_updates=p.value('native_effect_updates'),
            native_spatial_updates=p.value('native_walk_updates'),
            status='captured native job; timing/curve comparison required'if samples else 'job not observed; follow-up required')
        (out/(tag+'.json')).write_text(json.dumps(report,indent=2))
        print(json.dumps({k:v for k,v in report.items()if k!='samples'}),flush=True)
    finally:
        if p:p.close()
        session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe')
    parser.add_argument('--level',type=int,default=10705);parser.add_argument('--fps',type=int,default=240)
    parser.add_argument('--seconds',type=float,default=45);run(parser.parse_args())
