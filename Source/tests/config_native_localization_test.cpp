// Native UI literals must not enter the added-options translation catalog.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "pc_live_language_assets.h"
static int selected;
extern "C" int catherine_text_language_index(void){return selected;}
extern "C" int asset_pak_contains(const char*){return 0;}
extern "C" int asset_pak_read_romfs(void*,uint64_t,size_t){return 0;}
extern "C" int asset_pak_read_alloc(const char*,void**,size_t*){return 0;}
extern "C" void asset_pak_free(void* p){std::free(p);}
extern "C" unsigned catherine_pc_text_utf16(uint16_t*,unsigned,const char*){assert(!"Native UI entered the PC-added translation catalog");return 0;}
int main(){
 unsigned checks=0;
 const char16_t* native[]={u"On",u"Off",u"Normal",u"Reverse",u"Safety",u"Easy",u"Hard",u"Classic",u"Remix",u"Auto",u"None",u"Confirm",u"Return",u"Default Settings"};
 for(selected=0;selected<8;++selected)for(const auto* text:native){assert(!catherine_language_raw_text(uint64_t(uintptr_t(text))));++checks;}
 // Native ON/NORMAL stay untouched even though the same words are valid for
 // newly added PC controls and remain available to explicit PC-label rendering.
 for(const char* label:{"On","Normal","Auto","Button Prompts","Config Bindings","Frame-rate Limit","Text Language","Camera","Mouse","Arrow Keys","Numpad"}){
  const CatherinePcTranslation* found=nullptr;
  for(const auto& row:catherine_pc_translations)if(!std::strcmp(row.english,label))found=&row;
  assert(found);for(const char* text:found->translated){assert(text&&*text);++checks;}
 }
 std::printf("%u native-literal and added-option localization checks passed across eight languages.\n",checks);
}
