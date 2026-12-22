#pragma once
// Screen positions are in the game's 1920x1080 drawing coordinates.
typedef struct CatherinePhoneDot { float x, y, scale; } CatherinePhoneDot;
typedef struct CatherinePhoneHeader {
    const CatherinePhoneDot* dots;
    unsigned count;
} CatherinePhoneHeader;
#ifdef __cplusplus
extern "C"
#endif
CatherinePhoneHeader catherine_community_phone_header(unsigned word);
#ifdef __cplusplus
extern "C"
#endif
int catherine_community_phone_rtl(void);
