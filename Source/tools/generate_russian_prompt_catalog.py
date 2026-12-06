"""Match Russian prompt atlases to their Western counterparts; emit hashes only."""
from pathlib import Path
import hashlib, io, json, re, struct
from PIL import Image
import cpk_translation as cpk
import game_assets as game
from generate_live_language_textures import expanded

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT/'Build/russian-prompts'


def contents(data, name='', depth=0):
    data = expanded(data)
    yield name, data
    if depth >= 3 or len(data) < 16:
        return
    count = struct.unpack_from('<I', data, 4)[0]
    if not 0 < count < 8192 or 16+176*count > len(data):
        return
    rows = []
    for i in range(count):
        row = data[16+176*i:16+176*(i+1)]
        label = row[:128].split(b'\0')[0]
        stored, offset = struct.unpack_from('<I', row, 128)[0], struct.unpack_from('<I', row, 152)[0]
        if not label or offset < 16+176*count or offset+stored > len(data):
            return
        rows.append((label.decode('utf-8'), offset, stored))
    for label, offset, stored in rows:
        yield from contents(data[offset:offset+stored], label, depth+1)


def dds(payload):
    start = 0
    while True:
        at = payload.find(b'DDS ', start)
        if at < 0:
            return
        start = at+4
        if at+128 > len(payload) or struct.unpack_from('<I', payload, at+4)[0] != 124:
            continue
        h, w = struct.unpack_from('<II', payload, at+12)
        kind = payload[at+84:at+88]
        levels = max(1, struct.unpack_from('<I', payload, at+28)[0])
        if kind not in [b'DXT1', b'DXT3', b'DXT5'] or not 0 < w <= 8192 or not 0 < h <= 8192 or levels > 16:
            continue
        block = 8 if kind == b'DXT1' else 16
        base = ((w+3)//4)*((h+3)//4)*block
        size = sum(((max(1,w>>i)+3)//4)*((max(1,h>>i)+3)//4)*block for i in range(levels))
        if at+128+size <= len(payload):
            yield at+128, size, w, h, levels, base


def surfaces(data):
    result = {}
    for member, payload in contents(data):
        for i, spec in enumerate(dds(payload)):
            at, size, w, h, levels, base, *_ = spec
            if payload[at-44:at-40] != b'DXT5':
                continue
            result[member, i] = (spec, payload[at:at+base], payload[at-128:at+size])
    return result


def main():
    OUT.mkdir(exist_ok=True)
    source = (ROOT/'Source/imports/graphics/src/nvn/controller_art_catalog.inc').read_text()
    known = {h: int(kind) for kind, h in re.findall(r'\{(\d+),\s*\d+,\s*\d+,\s*"([0-9a-f]{40})"', source)}
    report = []
    entries = []
    seen = set()
    for archive in ['Base', 'Keyfree', 'Model', 'Puzzle']:
        path = ROOT/'Build/russian-merged'/f'{archive}.cpk'
        _, toc, base = cpk.archive(path)
        originals = {cpk_name(row): row for row in toc[4] if not cpk_name(row).startswith('russian/')}
        with path.open('rb') as stream:
            def read(row):
                stream.seek(base+row['FileOffset'])
                return bytes(game.decompress(stream.read(row['FileSize'])))
            for row in toc[4]:
                name = cpk_name(row)
                if not name.startswith('russian/') or not name.lower().endswith(('.apk', '.spd', '.gmd', '.dds')):
                    continue
                old = surfaces(read(originals[name[8:]]))
                matches = {key: known[hashlib.sha1(value[1]).hexdigest()] for key, value in old.items()
                           if hashlib.sha1(value[1]).hexdigest() in known}
                if not matches:
                    continue
                translated = surfaces(read(row))
                for key, kind in matches.items():
                    assert key in translated, (name, key)
                    spec, pixels, image = translated[key]
                    at, size, w, h, levels, length, *_ = spec
                    assert spec[2:4] == old[key][0][2:4]
                    sha = hashlib.sha1(pixels).hexdigest()
                    samples = [0, length//4, length//2, 3*length//4]
                    quick = 1469598103934665603
                    for offset in samples:
                        for value in pixels[offset:offset+32]:
                            quick = ((quick ^ value)*1099511628211) & ((1<<64)-1)
                    tag = f'{kind}-{len(report)}'
                    (OUT/(tag+'.dds')).write_bytes(image)
                    Image.open(io.BytesIO(image)).save(OUT/(tag+'.png'))
                    report.append(dict(kind=kind, archive=archive, path=name, member=key[0], surface=key[1],
                                       width=w, height=h, levels=levels, sha1=sha, tag=tag))
                    if sha not in seen:
                        entries += [f'// Russian {archive}.cpk {name}' + (f' -> {key[0]}' if key[0] else ''),
                                    '{'+f'{kind},{w},{h},"{sha}",'+
                                    '{'+','.join(map(str, samples))+'},'+f'0x{quick:016x}ull'+'},']
                        seen.add(sha)
                    print('Matched', kind, name, key, 'mips', levels, flush=True)
    assert {9, 10, 11, 14, 16, 19} <= {row['kind'] for row in report}, sorted({r['kind'] for r in report})
    (ROOT/'Source/imports/graphics/src/nvn/controller_art_russian_catalog.inc').write_text(
        '// Russian atlas identities only; no game artwork. Hashes cover the base mip.\n'+'\n'.join(entries)+'\n', encoding='utf-8')
    (OUT/'catalog.json').write_text(json.dumps(report, indent=2), encoding='utf-8')


def cpk_name(row):
    return '/'.join(value for value in (row['DirName'], row['FileName']) if value)


if __name__ == '__main__':
    main()
