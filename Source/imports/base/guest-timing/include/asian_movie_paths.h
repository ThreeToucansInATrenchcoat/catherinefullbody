#pragma once
#include "pc_localization.h"
#include "asset_pak.h"
// Preserve shared files; regional names are used only when the normal file is absent.
static const char* catherine_asian_movie_prefix(unsigned id) {
    const int language=catherine_text_language_index();if(language<6||language>7)return 0;
    return catherine_movie_asset_route(id,0)==1?(language==7?"K_":"C_"):0;
}
