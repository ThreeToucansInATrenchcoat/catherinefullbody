"""Package the current Windows build and supplied UI resources, without game/user data."""
from pathlib import Path
import argparse,configparser,hashlib,json,re,time,zipfile
ROOT=Path(__file__).resolve().parents[2]
FILES=['SMAA-LICENSE.txt','Catherine.exe','Catherine Japanese.cmd','Catherine Asian.cmd','assets-required-jpn.json','assets-required-asian.json','assets-profiles.json','Catherine DEV.cmd','CatherineInterpolation.dll','open_svpflow.dll','svpflow1_vs.dll','svpflow2_vs.dll','open-svpflow-LICENSE.txt','dev-checkpoints.pak','DEV-MODE.txt','BUILD-INFO.txt','README.txt','recomplauncher.json','assets-required.json','INSTALL-ASSETS.txt','ASSET-TOOLS-LICENSES.txt','CUTSCENES.txt','cutscene-catalog.json']
sha=lambda b:hashlib.sha256(b).hexdigest()
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--build-dir',type=Path,default=ROOT/'Build');args=parser.parse_args();build=args.build_dir.resolve()
 names=FILES+(['native-verification.json']if(build/'native-verification.json').is_file()else[])
 files=[build/n for n in names]+sorted(p for p in(build/'CathAssets').rglob('*')if p.is_file())
 assert all(p.is_file()for p in files)
 defaults=ROOT/'Source/resources/catherine-settings.ini'
 config=configparser.ConfigParser();config.read(defaults,encoding='utf-8')
 for key,value in dict(Fps='60',Fullscreen='1',WindowHeight='0',devmenu='false',DepthOfFieldScale='Auto',Supersampling='0',AnisotropicFiltering='1',AnisotropicFilteringLevel='16',ShadowFiltering='1',ShadowResolution='Auto',DistortionFilter='1').items():
  assert config['Catherine'][key]==value,('Unexpected release default',key)
 default_names=['catherine-settings.ini','Japanese/catherine-settings.ini','Asian/catherine-settings.ini']
 default_payloads={name:defaults.read_bytes().replace(b'TextLanguage=en',b'TextLanguage=zh-TW') if name.startswith('Asian/') else defaults.read_bytes() for name in default_names}
 assert(build/'recomplauncher.json').read_bytes()==(ROOT/'recomplauncher.json').read_bytes()
 for n in ['SMAA-LICENSE.txt','Catherine Japanese.cmd','Catherine Asian.cmd','assets-required-jpn.json','assets-required-asian.json','assets-profiles.json','dev-checkpoints.pak','DEV-MODE.txt','CUTSCENES.txt','cutscene-catalog.json','INSTALL-ASSETS.txt']:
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
  for name in default_names:z.writestr(name,default_payloads[name])
 with zipfile.ZipFile(temporary)as z:
  assert z.testzip()is None
  for p in files:assert z.read(p.relative_to(build).as_posix())==p.read_bytes()
  for p in(ROOT/'Source/CathAssets').rglob('*'):
   if p.is_file():assert z.read('CathAssets/'+p.relative_to(ROOT/'Source/CathAssets').as_posix())==p.read_bytes()
  artwork=json.loads(z.read('CathAssets/artwork-manifest.json'))
  for record in artwork['tutorials']:assert sha(z.read('CathAssets/'+record['path']))==record['sha256']
  for family in ['KeyboardMouse','Xbox','PS5','Switch','PS4']:assert len(z.read(f'CathAssets/Tutorials/{family}/tutorial.bc3'))==4*1024*1024
  assert not any(Path(n).name.lower()in {'assets.pak','assets-jpn.pak','assets-asian.pak','save.dat'}for n in z.namelist())
  assert sorted(n for n in z.namelist()if Path(n).name.lower()=='catherine-settings.ini')==sorted(default_names)
  for name in default_names:assert z.read(name)==default_payloads[name]
  assert not any('pipeline'in n.lower()and n.lower().endswith('.bin')for n in z.namelist())
 for attempt in range(10):
  try:temporary.replace(target);break
  except PermissionError:
   if attempt==9:raise
   time.sleep(.5)
 digest=sha(target.read_bytes());target.with_name(target.name+'.sha256').write_text(digest+'  '+target.name+'\n')
 report=dict(passed=True,exe_sha256=sha((build/'Catherine.exe').read_bytes()),zip_sha256=digest,entries=len(files)+len(default_names),cath_assets_files=len(files)-len(names),repository_artwork_exact=True,developer_resources_verified=True,launcher_profile_current=True,game_and_user_data_excluded=True,clean_default_ini_included=default_names,default_ini_sha256=sha(defaults.read_bytes()),default_ini_sha256_by_profile={name:sha(data)for name,data in default_payloads.items()})
 (build/'release-validation.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)
if __name__=='__main__':main()
