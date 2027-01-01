"""Install made-up .nup games with the real setup code. Needs no game files or keys.

Linux runs the setup tool. Windows runs Catherine.exe --prepare.
"""
from pathlib import Path
import base64, hashlib, json, os, shutil, struct, subprocess, sys, tempfile, zipfile

ROOT = Path(__file__).resolve().parents[2]
WINDOWS = os.name == 'nt'
exe = Path(sys.argv[1] if len(sys.argv) > 1 else
           ROOT / ('Build/Catherine.exe' if WINDOWS else 'Build/asset-setup-linux/embedded/CatherineAssetSetup')).resolve()

# A Zstandard frame of repeated made-up text, also used by zstd_dispatch_isa_test.py.
PACKED = bytes.fromhex('28b52ffd60b035e50000a06e61746976652d7a7374642d666978747572653a010032edf19309')
TEXT = b'native-zstd-fixture:' * 700


def module(tag):
    """The smallest NSO the setup reads: a header and one uncompressed segment."""
    image = struct.pack('<II', 0, 8) + b'MOD0' + struct.pack('<I', 8) + bytes(16) + tag.ljust(32, b'\0')
    header = bytearray(0x100)
    header[:4] = b'NSO0'
    struct.pack_into('<III', header, 0x10, 0x100, 0, len(image))
    struct.pack_into('<I', header, 0x60, len(image))
    return bytes(header) + image, image


def nup(path, packages):
    """packages: (kind, version, {path: content or (content, frame)})."""
    directories, files, children, names, records, blob = [], [], [], bytearray(), [], bytearray()

    def name(text):
        names.extend(text.encode())
        return len(names) - len(text.encode()), len(text.encode())

    def folder(tree, title=''):
        mine = len(directories)
        directories.append(None)
        nodes = []
        for key, value in sorted(tree.items()):
            if isinstance(value, dict):
                nodes.append(('directory', folder(value, key)))
            else:
                content, stored = value if isinstance(value, tuple) else (value, value)
                blob.extend(bytes(-len(blob) % 16))
                files.append((name(key), len(content), len(blob) if stored else None, len(stored),
                              hashlib.sha256(content).digest(), isinstance(value, tuple)))
                blob.extend(stored)
                nodes.append(('file', len(files) - 1))
        directories[mine] = (*name(title), len(children), len(nodes))
        children.extend(nodes)
        return mine

    for kind, version, content in packages:
        tree = {}
        for key, value in content.items():
            at = tree
            *parents, last = key.split('/')
            for parent in parents:
                at = at.setdefault(parent, {})
            at[last] = value
        first = len(directories)
        directories.append(None)
        parts = {key: folder(value, key) for key, value in sorted(tree.items())}
        directories[first] = (*name(''), len(children), len(parts))
        children.extend(('directory', part) for part in parts.values())
        records.append(struct.pack('<QIIIIBB38x', 0x0100000000001000, first, parts.get('exefs', 0xffffffff),
                                   parts.get('romfs', 0xffffffff), version, kind, 0))
    slots = [index if what == 'directory' else index + len(directories) for what, index in children]
    pool = 0x30 + 0x40 * len(records) + 0x18 * len(directories) + 0x50 * len(files) + 4 * len(slots)
    size = pool + len(names)
    start = (0x80 + size + 15) & ~15
    contents = struct.pack('<4sIQQQQQ', b'TOC\1', len(records), len(directories), len(files), pool, len(names), 0)
    contents += b''.join(records) + b''.join(struct.pack('<IIIIQ', *d, 0) for d in directories)
    contents += b''.join(struct.pack('<IIQQQ32sBBH12x', *title, length, 0 if offset is None else start + offset, packed, digest, codec, 0, 0)
                         for title, length, offset, packed, digest, codec in files)
    contents += struct.pack(f'<{len(slots)}I', *slots) + names
    path.write_bytes(struct.pack('<4sHHQQ32sQQII48x', b'NUP\1', 0x80, 1, 0x80, size, hashlib.sha256(contents).digest(),
                                 start, start + len(blob), len(records), 0) + contents + bytes(start - 0x80 - size) + blob)


main, image = module(b'made-up game')
other_main, other_image = module(b'made-up Japanese game')
big = bytes(range(256)) * 1200  # Longer than one read and one package block.
old = {'exefs/main': main, 'romfs/data/Base.cpk': b'old base'.ljust(64), 'romfs/data/big.bin': big,
       'romfs/data/packed.bin': (TEXT, PACKED), 'romfs/data/empty.bin': b''}
