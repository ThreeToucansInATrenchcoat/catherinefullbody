#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "pc_localization.h"
#include "../../asset_pak.h"


#ifdef __cplusplus
extern "C"
#endif
const void* catherine_classic_font_data(void);
// Route supported non-ASCII glyphs to the same proportional face as Latin.
// The original wide-character fallback remains available for game symbols.
static struct {uint64_t owner,paired,family;unsigned classic;} catherine_classic_font_owners[16];
static unsigned catherine_classic_font_creating;
static uint64_t catherine_classic_font_family;
extern void f_70000642c0(Cpu*);
extern int catherine_community_font(void);
static int catherine_classic_font_supports(unsigned codepoint){
    if(catherine_community_font()) {
        // The approved shaped faces use only this small CJK-extension range.
        // Ordinary Japanese/Chinese glyphs must keep their native fallback.
        unsigned last=0;
        switch(catherine_font_face_variant()) {
            case 11:last=0x37cf;break;case 12:last=0x3609;break;
            case 14:last=0x37e8;break;case 15:last=0x36d2;break;
            case 17:last=0x34f0;break;
        }
        if(codepoint>=0x3400 && codepoint<=last)return 1;
    }
    if(catherine_font_face_variant()==2 && codepoint>=0xe100 && codepoint<=0xe102)return 1;
    static const unsigned ranges[][2]={{0u,0u},{13u,13u},{32u,126u},{160u,263u},{268u,275u},{278u,283u},{286u,287u},{290u,291u},{298u,299u},{302u,305u},{310u,311u},{313u,318u},{321u,328u},{332u,333u},{336u,347u},{350u,357u},{362u,363u},{366u,371u},{376u,382u},{402u,402u},{536u,539u},{710u,711u},{713u,713u},{728u,733u},{806u,806u},{913u,929u},{931u,937u},{945u,961u},{963u,969u},{1025u,1025u},{1040u,1103u},{1105u,1105u},{8211u,8212u},{8216u,8218u},{8220u,8222u},{8224u,8226u},{8230u,8230u},{8240u,8240u},{8249u,8250u},{8260u,8260u},{8364u,8364u},{8467u,8467u},{8482u,8482u},{8486u,8486u},{8494u,8494u},{8706u,8706u},{8710u,8710u},{8719u,8719u},{8721u,8722u},{8725u,8725u},{8729u,8730u},{8734u,8734u},{8747u,8747u},{8776u,8776u},{8800u,8800u},{8804u,8805u},{9312u,9326u},{9332u,9346u},{9372u,9397u},{9472u,9475u},{9484u,9547u},{9632u,9633u},{9650u,9651u},{9655u,9655u},{9660u,9661u},{9665u,9665u},{9670u,9671u},{9674u,9675u},{9678u,9679u},{9733u,9734u},{9742u,9742u},{9756u,9756u},{9758u,9758u},{9792u,9792u},{9794u,9794u},{9824u,9825u},{9827u,9829u},{9831u,9831u},{9834u,9834u},{9837u,9837u},{64257u,64258u}};
    for(unsigned i=0;i<sizeof(ranges)/sizeof(ranges[0]);++i){
        if(codepoint<ranges[i][0])return 0;
        if(codepoint<=ranges[i][1])return 1;
    }
    return 0;
}
static void catherine_classic_font_register(uint64_t owner){
    const int language=catherine_text_language_index();
    if(!owner||(language>=5&&language!=8))return;
    for(unsigned i=0;i<16;++i)if(catherine_classic_font_owners[i].owner==owner)return;
    for(unsigned i=0;i<16;++i)if(!catherine_classic_font_owners[i].owner){
        catherine_classic_font_owners[i].owner=owner;
        catherine_classic_font_owners[i].classic=catherine_font_face_variant();
        catherine_classic_font_owners[i].family=catherine_classic_font_family?catherine_classic_font_family:owner;return;
    }
}
// Keep separate native rasterizers/atlases so existing glyph references stay valid.
// One reusable alternate provider per distinct face, including shaped fonts.
static uint64_t catherine_classic_font_provider(Cpu* c,uint64_t owner){
    if(catherine_classic_font_creating)return owner;
    const unsigned classic=catherine_font_face_variant();
    for(unsigned i=0;i<16;++i){
        if(catherine_classic_font_owners[i].owner!=owner)continue;
        if(catherine_classic_font_owners[i].classic==classic)return owner;
        for(unsigned j=0;j<16;++j)if(catherine_classic_font_owners[j].owner&&catherine_classic_font_owners[j].family==catherine_classic_font_owners[i].family&&catherine_classic_font_owners[j].classic==classic)return catherine_classic_font_owners[j].owner;
        Cpu create=*c;create.x[0]=LD64(owner+0x10);
        catherine_classic_font_family=catherine_classic_font_owners[i].family;
        ++catherine_classic_font_creating;f_70000642c0(&create);--catherine_classic_font_creating;
        catherine_classic_font_family=0;
        const uint64_t paired=create.x[0];if(!paired)return owner;
        catherine_classic_font_owners[i].paired=paired;
        for(unsigned j=0;j<16;++j)if(catherine_classic_font_owners[j].owner==paired)catherine_classic_font_owners[j].paired=owner;
        return paired;
    }
    return owner;
}
// Draw and measurement select their atlas through the central font manager.
static void catherine_classic_font_sync(Cpu* c){
    if(catherine_classic_font_creating)return;
    const uint64_t holder=LD64(0x7000cc9f98ull),context=holder?LD64(holder):0;
    const uint64_t owner=context?LD64(context+0x40):0;
    if(!owner)return;
    const uint64_t selected=catherine_classic_font_provider(c,owner);
    if(selected!=owner)ST64(context+0x40,selected);
}
// The native file cache transfers the original TTF payload only once.
// Alternate rasterizers borrow it from the retained first provider.
static const void* catherine_classic_font_source(uint64_t original,unsigned fallback){
    static void* originals[2];
    // The live-switch cache sizes single SFNT faces. Regional builds use
    // font collections (ttcf) and restart when switching to or from Russian.
    if(!catherine_regional_text_language() && !catherine_russian_language_restart() &&
       (asset_pak_russian_available() || catherine_text_language_count()>5)){
        if(original&&!originals[fallback?1:0]){
            const unsigned char* bytes=(const unsigned char*)(uintptr_t)original;
            unsigned tables=((unsigned)bytes[4]<<8)|bytes[5],length=12+16*tables;
            if(tables<=512){for(unsigned i=0;i<tables;++i){const unsigned char* row=bytes+12+16*i;uint64_t at=0,n=0;for(unsigned j=0;j<4;++j){at=(at<<8)|row[8+j];n=(n<<8)|row[12+j];}if(at+n>16u*1024*1024){length=0;break;}if(at+n>length)length=(unsigned)(at+n);}
                if(length){void* copy=malloc(length);if(copy){memcpy(copy,bytes,length);originals[fallback?1:0]=copy;}}
            }
        }
        const void* selected=fallback?0:catherine_classic_font_data();if(selected)return selected;
        if(originals[fallback?1:0])return originals[fallback?1:0];
    }
    const void* classic=fallback?0:catherine_classic_font_data();if(classic)return classic;
    if(original)return (const void*)(uintptr_t)original;
    for(unsigned i=0;i<16;++i){const uint64_t owner=catherine_classic_font_owners[i].owner;
        if(owner){const uint64_t data=LD64(owner+(fallback?0x2c8:0x1e0));if(data)return (const void*)(uintptr_t)data;}
    }
    return 0;
}
static uint64_t catherine_classic_font_context(uint64_t original,unsigned codepoint){
    if(!catherine_classic_font_supports(codepoint))return original;
    for(unsigned i=0;i<16;++i){const uint64_t owner=catherine_classic_font_owners[i].owner;
        if(owner&&catherine_classic_font_owners[i].classic&&(original==owner+0x110||original==owner+0x1f8))return owner+0x110;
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
