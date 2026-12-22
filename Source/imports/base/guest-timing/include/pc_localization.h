#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int catherine_text_language_index(void);
// Distinguish overlays for live caches while preserving native language IDs.
int catherine_display_language_index(void);
#define CATHERINE_LANGUAGE_OVERLAYS 10
int catherine_russian_assets(void);
int catherine_text_language_count(void);
int catherine_regional_audio_only(void);
int catherine_russian_language_restart(void);
unsigned catherine_font_face_variant(void);
int catherine_text_language_at(int index);
void catherine_prepare_movie_subtitles(void);
uint64_t catherine_movie_subtitle_table(uint64_t address);
uint64_t catherine_language_bank(uint64_t bank);
uint64_t catherine_language_raw_text(uint64_t text);
uint64_t catherine_localized_message(uint64_t source,uint64_t bank);
unsigned catherine_language_texture_match(const uint8_t *blocks,unsigned size,unsigned width,unsigned height);
const uint8_t *catherine_language_texture_data(unsigned identity,unsigned *size);
const uint8_t *catherine_pause_model_data(unsigned language,unsigned *size);
const char *catherine_pc_localize(const char *english);
unsigned catherine_pc_text_utf16(uint16_t *output, unsigned capacity, const char *english);
const uint16_t *catherine_pc_localize_utf16(const char *english);
#ifdef __cplusplus
}
#endif

static inline int catherine_asian_text_language(void){int language=catherine_text_language_index();return language==6||language==7;}
static inline int catherine_regional_text_language(void){int language=catherine_text_language_index();return language>=5&&language<=7;}