new = {**old, 'romfs/data/Base.cpk': b'new base'.ljust(64)}


def manifest(locale, content, updated, module_image):
    listed, offset = [], 512
    for path, value in content.items():
        value = value[0] if isinstance(value, tuple) else value
        entry = dict(path=path, size=len(value), sha256=hashlib.sha256(value).hexdigest(), romfsOffset=-1)
        if path.startswith('romfs/'):
            entry['romfsOffset'] = offset
            offset = (offset + len(value) + 15) & ~15
        if updated.get(path, content[path]) != content[path]:
            entry['alternatives'] = [dict(size=len(updated[path]), sha256=hashlib.sha256(updated[path]).hexdigest())]
        listed.append(entry)
    return dict(version=1, locale=locale, files=listed, romfsSize=offset, shaders=[],
                romfsMetadata=[dict(offset=0, data=base64.b64encode(b'made-up header').decode())],
                modules=[dict(name='main', base=0x8000000, size=len(module_image), imageSha256=hashlib.sha256(module_image).hexdigest())])


western = manifest('western', old, new, image)
japanese = manifest('ja', {**old, 'exefs/main': other_main}, {}, other_image)

(ROOT / 'Build').mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(prefix='nup setup ', dir=ROOT / 'Build') as temporary:
    base = Path(temporary)
    tools = base / 'program'
    tools.mkdir()
    lists = {'assets-required.json': json.dumps(western), 'assets-required-jpn.json': json.dumps(japanese),
             'assets-required-asian.json': json.dumps(dict(japanese, locale='asian', files=[dict(japanese['files'][0], sha256='0' * 64)])),
             'assets-required-russian.json': '{}', 'assets-profiles.json': '{"profiles":[]}'}
    if WINDOWS:
        shutil.copy2(exe, tools)
        for library in exe.parent.glob('*.dll'):
            shutil.copy2(library, tools)
        for name, text in lists.items():
            (tools / name).write_text(text)
    else:  # With no shaders to translate these are looked for, but never run.
        for name in ('spirv-dis', 'spirv-as', 'spirv-val'):
            (tools / name).touch()
    count = 0

    def install(game, update=None, keys=None, window=False):
        """Returns the RomFS and game module of the finished package, or the error text.

        window: pick the game on the pages of the Linux setup window instead.
        """
        global count
        count += 1
        data = base / f'data {count}'
        data.mkdir()
        env = {k: v for k, v in os.environ.items() if not k.startswith(('RECOMPLAUNCHER', 'CATHERINE_', 'NX_'))}
        if WINDOWS:
            command = [str(tools / exe.name), '--prepare', '--game=' + str(game)]
            command += ['--keys=' + str(keys)] if keys else []
            command += ['--update=' + str(update)] if update else []
            env['RECOMPLAUNCHER_DATA'] = str(data)
        else:
            for name, text in lists.items():
                (data / name).write_text(text)
            command = [str(exe), '--root', str(data), '--headless', '--packed', '--launcher-progress', '--container-game', str(game)]
            command += ['--keys', str(keys)] if keys else []
            command += ['--container-update', str(update)] if update else []
            if window:
                command = [*command[:3], '--native-progress']
                # Exercise the optional page without relying on a live GitHub download.
                shutil.copyfile(ROOT / 'Source/resources/Catherine-Languages.zip', data / 'Catherine-Languages.zip')
            env['PATH'] = str(tools) + os.pathsep + env['PATH']
            env['DOTNET_BUNDLE_EXTRACT_BASE_DIR'] = str(base / 'extracted')
        pick_update = f'path2\t{update}\n' if update else ''
        clicks = f'containers\npath1\t{game}\n{pick_update}install\nfinish0\n' if window else ''
        result = subprocess.run(command, cwd=base, env=env, input=clicks, capture_output=True, text=True, errors='replace', timeout=120)
        output = result.stdout + result.stderr
        if window:
            assert 'V\t9\t' in output, output
        if window and update:
            assert 'needs its update as a .nup too' in output, output
        if result.returncode:
            assert result.returncode == 1 and not (data / 'assets.pak').exists(), (result.returncode, output)
            return output
        assert ('V\t1\t15\t' if window else 'Assets ready') in output, output
        with zipfile.ZipFile(data / 'assets.pak') as pack:
            blocks = sorted(n for n in pack.namelist() if n.startswith('romfs/blocks/'))
            return b''.join(pack.read(n) for n in blocks), pack.read('main.image')

    def check(result, profile, content, module_image):
        assert not isinstance(result, str), result
        romfs, main_image = result
        assert main_image == module_image and len(romfs) == profile['romfsSize']
        for entry in profile['files']:
            if entry['romfsOffset'] >= 0:
                value = content[entry['path']]
                value = value[0] if isinstance(value, tuple) else value
                assert romfs[entry['romfsOffset']:][:len(value)] == value, entry['path']

    game, full, update, wrong = (base / name for name in ('game café.nup', 'full.nup', 'update.nup', 'wrong.nup'))
    nup(game, [(0, 0, old)])
    nup(full, [(0, 0, old), (1, 65536, new), (2, 0, {'romfs/data/Base.cpk': b'extra content'})])
    nup(update, [(1, 131072, new)])
    nup(wrong, [(1, 131072, {**new, 'romfs/data/Base.cpk': b'not this game'})])
    check(install(game), western, old, image)
    check(install(full), western, new, image)
    if not WINDOWS:
        check(install(full, window=True), western, new, image)
    check(install(game, update), western, new, image)
    check(install(full, update), western, new, image)

    # An unsupported update inside the game's .nup is left out, a picked one is refused.
    mixed = base / 'mixed.nup'
    nup(mixed, [(0, 0, old), (1, 131072, {**new, 'romfs/data/Base.cpk': b'not this game'})])
    check(install(mixed), western, old, image)
    refused = install(game, wrong)
    assert ('wrong update' if WINDOWS else 'not a supported Western update') in refused, refused

    japan = base / 'japan.nup'
    nup(japan, [(0, 0, {**old, 'exefs/main': other_main})])
    check(install(japan, wrong), japanese, {**old}, other_image)  # Other regions ignore the update.

    # Encrypted games still need keys, and their updates only fit an encrypted game.
    for name in ('game.nsp', 'game.xci', 'update.nsp'):
        (base / name).write_bytes(b'not a real game')
    for name in ('game.nsp', 'game.xci'):
        assert 'file first' in install(base / name), name
    assert 'needs its update as a .nup too' in install(game, base / 'update.nsp')

    if not WINDOWS:
        check(install(game, base / 'update.nsp', window=True), western, old, image)

    broken = base / 'broken.nup'
    # Keep the TOC checksum valid so each structural check is exercised.
    original = game.read_bytes()
    toc_size = struct.unpack_from('<Q', original, 0x10)[0]
    dirs, files = struct.unpack_from('<QQ', original, 0x88)
    first_dir = 0x80 + 0x30 + 0x40
    first_file = first_dir + 0x18 * dirs
    children = first_file + 0x50 * files
    exefs = struct.unpack_from('<I', original, 0x80 + 0x30 + 12)[0]
    slot = struct.unpack_from('<I', original, first_dir + exefs * 0x18 + 8)[0]
    for pos, value in ((0x10, 0x7fffffff), (0x88, 0x7fffffff), (0x98, 1),
                       (children + 4 * slot, exefs), (children + 4 * slot, dirs + files),
                       (first_file, 0x7fffffff), (first_file + 0x10, len(original)),
                       (first_file + 0x18, 1)):
        data = bytearray(original)
        struct.pack_into('<I', data, pos, value)
        data[0x18:0x38] = hashlib.sha256(data[0x80:0x80 + toc_size]).digest()
        broken.write_bytes(data)
        assert 'damaged or incomplete' in install(broken), pos

    broken.write_bytes(b'NUP\1')
    assert 'damaged or incomplete' in install(broken)
    broken.write_bytes(game.read_bytes()[:-20000])
    assert 'damaged or incomplete' in install(broken)
    nup(broken, [(0, 0, {k: v for k, v in old.items() if not k.endswith('big.bin')})])
    assert 'romfs/data/big.bin' in install(broken)
    nup(broken, [(0, 0, {**old, 'exefs/main': b'another game'})])
    assert 'not a supported Catherine Full Body base game' in install(broken)
print(f'PASS .nup setup: {count} installs; base game, included and separate updates, other regions, compressed files and errors')
