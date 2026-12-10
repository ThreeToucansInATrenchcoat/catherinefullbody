"""Check the production raw-text hook against privately supplied module images."""
from pathlib import Path
import argparse, hashlib, json, subprocess, zipfile

root = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--pak', type=Path, default=root/'Build/Russian/assets-russian.pak')
args = parser.parse_args()
out = root/'Build/phone-language-check'
out.mkdir(exist_ok=True)
with zipfile.ZipFile(args.pak) as package:
    for name in ['western/main.image', 'main.image']:
        (out/Path(name).name.replace('main', 'western-main' if name.startswith('western/') else 'russian-main')).write_bytes(package.read(name))
manifest = json.loads((root/'Source/build-manifest.json').read_text())
compiler = str(Path(manifest['compiler']).with_name('clang++.exe'))
tinfl = next(row['object'] for row in manifest['units'] if Path(row['source']).name == 'miniz_tinfl.c')
source = root/'Source/tests/russian_phone_confirmation_test.cpp'
include = root/'Source/imports/base/guest-timing/include'
subprocess.run([compiler, '-std=c++20', '-O2', '-D_CRT_SECURE_NO_WARNINGS', '-I'+str(include), '-I'+str(root/'Source/imports/base'),
                str(source), tinfl, '-o', str(out/'test.exe')], check=True)
subprocess.run([str(out/'test.exe'), str(out/'western-main.image'), str(out/'russian-main.image')], check=True)
(out/'result.json').write_text(json.dumps(dict(passed=True, production_raw_text_hook=True,
    cases=['send question', 'three native Yes/No tables', 'Rin and Katherine follow/wait', 'four Autoplay captions', 'cached captions', 'English/Russian round trip',
           'other locales unchanged', 'Western-only pack unchanged', 'unrelated text unchanged'],
    module_sha256={p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in out.glob('*.image')}), indent=2))
