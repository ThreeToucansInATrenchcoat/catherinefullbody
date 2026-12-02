"""CPU compilation and linking policy shared by the Windows build and its checks."""
from pathlib import Path

AVX_FLAGS = ['-DCATHERINE_COMPAT_CPU=1', '-mavx', '-mno-avx2', '-mno-fma']

def configure(manifest, build, profile, tune='generic'):
    """Mutate recipes; return original-to-profile objects and excluded objects."""
    if profile not in ('standard','automatic','compatible'):
        raise ValueError('Unknown CPU build profile: ' + profile)
    if profile == 'standard':
        return {}, []
    excluded = [u['object'] for u in manifest['units']
                if profile == 'compatible' and u.get('cpu_dispatch_role')]
    manifest['units'] = [u for u in manifest['units'] if u['object'] not in excluded]
    directory = build / ('obj-' + profile)
    directory.mkdir(parents=True, exist_ok=True)
    objects = {}
    for unit in manifest['units']:
        old = unit['object']
        new = str(directory / Path(old).name)
        objects[old.replace('\\', '/')] = new.replace('\\', '/')
        unit['object'] = new
        command = [new if arg == old else '-march=x86-64-v2'
                   if arg.startswith('-march=') else arg for arg in unit['command']]
        command += AVX_FLAGS
        if profile == 'automatic':
            command += ['-DCATHERINE_CPU_DISPATCH=1']
            if unit.get('cpu_dispatch_role') == 'avx2':
                command += ['-mavx2']
        if tune != 'generic':
            command += ['-mtune=' + tune]
        unit['command'] = command
    return objects, excluded

def link_response(text, objects, excluded, profile):
    omitted = {p.replace('\\', '/') for p in excluded}
    result = []
    for line in text.splitlines():
        arg = line.strip().strip('"')
        normalized = arg.replace('\\', '/')
        if normalized in omitted:
            continue
        if normalized in objects:
            line = '"' + objects[normalized] + '"'
        elif arg == '-march=x86-64-v3' and profile != 'standard':
            result.extend('"' + flag + '"' for flag in
                          ['-march=x86-64-v2', '-mavx', '-mno-avx2', '-mno-fma'])
            continue
        result.append(line)
    return '\n'.join(result) + '\n'
