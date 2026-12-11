from pathlib import Path
import json,shutil,subprocess
root=Path(__file__).resolve().parents[2];out=root/'Build/optional-russian-tests';out.mkdir(exist_ok=True)
manifest=json.loads((root/'Source/build-manifest.json').read_text())
unit=next(u for u in manifest['units']if u['source'].endswith('/asset_pak.cpp'))
cmd=unit['command'][:unit['command'].index('-c')];cmd.remove(unit['source'])
objects=[]
for u in manifest['units']:
 if '/third_party/miniz/'not in u['source']and not u.get('native_asset_decoder'):continue
 args=list(u['command']);obj=out/Path(u['object']).name;args[args.index('-o')+1]=str(obj);subprocess.run(args,cwd=root,check=True);objects.append(str(obj))
subprocess.run(cmd+['-DCATHERINE_PAK_TESTING','-UNDEBUG','-I'+str(root/'Source/imports/base'),str(root/'Source/tests/optional_russian_test.cpp'),*objects,'-o',str(out/'test.exe')],check=True,cwd=root)
shutil.copy2(root/'Build/optional-russian/Russian.pak',out/'Russian.pak')
for folder in ['container-base-install-test','native-full-install','container-japan-install-test','container-chinese-install-test']:
 subprocess.run([str(out/'test.exe'),str(root/'Build'/folder/'assets.pak')],cwd=out,check=True)
