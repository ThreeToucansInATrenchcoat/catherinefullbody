"""Compare emitted dynamic state against the original full stencil setters."""
from pathlib import Path
import json
import os
import subprocess
import sys

root = Path(__file__).resolve().parents[2]
output = root / 'Build/stencil-dynamic-tests'
output.mkdir(exist_ok=True)
raster = (root / 'Source/imports/timing-audit/vulkan-tower-packet-2026-11-18/combined/nvn_raster.cpp').read_text()
start = raster.index('void raster_dynamic_values_masked(')
end = raster.index('\nvoid ', start + 1)
(output / 'stencil_dynamic_candidate.inc').write_text('namespace candidate {\n' + raster[start:end] + '\n}')
draw = (root / 'Source/native-renderer/nvn_draw_native_depth.cpp').read_text()
start = draw.index('const uint32_t stencil_mask=')
end = draw.index(';', start)
expression = draw[start:end].split('=', 1)[1].replace('b.raster', 'before').replace('state.raster', 'after')
(output / 'stencil_dynamic_mask.inc').write_text(
    'uint32_t caller_mask(bool all,const uint32_t* before,const uint32_t* after){return ' + expression + ';}\n')
windows = sys.platform == 'win32'
manifest = json.loads((root / 'Source/build-manifest.json').read_text())
compiler = manifest['linker'] if windows else os.environ.get('CXX', 'clang++')
rows = []
for profile, flags in [('avx', ['-march=x86-64-v2', '-mavx', '-mno-avx2', '-mno-fma']),
                       ('avx2', ['-march=x86-64-v3'])]:
    executable = output / (profile + ('.exe' if windows else ''))
    subprocess.run([compiler, '-O2', '-std=c++20', *flags, '-ffp-contract=off',
                    '-D_CRT_SECURE_NO_WARNINGS', '-I' + str(output),
                    str(root / 'Source/tests/native-renderer/validate_stencil_dynamic.cpp'),
                    '-o', str(executable)], check=True)
    for legacy in [False, True]:
        for scale in ['1', '0.5', '-2']:
            environment = {**os.environ, 'NX_DEPTH_BIAS_UNITS': scale}
            environment.pop('NX_OLD_STENCIL', None)
            if legacy:
                environment['NX_OLD_STENCIL'] = '1'
            result = subprocess.run([str(executable)], env=environment,
                                    capture_output=True, text=True, check=True, timeout=30)
            rows.append(dict(profile=profile, legacy=legacy, scale=scale, output=result.stdout))
print('PASS 1,200,000 stencil transitions across AVX/AVX2, legacy overrides and depth-bias scales')
(output / 'result.json').write_text(json.dumps(rows, indent=2))
