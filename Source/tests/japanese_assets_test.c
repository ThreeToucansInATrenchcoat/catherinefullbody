#include "cpu.h"
#include "japanese_asset_paths.h"
#include "japanese_messages_guest.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static int language;
int catherine_text_language_index(void){return language;}
int main(int argc,char**argv){
    assert(argc==2);
    FILE* file=fopen(argv[1],"rb");assert(file);
    assert(!fseek(file,0,SEEK_END));long size=ftell(file);rewind(file);
    unsigned char* bytes=malloc((size_t)size);assert(bytes&&fread(bytes,1,(size_t)size,file)==(size_t)size);fclose(file);
    uint64_t bank=(uint64_t)(uintptr_t)(bytes+24);
    language=5;
    for(unsigned id=0;id<132;++id)assert(catherine_japanese_generic_id(bank,id)==id);
    for(unsigned id=132;id<135;++id)assert(catherine_japanese_generic_id(bank,id)==UINT32_MAX);
    assert(catherine_japanese_generic_id(bank,135)==132);
    language=0;assert(catherine_japanese_generic_id(bank,132)==132&&catherine_japanese_generic_id(bank,135)==135);
    assert(!strcmp(catherine_japanese_asset_path("EVENT_E/EVENT_SKIPHELP_SP2.SPD"),"event/event_skiphelp_sp2.spd"));
    assert(!strcmp(catherine_japanese_asset_path("puzzle/pausemenu/E_pause.GMD"),"puzzle/pausemenu/pause.GMD"));
    assert(!strcmp(catherine_japanese_asset_path("keyfree/kfsprite/E/cath_main02sp2.spd"),"keyfree/kfsprite/cath_main02sp2.spd"));
    const char* unknown="character/01/c01_00_0001.GMD";assert(catherine_japanese_asset_path(unknown)==unknown);
    for(size_t i=0;i<sizeof catherine_japanese_paths/sizeof *catherine_japanese_paths;++i) {
        const char* source=catherine_japanese_paths[i].source;
        const char* target=catherine_japanese_paths[i].target;
        if(i)assert(strcmp(catherine_japanese_paths[i-1].source,source)<0);
        assert(strlen(target)<=strlen(source));
        unsigned char buffer[520];memset(buffer,0xa5,sizeof buffer);strcpy((char*)buffer,source);
        const size_t size=catherine_japanese_generated_path((char*)buffer);
        assert(size==strlen(target)&&!strcmp((char*)buffer,target));
        assert(buffer[strlen(source)+1]==0xa5);
    }
    char unchanged[]="unknown/archive.APK";
    assert(catherine_japanese_generated_path(unchanged)==strlen(unchanged)&&!strcmp(unchanged,"unknown/archive.APK"));
    free(bytes);puts("Japanese generic-bank boundaries and native resource aliases passed.");
}
