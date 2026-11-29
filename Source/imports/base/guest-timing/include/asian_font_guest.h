#pragma once
#include <stdint.h>
#include "pc_localization.h"

// Both original regional fonts stay loaded. A stable choice per codepoint
// prevents native glyph-cache entries changing meaning during a live switch.
static struct {uint64_t owner;unsigned primary_korean;} catherine_asian_font_owners[8];
static void catherine_asian_font_register(uint64_t owner){
    const int language=catherine_text_language_index();if(language<6||language>7||!owner)return;
    for(unsigned i=0;i<8;++i)if(catherine_asian_font_owners[i].owner==owner)return;
    for(unsigned i=0;i<8;++i)if(!catherine_asian_font_owners[i].owner){
        catherine_asian_font_owners[i].owner=owner;catherine_asian_font_owners[i].primary_korean=language==7;return;
    }
}
static uint64_t catherine_asian_font_context(uint64_t original,unsigned codepoint){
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
