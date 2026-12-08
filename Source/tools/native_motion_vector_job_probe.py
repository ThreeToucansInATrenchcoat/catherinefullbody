"""Observe naturally queued Class7 vector jobs without changing guest state.

Queue reads are asynchronous discovery, not coherent curve acceptance. The real
callback fixture supplies curve/timing acceptance; this probe identifies live
owners, controller fields, job lifetimes and the number of concurrent jobs.
"""
import argparse
import gzip
import json
import math
from pathlib import Path
import struct
import time
from types import SimpleNamespace
import test_localized_ui as ui
from ultrawide_game_check import sha
from native_motion_probe import NativeProbe

ROOT = Path(__file__).resolve().parents[2]


def run(a):
    a.exe=a.exe.resolve(strict=True);a.assets_pak=a.assets_pak.resolve(strict=True)
    tag=f'beta-vector-jobs-{a.fps}-{time.time_ns()}'
    out=ROOT/'Build/native-motion'
    ini=out/(tag+'.ini')
    ini.write_text('[Catherine]\nVersion=7\ndevmenu=true\nTextLanguage=en\n'
        f'Fps={a.fps}\nWindowHeight=720\nVSync=false\nAntiAliasing=0\n'
        'P1Device=qa:controller-1\n[Game]\nPuzzleDifficulty=0\nPuzzleType=0\n')
    ui.a=SimpleNamespace(prefix=tag,exe=str(a.exe),assets_pak=a.assets_pak)
    session=ui.Session('en',level=10705,settings_from=ini,renderer_env=['CATHERINE_QA_NATIVE_ACTORS=1'])
    probe=None
    result=dict(passed=False,exe_sha256=sha(a.exe),qa=str(session.folder),fps=a.fps,samples=[],scope='Read-only asynchronous live queue discovery; natural phase and coherent curve acceptance are separate.')
    try:
        session.send('wait_ready',target=10705);session.send('wait',seconds=2)
        probe=NativeProbe(session)
        deadline=time.monotonic()+15;parent=0
        while time.monotonic()<deadline:
            count=probe.value('qa_native_actor_count','<I');assert count<=256
            for row in struct.iter_unpack('<5Q2I3fI',probe.read(probe.symbol('qa_native_actor_roster'),count*64)):
                if row[1]==0x7000ac2c48:
                    parent=row[0];break
            if parent:break
            time.sleep(.01)
        assert parent and probe.q(parent)==0x7000ac2c48,'Typed Class7 owner not observed'
        job_vt=probe.q(0x7000ccb058)+0x10
        methods=struct.unpack('<8Q',probe.read(job_vt,64))
        assert 0x700019f5c0 in methods,('Vector job callback identity',hex(job_vt),list(map(hex,methods)))
        result.update(parent=hex(parent),parent_vtable=hex(probe.q(parent)),controller_vtable=hex(probe.q(parent+0x508)),
            category_fields=struct.unpack('<2I',probe.read(parent+0xe0,8)),job_vtable=hex(job_vt),job_methods=list(map(hex,methods)),
            easing_constant=struct.unpack('<f',probe.read(0x700071a198,4))[0],easing_second_constant=struct.unpack('<f',probe.read(0x7000719e1c,4))[0])
        session.cap('before')
        if a.autoplay:
            probe.input(buttons=128);time.sleep(.12);probe.input();time.sleep(.7)
            probe.input(buttons=2);time.sleep(.1);probe.input()
        begin=time.monotonic()
        while time.monotonic()-begin<a.seconds:
            assert probe.q(parent)==0x7000ac2c48
            head=probe.q(parent+0x3e0);todo=[head];seen=set();jobs=[]
            try:
                while todo:
                    job=todo.pop()
                    if not job or job in seen:continue
                    assert len(seen)<512,'Unexpected job queue size'
                    seen.add(job)
                    raw=probe.read(job,0xa0)
                    vt=struct.unpack_from('<Q',raw)[0]
                    todo.extend(struct.unpack_from('<2Q',raw,0x18))
                    owner,target=struct.unpack_from('<2Q',raw,0x30)
                    if vt!=job_vt or owner!=parent or target!=parent+0x3f0:continue
                    delay,age,duration=struct.unpack_from('<3f',raw,0x88)
                    if not all(math.isfinite(v) for v in (delay,age,duration)):continue
                    jobs.append(dict(job=hex(job),delay=delay,age=age,duration=duration,ease=raw[0x94],relative=raw[0x95]))
                stable=head==probe.q(parent+0x3e0)
            except OSError:
                stable=False
            controller=probe.read(parent+0x508,0x40)
            controller_vt=struct.unpack_from('<Q',controller)[0]
            controller_state=struct.unpack_from('<I',controller,0x2c)[0]
            phase=struct.unpack_from('<f',controller,0x30)[0]
            result['samples'].append(dict(controller_vtable=hex(controller_vt),controller_state=controller_state,controller_elapsed=phase if math.isfinite(phase) else None,t=time.monotonic()-begin,stable_head=stable,queue_nodes=len(seen),jobs=jobs,
                controller_phase=struct.unpack('<2I',probe.read(parent+0x508+0x2c,8)),
                output=struct.unpack('<3f',probe.read(parent+0x3f0+0x10,12))))
            time.sleep(.01)
        session.cap('after')
        result.update(passed=True,max_concurrent_vector_jobs=max((len(r['jobs']) for r in result['samples']),default=0),
            vector_job_observations=sum(len(r['jobs']) for r in result['samples']),
            unique_job_addresses=len({j['job'] for r in result['samples'] for j in r['jobs']}))
        assert result['vector_job_observations']>0,'No naturally queued vector jobs were observed'
    except Exception as error:
        result.update(passed=False,error=repr(error))
        raise
    finally:
        close_error=None
        try:
            if probe:probe.close()
            session.close()
            validation=json.loads((session.folder/'validation.json').read_text())
            assert validation['exe_sha256']==result['exe_sha256'] and validation['user_data_unchanged'] and validation['snapshots_unchanged']
            result['validation']=validation
        except Exception as error:
            close_error=error;result.update(passed=False,cleanup_error=repr(error))
        path=out/(tag+'.json.gz')
        with gzip.open(path,'wt',encoding='utf-8') as f:json.dump(result,f)
        print(json.dumps(dict(artifact=str(path),**{k:v for k,v in result.items() if k not in ('samples','validation')})),flush=True)
        if close_error:raise close_error
    return result


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--assets-pak',type=Path,required=True)
    p.add_argument('--exe',type=Path,default=ROOT/'Build/Catherine1.exe')
    p.add_argument('--fps',type=int,choices=(30,60,120,240),required=True)
    p.add_argument('--seconds',type=float,default=25)
    p.add_argument('--autoplay',action='store_true')
    a=p.parse_args();assert 2<=a.seconds<=120
    run(a)
