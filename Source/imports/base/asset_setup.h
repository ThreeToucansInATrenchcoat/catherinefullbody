#pragma once
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>
#ifdef __cplusplus
extern "C" {
#endif
int catherine_check_game_updates(void);
int catherine_asset_setup(const wchar_t* pack_path);
int catherine_asset_setup_launch(const wchar_t* pack_path, const wchar_t* game, const wchar_t* update, int prepare);
int catherine_translate_shader(const char* hash,const uint8_t* code,size_t size,const uint8_t* control,void** binary,size_t* length,char** resources);
#ifdef __cplusplus
}
#endif
