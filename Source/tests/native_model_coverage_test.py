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
print('PASS: scene coverage cannot be hidden by passing clips elsewhere.')
