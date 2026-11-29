#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace catherine::inu {
// Temporary playtest switch. Set false to restore the one-in-fifty launch roll.
inline constexpr bool always_offer_for_testing = true;
inline constexpr unsigned language = 8;
inline constexpr const char16_t* barks[] = {u"bark",u"arf",u"woof",u"wan",u"ruff",u"bow",u"yip",u"yap",u"awoo"};
inline bool letter(uint16_t c) {
    return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||
        (c>=0xc0&&c<0x2000)||(c>=0x3040&&c<=0x9fff);
}
// BMD controls are native opcodes, not UTF-16 surrogate pairs. Their payload
// can contain punctuation, zeroes and other opcode values: copy it verbatim.
inline std::u16string transform(const uint16_t* source,size_t capacity,bool message=true) {
    if(!source || !capacity || (message&&source[0]!=0xd841))return {};
    std::u16string result;result.reserve(capacity);uint64_t seed=14695981039346656037ull;
    for(size_t i=0;i<capacity;) {
        const uint16_t c=source[i++];
        if((message&&c==0xd821)||(!message&&!c)){result+=char16_t(c);return result;}
        if(message&&c>=0xd800&&c<=0xdfff) {
            const unsigned extra=(c>>8)&7;if(extra>capacity-i)return {};
            result+=char16_t(c); // Payload is never parsed as text.
            for(unsigned n=0;n<extra;++n)result+=char16_t(source[i++]);
        } else if(letter(c)) {
            const bool capital=c>='A'&&c<='Z';seed=(seed^c)*1099511628211ull;
            while(i<capacity&&letter(source[i]))seed=(seed^source[i++])*1099511628211ull;
            auto bark=std::u16string(barks[(seed^(seed>>32))%std::size(barks)]);
            if(capital)bark[0]-=u'a'-u'A';result+=bark;
        } else {
            result+=char16_t(c);
            if(c=='?'||c=='!'||c==0xff1f||c==0xff01){result+=char16_t(c);result+=char16_t(c);}
        }
    }
    return {}; // Never return an unterminated or partial native stream.
}
}
