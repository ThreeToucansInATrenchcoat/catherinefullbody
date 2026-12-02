"""Exercise production GPU skinning health checks on Vulkan and a base-AVX build."""
from pathlib import Path
import json, subprocess

root = Path(__file__).resolve().parents[2]
manifest = json.loads((root / 'Source/build-manifest.json').read_text())
recipe = next(u['command'] for u in manifest['units'] if u['id'] == 182)
includes = [a for a in recipe if a.startswith('-I')]
vulkan = next(Path(a[2:]) for a in includes if (Path(a[2:]) / 'vulkan/vulkan.h').is_file())
out = root / 'Build/skin-health-checks'
out.mkdir(exist_ok=True)
exe = out / 'validate_skin_health.exe'
subprocess.run([manifest['linker'], '-std=c++20', '-O2', '-march=x86-64-v2',
                '-mavx', '-mno-avx2', '-mno-fma', '-ffp-contract=off',
                '-fms-runtime-lib=static', '-D_CRT_SECURE_NO_WARNINGS',
                '-I' + str(root / 'Source/native-renderer'), *includes,
                str(root / 'Source/tests/native-renderer/validate_skin_health.cpp'),
                str(vulkan.parent / 'Lib/vulkan-1.lib'), '-o', str(exe)], check=True)
subprocess.run([str(exe), str(out / 'private-data')], check=True, timeout=60)
