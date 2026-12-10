"""Check cross-host path relocation and the complete workspace constructor."""
from pathlib import Path, PurePosixPath
import copy
import json
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'Source/tools'))
from build_workspace import configure_workspace, relocate_text


class RelocationTests(unittest.TestCase):
    def test_separator_variants_and_argument_prefixes(self):
        root = PurePosixPath('/home/runner/work/Beta checkout')
        for path in (
            'C:/catherine/recomp/Source/resources/catherine.rc',
            r'C:\catherine\recomp\Source\resources\catherine.rc',
            r'C:\\catherine\\recomp\\Source\\resources\\catherine.rc',
            r'C:/catherine\\recomp//Source\\resources///catherine.rc',
        ):
            for prefix in ('', '-I'):
                with self.subTest(path=path, prefix=prefix):
                    actual = relocate_text(prefix + path, root)
                    self.assertEqual(actual, prefix + str(root) + '/Source/resources/catherine.rc')
                    self.assertNotIn('\\', actual)
        self.assertEqual(relocate_text('C:/catherine/recomp', root), str(root))
        recorded = json.loads((ROOT / 'Source/build-manifest.json').read_text())['resource']['source']
        self.assertEqual(relocate_text(recorded, root), str(root) + '/Source/resources/catherine.rc')
        self.assertNotIn('\\', relocate_text(recorded, root))

    def test_quoted_resources_spaces_and_unrelated_code(self):
        root = PurePosixPath('/home/runner/Beta checkout')
        text = '1 ICON "C:\\catherine\\recomp\\Source\\resources\\icon file.ico"\n'
        unrelated = r'const char *s = "D:\other\file\n";'
        self.assertEqual(relocate_text(text + unrelated, root),
                         '1 ICON "' + str(root) + '/Source/resources/icon file.ico"\n' + unrelated)
        self.assertEqual(relocate_text(r'-IC:\catherine\recomp\Source\include folder\nested', root),
                         str('-I' + str(root) + '/Source/include folder/nested'))
        self.assertEqual(relocate_text(r'"C:\catherine\recomp"', root), '"' + str(root) + '"')
        self.assertEqual(relocate_text(r'1 ICON "C:\catherine\recomp\Source\icons (English)\a.ico"', root),
                         '1 ICON "' + str(root) + '/Source/icons (English)/a.ico"')

    def test_unrelated_roots_and_destination_name_are_unchanged(self):
        for text in (r'C:\catherine\recomp-beta\Source\a.h',
                     r'C:\catherine\recomp-other\Source\a.h',
                     r'D:\catherine\recomp\Source\a.h',
                     r'const char *s="\\n\\t";',
                     'C:/catherine/recompile/Source/a.h'):
            self.assertEqual(relocate_text(text, '/work/Beta'), text)
        root = PurePosixPath('/work/root\\literal')
        self.assertEqual(relocate_text(r'C:\catherine\recomp\Source\a.h', root),
                         root.as_posix() + '/Source/a.h')

    def test_complete_constructor_with_recorded_windows_resource(self):
        with tempfile.TemporaryDirectory(prefix='workspace relocation ') as directory:
            root = Path(directory).resolve()
            resources = root / 'Source/resources'
            resources.mkdir(parents=True)
            header = root / 'Source/sample.h'
            header.write_text('// isolated worktree header\n')
            rc = resources / 'catherine.rc'
            rc.write_text('1 ICON "C:\\catherine\\recomp\\Source\\resources\\icon file.ico"\n')
            overlay = root / 'Source/input-overlay.json'
            overlay.write_text(json.dumps({'version': 0, 'roots': [{
                'type': 'file', 'name': r'C:\\catherine\\recomp\\Source\\sample.h',
                'external-contents': r'C:\catherine\recomp\Source\sample.h'}]}))
            manifest = {'units': [{'source': r'C:\catherine\recomp\Source\sample.h',
                'command': ['clang', r'-IC:\catherine\recomp\Source', '-ivfsoverlay',
                            r'C:\catherine\recomp\Source\input-overlay.json'],
                'dependencies': [r'C:\catherine\recomp\Source\sample.h']}],
                'resource': {'source': r'C:\catherine\recomp\Source\resources\catherine.rc'}}
            before = copy.deepcopy(manifest)
            result = configure_workspace(root, manifest)
            self.assertEqual(manifest, before)
            unit = result['units'][0]
            self.assertEqual(unit['source'], header.as_posix())
            self.assertEqual(unit['command'][1], '-I' + (root / 'Source').as_posix())
            converted = json.loads(Path(unit['command'][3]).read_text())
            self.assertEqual(converted['roots'][0]['external-contents'], header.as_posix())
            self.assertEqual(converted['roots'][0]['name'], header.as_posix())
            rewritten_rc = Path(result['resource']['source'])
            self.assertTrue(rewritten_rc.is_file())
            self.assertEqual(rewritten_rc.read_text(),
                             '1 ICON "' + resources.as_posix() + '/icon file.ico"\n')
            self.assertNotIn('\\', result['resource']['source'])
            aliases = json.loads(Path(unit['command'][-1]).read_text())['roots']
            self.assertIn({'type': 'file', 'name': 'C:/catherine/recomp/Source/sample.h',
                           'external-contents': header.as_posix()}, aliases)


    def test_native_headers_invalidate_incremental_objects(self):
        # Source replacements use recorded VFS paths; their quoted native headers
        # must also be tracked by the incremental object signature.
        import re
        canonical = 'C:/catherine/recomp/'
        native = (ROOT / 'Source/native-motion').resolve()
        def local(value):
            return ROOT / str(value).replace('\\', '/').removeprefix(canonical)
        def headers(path, seen):
            if path in seen or not path.is_file():
                return set()
            seen.add(path)
            found = set()
            for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', path.read_text(errors='replace'), re.M):
                included = (local(name) if name.replace('\\', '/').startswith(canonical) else path.parent / name).resolve()
                if included.is_file() and included.is_relative_to(native):
                    found.add(included)
                    found.update(headers(included, seen))
            return found
        manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text())
        for unit in manifest['units']:
            tracked = {local(value).resolve() for value in unit['dependencies']}
            required = set()
            for path in tracked:
                if path.suffix.lower() in {'.c', '.cpp', '.cc', '.h'}:
                    required.update(headers(path, set()))
            self.assertFalse(required - tracked,
                             f"Unit {unit['id']} has untracked native headers: {required - tracked}")


if __name__ == '__main__':
    unittest.main()
