# open-svpflow C API declarations

Upstream: <https://github.com/Z1xus/open-svpflow>

`include/open_svpflow.h` and `LICENSE` are unchanged copies from upstream commit
`badc0de43f58be9468edc98631fef612edfbab27`. The header is from
`crates/svpflow-capi/include/open_svpflow.h`. The upstream license is Apache 2.0.

Only the declarations used by Catherine's adapter are compiled into the adapter.
The implementation is loaded from the separately distributed third-party
`open_svpflow.dll` and SVPFlow plugin binaries. The header snapshot identifies
these declarations; it does not assert that the older distributed binaries were
built from this same upstream revision.

See [the adapter build notes](../../interpolation/README.md) for the runtime
interface, dependency distribution and source-build procedure.
