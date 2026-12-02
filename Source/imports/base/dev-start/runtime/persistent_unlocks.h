#pragma once
#include <stdint.h>
#include <string.h>

enum { CATHERINE_SLOT_SIZE=0x8000,CATHERINE_SLOT_COUNT=20,
       CATHERINE_SYSTEM_OFFSET=0xc8000,CATHERINE_SYSTEM_SIZE=0x9810,
       CATHERINE_SAVE_SIZE=0xd2000,CATHERINE_MEDALS=0x7b87 };
static uint32_t catherine_unlock_word(const unsigned char* p) {uint32_t v;memcpy(&v,p,4);return v;}

/* These are the six native Hard/Normal/Easy x Classic/Remix medal rows.
 * Every stage appears once: a better result cannot erase an earned medal. */
static void catherine_unlocks_keep_earned(unsigned char* record,const unsigned char* earned) {
    record[0]|=earned[0]&15; // Babel stage availability.
    // Native title notices mark 0x937..0x939 only after acknowledgement.
    // Preserve those marks through older system reads without hiding new unlocks.
    record[6]|=earned[6]&0x80;
    record[7]|=earned[7]&3;
    record[9]|=earned[9]&0x80; // Story cleared; also enables Free Play.
    record[10]|=earned[10]; // Seen endings 0x950..0x95c.
    record[11]|=earned[11]&0x1f;
    record[0x1e]|=earned[0x1e]&0x0b; // Babel, Colosseum and Joker introductions.
    for(unsigned i=0;i<6*13;++i) {
        unsigned char* target=record+CATHERINE_MEDALS+i;const unsigned best=earned[CATHERINE_MEDALS+i];
        if(best<=3&&*target<=3&&best>*target)*target=(unsigned char)best;
    }
}
static void catherine_unlocks_from_medals(unsigned char* record) {
    // Both authored ending scripts set these after their ending sequence.
    // Ending records are shared, not guessed from a final-stage campaign slot.
    if(record[10] || (record[11]&0x1f)) {record[9]|=0x80;record[0]|=8;}
    unsigned most=0;
    for(unsigned style=0;style<2;++style) {
        unsigned gold=0;
        for(unsigned stage=1;stage<=10;++stage)
            gold+=record[CATHERINE_MEDALS+style*39+stage]==3 ||
                  record[CATHERINE_MEDALS+style*39+13+stage]==3;
        if(gold>most)most=gold;
    }
    // Native result thresholds: Altar, Menhir, Obelisk, Axis Mundi.
    static const unsigned needed[]={1,3,5,10};
    for(unsigned i=0;i<4;++i)if(most>=needed[i])record[0]|=(unsigned char)(1u<<i);
}
static unsigned catherine_unlocks_scan(unsigned char* record,const unsigned char* container,unsigned size) {
    if(!record||!container||size!=CATHERINE_SAVE_SIZE)return 0;
    unsigned valid=0;
    for(unsigned slot=0;slot<CATHERINE_SLOT_COUNT;++slot) {
        const unsigned char* saved=container+slot*CATHERINE_SLOT_SIZE;
        if(saved[0]!=slot||saved[1]!=1||catherine_unlock_word(saved+0x3674)!=0x10300)continue;
        ++valid;
        for(unsigned row=0;row<6;++row)for(unsigned stage=0;stage<10;++stage) {
            // Native campaign payload is slot+48 / Game+9818. Each night
            // result is 74 bytes; its earned medal is byte6 (0..3).
            const unsigned medal=saved[0x398+row*0x488+stage*0x74+6];
            unsigned char* target=record+CATHERINE_MEDALS+row*13+stage+1;
            if(medal<=3&&*target<=3&&medal>*target)*target=(unsigned char)medal;
        }
    }
    catherine_unlocks_from_medals(record);
    return valid;
}
