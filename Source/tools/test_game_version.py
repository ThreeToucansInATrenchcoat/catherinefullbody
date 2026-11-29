"""Validate an extracted game against the shipped installer in a private fixture."""
from pathlib import Path
import argparse,hashlib,json,subprocess,zipfile
R=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--extracted',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
a.output.mkdir(parents=True,exist_ok=False)
manifest=json.loads((R/'Source/resources/assets-required.json').read_text())
protected={n:hashlib.sha256((R/'Build'/n).read_bytes()).hexdigest()for n in ['save.dat','catherine-settings.ini']}
installer=R/'Build/asset-setup/publish/CatherineAssetSetup.exe'
def run(folder,*args):
    result=subprocess.run([str(installer),'--root',str(folder),'--headless',*args],capture_output=True,text=True,creationflags=subprocess.CREATE_NO_WINDOW,timeout=600)
    assert result.returncode==0,(result.returncode,result.stderr,(folder/'assets-errors.log').read_text()if(folder/'assets-errors.log').exists()else '')
full=a.output/'scan';full.mkdir();(full/'assets-required.json').write_text(json.dumps(manifest))
run(full,'--scan-only','--scan',str(a.extracted.resolve()))
assert not(full/'assets-missing.txt').exists() and not(full/'assets.pak').exists()
print('All required inputs accepted by the shipped installer.',flush=True)
mini=dict(manifest,files=[f for f in manifest['files']if f['path'].startswith('exefs/')],romfsSize=0,romfsMetadata=[],shaders=[],packageSha256=[],canonicalPackageSha256='')
modules=a.output/'modules';modules.mkdir();(modules/'assets-required.json').write_text(json.dumps(mini))
run(modules,'--scan',str((a.extracted/'exefs').resolve()))
checks={}
with zipfile.ZipFile(modules/'assets.pak')as package:
    assert package.testzip()is None
    for spec in manifest['modules']:
        data=package.read(spec['name']+'.image');digest=hashlib.sha256(data).hexdigest()
        assert digest==spec['imageSha256'] and len(data)==spec['size'],spec['name']
        checks[spec['name']]=digest
assert all(hashlib.sha256((R/'Build'/n).read_bytes()).hexdigest()==h for n,h in protected.items())
report=dict(passed=True,required_inputs=len(manifest['files']),all_inputs_accepted=True,canonical_modules=checks,user_data_unchanged=True)
(a.output/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)
