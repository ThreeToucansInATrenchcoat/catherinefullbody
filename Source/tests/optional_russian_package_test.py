"""Asset-free checks for the optional Russian pack in both release layouts.

Every executable, library, image and translation entry below is synthetic.
This exercises packaging admission, not translation/runtime compatibility.
"""
from pathlib import Path
import io
import shutil
import struct
import sys
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "Source/tools"))
from release_package_layout import COMMON_FILES, RUNTIME_ARTWORK, WINDOWS_FILES, validate_layout, validate_russian_pack


def synthetic_pack(*, index=True, marker=b"CATRRU01", edits=b"CATRED01" + struct.pack("<I", 0), payload=b"synthetic translation"):
    """A tiny ZIP with format markers; intentionally contains no real assets."""
    output = io.BytesIO()
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        if index:
            archive.writestr("runtime/index.bin", marker + struct.pack("<6I", 0, 0, 0, 0, 0, 0))
        if edits is not None:
            archive.writestr("runtime/main.edits", edits)
        archive.writestr("fixture.txt", payload)
    return output.getvalue()


class OptionalRussianPackageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temporary = tempfile.TemporaryDirectory(prefix="catherine-synthetic-package-")
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.workspace = Path(cls.temporary.name)
        cls.source = cls.workspace / "source"
        cls.pack = synthetic_pack()
        for name in COMMON_FILES:
            path = cls.source / (name if name == "recomplauncher.json" else "Source/resources/" + name)
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(("synthetic " + name).encode())
        for name in RUNTIME_ARTWORK:
            path = cls.source / "Source" / name
            path.parent.mkdir(parents=True, exist_ok=True)
            if name.endswith("tutorial.bc3") or "Polls/" in name:
                with path.open("wb") as stream:
                    stream.truncate(1320 * 472 * 4 if "Polls/" in name else 4 * 1024 * 1024)
            else:
                path.write_bytes(b"CATRIMG1" + struct.pack("<I", 1) if name.endswith("prompts.rgba") else b"synthetic artwork")
        cls.stages = {}
        for platform in ("Windows", "Linux"):
            stage = cls.workspace / platform
            stage.mkdir()
            cls.stages[platform] = stage
            for name in COMMON_FILES:
                source = cls.source / (name if name == "recomplauncher.json" else "Source/resources/" + name)
                shutil.copyfile(source, stage / name)
            for name in RUNTIME_ARTWORK:
                target = stage / name
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(cls.source / "Source" / name, target)
            if platform == "Windows":
                for name in WINDOWS_FILES:
                    (stage / name).write_bytes(b"synthetic Windows runtime")
            else:
                (stage / "catherine").write_bytes(b"synthetic Linux runtime")
                runtime = stage / "ffmpeg-runtime"
                runtime.mkdir()
                for name in ("libavcodec.so.61", "libavutil.so.59", "libswscale.so.8", "ffmpeg-synthetic.tar.xz", "COPYING.LGPLv2.1", "build_bundled_ffmpeg.sh", "README.txt"):
                    (runtime / name).write_bytes(b"synthetic FFmpeg fixture")

    def test_runtime_packages_exclude_translation(self):
        self.assertNotIn("Russian.pak", COMMON_FILES)
        for platform, stage in self.stages.items():
            with self.subTest(platform=platform):
                self.assertNotIn("Russian.pak", validate_layout(stage, self.source, platform))
                stray = stage / "Russian.pak"
                stray.write_bytes(self.pack)
                try:
                    with self.assertRaises(AssertionError):
                        validate_layout(stage, self.source, platform)
                finally:
                    stray.unlink()

    def test_launcher_addon(self):
        import json
        profile = json.loads((ROOT / "recomplauncher.json").read_text())
        self.assertFalse(any(i.get("id") == "russian" for i in profile["inputs"]))
        addons=profile["prepare"]["options"]
        self.assertEqual(len(addons),10)
        import hashlib,re
        archive=ROOT/"Source/resources/Catherine-Languages.zip"
        backend=(ROOT/"Source/asset_setup/LanguageBundle.cs").read_text()
        self.assertIn(hashlib.sha256(archive.read_bytes()).hexdigest().upper(),backend)
        codes=re.findall(r'SETUP_TEXT\("([^"]+)"\), SETUP_TEXT', (ROOT/"Source/platform/setup_languages.h").read_text())
        self.assertEqual(codes,json.loads(re.search(r'Codes = (\[.*\]);',backend)[1]))
        with zipfile.ZipFile(archive) as bundle:
            self.assertEqual(bundle.namelist(),[code+".pak" for code in codes])
            self.assertEqual([a["args"] for a in addons],[["--keep-language="+name[:-4]] for name in bundle.namelist()])
            self.assertTrue(all(a["default"] is False for a in addons))
            self.assertIn("ru.pak",bundle.namelist())
            self.assertNotIn("Russian.pak",bundle.namelist())

    def test_standalone_pack(self):
        path = self.workspace / "Russian.pak"
        path.write_bytes(self.pack)
        validate_russian_pack(path)
        bad = {
            "LFS pointer": b"version https://git-lfs.github.com/spec/v1\noid sha256:" + b"0" * 64 + b"\nsize 123\n",
            "research-only ZIP": synthetic_pack(index=False, edits=None),
            "invalid runtime marker": synthetic_pack(marker=b"RESEARCH"),
            "missing main edits": synthetic_pack(edits=None),
            "empty main edits": synthetic_pack(edits=b""),
        }
        for label, payload in bad.items():
            with self.subTest(case=label):
                path.write_bytes(payload)
                with self.assertRaises((AssertionError, KeyError, zipfile.BadZipFile)):
                    validate_russian_pack(path)


if __name__ == "__main__":
    unittest.main(verbosity=2)
