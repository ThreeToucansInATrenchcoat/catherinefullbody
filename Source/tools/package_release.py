"""Package the current Windows build and supplied UI resources, without game/user data."""
from pathlib import Path
import argparse,hashlib,json,re,time,zipfile
ROOT=Path(__file__).resolve().parents[2]
FILES=['Catherine.exe','Catherine DEV.cmd','CatherineInterpolation.dll','open_svpflow.dll','svpflow1_vs.dll','svpflow2_vs.dll','open-svpflow-LICENSE.txt','dev-checkpoints.pak','DEV-MODE.txt','BUILD-INFO.txt','README.txt','recomplauncher.json','assets-required.json','INSTALL-ASSETS.txt','ASSET-TOOLS-LICENSES.txt','CUTSCENES.txt','cutscene-catalog.json']
sha=lambda b:hashlib.sha256(b).hexdigest()
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--build-dir',type=Path,default=ROOT/'Build');args=parser.parse_args();build=args.build_dir.resolve()
 names=FILES+(['native-verification.json']if(build/'native-verification.json').is_file()else[])
 files=[build/n for n in names]+sorted(p for p in(build/'CathAssets').rglob('*')if p.is_file())
 assert all(p.is_file()for p in files)
 assert(build/'recomplauncher.json').read_bytes()==(ROOT/'recomplauncher.json').read_bytes()
 for n in ['dev-checkpoints.pak','DEV-MODE.txt','CUTSCENES.txt','cutscene-catalog.json','INSTALL-ASSETS.txt']:
  assert(build/n).read_bytes()==(ROOT/'Source/resources'/n).read_bytes(),('Stale release resource',n)
 catalog='\n'.join(p.read_text()for p in(ROOT/'Source/imports/base/dev-start/runtime').glob('*catalog.inc'))
 checkpoints=set(re.findall(r'"(checkpoints/[A-F0-9]{64}\.dat)","([A-F0-9]{64})"',catalog));assert len(checkpoints)==31
 with zipfile.ZipFile(build/'dev-checkpoints.pak')as archive:
  assert archive.testzip()is None
  for name,expected in checkpoints:
   data=archive.read(name);assert len(data)==0xd2000 and sha(data).upper()==expected
 target=build/'Catherine-Release.zip';temporary=build/'Catherine-Release.zip.building'
 with zipfile.ZipFile(temporary,'w',zipfile.ZIP_DEFLATED,compresslevel=6)as z:
  for p in files:z.write(p,p.relative_to(build).as_posix())
 with zipfile.ZipFile(temporary)as z:
  assert z.testzip()is None
  for p in files:assert z.read(p.relative_to(build).as_posix())==p.read_bytes()
  for p in(ROOT/'Source/CathAssets').rglob('*'):
   if p.is_file():assert z.read('CathAssets/'+p.relative_to(ROOT/'Source/CathAssets').as_posix())==p.read_bytes()
  artwork=json.loads(z.read('CathAssets/artwork-manifest.json'))
  for record in artwork['tutorials']:assert sha(z.read('CathAssets/'+record['path']))==record['sha256']
  for family in ['KeyboardMouse','Xbox','PS5','Switch','PS4']:assert len(z.read(f'CathAssets/Tutorials/{family}/tutorial.bc3'))==4*1024*1024
  assert not any(Path(n).name.lower()in {'assets.pak','save.dat','catherine-settings.ini'}for n in z.namelist())
  assert not any('pipeline'in n.lower()and n.lower().endswith('.bin')for n in z.namelist())
 for attempt in range(10):
  try:temporary.replace(target);break
  except PermissionError:
   if attempt==9:raise
   time.sleep(.5)
 digest=sha(target.read_bytes());target.with_name(target.name+'.sha256').write_text(digest+'  '+target.name+'\n')
 report=dict(passed=True,exe_sha256=sha((build/'Catherine.exe').read_bytes()),zip_sha256=digest,entries=len(files),cath_assets_files=len(files)-len(names),repository_artwork_exact=True,developer_resources_verified=True,launcher_profile_current=True,game_and_user_data_excluded=True)
 (build/'release-validation.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)
if __name__=='__main__':main()
