#pragma once
#include "japanese_asset_paths.h"
#include "asian_asset_paths.h"
#include "regional_voice_paths.h"
#include "russian_asset_paths.h"

// Every name-based resource API must agree with the file-open identity.
static const char* catherine_regional_asset_path_impl(const char* source) {
    const int language = catherine_text_language_index();
    // The Western English ACF has only A-K; its Japanese counterpart adds
    // L-N with otherwise identical bus/category/control tables. Use that
    // superset from startup so changing voices can resolve all 14 labels.
    if ((language < 5||language==8) && asset_pak_peek_profile()!=1 && asset_pak_peek_profile()!=2 && source && !strcmp(source,"sound/catherineFB.acf"))
        return "sound_JP/catherineFB.acf";
    // Use Japanese semantics in the canonical runtime, while regional archives
    // keep the same Japanese ACF and voice banks in their sound/ directory.
    const int profile=asset_pak_peek_profile();
    source = catherine_regional_voice_path(source, language==8?(profile==1?5:profile==2?6:language):language);
    if (language == 5) return catherine_japanese_asset_path(source);
    if (language == 6 || language == 7) return catherine_asian_asset_path(source);
    const char* translated=catherine_russian_asset_path(source);
    if(language==8 && translated==source && asset_pak_russian_available()){
        if(asset_pak_russian_inner_path(source))return source;
        if(asset_pak_peek_profile()==1)return catherine_japanese_asset_path(source);
        if(asset_pak_peek_profile()==2)return catherine_asian_asset_path_for_language(source,6);
    }
    return translated;
}

static const char* catherine_regional_asset_path(const char* source){
    const char* target=catherine_regional_asset_path_impl(source);
    if(getenv("CATHERINE_TRACE_RUSSIAN_PATHS"))fprintf(stderr,"Russian route: %s -> %s\n",source?source:"(null)",target?target:"(null)");
    return target;
}
