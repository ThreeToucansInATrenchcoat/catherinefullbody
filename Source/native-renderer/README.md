# Default native renderer

The regular `python build.py` recipe includes the selected native renderer. No
separate experimental checkout, launcher environment variables, or cached game
objects are required. Character skinning always runs on the CPU, using the
optimized AVX/FMA kernel where supported or the portable baseline otherwise.
There is no GPU skinning implementation, mode toggle, health test, failure
cache or automatic switching path. Legacy NativeGpuSkinning entries/comments
are ignored and removed when settings are rewritten. Recognized skinning
shaders never reach generic GPU compute; rejected inputs are reported and the
unsafe dispatch is skipped. Other rendering and non-skinning compute still
use Vulkan normally.

The source also includes automatic/manual shadow quality,
internal resolution, VSync/triple buffering, extracted asset-folder support, the
direct-load pause mouse fix, and the high-refresh sheep-push fix.

`selected-vfs.json` preserves the compiler's original virtual file identities so
relative includes and profile matching remain unchanged. Names containing
`C:/catherine/native-gpu-experiment/Source` are virtual aliases: their backing files
are all here in the repository. Do not replace them with a dependency on a sibling
checkout. Each translation unit's physical dependency closure is recorded in
`Source/build-manifest.json` for incremental rebuilds.

Windows uses the selected O3 + ThinLTO profile (`release.profdata`) by default.
The profile SHA-256 is recorded in the build manifest. The embedded installer uses
.NET SDK 10.0.203, pinned by `global.json`. LLVM 22.1.3 produced the accepted Windows
build. LLVM can reorder equivalent PHI inputs/code during optimization, so matching
source and settings do not guarantee a byte-identical executable. The timestamp is
pinned to the reference release to remove timestamp-only differences.

Linux uses the same sources with O3 + ThinLTO, without the Windows compiler profile.
The build creates local aliases for the preserved virtual include identities.

## Linux profile-guided builds

Build a training executable with the same Clang version used for the final build:

```sh
CATHERINE_PGO_TRAIN=1 python3 build.py --output catherine1 --jobs 12
LLVM_PROFILE_FILE="$PWD/Build/pgo-linux/%p.profraw" ./Build/catherine1
```

Play representative scenes and close the game normally so the training build writes its profile. More runs can cover additional scenes. Merge the captures and build:

```sh
llvm-profdata merge -o Build/pgo-linux/merged.profdata Build/pgo-linux/*.profraw
python3 build.py --pgo --jobs 12
```

Checks:

```powershell
python build.py --check-dependencies
python build.py --rebuild
python Source/tools/release_input_checks.py
python Source/tools/native_renderer_checks.py --compatible
python Source/tests/cpu_only_skinning_test.py
python Source/tools/test_asset_folder.py
```

The CPU-only dispatch check verifies that recognized skinning shaders cannot
reach GPU dispatch, including when CPU input validation rejects the work.

## Automatic Windows and Linux CPU selection

The default Windows and Linux builds use `--cpu automatic`: x86-64-v2 plus AVX common
code, without an AVX2 or FMA requirement. `cpu_dispatch.cpp` checks CPUID,
OSXSAVE and XCR0 before selecting an immutable function table. The five kernels
in `cpu_kernels.cpp` are compiled twice, in separately named objects. The AVX2
object enables AVX2 without enabling FMA; it is only reached through the table.
These cover byte comparisons, uniform shapes, preserved vertex words, palette
bounds and selective writeback. This does not duplicate the entire game at both
CPU targets or promise parity with every compiler optimization of the old AVX2
build.

`Source/tools/cpu_build_profile.py` keeps the common and dispatch objects in
`Build/obj-automatic` on Windows and `Build/obj-linux-automatic` on Linux. The
explicit `--cpu standard` profile retains the old AVX2 target for comparison;
Windows also retains its developer `--cpu compatible` profile. Releases publish
one automatic executable per platform. Linux uses the same five optimized
kernels, CPU/OS checks and forced-AVX diagnostic option as Windows.

Checks for the official Windows build:

```powershell
python Source/tools/cpu_dispatch_check.py
python Source/tools/cpu_compat_check.py Build/Catherine.exe --allow-avx --allow-dispatched-avx2 --allow-dispatched-fma --report Build/automatic-cpu-verified.json
```

For a diagnostic launch, the process environment variable `CATHERINE_CPU_MODE=avx`
forces the common kernels even on an AVX2 CPU. It cannot force unsupported CPU
instructions. `CATHERINE_CPU_DIAGNOSTICS=1` enables in-memory kernel counters;
normal launches keep them disabled. The compatibility instruction check allows
AVX2 only in the dedicated AVX2 object and FMA only in guarded skin/morph kernels;
it rejects other newer requirements
there. A forced AVX run on a newer CPU supplements, rather than replaces, testing
on actual AVX-only hardware.
