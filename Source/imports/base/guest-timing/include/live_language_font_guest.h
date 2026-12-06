#pragma once

#ifdef __cplusplus
extern "C"
#endif
const void* catherine_classic_font_data(void);
#include "cpu.h"
#include <string.h>
#include "pc_localization.h"

/* Native UI glyph handles retain their source bank/page. Rebuild a cached
 * handle lazily in the selected locale, including its native width metrics.
 * These calls run on the same guest UI thread as the native font manager. */
extern uint64_t catherine_language_raw_text(uint64_t);
extern void f_700006ca80(Cpu*);
extern void f_700006b160(Cpu*);
extern void f_700006b3b0(Cpu*);
extern void f_700006e190(Cpu*);
extern void f_70000686b0(Cpu*);
extern void f_7000068870(Cpu*);
typedef struct {
    uint64_t original,arguments[8],variants[9],bank;
    unsigned builder;
} CatherineLiveFont;
static CatherineLiveFont catherine_live_fonts[8192];
static _Thread_local unsigned catherine_live_font_building;

static unsigned catherine_live_font_slot(uint64_t object) {
    uint64_t h=object>>4;h^=h>>17;h*=0xff51afd7ed558ccdull;h^=h>>32;return (unsigned)h&8191;
}
static CatherineLiveFont* catherine_live_font_find(uint64_t object,int insert) {
    if(!object)return 0;
    const unsigned first=catherine_live_font_slot(object);CatherineLiveFont* removed=0;
    for(unsigned i=0;i<8192;++i) {
        CatherineLiveFont* entry=&catherine_live_fonts[(first+i)&8191];
        if(entry->original==object)return entry;
        if(entry->original==1 && !removed)removed=entry;
        if(!entry->original)return insert?(removed?removed:entry):0;
    }
    return insert?removed:0;
}
static void catherine_live_font_register(uint64_t object,const uint64_t* arguments,unsigned language,uint64_t bank,unsigned builder) {
    if(catherine_live_font_building || !object || (language>=9 || language==5))return;
    CatherineLiveFont* entry=catherine_live_font_find(object,1);if(!entry || entry->original==object)return;
    memset(entry,0,sizeof *entry);entry->original=object;
    memcpy(entry->arguments,arguments,sizeof entry->arguments);entry->variants[language]=object;entry->bank=bank;entry->builder=builder;
    /* Raw builders can reuse an existing font; each locale variant must own
     * a fresh object instead of writing into that original handle. */
    if(builder==2)entry->arguments[6]=0;
}
static uint64_t catherine_live_font_for(Cpu* c,uint64_t object) {
    if(catherine_live_font_building)return object;
    CatherineLiveFont* entry=catherine_live_font_find(object,0);if(!entry)return object;
    const unsigned language=(unsigned)catherine_text_language_index();if((language>=9 || language==5))return object;
    if(!entry->variants[language]) {
        Cpu build=*c;for(unsigned i=0;i<8;++i)build.x[i]=entry->arguments[i];
        uint64_t bank_id=0;
        if(entry->builder!=2) {
            if(!entry->bank)return object;
            Cpu add=*c;add.x[0]=entry->arguments[0];add.x[1]=entry->bank;
            f_70000686b0(&add);bank_id=add.x[0];build.x[1]=bank_id;
        }
        ++catherine_live_font_building;
        if(entry->builder==2)f_700006ca80(&build);
        else if(entry->builder)f_700006b3b0(&build);else f_700006b160(&build);
        --catherine_live_font_building;
        entry->variants[language]=build.x[0];
        if(bank_id){Cpu release=*c;release.x[0]=entry->arguments[0];release.x[1]=bank_id;f_7000068870(&release);}
    }
    return entry->variants[language]?entry->variants[language]:object;
}
static void catherine_live_font_release(Cpu* c,uint64_t object) {
    CatherineLiveFont* entry=catherine_live_font_find(object,0);if(!entry)return;
    const CatherineLiveFont saved=*entry;memset(entry,0,sizeof *entry);entry->original=1;
    const uint64_t context=LD64(LD64(0x7000cc9f98ull));
    if(!context)return;
    const uint64_t manager=LD64(context+0x40);
    for(unsigned i=0;i<9;++i) {
        uint64_t variant=saved.variants[i];if(!variant || variant==object)continue;
        Cpu destroy=*c;destroy.x[0]=manager;destroy.x[1]=(uint64_t)(uintptr_t)&variant;
        f_700006e190(&destroy);
    }
}

uint64_t catherine_localized_font(Cpu* c,uint64_t object) { return catherine_live_font_for(c,object); }
