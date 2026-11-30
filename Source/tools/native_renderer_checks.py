"""Check the default renderer's caches, shadow transforms and optional GPU kernels."""
from pathlib import Path
import argparse
import json
import subprocess

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--gpu', action='store_true')
parser.add_argument('--compatible', action='store_true')
args = parser.parse_args()
manifest = json.loads((ROOT/'Source/build-manifest.json').read_text())
recipe = next(u['command'] for u in manifest['units'] if u['id'] == 182)
includes = [a for a in recipe if a.startswith('-I')]
source = ROOT/'Source/tests/native-renderer'
out = ROOT/'Build/native-renderer-checks'
out.mkdir(parents=True, exist_ok=True)
names = ['validate_shadow_quality', 'validate_state_values', 'validate_layout_memo', 'validate_packed_layout', 'validate_palette_upload_cache',
         'validate_uniform_shapes', 'validate_record_scope', 'validate_force_snapshot']
if args.compatible:names+=['validate_compat_simd']
if args.gpu:
    names += ['validate_kernel', 'validate_morph_kernel']
for name in names:
    exe = out/(name+'.exe')
    cpu=['-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-DCATHERINE_COMPAT_CPU=1']if args.compatible else ['-march=x86-64-v3']
    command = [manifest['linker'], '-std=c++20', '-O2', *cpu,
               '-ffp-contract=off', '-fms-runtime-lib=static', '-DNOMINMAX','-D_CRT_SECURE_NO_WARNINGS',
               '-I'+str(ROOT/'Source/native-renderer'), *includes,
               '-ivfsoverlay', str(ROOT/'Source/native-renderer/selected-vfs.json'),
               str(source/(name+'.cpp')), '-o', str(exe)]
    if name in ('validate_kernel', 'validate_morph_kernel'):
        vulkan = next(Path(a[2:]) for a in includes if (Path(a[2:])/'vulkan/vulkan.h').is_file())
        command.append(str(vulkan.parent/'Lib/vulkan-1.lib'))
    subprocess.run(command, cwd=ROOT, check=True)
    subprocess.run([str(exe)], cwd=ROOT, check=True, timeout=120)
print('Default native renderer checks passed')
