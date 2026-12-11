#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int catherine_alt_build_mode(void);
// 1: validated package or extracted folder; 0: default package absent (legacy loose assets); -1: failed.
// An explicit path or an existing invalid package never falls back to loose assets.
int asset_pak_initialize(void);
int asset_pak_russian_available(void);
int asset_pak_russian_inner_path(const char* path);
int asset_pak_russian_asset(uint64_t offset,void** output,size_t* size);
int asset_pak_russian_main(void** output,size_t* size);
const void* asset_pak_russian_font(void);
// Set the package location during startup, before any other asset access.
int asset_pak_initialize_from(const wchar_t* path);
#ifndef _WIN32
// Accept a native filesystem path without a locale-dependent conversion.
int asset_pak_initialize_from_native_path(const char* path);
#endif
const char* asset_pak_error(void);
// Inspect package metadata without opening the global reader or requiring shaders.
// 0=Western, 1=Japanese, 2=Asian, 3=legacy Russian, -1=unreadable.
int asset_pak_probe_profile(const wchar_t* path,const char* native_path);
int asset_pak_peek_profile(void);
int asset_pak_read(const char* relative_path, void* output, size_t exact_size);
int asset_pak_read_alloc(const char* relative_path, void** output, size_t* size);
int asset_pak_contains(const char* relative_path);
void asset_pak_free(void* allocation);
uint64_t asset_pak_romfs_size(void);
// Settings defaults must inspect an already opened package without opening a
// different package or recursively entering startup's call_once.
uint64_t asset_pak_peek_romfs_size(void);
int asset_pak_peek_contains(const char* relative_path);
int asset_pak_read_romfs(void* output, uint64_t offset, size_t size);
// 1=file exists, 0=absent, -1=unreadable directory. Paths are relative to RomFS.
int asset_pak_romfs_file_exists(const char* relative_path);
// 0=ordinary movie, 1=selected regional variant, -1=unavailable; optionally log failure.
int catherine_movie_asset_route(unsigned movie_id, int log_failure);
void catherine_movie_log_error(unsigned movie_id, const char* reason);
#ifdef CATHERINE_PAK_TESTING
uint64_t asset_pak_decoder_count_for_test(unsigned which);
int asset_pak_initialize_for_test(const wchar_t* path);
int asset_folder_initialize_for_test(const wchar_t* path);
#endif
#ifdef __cplusplus
}
#endif
