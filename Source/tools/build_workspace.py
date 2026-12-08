"""Relocate the recorded build into an isolated worktree without editing main."""
from pathlib import Path, PurePath
import json
import re

CANONICAL = 'C:/catherine/recomp'

def relocate_text(value, root):
    # Restrict separator normalization to the relocated path, including quoted
    # resource paths with spaces; other strings can contain C escape sequences.
    pattern = r'C:[/\\]+catherine[/\\]+recomp(?=[/\\\"\']|$)(?P<suffix>(?:[/\\]+[^/\\\r\n\"\'<>|]*)*)'
    def replace(match):
        suffix = re.sub(r'[/\\]+', '/', match.group('suffix'))
        destination = root if isinstance(root, PurePath) else Path(root)
        return destination.as_posix() + suffix
    return re.sub(pattern, replace, value, flags=re.I)

def configure_workspace(root, manifest):
    root = Path(root).resolve()
    if root.as_posix().lower() == CANONICAL.lower():
        return manifest
    build = root / 'Build'
    out = build / 'workspace-overlays'
    out.mkdir(parents=True, exist_ok=True)
    def relocate(value):
        if isinstance(value, str): return relocate_text(value, root)
        if isinstance(value, list): return [relocate(v) for v in value]
        if isinstance(value, dict): return {k: relocate(v) for k, v in value.items()}
        return value
    result = relocate(manifest)
    # Includes in the historical sources also contain absolute canonical paths.
    # Redirect those reads into this worktree rather than using main's headers.
    aliases = [{'type': 'file', 'name': CANONICAL + '/' + p.relative_to(root).as_posix(),
                'external-contents': p.as_posix()}
               for p in sorted((root / 'Source').rglob('*')) if p.is_file()
               and p.suffix.lower() in ('.h','.hpp','.c','.cpp','.inc','.def','.inl','.glsl','.hlsl','.vert','.frag','.comp')
               and '__pycache__' not in p.parts
               and not any(p.is_relative_to(root/'Source/asset_setup'/d) for d in ('obj','bin'))]
    global_overlay = out / 'source-aliases.json'
    global_overlay.write_text(json.dumps({'version': 0, 'case-sensitive': False,
        'use-external-names': False, 'roots': aliases}), encoding='utf-8')
    converted = {}
    for unit in result['units']:
        command = unit['command']
        for i, arg in enumerate(command):
            if arg != '-ivfsoverlay': continue
            original = Path(command[i + 1])
            if original not in converted:
                target = out / ('overlay-' + str(len(converted)) + '.json')
                target.write_text(json.dumps(relocate(json.loads(original.read_text()))), encoding='utf-8')
                converted[original] = target.as_posix()
            command[i + 1] = converted[original]
        command += ['-ivfsoverlay', global_overlay.as_posix()]
        unit['dependencies'] += [global_overlay.as_posix()]
    resource = result['resource']
    source = out / 'catherine.rc'
    source.write_text(relocate_text(Path(resource['source']).read_text(), root), encoding='utf-8')
    resource['source'] = source.as_posix()
    return result
