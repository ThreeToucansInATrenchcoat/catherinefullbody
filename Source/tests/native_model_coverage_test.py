"""A passing scene must not hide an unobserved or missing scene in a matrix."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from native_motion_model_validate import compare_cases


def capture(level, fps, clip=3, advancing=True):
    return dict(level=level, fps=fps, coherent_missed=0, samples=[
        dict(model='0x10000', ids=[1, 2, 3, 4], frame=i, delta=1/fps,
             clip=dict(id=clip, elapsed=i/fps if advancing else 1.0))
        for i in range(fps*2)])


good = [capture(1, 30), capture(1, 240)]
assert compare_cases(good)['passed']
unmatched = good + [capture(2, 30), capture(2, 240, clip=9)]
result = compare_cases(unmatched)
assert not result['passed'] and result['levels'][1]['compared'] == 0
held = good + [capture(2, 30, advancing=False), capture(2, 240, advancing=False)]
assert not compare_cases(held)['passed']
assert not compare_cases(good, {1, 2})['passed']
assert not compare_cases(good + [capture(2, 30)], {1, 2})['passed']
assert not compare_cases(good + [capture(1, 240)])['passed']
assert not compare_cases([])['passed']
try:
    lost = capture(1, 240)
    lost['coherent_missed'] = 1
    compare_cases([capture(1, 30), lost])
except AssertionError:
    pass
else:
    raise AssertionError('Lost coherent records must not be accepted')


def named_capture(fps, serial, model, path='event/actor.GMD'):
    report = capture(1, fps)
    report['resource_missed'] = 0
    report['resources'] = [dict(kind=3, serial=serial, model=model, path=path)]
    for row in report['samples']:
        row.update(model=model, ids=[0xffffffff]*3+[0], resource_serial=serial)
    return report


named = [named_capture(30, 11, '0x10000'), named_capture(240, 99, '0x50000')]
assert compare_cases(named)['passed']  # Heap addresses/serials differ between processes.
assert not compare_cases([named[0], named_capture(240, 99, '0x50000', 'event/other.GMD')])['passed']
assert compare_cases(good+named, {1})['passed'] is False  # Ambiguous duplicate captures.
for broken in ('pending', 'wrong_model', 'missing', 'conflict', 'lost'):
    native = named_capture(240, 99, '0x50000')
    if broken == 'pending':
        native['resources'][0]['kind'] = 1
    elif broken == 'wrong_model':
        native['resources'][0]['model'] = '0x60000'
    elif broken == 'missing':
        native['resources'] = []
    elif broken == 'conflict':
        native['resources'].append(dict(kind=3, serial=99, model='0x50000', path='event/other.GMD'))
    else:
        native['resource_missed'] = 1
    try:
        compare_cases([named[0], native])
    except AssertionError:
        pass
    else:
        raise AssertionError(f'Invalid filename lifetime was accepted: {broken}')

mixed_reference = capture(1, 30)
mixed_reference['samples'] += named[0]['samples']
mixed_reference['resources'] = named[0]['resources']
mixed_native = capture(1, 240)
mixed_native['samples'] += named[1]['samples']
mixed_native['resources'] = named[1]['resources']
assert len(compare_cases([mixed_reference, mixed_native])['results']) == 2
print('PASS: per-scene coverage and filename identities reject missing, pending, lost or reused bindings.')

# A real startup/title model must not make an otherwise empty story scene pass.
title_only = [named_capture(30, 10, '0x10000', 'field/obj/m091_001.GMD'),
              named_capture(240, 20, '0x50000', 'field/obj/m091_001.GMD')]
assert not compare_cases(title_only)['passed']
for report in title_only:report['level'] = 0
assert compare_cases(title_only)['passed']
print('PASS: title transition resources cannot supply another scene coverage.')

# The actual SDK advances using the previous publication's delta. Include
# strongly different loader stalls; indexing the current delta must not pass.
from native_motion_model_validate import rates
clock_cases=[]
for fps,stall in ((30,1.8),(240,.3)):
 report=capture(3,fps);phase=0
 for i,row in enumerate(report['samples']):
  row['delta']=stall if i==2 else 1/fps
  row['clip']['elapsed']=phase
  phase+=row['delta']*1.3
 measured=next(iter(rates(report).values()))['rate']
 assert abs(measured-1.3)<1e-10, measured
 clock_cases.append(report)
assert compare_cases(clock_cases)['passed']
print('PASS: variable elapsed clocks compare the actual SDK publication order.')
