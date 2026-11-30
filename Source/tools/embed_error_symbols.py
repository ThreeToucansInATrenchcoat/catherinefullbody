"""Append a compact, self-contained crash symbol index without changing PE RVAs."""
from pathlib import Path
import argparse
import hashlib
import re
import struct

FOOTER = struct.Struct('<Q8s')
HEADER = struct.Struct('<8sIIII32s')

def embed(exe: Path, map_file: Path):
    data = exe.read_bytes()
    if len(data) >= FOOTER.size:
        size, magic = FOOTER.unpack_from(data, len(data)-FOOTER.size)
        if magic == b'CTHESYM1':
            if size > len(data)-FOOTER.size:
                raise ValueError('Invalid existing symbol overlay')
            data = data[:-size-FOOTER.size]
    if data[:2] != b'MZ': raise ValueError('Expected a PE executable')
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    if data[pe:pe+4] != b'PE\0\0': raise ValueError('Invalid PE header')
    image_size = struct.unpack_from('<I', data, pe+24+56)[0]
    image_base = struct.unpack_from('<Q', data, pe+24+24)[0]
    text = map_file.read_text(encoding='utf-8', errors='replace')
    preferred = re.search(r'Preferred load address is\s+([0-9a-fA-F]+)', text)
    if not preferred or int(preferred[1],16) != image_base:
        raise ValueError('Map/image base mismatch')
    table = {}
    for line in text.splitlines():
        match = re.match(r'\s*0001:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]{12,16})\b', line)
        if not match: continue
        name, address = match[1], int(match[2],16)
        rva = address-image_base
        if not 0 <= rva < image_size: continue
        if rva not in table or name.startswith('f_700'): table[rva] = name
    if not table: raise ValueError('No code symbols found')
    strings = bytearray(); records = bytearray()
    for rva,name in sorted(table.items()):
        records += struct.pack('<II',rva,len(strings))
        strings += name.encode('utf-8')+b'\0'
    payload = HEADER.pack(b'CTHIDX01',1,len(table),len(strings),image_size,hashlib.sha256(data).digest())+records+strings
    # The linker has already replaced the candidate. Never mutate an existing
    # hard-linked executable or a release snapshot in place.
    temporary = exe.with_name(exe.name+'.symbols-building')
    temporary.write_bytes(data+payload+FOOTER.pack(len(payload),b'CTHESYM1'))
    temporary.replace(exe)
    return dict(symbols=len(table),overlay_bytes=len(payload)+FOOTER.size,exe_sha256=hashlib.sha256(exe.read_bytes()).hexdigest())

if __name__ == '__main__':
    parser=argparse.ArgumentParser();parser.add_argument('exe',type=Path);parser.add_argument('map',type=Path);args=parser.parse_args()
    print(embed(args.exe,args.map))
