#pragma once

// Port release version, shared by the Windows and Linux title bars.
// Build tooling may override the string for a tagged release.
#ifndef CATHERINE_APP_VERSION
#define CATHERINE_APP_VERSION "1.1.2b"
#endif
#define CATHERINE_VERSION_WIDE_INNER(value) L##value
#define CATHERINE_VERSION_WIDE(value) CATHERINE_VERSION_WIDE_INNER(value)
namespace catherine::app_version {
inline constexpr char number[] = CATHERINE_APP_VERSION;
inline constexpr char label[] = "[v" CATHERINE_APP_VERSION "]";
inline constexpr wchar_t wide_label[] = L"[v" CATHERINE_VERSION_WIDE(CATHERINE_APP_VERSION) L"]";
}
#undef CATHERINE_VERSION_WIDE
#undef CATHERINE_VERSION_WIDE_INNER
