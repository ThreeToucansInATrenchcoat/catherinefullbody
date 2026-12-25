"""Package freshly compiled CI runtimes without launchers or development extras."""
import hashlib,json,os,re,shutil,subprocess,sys,tarfile,tempfile,zipfile
from pathlib import Path
from release_package_layout import COMMON_FILES,WINDOWS_FILES,RUNTIME_ARTWORK,validate_layout

root=Path(__file__).resolve().parents[2];build=root/'Build'
from app_version import default_version
requested_version=os.environ.get('RELEASE_VERSION','').removeprefix('v')
version=requested_version if re.fullmatch(r'[0-9][A-Za-z0-9._+-]{0,63}',requested_version) else default_version(root)
platform='Windows'if sys.platform=='win32'else'Linux'
variant=os.environ.get('BUILD_VARIANT','automatic')
assert variant in ('automatic','standard','compatible')
compatible=variant=='compatible'
assert not compatible or platform=='Windows','AVX compatibility packaging is Windows-only'
exe='Catherine.exe'if platform=='Windows'else'catherine'
source_exe='Catherine-compatible.exe'if compatible else exe
with tempfile.TemporaryDirectory(prefix='release-stage-',dir=build)as folder:
    stage=Path(folder);assert stage.resolve().parent==build.resolve()
    def copy(source,name):
        target=stage/name;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,target)
    copy(build/source_exe,exe);copy(root/'recomplauncher.json','recomplauncher.json')
    for name in COMMON_FILES:
        if name not in ('recomplauncher.json','ASSET-TOOLS-LICENSES.txt'):copy(root/'Source/resources'/name,name)
    for name in RUNTIME_ARTWORK:copy(root/'Source'/name,name)
    licenses=[]
    for path in sorted((root/'Source/asset_setup/vendor/licenses').glob('*')):
        licenses.append(path.name+'\n\n'+path.read_text(encoding='utf-8-sig'))
    (stage/'ASSET-TOOLS-LICENSES.txt').write_text('\n\n'.join(licenses),encoding='utf-8')
    if platform=='Windows':
        prior=next((build/'previous').glob('*Windows-x86_64.zip'))
        assert hashlib.file_digest(prior.open('rb'),'sha256').hexdigest()=='3cb36758ac3294739d3179664b2c38117c1438c2ee16c476eb6fd5bf938ec6e9','Previous release checksum mismatch'
        with zipfile.ZipFile(prior)as archive:
            for name in WINDOWS_FILES:
                if name!=exe:(stage/name).write_bytes(archive.read(name))
    else:
        for lib in ('avcodec','avutil','swscale'):
            candidates=list((build/'ffmpeg-runtime').glob('lib'+lib+'.so.*'));assert len(candidates)==1
            copy(candidates[0],'ffmpeg-runtime/'+candidates[0].name)
        source=root/'Source/third_party/ffmpeg';archives=list(source.glob('ffmpeg-*.tar.xz'));assert len(archives)==1
        copy(archives[0],'ffmpeg-runtime/'+archives[0].name)
        copy(source/'COPYING.LGPLv2.1','ffmpeg-runtime/COPYING.LGPLv2.1')
        copy(root/'Source/tools/build_bundled_ffmpeg.sh','ffmpeg-runtime/build_bundled_ffmpeg.sh')
        (stage/'ffmpeg-runtime/README.txt').write_text('FFmpeg is dynamically linked under the GNU LGPL v2.1 or later.\nThe corresponding source archive and build script are included here.\nhttps://ffmpeg.org/\n',encoding='utf-8')
    names=validate_layout(stage,root,platform)
    out=build/'release';out.mkdir(exist_ok=True)
    if variant=='automatic':
        shutil.copy2(root/'Source/resources/Catherine-Languages.zip',out/'Catherine-Languages.zip')
    variant_suffix='-AVX'if compatible else ''
    base=f'Catherine-Full-Body-PC-{version}-{platform}{variant_suffix}-x86_64'
    if platform=='Windows':
        package=out/(base+'.zip')
        with zipfile.ZipFile(package,'w',zipfile.ZIP_DEFLATED,compresslevel=6)as z:
            for name in names:z.write(stage/name,name)
        with zipfile.ZipFile(package)as z:
            assert z.testzip()is None and set(z.namelist())==set(names)
    else:
        package=out/(base+'.tar.gz')
        with tarfile.open(package,'w:gz')as tar:
            for name in names:tar.add(stage/name,arcname=name,recursive=False)
        with tarfile.open(package,'r:gz')as tar:
            assert set(tar.getnames())==set(names)
            assert tar.getmember('catherine').mode&0o111
    digest=hashlib.file_digest(package.open('rb'),'sha256').hexdigest()
    package.with_name(package.name+'.sha256').write_text(digest+'  '+package.name+'\n')
    # Artifact-only main builds have no GitHub release page for the notes.
    notes=root/'.github'/f'{version}-notes.md'
    if requested_version=='main' and notes.is_file():
        shutil.copyfile(notes,out/notes.name)
    report=dict(version=version,commit=subprocess.check_output(['git','rev-parse','HEAD'],cwd=root,text=True).strip(),platform=platform,variant=variant,package=package.name,sha256=digest,exe_sha256=hashlib.file_digest((stage/exe).open('rb'),'sha256').hexdigest(),runtime_only=True,files=names)
    if variant=='automatic':report.update(cpu_baseline='x86-64-v2 + AVX',requires_avx=True,requires_avx2=False,requires_fma=False,automatic_avx2=True,avx2_kernels=5)
    if compatible:report.update(cpu_baseline='x86-64-v2 + AVX',requires_avx=True,requires_avx2=False,requires_fma=False,cpu_tuning='generic')
    report_suffix='-avx'if compatible else ''
    (build/f'package-{platform.lower()}{report_suffix}-verified.json').write_text(json.dumps(report,indent=2))
    print(package,flush=True)
