"""Read ordinary autoplay decisions on a private, immutable executable snapshot.

Works with the mapped main build as well as Beta; no Beta observation exports,
guest-state writes, synthetic decisions or forced goal flags are required.
"""
import argparse
import json
from pathlib import Path
import struct
import time
from types import SimpleNamespace
import test_localized_ui as ui
from native_motion_probe import NativeProbe
from ultrawide_game_check import sha

ROOT=Path(__file__).resolve().parents[2]


def run(args):
    tag=f'autoplay-route-{args.fps}-{time.time_ns()}'
    out=ROOT/'Build/native-motion'
    settings=out/(tag+'.ini')
    settings.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
        f'Fps={args.fps}\nWindowHeight=720\nFullscreen=false\nVSync=false\n'
        'InternalUpscaling=0\nSupersampling=0\nAntiAliasing=0\nP1Device=qa:controller-1\n')
    ui.a=SimpleNamespace(prefix=tag,exe=str(args.exe),assets_pak=args.assets_pak)
    session=ui.Session('en',level=10906,settings_from=settings,renderer_env=args.renderer_env)
    probe=None
    result=dict(passed=False,qa=str(session.folder),exe_sha256=sha(args.exe),fps=args.fps,
        samples=[],scope='Read-only asynchronous route/decision discovery; not coherent movement acceptance.',
        probe_sha256=sha(Path(__file__)),requested_seconds=args.seconds,renderer_env=args.renderer_env)
    try:
        session.send('wait_ready',target=10906)
        probe=NativeProbe(session)
        result['stage_phase_table']=[hex(0x70007cd338+v)
            for v in struct.unpack('<98i',probe.read(0x70007cd338,98*4))]
        result['command_dispatch_table']=[hex(0x70007cd240+v)
            for v in struct.unpack('<31i',probe.read(0x70007cd240,31*4))]
        result['actor_command_table']=[hex(0x70007ca584+v)
            for v in struct.unpack('<35i',probe.read(0x70007ca584,35*4))]
        probe.input(buttons=128);time.sleep(.12);probe.input();time.sleep(.7)
        probe.input(buttons=2);time.sleep(.12);probe.input()
        start=time.monotonic();next_progress=10
        while time.monotonic()-start<args.seconds:
            elapsed=time.monotonic()-start
            player=probe.q(probe.q(0x7000ccadf0));model=probe.q(player+0x20)
            task=probe.q(probe.q(0x7000ccb640))
            autoplay=probe.q(player+0x8998)
            row=dict(t=elapsed,player=hex(player),position=struct.unpack('<3f',probe.read(model+0x5d0,12)),
                player_state=struct.unpack('<2I',probe.read(player+0x18c,8)),
                player_grid=struct.unpack('<3i',probe.read(player+0x138,12)),
                puzzle_phase=struct.unpack('<I',probe.read(task+8,4))[0],autoplay=hex(autoplay))
            if autoplay:
                expected=probe.q(0x7000ccb5f8)+0x10
                assert probe.q(autoplay)==expected, 'Unexpected autoplay controller type'
                stream=probe.q(autoplay+0x30)
                if stream and 'script' not in result:
                    header=probe.q(stream+0x18)
                    if header:
                        count,stride=struct.unpack('<2i',probe.read(header,8))
                        data=probe.q(header+0x10)
                        if data and 0<count<10000 and 4<=stride<=64:
                            result['script']=dict(count=count,stride=stride,
                                bytes=probe.read(data,count*stride).hex())
                row.update(autoplay_flags=hex(struct.unpack('<I',probe.read(autoplay+8,4))[0]),
                    cursor=struct.unpack('<I',probe.read(autoplay+0x38,4))[0],
                    limits=struct.unpack('<2i',probe.read(autoplay+0x3c,8)),
                    clocks=struct.unpack('<4f',probe.read(autoplay+0xc,16)))
            question=probe.value('catherine_pc_question_mouse_owner')
            if question:
                phase,kind=struct.unpack('<2I',probe.read(question+8,8))
                if phase==4:row['question_type']=kind
            if row.get('cursor',0)>=398:
                row['action_age']=struct.unpack('<2I',probe.read(player+0x178,8))
                row['turn_angle']=struct.unpack('<f',probe.read(player+0x118,4))[0]
                row['facing']=struct.unpack('<2i',probe.read(player+0x170,8))
                node=probe.q(probe.q(player+0x88d8)+8);queue=[]
                for _ in range(12):
                    if not node:break
                    command=probe.q(node+0x18)
                    queue.append(dict(node=hex(node),command=hex(command),
                        values=struct.unpack('<4i',probe.read(command,16))))
                    node=probe.q(node+0x30)
                row['queue']=queue
                row['grab']=dict(block=hex(probe.q(player+0x700)),
                    position=struct.unpack('<3i',probe.read(player+0x868,12)),
                    offset=struct.unpack('<3i',probe.read(player+0x718,12)))
                grid=probe.q(probe.q(probe.q(0x7000ccac90))+0x78260)
                if grid:
                    gx,gy,gz=row['player_grid'];cells=[]
                    for dy in (-1,0,1):
                        for dz in (-1,0,1):
                            xyz=(gx,gy+dy,gz+dz)
                            cell=grid+0x38+(xyz[1]%48)*0x2800+(xyz[2]%16)*0x280+(gx%16)*0x28
                            owner=probe.q(cell+0x18)
                            values=dict(xyz=xyz,flags=struct.unpack('<I',probe.read(cell+0x10,4))[0],owner=hex(owner))
                            if owner:values.update(block_flags=struct.unpack('<I',probe.read(owner+0xec,4))[0],
                                position=struct.unpack('<3i',probe.read(owner+0x108,12)))
                            cells.append(values)
                    row['cells']=cells
            result['samples'].append(row)
            if elapsed>=next_progress:
                next_progress=elapsed+10;print(json.dumps(row),flush=True)
            if row.get('question_type')==84:
                session.cap('endautoplay');result['notice']=row;break
            time.sleep(.003 if row.get('cursor',0)>=398 else .02)
        session.cap('after')
        result['maximum_cursor']=max((r.get('cursor',0) for r in result['samples']),default=0)
        result['highest_grid_y']=max((r['player_grid'][1] for r in result['samples']),default=0)
        if args.require_progress:
            assert not result.get('notice'),('Unexpected end-of-autoplay notice',result['notice'])
            assert result['highest_grid_y']>=args.require_progress,('Route did not reach the required progress',result['highest_grid_y'])
        result['passed']=True
    except Exception as error:
        result['error']=repr(error)
        raise
    finally:
        cleanup_error=None
        try:
            if probe:probe.close()
            session.close()
            validation=json.loads((session.folder/'validation.json').read_text())
            assert validation['exe_sha256']==result['exe_sha256']
            assert validation['user_data_unchanged'] and validation['snapshots_unchanged']
            result['validation']=validation
        except Exception as error:
            cleanup_error=error;result.update(passed=False,cleanup_error=repr(error))
        temporary=out/(tag+'.partial.json')
        with temporary.open('x',encoding='utf-8')as stream:json.dump(result,stream,indent=2)
        artifact=out/(tag+'.json');temporary.replace(artifact)
        print(json.dumps(dict(artifact=str(artifact),**{k:v for k,v in result.items()
            if k not in ('samples','validation','stage_phase_table','script','command_dispatch_table','actor_command_table')})),flush=True)
        if cleanup_error:raise cleanup_error


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',type=Path,required=True)
    parser.add_argument('--assets-pak',type=Path,required=True)
    parser.add_argument('--fps',type=int,choices=(30,240),required=True)
    parser.add_argument('--seconds',type=float,default=170)
    parser.add_argument('--renderer-env',action='append',default=[])
    parser.add_argument('--require-progress',type=int,default=0,help='Optional route assertion; no guest-state manipulation')
    args=parser.parse_args();assert 2<=args.seconds<=300
    run(args)
