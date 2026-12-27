# Windows FMV interpolation adapter

`catherine_interpolation.cpp` builds **CatherineInterpolation.dll**, the project's
adapter between the movie decoder's NV12 frame pairs and the open-svpflow C API.
It is used by the optional FMV smoothing setting. Linux retains its existing
in-process frame-blending path.

The original adapter source could not be recovered. This replacement implements
the four exports already used by
[`movie_decoder.cpp`](../imports/base/movie_decoder.cpp), using the upstream C API:

- `catherine_interpolation_open()` creates a context, or returns null on failure.
- `catherine_interpolation_begin_nv12(context, left, right, width, height, intervals)`
  copies two tightly packed NV12 frames and prepares their interpolation graph.
  Dimensions must be even, at most 4096 x 2304; intervals must be 2 through 16.
- `catherine_interpolation_frame_nv12(context, phase, output)` writes a tightly
  packed NV12 frame for an interior phase, 1 through intervals minus one.
- `catherine_interpolation_close(context)` releases the context. Null is accepted.

Begin and Frame return 1 on success, 0 on failure. Output capacity must be at
least `width * height * 3 / 2` bytes. Close must not race other calls. Each context
serializes Begin and Frame, and retains its own copy of the input frames.

The adapter converts NV12 to planar YUV420P8 for open-svpflow and converts its
output back to NV12, respecting per-plane row strides. It preserves the shipped
adapter's algorithm 13, scene options, half-analysis and GPU settings, with a
CPU fallback when the GPU graph cannot be created. The `rate` option is the
interpolation multiplier, not an absolute frame rate.

## Build

The normal Windows `python build.py` build compiles this DLL from source using
the selected Clang++ compiler. It uses a static C++ runtime and an x86-64-v2
baseline. To compile only the adapter:

```powershell
python Source/tools/build_interpolation.py
```

Output: `Build/CatherineInterpolation.dll`. The build stamp includes the source,
vendored C API header, build script, compiler and output digest. Replacing the
output filename preserves hard-linked copies of older builds.

The DLL loads `open_svpflow.dll` from its own directory. The backend's
`svpflow1_vs.dll` and `svpflow2_vs.dll` belong beside it. These are third-party
dependencies with upstream source at <https://github.com/Z1xus/open-svpflow>.
The vendored header and upstream license are in
[`../third_party/open-svpflow`](../third_party/open-svpflow).

Windows CI continues to fetch the pinned third-party backend binaries and
license from the original alpha archive. Packaging explicitly takes
**CatherineInterpolation.dll from the current build**, never from that archive.
The adapter compiles without the backend binaries being installed.

## Checks

```powershell
python Source/tests/interpolation_wrapper_test.py
```

The tests compile the actual adapter and a controlled backend fixture. They
exercise NV12 conversion, padded strides, GPU fallback, context lifetime,
invalid inputs, backend failures, missing dependencies and release packaging.
They do not require a game dump or a GPU.
