#pragma once
#include <string.h>
#include "pc_localization.h"
#include "../../asset_pak.h"
#include "russian_asset_index.h"
static int catherine_russian_compare(const char* a,const char* b){
    while(*a&&*b){unsigned x=(unsigned char)*a++,y=(unsigned char)*b++;if(x>='A'&&x<='Z')x+=32;if(y>='A'&&y<='Z')y+=32;if(x!=y)return x<y?-1:1;}return (unsigned char)*a-(unsigned char)*b;
}
static const char* catherine_russian_asset_path(const char* source){
    if(!source||!catherine_russian_assets())return source;
    // The extended Latin/Cyrillic face is stable across switches; text and
    // artwork continue selecting independent English and Russian resources.
    const size_t size=strlen(source);const int font=size>=4&&!catherine_russian_compare(source+size-4,".ttf");
    if(font && asset_pak_russian_available())return source;
    if(catherine_text_language_index()!=8&&!font)return source;
    size_t first=0,last=sizeof(catherine_russian_paths)/sizeof(catherine_russian_paths[0]);
    while(first<last){size_t middle=first+(last-first)/2;int order=catherine_russian_compare(source,catherine_russian_paths[middle].source);if(order<0)last=middle;else if(order>0)first=middle+1;else return catherine_russian_paths[middle].target;}
    return source;
}
