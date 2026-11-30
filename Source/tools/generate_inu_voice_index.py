"""Read-only HCA voice fingerprints; require disjoint music/environment headers."""
from pathlib import Path
import struct
import game_assets as game


def main():
    voice, other = set(), set()
    for row in game.f.index:
        if not row["path"].endswith(".awb"):
            continue
        game.f.seek(row["offset"])
        magic, version, width, id_width, unused, count, alignment, key = struct.unpack("<4sBBBBIHH", game.f.read(16))
        assert magic == b"AFS2" and width in (2, 4, 8) and 0 < count < 100000 and alignment
        game.f.seek(row["offset"] + 16 + id_width * count)
        table = game.f.read(width * (count + 1))
        offsets = [int.from_bytes(table[i:i + width], "little") for i in range(0, len(table), width)]
        is_voice = "/evv_awb/" in row["path"] or "_voice.awb" in row["path"] or row["path"].endswith("/voice.awb")
        for start, end in zip(offsets, offsets[1:]):
            start = (start + alignment - 1) // alignment * alignment
            if end - start < 96:
                continue
            assert 0 <= start < end <= row["size"]
            game.f.seek(row["offset"] + start)
            raw = game.f.read(96)
            assert bytes(value & 127 for value in raw[:4]) == b"HCA\0"
            value = 14695981039346656037
            for byte in raw:
                value = ((value ^ byte) * 1099511628211) & 0xffffffffffffffff
            (voice if is_voice else other).add(value)
    assert voice and not voice.intersection(other), "Voice fingerprint overlaps music/environment"
    output = Path(__file__).resolve().parents[1] / "imports/graphics/src/inu_voice_index.h"
    output.write_text("// Generated HCA header fingerprints only; no original audio. Music/environment banks are disjoint.\n#pragma once\n#include <cstdint>\ninline constexpr uint64_t catherine_inu_voice_headers[]={\n" +
                      "".join(f"0x{value:016x}ull,\n" for value in sorted(voice)) + "};\n", encoding="utf-8")
    print(f"PASS {len(voice)} voice fingerprints, {len(other)} nonvoice fingerprints, zero overlaps")


if __name__ == "__main__":
    main()
