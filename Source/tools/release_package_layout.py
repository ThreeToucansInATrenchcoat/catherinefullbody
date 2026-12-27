"""The runtime-only release layout shared by local and CI packaging."""
from pathlib import Path
import hashlib,re,struct,zipfile
import shutil

COMMON_FILES=(
    'recomplauncher.json','assets-required.json','assets-required-jpn.json',
    'assets-required-asian.json','assets-required-russian.json','assets-profiles.json','SMAA-LICENSE.txt',
    'ASSET-TOOLS-LICENSES.txt','LIBDEFLATE-LICENSE.txt','version.txt',
)
WINDOWS_FILES=('Catherine.exe','CatherineInterpolation.dll','open_svpflow.dll',
               'svpflow1_vs.dll','svpflow2_vs.dll','open-svpflow-LICENSE.txt')

def copy_windows_video_libraries(build,stage,archive):
    # Catherine's adapter is always the one compiled from this checkout.
    # Only third-party backend binaries and their license come from the archive.
    build,stage=Path(build),Path(stage)
    shutil.copy2(build/'CatherineInterpolation.dll',stage/'CatherineInterpolation.dll')
    for name in WINDOWS_FILES:
        if name not in ('Catherine.exe','CatherineInterpolation.dll'):
            (stage/name).write_bytes(archive.read(name))
POLL_ARTWORK=tuple('CathAssets/Polls/'+lang+'.rgba' for lang in ('en','fr','de','it','es','ja','zh-TW','ko','ru'))
RUNTIME_ARTWORK=('CathAssets/prompts.rgba',)+POLL_ARTWORK+tuple(
    'CathAssets/Tutorials/'+family+'/tutorial.bc3'
    for family in ('KeyboardMouse','Xbox','PS5','Switch','PS4'))+('CathAssets/Fonts/Chivo-Regular.ttf','CathAssets/Fonts/OFL-Chivo.txt')

def digest(path):
    with Path(path).open('rb')as f:return hashlib.file_digest(f,'sha256').hexdigest()

def validate_russian_pack(path):
    path=Path(path)
    with path.open('rb')as stream:
        assert stream.read(4)==b'PK\x03\x04','Russian.pak is missing its data; fetch Git LFS objects before packaging'
    with zipfile.ZipFile(path)as archive:
        assert archive.read('runtime/index.bin').startswith(b'CATRRU01'),'Russian.pak is not runtime-ready'
        assert archive.getinfo('runtime/main.edits').file_size>0,'Russian.pak has no compatibility edits'

def validate_layout(stage,source_root,platform):
    stage,source_root=Path(stage),Path(source_root)
    assert not (stage/'Catherine-Languages.zip').exists()
    expected=set(COMMON_FILES)|set(RUNTIME_ARTWORK)
    if platform=='Windows':expected.update(WINDOWS_FILES)
    else:
        expected.add('catherine')
        runtime=stage/'ffmpeg-runtime'
        for name in ('avcodec','avutil','swscale'):
            libs=[p for p in runtime.glob('lib'+name+'.so.*')if p.is_file()]
            assert len(libs)==1,('Expected one FFmpeg runtime library',name,libs)
            expected.add(libs[0].relative_to(stage).as_posix())
        sources=list(runtime.glob('ffmpeg-*.tar.xz'));assert len(sources)==1
        expected.add(sources[0].relative_to(stage).as_posix())
        expected.update('ffmpeg-runtime/'+n for n in ('COPYING.LGPLv2.1','build_bundled_ffmpeg.sh','README.txt'))
    actual={p.relative_to(stage).as_posix()for p in stage.rglob('*')if p.is_file()}
    assert actual==expected,dict(missing=sorted(expected-actual),unexpected=sorted(actual-expected))
    assert not any(n.lower().endswith(('.cmd','.bat'))for n in actual)
    for name in RUNTIME_ARTWORK:
        assert digest(stage/name)==digest(source_root/'Source'/name),('Stale runtime artwork',name)
    header=(stage/'CathAssets/prompts.rgba').read_bytes()[:12]
    assert header[:8]==b'CATRIMG1' and 0<struct.unpack_from('<I',header,8)[0]<=4096
    for name in RUNTIME_ARTWORK:
        if name in POLL_ARTWORK:assert(stage/name).stat().st_size==1320*472*4
        if name.endswith('tutorial.bc3'):assert(stage/name).stat().st_size==4*1024*1024
    assert(stage/'recomplauncher.json').read_bytes()==(source_root/'recomplauncher.json').read_bytes()
    for name in ('assets-required.json','assets-required-jpn.json','assets-required-asian.json','assets-required-russian.json','assets-profiles.json','SMAA-LICENSE.txt','LIBDEFLATE-LICENSE.txt','version.txt'):
        assert(stage/name).read_bytes()==(source_root/'Source/resources'/name).read_bytes()
    return sorted(expected)
