"""Add exact developer-entry fingerprints from the Japanese gameSequence.pac."""
from pathlib import Path
import argparse, hashlib, json, re, struct

ROOT = Path(__file__).resolve().parents[2]

def generate(pac, descriptors):
    files = {}
    at = 0
    while at + 256 <= len(pac) and pac[at]:
        name = pac[at:at + 252].split(b'\0')[0].decode('ascii')
        size = struct.unpack_from('<I', pac, at + 252)[0]
        assert size and at + 256 + size <= len(pac)
        files[name] = pac[at + 256:at + 256 + size]
        at = (at + 256 + size + 63) & ~63
    originals = {}
    for match in re.finditer(r'^\{(\d+),([^\n]+)', descriptors, re.M):
        values = match[0][1:].split(',')
        originals.setdefault(int(values[0]), [int(v) for v in values[:13]])
    lines = ['/* Generated metadata only; no script instructions or text. */']
    report = []
    for recipe, old in originals.items():
        _, stage, floor, time, *_ = old
        data = files['story_%02d.bf' % stage]
        word = lambda off: struct.unpack_from('<I', data, off)[0]
        declared, words, code, labels, labeloff = [word(off) for off in (4, 0x48, 0x4c, 0x38, 0x3c)]
        assert data[8:12] == b'FLW0' and len(data) == declared + 240
        assert data[0x70:0x90].split(b'\0')[0] == ('story_day_%02d' % stage).encode()
        assert code + words * 4 == word(0x5c)
        # Native CALL_PUZZLE takes floor, stage and mode, in this exact order.
        needle = struct.pack('<4I', (floor << 16) | 0x1d, (stage << 16) | 0x1d, 0x1d, 0x20000008)
        matches = [i for i in range(words - 3) if data[code + 4*i:code + 4*i + 16] == needle]
        assert len(matches) == 1, (recipe, matches)
        entry = matches[0]
        # Prove each verified entry retains the previously established PCs.
        assert [entry, entry + 3, entry + 4] == old[4:7], recipe
        digest = 0xcbf29ce484222325
        for value in data:
            digest = ((digest ^ value) * 0x100000001b3) & 0xffffffffffffffff
        sha = hashlib.sha256(data).hexdigest()
        fields = [recipe, stage, floor, time, entry, entry+3, entry+4, declared, len(data), words, code, labels, labeloff]
        lines.append('{' + ','.join(map(str, fields)) + ',0x%016xull,"story_day_%02d","%s"},' % (digest, stage, sha))
        report.append(dict(recipe=recipe, sha256=sha, entry=entry, declared=declared, size=len(data)))
    return '\n'.join(lines) + '\n', report

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('pac', type=Path)
    parser.add_argument('--output', type=Path, default=ROOT/'Source/imports/base/dev-start/generated/include/japanese-entry-descriptors.inc')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    text, rows = generate(args.pac.read_bytes(), (ROOT/'Source/imports/base/dev-start/generated/include/entry-descriptors.h').read_text())
    if args.check:
        assert args.output.read_text() == text
    else:
        args.output.write_text(text, encoding='ascii', newline='\n')
    print(json.dumps(dict(passed=True, profiles=len(rows), entry_arguments_and_pcs_verified=True, samples=rows)))
