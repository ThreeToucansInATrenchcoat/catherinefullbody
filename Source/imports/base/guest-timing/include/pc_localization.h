#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int catherine_text_language_index(void);
int catherine_inu_available(void);
void catherine_reveal_inu(void);
/* Only a direct pointer choice can enter the secret sixth slot. */
static inline int catherine_inu_choice(int selected,int change) {
    if(change>=100){int value=change-100;return value<0?0:value>5?5:value;}
    if(selected==5)return change<0?4:0;
    return (selected+(change<0?4:1))%5;
}
static inline int catherine_menu_language_index(void) { int i=catherine_text_language_index();return i==8?0:i; }
uint64_t catherine_language_bank(uint64_t bank);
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
