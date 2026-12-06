#pragma once
#include <stdint.h>
#include "pc_localization.h"


#ifdef __cplusplus
extern "C"
#endif
const void* catherine_classic_font_data(void);
// Route supported non-ASCII glyphs to the same proportional face as Latin.
// The original wide-character fallback remains available for game symbols.
static uint64_t catherine_classic_font_owners[8];
static int catherine_classic_font_supports(unsigned codepoint){
    static const unsigned ranges[][2]={{0u,0u},{13u,13u},{32u,126u},{160u,263u},{268u,275u},{278u,283u},{286u,287u},{290u,291u},{298u,299u},{302u,305u},{310u,311u},{313u,318u},{321u,328u},{332u,333u},{336u,347u},{350u,357u},{362u,363u},{366u,371u},{376u,382u},{402u,402u},{536u,539u},{710u,711u},{713u,713u},{728u,733u},{806u,806u},{913u,929u},{931u,937u},{945u,961u},{963u,969u},{1025u,1025u},{1040u,1103u},{1105u,1105u},{8211u,8212u},{8216u,8218u},{8220u,8222u},{8224u,8226u},{8230u,8230u},{8240u,8240u},{8249u,8250u},{8260u,8260u},{8364u,8364u},{8467u,8467u},{8482u,8482u},{8486u,8486u},{8494u,8494u},{8706u,8706u},{8710u,8710u},{8719u,8719u},{8721u,8722u},{8725u,8725u},{8729u,8730u},{8734u,8734u},{8747u,8747u},{8776u,8776u},{8800u,8800u},{8804u,8805u},{9312u,9326u},{9332u,9346u},{9372u,9397u},{9472u,9475u},{9484u,9547u},{9632u,9633u},{9650u,9651u},{9655u,9655u},{9660u,9661u},{9665u,9665u},{9670u,9671u},{9674u,9675u},{9678u,9679u},{9733u,9734u},{9742u,9742u},{9756u,9756u},{9758u,9758u},{9792u,9792u},{9794u,9794u},{9824u,9825u},{9827u,9829u},{9831u,9831u},{9834u,9834u},{9837u,9837u},{64257u,64258u}};
    for(unsigned i=0;i<sizeof(ranges)/sizeof(ranges[0]);++i){
        if(codepoint<ranges[i][0])return 0;
        if(codepoint<=ranges[i][1])return 1;
    }
    return 0;
}
static void catherine_classic_font_register(uint64_t owner){
    if(!owner||!catherine_classic_font_data())return;
    for(unsigned i=0;i<8;++i)if(catherine_classic_font_owners[i]==owner)return;
    for(unsigned i=0;i<8;++i)if(!catherine_classic_font_owners[i]){catherine_classic_font_owners[i]=owner;return;}
}
static uint64_t catherine_classic_font_context(uint64_t original,unsigned codepoint){
    if(!catherine_classic_font_supports(codepoint))return original;
    for(unsigned i=0;i<8;++i){const uint64_t owner=catherine_classic_font_owners[i];
        if(owner&&(original==owner+0x110||original==owner+0x1f8))return owner+0x110;
    }
    return original;
}

// Both original regional fonts stay loaded. A stable choice per codepoint
// prevents native glyph-cache entries changing meaning during a live switch.
static struct {uint64_t owner;unsigned primary_korean;} catherine_asian_font_owners[8];
static void catherine_asian_font_register(uint64_t owner){
    catherine_classic_font_register(owner);
    const int language=catherine_text_language_index();if(language<6||language>7||!owner)return;
    for(unsigned i=0;i<8;++i)if(catherine_asian_font_owners[i].owner==owner)return;
    for(unsigned i=0;i<8;++i)if(!catherine_asian_font_owners[i].owner){
        catherine_asian_font_owners[i].owner=owner;catherine_asian_font_owners[i].primary_korean=language==7;return;
    }
}
static uint64_t catherine_asian_font_context(uint64_t original,unsigned codepoint){
    original=catherine_classic_font_context(original,codepoint);
    const int language=catherine_text_language_index();if(language<6||language>7)return original;
    const unsigned korean=(codepoint>=0xac00&&codepoint<=0xd7af)||(codepoint>=0x1100&&codepoint<=0x11ff)||
        (codepoint>=0x3130&&codepoint<=0x318f)||(codepoint>=0xa960&&codepoint<=0xa97f)||(codepoint>=0xd7b0&&codepoint<=0xd7ff);
    for(unsigned i=0;i<8;++i){const uint64_t owner=catherine_asian_font_owners[i].owner;if(!owner)continue;
        if(original==owner+0x110||original==owner+0x1f8)
            return owner+(korean==catherine_asian_font_owners[i].primary_korean?0x110:0x1f8);
    }
    return original;
}

extern void f_70005c8310(Cpu*);
extern void f_70005c8320(Cpu*);
static uint64_t catherine_asian_other_font(uint64_t original){
    for(unsigned i=0;i<8;++i){const uint64_t owner=catherine_asian_font_owners[i].owner;
        if(owner && (original==owner+0x110||original==owner+0x1f8))return original==owner+0x110?owner+0x1f8:owner+0x110;
    }
    return 0;
}
// Mirror native sizing and style changes to the other loaded regional face.
static void catherine_asian_font_size(Cpu* c){
    Cpu other=*c;const uint64_t target=catherine_asian_other_font(c->x[0]);f_70005c8310(c);
    if(target){other.x[0]=target;f_70005c8310(&other);}
}
static void catherine_asian_font_style(Cpu* c){
    Cpu other=*c;const uint64_t target=catherine_asian_other_font(c->x[0]);f_70005c8320(c);
    if(target){other.x[0]=target;f_70005c8320(&other);}
}
