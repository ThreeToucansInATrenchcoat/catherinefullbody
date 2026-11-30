"""Exercise the save adapter's host-close and native slot/reread boundaries in private files."""
from pathlib import Path
import hashlib
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
RUNTIME = ROOT / "Source/imports/base/dev-start/runtime"
HARNESS = r"""
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static void domain_reply(uint32_t *m, unsigned r, uint64_t v, unsigned s, unsigned c, unsigned h) {}
unsigned catherine_legacy_intro_flags(void) { return 0; }
#include "save_fs.inc"

int main(int argc, char **argv) {
    static unsigned char source[PROGRESS_SIZE], stale[PROGRESS_SIZE];
    FILE *file = fopen("save.dat", "rb");
    if (!file || fseek(file, PROGRESS_OFFSET, SEEK_SET) ||
        fread(source, 1, sizeof source, file) != sizeof source) return 1;
    fclose(file);
    if (!strcmp(argv[1], "early")) {
        catherine_progress_frame(source);
        catherine_freeze_saves();
        return 0;
    }
    catherine_progress_loaded(source);
    source[0x20] |= 1;
    source[0x60] = 47;
    source[0x2f4 - 8] ^= 1; /* PC Config owns this preference. */
    if (!strcmp(argv[1], "dev")) {
        if (catherine_dev_save_isolate_startup() != 1) return 2;
        catherine_progress_frame(source);
        catherine_freeze_saves();
        DeleteFileA(catherine_dev_save_path());
        char *slash = strrchr(dev_save_filename, '\\');
        if (slash) { *slash = 0; RemoveDirectoryA(dev_save_filename); }
        return 0;
    }
    /* A reader without delete sharing prevents replacement, after temp flush. */
    HANDLE held = CreateFileA("save.dat", GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (held == INVALID_HANDLE_VALUE) return 3;
    catherine_progress_frame(source);
    if (!progress_dirty) return 4;
    catherine_progress_after_read(stale);
    if (stale[0x60] != 47 || !(stale[0x20] & 1)) return 5;
    memset(stale, 0, sizeof stale);
    catherine_progress_prepare(stale);
    if (stale[0x60] != 47 || !(stale[0x20] & 1) || stale[0x2f4 - 8]) return 6;
    if (strcmp(argv[1], "deny")) CloseHandle(held);
    catherine_freeze_saves();
    return 0;
}
"""


def main():
    with tempfile.TemporaryDirectory(prefix="catherine-progress-") as temp:
        folder = Path(temp)
        (folder / "source.c").write_text(HARNESS)
        exe = folder / "check.exe"
        subprocess.run([shutil.which("clang") or "clang", "-D_CRT_SECURE_NO_WARNINGS", "-I", str(RUNTIME), "-O2",
                        str(folder / "source.c"), "-o", str(exe)], check=True)
        # Preserve nonempty slots, the opaque padding and an independent flag.
        original = bytearray(hashlib.shake_256(b"native save fixture").digest(0xd2000))
        original[0xc800a:0xc800c] = bytes(2)
        original[0xc8000 + 0x7b87:0xc8000 + 0x7b87 + 78] = bytes(78)
        original[0xc8020] = 0x10
        original[0xc8060] = 12
        expected = original.copy()
        expected[0xc8020] |= 1
        expected[0xc8060] = 47
        for mode in ("early", "deny", "dev", "commit"):
            (folder / "save.dat").write_bytes(original)
            subprocess.run([exe, mode], cwd=folder, check=True, timeout=10)
            assert (folder / "save.dat").read_bytes() == (expected if mode == "commit" else original), mode
            assert not list(folder.glob("save.dat.progress-*.tmp")), mode
            print(f"Passed {mode}")
if __name__ == "__main__":
    main()
