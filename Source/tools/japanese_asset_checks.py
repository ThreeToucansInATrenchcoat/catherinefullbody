"""Check the real Japanese text bank, resource metadata and normalized package modules."""
from pathlib import Path
import hashlib,json,subprocess,zipfile
R=Path(__file__).resolve().parents[2];D=R/'Build/japanese-compatibility'
m=json.loads((R/'Source/build-manifest.json').read_text());compiler=Path(m['units'][0]['command'][0]).with_name('clang.exe')
exe=D/'japanese-assets-test.exe'
subprocess.run([str(compiler),'-std=c11','-O2','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),str(R/'Source/tests/japanese_assets_test.c'),'-o',str(exe)],check=True,cwd=R)
subprocess.run([str(exe),str(D/'generic-jpn.bmd')],check=True,cwd=R)
manifest=json.loads((R/'Source/resources/assets-required-jpn.json').read_text())
with zipfile.ZipFile(D/'install/assets-jpn.pak') as archive:
    modules={}
    for row in manifest['modules']:
        data=archive.read(row['name']+'.image');digest=hashlib.sha256(data).hexdigest()
        assert len(data)==row['size'] and digest==row['imageSha256'],row['name'];modules[row['name']]=digest
    assert all(archive.getinfo('spirv/'+s['hash']+'.spv').file_size>20 for s in manifest['shaders'])
report=dict(passed=True,generic_bank_guard=True,resource_aliases=True,canonical_modules=modules,japanese_shaders=len(manifest['shaders']))
(D/'asset-checks.json').write_text(json.dumps(report,indent=2));print(json.dumps(report))
