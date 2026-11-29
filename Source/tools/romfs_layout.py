"""Build native RomFS directory metadata from validated, extracted file records."""
import struct
from pathlib import PurePosixPath

EMPTY = 0xffffffff

def align(value, boundary):
    return (value + boundary - 1) // boundary * boundary

def name_hash(parent, name):
    value = parent ^ 123456789
    for byte in name:
        value = (((value >> 5) | (value << 27)) & 0xffffffff) ^ byte
    return value

def buckets(count):
    size = max(3, count | 1)
    while any(size % divisor == 0 for divisor in range(3, int(size ** .5) + 1, 2)):
        size += 2
    return [EMPTY] * size

def build_layout(files):
    """Return total size, metadata segments and absolute file data offsets."""
    records = sorted(files, key=lambda row: row['path'].encode('utf-8'))
    assert len({row['path'] for row in records}) == len(records)
    directory_names = {''}
    for row in records:
        path = PurePosixPath(row['path'])
        assert not path.is_absolute() and all(part not in ('.', '..') for part in path.parts)
        assert row['size'] >= 0 and '\\' not in row['path']
        directory_names.update(str(parent) for parent in path.parents if str(parent) != '.')
    names = sorted(directory_names, key=lambda name: name.encode('utf-8'))
    directory_offsets = {}
    cursor = 0
    for name in names:
        directory_offsets[name] = cursor
        cursor += 24 + align(len(PurePosixPath(name).name.encode('utf-8')) if name else 0, 4)
    directory_table = bytearray(cursor)
    file_offsets = {}
    cursor = 0
    for row in records:
        file_offsets[row['path']] = cursor
        cursor += 32 + align(len(PurePosixPath(row['path']).name.encode('utf-8')), 4)
    file_table = bytearray(cursor)
    child_dirs = {name: [] for name in names}
    child_files = {name: [] for name in names}
    for name in names[1:]:
        parent = str(PurePosixPath(name).parent)
        child_dirs['' if parent == '.' else parent].append(name)
    for row in records:
        parent = str(PurePosixPath(row['path']).parent)
        child_files['' if parent == '.' else parent].append(row['path'])
    dir_hash = buckets(len(names))
    file_hash = buckets(len(records))
    data_offsets = {}
    data_end = 512
    for row in records:
        data_end = align(data_end, 16)
        data_offsets[row['path']] = data_end
        data_end += row['size']
    for name in names:
        at = directory_offsets[name]
        parent = str(PurePosixPath(name).parent) if name else ''
        parent = '' if parent == '.' else parent
        siblings = child_dirs[parent]
        sibling = siblings[siblings.index(name) + 1] if name and siblings.index(name) + 1 < len(siblings) else None
        short = PurePosixPath(name).name.encode('utf-8') if name else b''
        slot = name_hash(directory_offsets[parent], short) % len(dir_hash)
        struct.pack_into('<6I', directory_table, at, directory_offsets[parent],
                         directory_offsets[sibling] if sibling else EMPTY,
                         directory_offsets[child_dirs[name][0]] if child_dirs[name] else EMPTY,
                         file_offsets[child_files[name][0]] if child_files[name] else EMPTY,
                         dir_hash[slot], len(short))
        directory_table[at + 24:at + 24 + len(short)] = short
        dir_hash[slot] = at
    for row in records:
        path = row['path']; at = file_offsets[path]
        parent = str(PurePosixPath(path).parent)
        parent = '' if parent == '.' else parent
        siblings = child_files[parent]; index = siblings.index(path)
        sibling = siblings[index + 1] if index + 1 < len(siblings) else None
        short = PurePosixPath(path).name.encode('utf-8')
        slot = name_hash(directory_offsets[parent], short) % len(file_hash)
        struct.pack_into('<IIQQII', file_table, at, directory_offsets[parent],
                         file_offsets[sibling] if sibling else EMPTY,
                         data_offsets[path] - 512, row['size'], file_hash[slot], len(short))
        file_table[at + 32:at + 32 + len(short)] = short
        file_hash[slot] = at
    metadata_offset = align(data_end, 16)
    parts = [struct.pack('<' + 'I' * len(dir_hash), *dir_hash), bytes(directory_table),
             struct.pack('<' + 'I' * len(file_hash), *file_hash), bytes(file_table)]
    header = [80]
    cursor = metadata_offset
    for part in parts:
        header += [cursor, len(part)]
        cursor += len(part)
    header += [512]
    return cursor, [(0, struct.pack('<10Q', *header)), (metadata_offset, b''.join(parts))], data_offsets
