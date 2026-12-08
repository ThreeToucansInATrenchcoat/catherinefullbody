"""Audit coherent knock-off handoff separately from later falling/death phases."""
import argparse
import json
from pathlib import Path


def audit(case):
    assert case['coherent_missed'] == 0, 'Lost player publications'
    rows = case['coherent']
    starts = [r for r in rows if r['event'] == 0 and r['state'] == 0x1400001]
    assert len(starts) == 1, 'Expected one real-input knock-off entry'
    start = starts[0]
    paired = [r for r in rows if r['event'] == 1 and r['actor'] == start['actor']
              and r['frame'] == start['frame']]
    assert len(paired) == 1, 'Missing or ambiguous common-update exit'
    end = paired[0]
    assert end['state'] == 0x801, 'Knock-off did not hand off in the same update'
    assert start['position'] == [1050.0, 525.0, 1050.0], 'Different contact fixture'
    assert end['position'][::2] == start['position'][::2], 'Unexpected lateral movement'
    dt = start['delta']
    assert 0 < dt < .1
    expected = 30.0 if case['fps'] == 30 else 900 * min(dt, 1 / 30) + 300 * max(0, dt - 1 / 30)
    displacement = start['position'][1] - end['position'][1]
    assert abs(displacement - expected) < .01, ('Initial native fall step', displacement, expected)
    following = next(r for r in rows if r['event'] == 0 and r['actor'] == start['actor']
                     and r['frame'] > start['frame'])
    assert following['frame'] == start['frame'] + 1 and following['state'] == 0x801
    return dict(fps=case['fps'], qa=case['qa'], actor=start['actor'],
                entry_frame=start['frame'], exit_frame=end['frame'],
                displacement=displacement, expected_displacement=expected,
                error=abs(displacement - expected), passed=True)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--input', action='append', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    args = p.parse_args()
    results = []
    for path in args.input:
        for case in json.loads(path.read_text())['results']:
            results.append(dict(source=str(path), **audit(case)))
    assert {r['fps'] for r in results} >= {0, 30, 60, 120, 240}
    report = dict(passed=True, results=results,
                  scope='The transient contact state hands off within one common update, including its first elapsed fall step. Later death/expiry phases remain separate.')
    args.output.write_text(json.dumps(report, indent=2))
    print(json.dumps(dict(passed=True, cases=len(results), max_error=max(r['error'] for r in results))))


if __name__ == '__main__':
    main()
