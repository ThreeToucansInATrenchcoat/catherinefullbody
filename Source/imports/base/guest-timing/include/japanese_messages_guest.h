#pragma once
#include "pc_localization.h"
#include <stdint.h>
#include <string.h>
#include "asian_messages_guest.h"

/* The Western generic bank appends three voice-language menu entries before
 * its final empty entry. Those options do not exist in the Japanese release. */
static unsigned catherine_japanese_generic_id(uint64_t bank,unsigned id) {
    if(catherine_menu_language_index()>=6)return catherine_asian_generic_id(bank,id);
    if(catherine_menu_language_index()!=5 || !bank || id<132)return id;
    if(LD32(bank)!=16 || LD32(bank+4)!=133 || LD32(bank+8)!=27464)return id;
    const unsigned first=LD32(bank+16);
    if(first>=27464-40 || memcmp((const void*)(uintptr_t)(bank+first+4),"MSG_2P_error_Babel",18))return id;
    return id==135?132:id<135?UINT32_MAX:id;
}
