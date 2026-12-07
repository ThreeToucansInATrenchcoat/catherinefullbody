"""Lock the real maximum-up camera and observe incoming rows during autoplay.

Physical snapshots and exact submitted world matrices are separate evidence.
Neither a successful climb nor correct physical spacing proves visual overlap
absent; retain captures and traces for comparison with the user's rare repro.
"""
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
FRAME_BYTES=14352

def run(args):
    out=ROOT/'Build/native-motion';out.mkdir(parents=True,exist_ok=True)
    tag=f'beta-falling-{args.fps}-{time.time_ns()}'
    trace=out/(tag+'-rigid.bin')
    ini=out/(tag+'.ini')
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
        f'Fps={args.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
        'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    ui.a=SimpleNamespace(prefix=tag,exe=str(args.exe),assets_pak=args.assets_pak)
    session=ui.Session('en',level=10202,settings_from=ini,renderer_env=[
        'CATHERINE_QA_NATIVE_CAMERA=1','CATHERINE_TRACE_NATIVE_RIGID=1',
        f'CATHERINE_TRACE_RIGID_MOTION={trace}'])
    p=None
    try:
        session.send('wait_ready',target=10202);session.send('wait',seconds=3)
        p=NativeProbe(session);p.write('qa_native_camera_mode',1,'<I')
        p.input(ry=32767);session.send('wait',seconds=2)
        selected=p.value('native_camera_owner')
        count=p.value('qa_native_camera_count','<I')
        records=[struct.unpack('<8Q',p.read(p.symbol('qa_native_camera_records')+i*64,64))for i in range(min(count,16))]
        # The movement controller and the final view object have different
        # owners. Select the native puzzle view setter's actual return address.
        views=[row for row in records if row[1] in (0x70001327bc,0x7000130c90,0x700007da04)]
        assert len(views)==1,[(hex(r[0]),hex(r[1]))for r in records]
        chosen=views[0];selected=chosen[0]
        floats=lambda words:[struct.unpack('<f',struct.pack('<I',v))[0]for v in words]
        eye=floats(chosen[2:5]);target=floats(chosen[5:8]);direction=[b-a for a,b in zip(eye,target)]
        assert all(math.isfinite(v)for v in direction)and direction[1]>0,chosen
        p.write('qa_native_camera_selected',selected)
        p.write('qa_native_camera_direction',tuple(direction),'<3f')
        p.write('qa_native_camera_mode',2,'<I');p.input();session.send('wait',seconds=.2)
        session.cap('locked-up')
        p.write('qa_overlap_enabled',1,'<I')
        p.input(buttons=128);time.sleep(.12);p.input();time.sleep(.35)
        p.input(buttons=2);time.sleep(.1);p.input()
        last_saved=0;last_capture=last_confirm=start=time.monotonic();highest=0
        stream=session.folder/'coherent-stream.bin'
        with stream.open('wb')as captured:
            while time.monotonic()-start<args.seconds:
                total=p.value('qa_overlap_count')
                blob=p.read(p.symbol('qa_overlap_frames'),2048*FRAME_BYTES)
                frames=[]
                for i in range(2048):
                    offset=i*FRAME_BYTES;seq=struct.unpack_from('<Q',blob,offset)[0]
                    if max(last_saved,total-2040)<seq<=total-2:frames.append((seq,offset))
                for seq,offset in sorted(frames):captured.write(blob[offset:offset+FRAME_BYTES]);last_saved=seq
                actor=p.q(p.q(0x7000ccadf0))
                highest=max(highest,struct.unpack('<i',p.read(actor+0x654,4))[0])
                if time.monotonic()-last_confirm>.5:
                    # Tutorial speech is a separate native UI from questions.
                    # Autoplay owns movement; South advances either UI safely.
                    p.input(buttons=2);time.sleep(.06);p.input()
                    last_confirm=time.monotonic()
                if time.monotonic()-last_capture>5:
                    session.cap(f'climb-{highest}-{int(time.monotonic()-start)}');last_capture=time.monotonic()
                    print('climb',highest,'captured through',last_saved,flush=True)
                time.sleep(.3)
        p.write('qa_overlap_enabled',0,'<I');session.cap('after')
        report=dict(qa=str(session.folder),fps=args.fps,highest=highest,direction=direction,
            locked_frames=p.value('qa_native_camera_frames'),trace=str(trace),stream=str(stream))
        moving=frames=0;minimum=150.;bad=[];duplicate_frames=0;duplicates=[]
        with stream.open('rb')as captured:
            while frame:=captured.read(FRAME_BYTES):
                seq,n=struct.unpack_from('<QI',frame);frames+=1;columns=collections.defaultdict(list);active=False;cells=collections.defaultdict(list)
                for j in range(min(n,256)):
                    obj,flags,af,*values=struct.unpack_from('<QII3i6f4x',frame,16+j*56)
                    xyz=values[3:6];active|=bool(flags&0x40)
                    columns[(round(xyz[0],1),round(xyz[2],1))].append((xyz[1],flags,obj))
                    if flags&1 and not flags&0xe2:cells[tuple(values[:3])].append((obj,flags,xyz))
                moving+=active
                repeated={grid:owners for grid,owners in cells.items()if len(owners)>1}
                duplicate_frames+=bool(repeated)
                if repeated and len(duplicates)<50:duplicates.append(dict(sequence=seq,cells=[dict(grid=grid,owners=owners)for grid,owners in repeated.items()]))
                for rows in columns.values():
                    rows.sort()
                    for lo,hi in zip(rows,rows[1:]):
                        if(lo[1]|hi[1])&0x40:
                            gap=hi[0]-lo[0];minimum=min(minimum,gap)
                            if gap<130 and len(bad)<100:bad.append(dict(sequence=seq,gap=gap,objects=[lo[2],hi[2]]))
        report.update(physical_frames=frames,moving_frames=moving,minimum_physical_gap=minimum,physical_overlaps=bad,
            settled_duplicate_cell_frames=duplicate_frames,settled_duplicate_cells=duplicates,
            visual_overlap_status='pending draw trace and capture review')
        (out/(tag+'.json')).write_text(json.dumps(report,indent=2))
        print(json.dumps({k:v for k,v in report.items()if k not in ('physical_overlaps','settled_duplicate_cells')}),flush=True)
    finally:
        if p:p.close()
        session.close()

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine.exe')
    parser.add_argument('--fps',type=int,default=240);parser.add_argument('--seconds',type=float,default=60)
    run(parser.parse_args())
