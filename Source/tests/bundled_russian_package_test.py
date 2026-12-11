"""Asset-free checks for the bundled Russian pack in both release layouts.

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
from release_package_layout import COMMON_FILES, RUNTIME_ARTWORK, WINDOWS_FILES, validate_layout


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


class BundledRussianPackageTests(unittest.TestCase):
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
            path.write_bytes(cls.pack if name == "Russian.pak" else ("synthetic " + name).encode())
        for name in RUNTIME_ARTWORK:
            path = cls.source / "Source" / name
            path.parent.mkdir(parents=True, exist_ok=True)
            if name.endswith("tutorial.bc3"):
                with path.open("wb") as stream:
                    stream.truncate(4 * 1024 * 1024)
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

    def setUp(self):
        (self.source / "Source/resources/Russian.pak").write_bytes(self.pack)
        for stage in self.stages.values():
            (stage / "Russian.pak").write_bytes(self.pack)

    def test_both_layouts_accept_bundled_runtime_pack(self):
        self.assertIn("Russian.pak", COMMON_FILES)
        for platform, stage in self.stages.items():
            with self.subTest(platform=platform):
                names = validate_layout(stage, self.source, platform)
                self.assertEqual(names.count("Russian.pak"), 1)

    def test_missing_pack_is_rejected_in_both_layouts(self):
        for platform, stage in self.stages.items():
            with self.subTest(platform=platform):
                (stage / "Russian.pak").unlink()
                with self.assertRaises(AssertionError):
                    validate_layout(stage, self.source, platform)
                (stage / "Russian.pak").write_bytes(self.pack)

    def test_invalid_or_unhydrated_data_is_rejected_in_both_layouts(self):
        bad = {
            "LFS pointer": b"version https://git-lfs.github.com/spec/v1\noid sha256:" + b"0" * 64 + b"\nsize 123\n",
            "research-only ZIP": synthetic_pack(index=False, edits=None),
            "invalid runtime marker": synthetic_pack(marker=b"RESEARCH"),
            "missing main edits": synthetic_pack(edits=None),
            "empty main edits": synthetic_pack(edits=b""),
        }
        for label, payload in bad.items():
            # Even matching source/stage bytes cannot bless an invalid pack.
            (self.source / "Source/resources/Russian.pak").write_bytes(payload)
            for platform, stage in self.stages.items():
                with self.subTest(platform=platform, case=label):
                    (stage / "Russian.pak").write_bytes(payload)
                    with self.assertRaises((AssertionError, KeyError, zipfile.BadZipFile)):
                        validate_layout(stage, self.source, platform)

    def test_structurally_valid_but_tampered_stage_is_rejected(self):
        tampered = synthetic_pack(payload=b"different synthetic translation")
        for platform, stage in self.stages.items():
            with self.subTest(platform=platform):
                (stage / "Russian.pak").write_bytes(tampered)
                with self.assertRaisesRegex(AssertionError, "Stale Russian translation pack"):
                    validate_layout(stage, self.source, platform)


if __name__ == "__main__":
    unittest.main(verbosity=2)
