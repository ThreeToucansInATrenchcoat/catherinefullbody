#pragma once
#include "japanese_asset_paths.h"
#include "asian_asset_paths.h"
#include "regional_voice_paths.h"
#include "russian_asset_paths.h"

// Every name-based resource API must agree with the file-open identity.
static const char* catherine_regional_asset_path(const char* source) {
    const int language = catherine_text_language_index();
    // The Western English ACF has only A-K; its Japanese counterpart adds
    // L-N with otherwise identical bus/category/control tables. Use that
    // superset from startup so changing voices can resolve all 14 labels.
    if ((language < 5||language==8) && source && !strcmp(source,"sound/catherineFB.acf"))
        return "sound_JP/catherineFB.acf";
    // Use Japanese semantics in the canonical runtime, while regional archives
    // keep the same Japanese ACF and voice banks in their sound/ directory.
    source = catherine_regional_voice_path(source, language);
    if (language == 5) return catherine_japanese_asset_path(source);
    if (language == 6 || language == 7) return catherine_asian_asset_path(source);
    return catherine_russian_asset_path(source);
}
