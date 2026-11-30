#include "inu_language.h"
#include "pc_localization.h"
#include "controller_tutorial_text.h"
#include <cassert>
#include <cstdio>
#include <set>
using namespace catherine::inu;
static std::u16string punctuation(const std::u16string& s,bool triple) {
    std::u16string result;
    for(size_t i=0;i<s.size();++i) {
        auto c=s[i];
        if(c>=0xd800&&c<=0xdfff){result+=c;unsigned n=(c>>8)&7;while(n--)result+=s[++i];}
        else if(!letter(c)) {result+=c;if(triple&&(c=='?'||c=='!')){result+=c;result+=c;}}
    }
    return result;
}
int main() {
    for(int selected=0;selected<6;++selected)for(int direction:{-1,1})assert(catherine_inu_choice(selected,direction)<5);
    assert(catherine_inu_choice(0,-1)==4&&catherine_inu_choice(4,1)==0);
    assert(catherine_inu_choice(5,-1)==4&&catherine_inu_choice(5,1)==0);
    assert(catherine_inu_choice(0,105)==5);
    // These punctuation-valued control arguments must never be tripled.
    std::u16string source={0xd841,0xda61,'?', '!',0xd901,4};
    source+=u"Hello?! Why!!\0";source+=char16_t(0);source+=u"Bark arf wan woof?";source+=char16_t(0xd821);
    auto result=transform(reinterpret_cast<const uint16_t*>(source.data()),source.size());
    assert(!result.empty()&&result!=source);
    assert(result.substr(0,6)==source.substr(0,6));
    assert(punctuation(result,false)==punctuation(source,true));
    assert(result==transform(reinterpret_cast<const uint16_t*>(source.data()),source.size()));
    assert(transform(reinterpret_cast<const uint16_t*>(source.data()),source.size()-1).empty());
    uint16_t malformed[]={0xd841,0xdf01,1,2};assert(transform(malformed,4).empty());
    assert(transform(nullptr,1).empty());
    auto raw=transform(reinterpret_cast<const uint16_t*>(u"Who?!"),6,false);
    assert(raw.ends_with(std::u16string(u"???" u"!!!\0",7)));
    std::set<std::u16string> seen;
    for(unsigned i=0;i<500;++i){auto word=catherine::tutorial::widen(std::to_string(i).c_str());word+=char16_t(0);auto bark=transform(reinterpret_cast<const uint16_t*>(word.data()),word.size(),false);bark.pop_back();seen.insert(bark);}
    assert(seen.size()==std::size(barks)&&seen.count(u"wan"));
    // Exercise the real tutorial replacement with native voice/color controls.
    for(unsigned voice:{10054u,10058u,10063u,18556u,18549u,18550u,40560u}) {
        std::u16string tutorial={0xd841,0xda61,char16_t(voice),0,0xd901,1};
        tutorial+=catherine::tutorial::sentence(catherine::tutorial::topic(voice),{});tutorial+=char16_t(0xd821);
        auto bark=transform(reinterpret_cast<const uint16_t*>(tutorial.data()),tutorial.size());
        assert(!bark.empty()&&bark[2]==voice);
        assert(punctuation(bark,false)==punctuation(tutorial,true));
        assert(catherine::tutorial::replace(reinterpret_cast<const uint16_t*>(bark.data()),{}).empty());
    }
    puts("PASS Inu bark variety, wan, deterministic text, triple punctuation, native controls, original tutorial voices and bounded input");
}
