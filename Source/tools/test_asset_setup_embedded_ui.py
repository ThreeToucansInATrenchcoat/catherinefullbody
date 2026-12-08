"""Check the shipped game's embedded setup on an isolated desktop and data root."""
from pathlib import Path
import argparse, ctypes as C, hashlib, json, os, shutil, subprocess, sys, tempfile, time
from ctypes import wintypes as W
from test_asset_setup_clean_install import ROOT, parent, windows, u, k

def sha(path):
    with Path(path).open('rb') as file:
        return hashlib.file_digest(file, 'sha256').hexdigest()

def embedded(exe):
    k.LoadLibraryExW.argtypes = [W.LPCWSTR, W.HANDLE, W.DWORD]
    k.LoadLibraryExW.restype = W.HMODULE
    k.FindResourceW.argtypes = [W.HMODULE, C.c_void_p, C.c_void_p]
    k.FindResourceW.restype = W.HANDLE
    k.SizeofResource.argtypes = [W.HMODULE, W.HANDLE]
    k.LoadResource.argtypes = [W.HMODULE, W.HANDLE]
    k.LoadResource.restype = W.HANDLE
    k.LockResource.argtypes = [W.HANDLE]
    k.LockResource.restype = C.c_void_p
    k.FreeLibrary.argtypes = [W.HMODULE]
    module = k.LoadLibraryExW(str(exe), None, 2)
    assert module
    try:
        resource = k.FindResourceW(module, 102, 10)
        assert resource, 'Missing embedded setup'
        size = k.SizeofResource(module, resource)
        return C.string_at(k.LockResource(k.LoadResource(module, resource)), size)
    finally:
        k.FreeLibrary(module)

def driver(exe, out):
    out.mkdir(exist_ok=True)
    copy = out / 'Catherine.exe'
    shutil.copy2(exe, copy)
    manifest = dict(version=1, files=[dict(path='romfs/game.bin', size=5,
        sha256=hashlib.sha256(b'hello').hexdigest(), kind='game', romfsOffset=0)],
        modules=[], shaders=[], romfsSize=5, romfsMetadata=[], packageSha256=[], canonicalPackageSha256='')
    (out / 'assets-required.json').write_text(json.dumps(manifest))
    env = {key: value for key, value in os.environ.items()
        if not key.startswith(('NX_', 'CATHERINE_', 'RECOMPLAUNCHER_'))}
    for name in ['AppData', 'Temp', 'Bundle']:
        (out / name).mkdir(exist_ok=True)
    env.update(LOCALAPPDATA=str(out / 'AppData'), TEMP=str(out / 'Temp'),
               TMP=str(out / 'Temp'), DOTNET_BUNDLE_EXTRACT_BASE_DIR=str(out / 'Bundle'))
    with (out / 'game.log').open('wb') as log:
        proc = subprocess.Popen([str(copy)], cwd=out, env=env, stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 60
            while time.monotonic() < deadline:
                assert proc.poll() is None, 'Game exited before setup'
                setup = [w for w in windows() if w['visible'] and w['text'] == 'Catherine Full Body Setup']
                if setup:
                    controls = windows(setup[0]['hwnd'])
                    buttons = [w for w in controls if w['visible'] and w['cls'].lower().startswith('windowsforms10.button')]
                    if len(buttons) == 1 and buttons[0]['text'] == 'Open Folder':
                        break
                time.sleep(.1)
            else:
                raise TimeoutError('New embedded setup did not open')
            assert any('Select your extracted game files' in w['text'] for w in controls)
            # The folder picker must remain closed until the single action is clicked.
            time.sleep(.4)
            assert not any(w['visible'] and w['cls'] == '#32770' for w in windows())
            rect = W.RECT()
            u.GetWindowRect.argtypes = [W.HWND, C.POINTER(W.RECT)]
            assert u.GetWindowRect(setup[0]['hwnd'], C.byref(rect))
            size = [rect.right - rect.left, rect.bottom - rect.top]
            assert size[0] <= 1280 and size[1] <= 720, size
            u.PostMessageW(setup[0]['hwnd'], 0x10, 0, 0)
            assert proc.wait(timeout=20) == 0, 'Closing setup must be a successful, quiet exit'
            assert not any(w['visible'] and w['text'] == 'Catherine: Full Body' for w in windows()), 'Closing setup showed an error dialog'
            assert 'Asset setup did not complete' not in (out / 'game.log').read_text(errors='replace'), 'Closing setup logged a startup error'
            assert not (out / 'assets.pak').exists()
            return dict(passed=True, direct_game_setup=True, single_button=True,
                open_folder_initial=True, no_automatic_picker=True,
                window_size=size, close_cancels=True, close_exits_without_error=True, controls=controls)
        finally:
            for window in windows():
                if window['visible'] and window['text'] == 'Catherine Full Body Setup':
                    # This driver runs alone on its private test desktop.
                    u.PostMessageW(window['hwnd'], 0x10, 0, 0)
            if proc.poll() is None:
                proc.terminate()
                proc.wait(15)

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, default=ROOT / 'Build/catherine2.exe')
    parser.add_argument('--driver', action='store_true')
    parser.add_argument('--out', type=Path)
    args = parser.parse_args()
    if args.driver:
        report = driver(args.exe, args.out)
        (args.out / 'result.json').write_text(json.dumps(report, indent=2))
    else:
        protected = {str(ROOT / 'Build' / name): sha(ROOT / 'Build' / name)
            for name in ['catherine.exe', 'save.dat', 'catherine-settings.ini', 'Catherine-Release.zip']}
        payload = embedded(args.exe)
        installer = ROOT / 'Build/asset-setup/publish/CatherineAssetSetup.exe'
        assert payload == installer.read_bytes(), 'Stale embedded installer'
        out = Path(tempfile.mkdtemp(prefix='embedded-ui-', dir=ROOT / 'Build/asset-setup'))
        parent(False, [sys.executable, str(Path(__file__).resolve()), '--driver',
            '--exe', str(args.exe.resolve()), '--out', str(out)])
        report = json.loads((out / 'result.json').read_text())
        assert all(sha(path) == digest for path, digest in protected.items())
        report.update(exe_sha256=sha(args.exe), installer_sha256=sha(installer),
            embedded_installer_exact=True, user_files_unchanged=True, fixture=str(out))
        (ROOT / 'Build/asset-setup/embedded-window-tests.json').write_text(json.dumps(report, indent=2))
        print(json.dumps({key: value for key, value in report.items() if key != 'controls'}, indent=2))
