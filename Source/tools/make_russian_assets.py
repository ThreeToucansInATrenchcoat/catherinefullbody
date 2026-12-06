"""Prepare the combined Western/Russian profile from private inputs.

Only hashes, layout metadata and input paths enter the source manifest. The
translation IPS and game payloads remain local. The shipped converter builds
the combined package from an ordinary exefs/romfs extraction plus its optional
patch/ directory, keeping the original Western languages intact.
"""
from pathlib import Path
import argparse, base64, copy, functools, hashlib, json, struct, zipfile, zlib

ROOT = Path(__file__).resolve().parents[2]
BLOCK = 262144
ARCHIVES = ('Base.cpk', 'Keyfree.cpk', 'Model.cpk', 'Puzzle.cpk')
IPS_HASH = '62069f5c97d9296649079004e00c60ca0a65957a8b196785b5171b005240da13'


def digest(path):
    with Path(path).open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def translate_main(original, patch):
    """Apply verified translation data to the canonical, already relocated image."""
    if hashlib.sha256(patch).hexdigest() != IPS_HASH:
        raise ValueError('This is not the verified Russian IPS translation.')
    image = bytearray(original)
    at = 5
    assert patch[:5] == b'PATCH'
    while patch[at:at+3] != b'EOF':
        offset = int.from_bytes(patch[at:at+3], 'big') - 0x100
        size = int.from_bytes(patch[at+3:at+5], 'big')
        at += 5
        if size:
            data = patch[at:at+size]; at += size
        else:
            size = int.from_bytes(patch[at:at+2], 'big')
            data = patch[at+2:at+3] * size; at += 3
        assert size and len(data) == size and 0x5ca000 <= offset < offset+size <= 0xcd5230
        image[offset:offset+size] = data
    assert at+3 == len(patch)
    # The IPS also updates RELA addends. Re-resolve those pointers rather than
    # leaving the canonical English addresses pointing into translated strings.
    mod = struct.unpack_from('<I', image, 4)[0]
    dynamic = mod + struct.unpack_from('<I', image, mod+4)[0]
    tags = {}
    while True:
        tag, value = struct.unpack_from('<QQ', image, dynamic); dynamic += 16
        if not tag: break
        tags[tag] = value
    count = 0
    for table, length in ((7, 8), (23, 2)):
        for offset in range(tags.get(table, 0), tags.get(table, 0)+tags.get(length, 0), 24):
            if image[offset:offset+24] == original[offset:offset+24]: continue
            target, info, addend = struct.unpack_from('<QQq', image, offset)
            assert info == 1027 and 0 <= target <= len(image)-8
            struct.pack_into('<Q', image, target, 0x7000000000+addend)
            count += 1
    assert count == 8201 and image[:0x5ca000] == original[:0x5ca000]
    return bytes(image)


def main():
    from make_russian_language_manifest import main as generate
    generate()

if __name__=='__main__':main()
