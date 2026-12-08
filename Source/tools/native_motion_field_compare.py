"""Observe manual walking and the live camera in the bar and landings."""
from pathlib import Path
from types import SimpleNamespace
import argparse
import json
import gzip
import struct
import time
import test_localized_ui as ui
from native_motion_probe import NativeProbe

ROOT=Path(__file__).resolve().parents[2]

def run(args,level,fps):
    out=ROOT/'Build/native-motion';out.mkdir(parents=True,exist_ok=True)
    tag=f'field-{level}-{fps}-{time.time_ns()}';ini=out/(tag+'.ini')
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
        f'Fps={fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\nP1Device=qa:controller-1\n')
    ui.a=SimpleNamespace(prefix=f'beta-field-{level}-{fps}-{time.time_ns()}',exe=str(args.exe),assets_pak=args.assets_pak)
    field_mode=getattr(args,'field_mode','on')
    flags=['CATHERINE_QA_NATIVE_CAMERA=1','CATHERINE_QA_NATIVE_FIELD_PHASE=1',f'CATHERINE_NATIVE_SCRIPT_CAMERAS={int(args.script_cameras)}']
    if field_mode!='default':flags.append(f'CATHERINE_NATIVE_FIELD={int(field_mode=="on")}')
    if getattr(args,'record_models',False):flags.append('CATHERINE_QA_NATIVE_MODELS=1')
    session=ui.Session('en',level=level,settings_from=ini,renderer_env=flags)
    p=None
    try:
        seated_entry=getattr(args,'seated_entry',False)
        if seated_entry:session.send('wait',seconds=8)
        else:session.send('wait_ready',target=level);session.send('wait',seconds=3)
        p=NativeProbe(session);p.write('qa_native_camera_mode',1,'<I')
        model_rows=[];model_resources=[];model_missed=resource_missed=0;resource_after=0
        model_after=p.value('qa_native_model_count')if getattr(args,'record_models',False)else 0
        session.cap('before')
        holder=p.q(0x7000cca2c8);root=p.q(holder)if holder else 0
        is_pub=bool(root and p.q(root+0x80)==0x70009f74b0)
        if not is_pub:
            holder=p.q(0x7000cca408);root=p.q(holder)if holder else 0
        actor=root+(0x80 if is_pub else 0x30)
        assert root and p.q(actor)in(0x70009f74b0,0x70009f7f70),'No initialized field player'
        owner=actor+0x10
        if seated_entry:
            assert is_pub and p.q(actor+0x5a0)==actor+0x2a8,'Expected the observed counter-seat state'
            first=p.q(actor+0x588);assert first and struct.unpack('<I',p.read(first,4))[0]==5
        visual_clock_name=next(line.split()[1]for line in p.text.splitlines()if ' visual_clock.llvm.'in line)
        def phase_sample():
            for _ in range(4):
                sequence=p.value('qa_native_field_phase_sequence')
                if sequence&1:continue
                row=struct.unpack('<3Q9fI2f',p.read(p.symbol('qa_native_field_phase'),72))
                if p.value('qa_native_field_phase_sequence')==sequence and row[0]==owner:
                    return dict(owner=hex(row[0]),model=hex(row[1]),frame=row[2],
                        published=row[3:6],component=row[6:9],target=row[9:12],clip=dict(id=row[12],elapsed=row[13]),delta=row[14])
            return None
        def sample():
            nonlocal model_after,resource_after,model_missed,resource_missed
            if getattr(args,'record_models',False):
                from native_motion_model_probe import read_records,read_resources
                batch=read_resources(p,resource_after)
                if batch is not None:resource_after=batch['after'];resource_missed+=batch['missed'];model_resources.extend(batch['records'])
                batch=read_records(p,model_after)
                if batch is not None:model_after=batch['after'];model_missed+=batch['missed'];model_rows.extend(batch['records'])
            coords=struct.unpack('<3f',p.read(owner+0x30,12))
            target=struct.unpack('<3f',p.read(owner+0x50,12))
            model=p.value('native_field_model');noted=p.value('native_field_owner')
            published=struct.unpack('<3f',p.read(model+0x5d0,12))if model and noted==owner else None
            camera=None
            if p.value('qa_native_camera_count','<I')==1:
                row=struct.unpack('<8Q',p.read(p.symbol('qa_native_camera_records'),64))
                values=[struct.unpack('<f',struct.pack('<I',v))[0]for v in row[2:]]
                camera=dict(owner=hex(row[0]),caller=hex(row[1]),eye=values[:3],target=values[3:])
            state=p.q(actor+(0x5a0 if is_pub else 0x878))
            return dict(visual_clock=hex(p.value(visual_clock_name)),phase=phase_sample(),position=coords,target=target,published=published,clip=p.clip(model)if model and noted==owner else None,camera=camera,state_offset=state-actor,script_updates=p.value('native_script_camera_updates'),script_mode=p.value('native_script_camera_mode','<I'),script_phase=p.value('native_script_camera_phase','<f'))
        stand_samples=[]
        if is_pub:
            start=time.monotonic();p.input(buttons=1);time.sleep(.1);p.input()
            while time.monotonic()-start<5:
                stand_samples.append(dict(t=time.monotonic()-start,**sample()));time.sleep(.01)
            session.cap('after-stand')
            if seated_entry:session.send('wait_ready',target=level)
        phase_limit=getattr(args,'release_clip_time',None)
        if phase_limit is not None:assert not is_pub and 0<phase_limit<1.5,'Clip release currently covers the landing walk only'
        before=sample();samples=[];start=time.monotonic();release_phase=None
        p.input(lx=32767)
        while time.monotonic()-start<(3 if phase_limit is not None else 1):
            row=dict(t=time.monotonic()-start,**sample());samples.append(row)
            phase=row['phase']
            if phase_limit is not None and phase and phase['clip']['id']==21 and phase['clip']['elapsed']>=phase_limit:
                release_phase=phase;break
            time.sleep(.003)
        if phase_limit is not None:assert release_phase,'Walking clip did not reach the requested phase'
        p.input();session.send('wait',seconds=1);after=sample();session.cap('after')
        row=dict(field_mode=field_mode,seated_entry=seated_entry,release_clip_time=phase_limit,release_phase=release_phase,level=level,fps=fps,qa=str(session.folder),before=before,after=after,samples=samples,stand_samples=stand_samples,
            native_updates=p.value('native_field_updates'),
            distinct_positions=len({tuple(s['position'])for s in samples}),
            distinct_published=len({tuple(s['published'])for s in samples if s['published']}),
            camera_count=p.value('qa_native_camera_count','<I'),script_updates=p.value('native_script_camera_updates'))
        if getattr(args,'record_models',False):
            model=hex(p.value('native_field_model'));assert model!='0x0'
            player_rows=[r for r in model_rows if r['model']==model];assert player_rows
            artifact=out/(tag+'-player-models.json.gz')
            artifact.write_bytes(gzip.compress(json.dumps(dict(level=level,fps=fps,coherent_missed=model_missed,resource_missed=resource_missed,resources=model_resources,samples=player_rows),separators=(',',':')).encode(),compresslevel=1))
            row.update(model_artifact=str(artifact),model_records=len(player_rows),model_missed=model_missed,resource_missed=resource_missed)
        (out/(tag+'.json')).write_text(json.dumps(row,indent=2))
        print(json.dumps({k:v for k,v in row.items()if k not in ('samples','stand_samples')}),flush=True)
        return row
    finally:
        if p:p.close()
        session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe')
    parser.add_argument('--script-cameras',action='store_true')
    parser.add_argument('--record-models',action='store_true',help='Keep coherent player SDK clips during stand and walk')
    parser.add_argument('--seated-entry',action='store_true',help='Observe the known counter seat, leave it normally, then require loader readiness')
    parser.add_argument('--release-clip-time',type=float)
    parser.add_argument('--field-mode',choices=('default','on','off'),default='on')
    parser.add_argument('--levels',default='5100,5001');parser.add_argument('--fps',default='30,240')
    parser.add_argument('--output',type=Path,default=ROOT/'Build/native-motion/field-comparison.json')
    args=parser.parse_args()
    rows=[run(args,level,fps)for level in map(int,args.levels.split(','))for fps in map(int,args.fps.split(','))]
    args.output.write_text(json.dumps({'observations':rows,'timing_acceptance':'pending path/obstacle review'},indent=2))
