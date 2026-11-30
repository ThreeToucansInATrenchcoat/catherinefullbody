"""Package the installed Windows runtime without launch scripts or development extras."""
from pathlib import Path
import argparse,hashlib,json,tempfile,time,zipfile
from release_package_layout import COMMON_FILES,WINDOWS_FILES,RUNTIME_ARTWORK,RUNTIME_AUDIO,validate_layout
ROOT=Path(__file__).resolve().parents[2]

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--build-dir',type=Path,default=ROOT/'Build');args=parser.parse_args();build=args.build_dir.resolve()
    names=list(WINDOWS_FILES+COMMON_FILES+RUNTIME_ARTWORK+RUNTIME_AUDIO)
    assert all((build/name).is_file()for name in names)
    # Validate the allowlist in an isolated staging tree. Existing user data and
    # any obsolete files in Build never become archive entries.
    import shutil
    with tempfile.TemporaryDirectory(prefix='runtime-package-',dir=build)as folder:
        stage=Path(folder);assert stage.resolve().parent==build
        for name in names:
            target=stage/name;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(build/name,target)
        names=validate_layout(stage,ROOT,'Windows')
        target=build/'Catherine-Release.zip';temporary=build/'Catherine-Release.zip.building'
        with zipfile.ZipFile(temporary,'w',zipfile.ZIP_DEFLATED,compresslevel=6)as z:
            for name in names:z.write(stage/name,name)
        with zipfile.ZipFile(temporary)as z:
            assert z.testzip()is None and set(z.namelist())==set(names)
            for name in names:assert z.read(name)==(stage/name).read_bytes()
        for attempt in range(10):
            try:temporary.replace(target);break
            except PermissionError:
                if attempt==9:raise
                time.sleep(.5)
    digest=hashlib.file_digest(target.open('rb'),'sha256').hexdigest()
    target.with_name(target.name+'.sha256').write_text(digest+'  '+target.name+'\n')
    report=dict(passed=True,exe_sha256=hashlib.file_digest((build/'Catherine.exe').open('rb'),'sha256').hexdigest(),zip_sha256=digest,entries=len(names),runtime_artwork_files=len(RUNTIME_ARTWORK),runtime_audio_files=len(RUNTIME_AUDIO),runtime_only=True,launch_scripts_excluded=True,default_ini_generated_on_launch=True,game_and_user_data_excluded=True,files=names)
    (build/'release-validation.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)
if __name__=='__main__':main()
