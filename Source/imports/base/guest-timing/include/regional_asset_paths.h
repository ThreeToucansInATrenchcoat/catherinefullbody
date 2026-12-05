#pragma once
#include "japanese_asset_paths.h"
#include "asian_asset_paths.h"

// Every name-based resource API must agree with the file-open identity.
static const char* catherine_regional_asset_path(const char* source) {
    const int language = catherine_text_language_index();
    // The Western English ACF has only A-K; its Japanese counterpart adds
    // L-N with otherwise identical bus/category/control tables. Use that
    // superset from startup so changing voices can resolve all 14 labels.
    if (language < 5 && source && !strcmp(source,"sound/catherineFB.acf"))
        return "sound_JP/catherineFB.acf";
    // Regional packages keep the Japanese voice configuration under sound/.
    // Without it CRI cannot resolve CatherineVoiceChange switch labels.
    if (language >= 5 && language <= 7 && source &&
        !strcmp(source, "sound_JP/catherineFB.acf")) return "sound/catherineFB.acf";
    if (language == 5) return catherine_japanese_asset_path(source);
    if (language == 6 || language == 7) return catherine_asian_asset_path(source);
    return source;
}
