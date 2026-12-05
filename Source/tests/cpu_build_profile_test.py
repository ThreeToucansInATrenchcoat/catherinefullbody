"""Check CPU recipe isolation, CI remapping and Windows/Linux AVX targeting."""
from pathlib import Path
import copy, json, sys, tempfile
from unittest.mock import patch
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'Source/tools'))
from cpu_build_profile import configure,link_response
from build_linux import native_command
manifest=json.loads((ROOT/'Source/build-manifest.json').read_text())
response=(ROOT/'Build/Catherine.rsp').read_text()
with tempfile.TemporaryDirectory(dir=ROOT/'Build',prefix='cpu-recipe-check-')as directory:
    for profile in ['automatic','compatible','standard']:
        active=copy.deepcopy(manifest)
        objects,excluded=configure(active,Path(directory)/profile,profile)
        linked=link_response(response,objects,excluded,profile)
        if profile=='standard':
            assert not objects and not excluded and linked==response
            continue
        assert '-march=x86-64-v3'not in linked
        assert len(active['units'])==len(manifest['units'])-(3 if profile=='compatible'else 0)
        for unit in active['units']:
            command=unit['command']
            assert all(a=='-march=x86-64-v2'for a in command if a.startswith('-march='))
            assert '-mavx'in command and '-mno-fma'in command
            assert command[command.index('-o')+1]==unit['object']
            assert unit['object'].replace('\\','/')in linked
            if unit.get('cpu_dispatch_role')=='avx2':
                assert profile=='automatic'and command.index('-mno-avx2')<len(command)-1
                assert command[-1]=='-mavx2'
            else:
                assert not any(a=='-mavx2'for a in command)
            assert ('-DCATHERINE_CPU_DISPATCH=1'in command)==(profile=='automatic')
            if profile=='automatic':
                with patch('build_linux.subprocess.check_output',return_value=''):
                    linux,_=native_command(unit,ROOT,Path(directory),{},('clang','clang++'),None,{})
                assert linux[2]=='-march=x86-64-v2'
                assert '-march=x86-64-v3'not in linux
                assert '-mno-avx2'in linux and '-mno-fma'in linux
                assert '-DCATHERINE_CPU_DISPATCH=1'in linux
                assert ('-mavx2'in linux)==(unit.get('cpu_dispatch_role')=='avx2')
                if unit.get('cpu_dispatch_role')=='avx2':assert linux.index('-mno-avx2')<linux.index('-mavx2')
        assert all(path not in linked for path in excluded)
        assert all(unit['object']not in linked for unit in manifest['units'])
    for unit in [manifest['units'][0],*manifest['units'][-3:]]:
        command,_=native_command(unit,ROOT,Path(directory),{},('clang','clang++'),None,{})
        assert command[2]=='-march=x86-64-v3'
        assert '--target=x86_64-pc-windows-msvc'not in command
        assert '-DCATHERINE_CPU_DISPATCH=1'not in command
print('PASS Windows/Linux automatic AVX recipes, legacy comparison target, object isolation, CI remapping and guarded AVX2 kernels')

from asset_decoder_isa import guarded_asset_kernel
assert guarded_asset_kernel('deflate_decompress_bmi2',{'bzhi':1},'266-libdeflate-lib-deflate_decompress.obj')
assert not guarded_asset_kernel('libdeflate_deflate_decompress',{'bzhi':1},'266-libdeflate-lib-deflate_decompress.obj')
assert not guarded_asset_kernel('deflate_decompress_bmi2',{'bzhi':1},'259-asset_pak.obj')
assert not guarded_asset_kernel('crc32_x86_vpclmulqdq_avx2',{'vfmadd132ps':1},'267-libdeflate-lib-crc32.obj')
