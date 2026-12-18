"""Make a single-file Flatpak from the verified GitHub Linux release archive."""
import argparse
import hashlib
import os
import platform
import re
import shutil
import struct
import subprocess
import tarfile
import tempfile
from pathlib import Path

from release_package_layout import validate_layout

ROOT = Path(__file__).resolve().parents[2]
RESOURCES = ROOT / 'Source/flatpak'
APP_ID = 'io.github.ThreeToucansInATrenchcoat.CatherineFullBody'
PLATFORM = 'org.freedesktop.Platform'
RUNTIME = '25.08'
FLATHUB = 'https://dl.flathub.org/repo/flathub.flatpakrepo'
SPIRV = ('spirv-as', 'spirv-dis', 'spirv-val')


def run(*args):
    subprocess.run(args, check=True)


def checksum(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def unpack(archive, stage):
    expected, name = Path(str(archive) + '.sha256').read_text().strip().split()
    if name != archive.name or checksum(archive) != expected:
        raise ValueError('Linux archive does not match its SHA-256 file')
    with tarfile.open(archive, 'r:gz') as tar:
        entries = tar.getmembers()
        for entry in entries:
            if not entry.isfile() or any(p in ('', '.', '..') for p in entry.name.split('/')):
                raise ValueError('Expected regular files with relative release paths')
        if len(set(tar.getnames())) != len(entries):
            raise ValueError('Duplicate file in Linux release')
        tar.extractall(stage, filter='data')
    validate_layout(stage, ROOT, 'Linux')
    version = (stage / 'version.txt').read_text(encoding='utf-8-sig').strip()
    if (not re.fullmatch(r'[0-9][A-Za-z0-9._+-]{0,63}', version) or
            archive.name != f'Catherine-Full-Body-PC-{version}-Linux-x86_64.tar.gz'):
        raise ValueError('Linux archive name does not match version.txt')
    if not os.access(stage / 'catherine', os.X_OK):
        raise ValueError('Missing Linux executable bit')
    return version


def copy(source, target, mode=0o644):
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, target)
    target.chmod(mode)


def install_desktop(prefix):
    desktop = RESOURCES / (APP_ID + '.desktop')
    run('desktop-file-validate', desktop)
    copy(desktop, prefix / 'share/applications' / desktop.name)
    # Use the existing PNG payloads verbatim. No separate icon assets or Pillow.
    ico = (ROOT / 'Source/resources/catherine.ico').read_bytes()
    reserved, kind, count = struct.unpack_from('<HHH', ico)
    if reserved or kind != 1:
        raise ValueError('Invalid game icon')
    sizes = set()
    for i in range(count):
        w, h, size, pos = struct.unpack_from('<BB6xII', ico, 6 + i * 16)
        edge = w or 256
        if w != h or edge not in (48, 64, 128, 256):
            continue
        png = ico[pos:pos+size]
        if (len(png) != size or not png.startswith(b'\x89PNG\r\n\x1a\n')
                or struct.unpack_from('>II', png, 16) != (edge, edge)):
            raise ValueError('Invalid PNG in game icon')
        icons = prefix / f'share/icons/hicolor/{edge}x{edge}/apps'
        icons.mkdir(parents=True, exist_ok=True)
        (icons / (APP_ID + '.png')).write_bytes(png)
        sizes.add(edge)
    if not {128, 256} <= sizes:
        raise ValueError('Missing desktop icons')


def build(archive, output):
    if platform.system() != 'Linux' or platform.machine() != 'x86_64':
        raise RuntimeError('Build the Flatpak on x86-64 Linux')
    if not __debug__:
        raise RuntimeError('Package layout validation requires Python assertions')
    with tempfile.TemporaryDirectory(prefix='catherine-flatpak-') as tmp:
        app = Path(tmp) / 'app'
        repo = Path(tmp) / 'repo'
        # This is a prebuilt binary, so build-init can use the base runtime alone.
        run('flatpak', 'build-init', '--arch=x86_64', app, APP_ID, PLATFORM, PLATFORM, RUNTIME)
        prefix = app / 'files'
        version = unpack(archive, prefix / 'lib/catherine')
        copy(RESOURCES / 'catherine', prefix / 'bin/catherine', 0o755)
        install_desktop(prefix)
        # The Ubuntu 24.04 binaries link only to the C/C++ runtime libraries.
        for tool in SPIRV:
            copy(Path('/usr/bin') / tool, prefix / 'bin' / tool, 0o755)
        licenses = prefix / 'share/licenses/spirv-tools'
        copy('/usr/share/doc/spirv-tools/copyright', licenses / 'copyright')
        copy('/usr/share/common-licenses/Apache-2.0', licenses / 'Apache-2.0')
        # Write the input permission as metadata so Ubuntu 24.04's Flatpak 1.14
        # can package it. Older clients ignore input and still have graphics.
        run('flatpak', 'build-finish', '--command=catherine',
            '--sdk=org.freedesktop.Sdk/x86_64/' + RUNTIME,
            '--share=ipc', '--share=network', '--socket=pulseaudio',
            '--socket=wayland', '--socket=fallback-x11',
            '--metadata=Context=devices=dri;input;', app)
        run('flatpak', 'build-export', '--arch=x86_64', repo, app, 'stable')
        output.mkdir(parents=True, exist_ok=True)
        filename = f'Catherine-Full-Body-PC-{version}-x86_64.flatpak'
        bundle = Path(tmp) / filename
        run('flatpak', 'build-bundle', '--arch=x86_64', '--runtime-repo=' + FLATHUB,
            repo, bundle, APP_ID, 'stable')
        digest = checksum(bundle)
        copy(bundle, output / filename)
        (output / (filename + '.sha256')).write_text(f'{digest}  {filename}\n')
        print(output / filename, flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path, help='Official Linux .tar.gz with adjacent .sha256')
    parser.add_argument('--output', type=Path, default=ROOT / 'Build/flatpak')
    args = parser.parse_args()
    build(args.archive.resolve(), args.output.resolve())
