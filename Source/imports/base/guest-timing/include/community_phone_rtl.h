#pragma once
#include "community_phone.h"

// The mail UI submits both whole messages and individual lines. The guest
// has already wrapped the text. Align each completed line using the same
// advances as its draw loop so reveal, scroll and save data are unaffected.
static float catherine_phone_text_box(uint64_t caller) {
    unsigned width;
    switch (caller) {
        // Body, outbox and the reply being typed. Origin x=229 at 720p.
        case 0x700001a270ull: case 0x700001a344ull:
        case 0x700001aff0ull: case 0x700001b038ull: width=400;break;
        // The three reply choices. Leave the selection arrow at the left.
        case 0x7000011d04ull: case 0x7000011d50ull:
        case 0x7000019fa0ull: width=379;break;
        // Sender on the read and compose screens.
        case 0x700001b340ull: width=239;break;
        // Sender and subject in the inbox.
        case 0x700000bd28ull: width=206;break;
        case 0x70000103d8ull: case 0x70000103f8ull:
        case 0x7000010418ull: case 0x7000010438ull:
        case 0x7000010458ull: case 0x7000010478ull:
        case 0x7000010494ull: width=359;break;
        default:return 0;
    }
    return catherine_community_phone_rtl()?1.5f*width:0;
}

static float catherine_phone_metric(uint64_t ea) {
    const uint32_t bits=LD32(ea);
    float value;
    __builtin_memcpy(&value,&bits,sizeof(value));
    return value;
}

static float catherine_phone_start(float available,uint64_t node,uint64_t codes,
  uint64_t index,uint64_t style) {
    const float spacing=catherine_phone_metric(style+4);
    // The code array runs from +0x4e3c up to the glyph list at +0x5a48.
    for (;node && index<(0x5a48-0x4e3c)/4;index++) {
        if (LD32(codes+4*index)>>31)break;
        const uint64_t glyph=LD64(node+16);
        if (!glyph)return 0;
        available-=catherine_phone_metric(glyph+40)+spacing;
        if (!(available>0))return 0;
        node=LD64(node);
    }
    return available;
}
