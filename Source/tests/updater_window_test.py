"""Test production updater UI timing on a private desktop, without real downloads."""
from pathlib import Path
import json, subprocess, sys, tempfile

root = Path(__file__).resolve().parents[2]
if len(sys.argv) > 1 and sys.argv[1] == '--driver':
    out = Path(sys.argv[2])
    for index in range(11):
        result = subprocess.run([str(root/'Build/updater-window-test.exe'),str(index)], capture_output=True, text=True, timeout=10)
        with (out/'result.txt').open('a') as log: log.write(result.stdout+result.stderr)
        if result.returncode: raise SystemExit(result.returncode)
    raise SystemExit(0)

compiler = json.loads((root/'Source/build-manifest.json').read_text())['linker']
subprocess.run([compiler, '--target=x86_64-pc-windows-msvc', '-std=c++20', '-O1',
    '-fms-runtime-lib=static', str(root/'Source/tests/updater_window_test.cpp'),
    '-o', str(root/'Build/updater-window-test.exe'),
    *['-l'+name for name in ['user32','gdi32','gdiplus','comctl32','ole32','shell32','uuid','comdlg32']]], check=True)
sys.path.insert(0, str(root/'Source/tools'))
from test_asset_setup_clean_install import parent
out = Path(tempfile.mkdtemp(prefix='updater-window-', dir=root/'Build'))
parent(False, [sys.executable, str(Path(__file__).resolve()), '--driver', str(out)])
print((out/'result.txt').read_text())
print('Isolated evidence:', out)
