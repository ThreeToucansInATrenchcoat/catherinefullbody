"""Compare natural recovery phases using explicit asynchronous boundary intervals.

These captures establish the real phase, timing and property endpoints. Exact
curve/rounding acceptance is supplied by native_environment_callback_test.py;
asynchronous reads are not presented as coherent per-render publications.
"""
import argparse
import json
import math
from pathlib import Path


def interval_gap(a, b):
    return max(0.0, a[0]-b[1], b[0]-a[1])


def observation(path, fps):
    data=json.loads(path.read_text())
    assert data['passed'] and data['fps']==fps
    for key in ('user_data_unchanged','snapshots_unchanged'):
        assert data['validation'][key], key
    assert data['class9_calls_after_ready']>0
    assert data['class9_vt']=='0x7000ac2fd0'
    assert data['class9_caller']=='0x700018bd04'
    assert data['autoplay_stop']['progress']==114
    assert data['autoplay_stop_confirmed']['question_type']==26
    assert not int(data['autoplay_stop_confirmed']['request_flags'],16)&0x100
    samples=data['samples']
    indices=[i for i,row in enumerate(samples) if row['boss_action']==5]
    assert indices and indices==list(range(indices[0],indices[-1]+1))
    assert 0<indices[0] and indices[-1]+1<len(samples), 'Incomplete recovery lifetime'
    phases=[]
    for phase in range(4):
        selected=[i for i in indices if samples[i]['boss_environment_phase']==phase]
        assert selected and selected==list(range(selected[0],selected[-1]+1))
        lo,hi=selected[0],selected[-1]
        entry=(samples[lo-1]['t'],samples[lo]['t'])
        exit=(samples[hi]['t'],samples[hi+1]['t'])
        phases.append(dict(phase=phase,entry=entry,exit=exit,
            duration_interval=(exit[0]-entry[1],exit[1]-entry[0])))
    assert [samples[i]['boss_environment_phase'] for i in indices]==sorted(
        samples[i]['boss_environment_phase'] for i in indices)
    active=[samples[i] for i in indices if samples[i]['boss_environment_phase']==3]
    for row in active:
        assert all(math.isfinite(v) for key in ('rgb','fog','light') for v in row[key])
    players=[p for p in data['player_samples']
        if samples[indices[0]]['t']<=p['t']<=samples[indices[-1]]['t']]
    assert players and all(p['puzzle_phase']==32 for p in players)
    assert all(tuple(p['stage_floor'])==(9,6) for p in players)
    assert len({tuple(p['position']) for p in players})==1
    return dict(artifact=str(path),fps=fps,exe_sha256=data['exe_sha256'],phases=phases,
        player_position=players[0]['position'],calls=data['class9_calls'],
        native_updates=data['native_updates'],autoplay_goal_notices=len(data['goal_prompts']),
        endpoints={key:active[-1][key] for key in ('rgb','fog','light')},
        distinct_properties={key:len({tuple(r[key]) for r in active}) for key in ('rgb','fog','light')})


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reference',type=Path,required=True)
    parser.add_argument('--native',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    reference=observation(args.reference,30)
    native=observation(args.native,240)
    assert reference['exe_sha256']==native['exe_sha256']
    assert reference['player_position']==native['player_position']
    assert native['native_updates']>0 and reference['native_updates']==0
    comparisons=[]
    # Native completion may occur within the authored 30 Hz boundary. Compare
    # interval separation, retaining polling uncertainty instead of hiding it
    # inside a loose percentage of a several-second lifetime.
    for a,b in zip(reference['phases'],native['phases']):
        gap=interval_gap(a['duration_interval'],b['duration_interval'])
        assert gap<=1/30+1e-4, (a['phase'],a,b,gap)
        comparisons.append(dict(phase=a['phase'],reference_duration=a['duration_interval'],
            native_duration=b['duration_interval'],minimum_duration_difference=gap))
    errors={key:max(abs(a-b) for a,b in zip(reference['endpoints'][key],native['endpoints'][key]))
        for key in ('rgb','fog','light')}
    assert errors['rgb']<=1/255+1e-6 and errors['fog']<=1e-5 and errors['light']<=1e-5, errors
    for key in ('rgb','light'):
        assert native['distinct_properties'][key]>reference['distinct_properties'][key]>1
    result=dict(passed=True,reference=reference,native=native,phases=comparisons,endpoint_errors=errors,
        scope='Natural phase/lifetime and endpoint acceptance with asynchronous boundary intervals. '
              'Exact four-property curves, brightness rounding and pause/lifetime guards remain '
              'covered separately by the actual callback fixtures. Other boss phases remain open.',
        autoplay_followup_required=native['autoplay_goal_notices']!=reference['autoplay_goal_notices'])
    args.output.write_text(json.dumps(result,indent=2))
    print(json.dumps(dict(passed=True,output=str(args.output),phases=comparisons,
        endpoint_errors=errors,autoplay_followup_required=result['autoplay_followup_required'])))


if __name__=='__main__':
    main()
