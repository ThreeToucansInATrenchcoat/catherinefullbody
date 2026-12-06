#pragma once
#include "cpu.h"
#include "pc_localization.h"
#include <string.h>
extern void f_7000299690(Cpu*);
extern void f_700008e2b0(Cpu*);
extern void f_700008e4e0(Cpu*);
extern void f_700008e520(Cpu*);
extern void f_700009ced0(Cpu*);

/* The two field sprite sheets have locale-specific frame bounds as well as
 * pixels. Keep complete native sprite resources, using the same loader and
 * destructor as the field's original resources. */
static struct { uint64_t owner,original[3],variants[9][3];unsigned language; } catherine_field_language;
static void catherine_field_language_release(Cpu* c,uint64_t owner) {
    if(catherine_field_language.owner!=owner)return;
    for(unsigned language=0;language<9;++language)for(unsigned sheet=0;sheet<3;++sheet) {
        const uint64_t handle=catherine_field_language.variants[language][sheet];
        if(!handle || handle==catherine_field_language.original[sheet])continue;
        Cpu drop=*c;drop.x[0]=handle;f_700008e4e0(&drop);
    }
    memset(&catherine_field_language,0,sizeof catherine_field_language);
}
static void catherine_field_language_register(Cpu* c,uint64_t owner) {
    if(catherine_field_language.owner)catherine_field_language_release(c,catherine_field_language.owner);
    const unsigned language=(unsigned)catherine_text_language_index();if((language>=9 || language==5))return;
    catherine_field_language.owner=owner;catherine_field_language.language=language;
    for(unsigned i=0;i<3;++i)catherine_field_language.variants[language][i]=catherine_field_language.original[i]=LD64(owner+8*i);
}
static uint64_t catherine_field_language_sprite(Cpu* c,uint64_t original) {
    const unsigned language=(unsigned)catherine_text_language_index();if((language>=9 || language==5) || !catherine_field_language.owner)return original;
    for(unsigned i=0;i<3;++i)if(catherine_field_language.original[i]==original) {
        uint64_t handle=catherine_field_language.variants[language][i];
        if(!handle) {
            Cpu path=*c;path.sp=(c->sp-0x80)&~15ull;
            uint64_t name=0;
            static const char* common[9]={
                "keyfree/kfsprite/E/cath_main02sp2.spd","keyfree/kfsprite/F/cath_main02sp2.spd",
                "keyfree/kfsprite/G/cath_main02sp2.spd","keyfree/kfsprite/I/cath_main02sp2.spd",
                "keyfree/kfsprite/S/cath_main02sp2.spd",0,
                "keyfree/kfsprite/C/cath_main02sp2.spd","keyfree/kfsprite/K/cath_main02sp2.spd","keyfree/kfsprite/E/cath_main02sp2.spd"};
            if(i==1)name=(uint64_t)(uintptr_t)common[language];
            else {path.x[8]=path.sp;path.x[0]=i?4:1;f_7000299690(&path);name=LD64(path.sp);}
            if(!name)return original;
            Cpu load=*c;load.sp=path.sp;load.x[0]=name;f_700008e2b0(&load);handle=load.x[0];
            if(i!=1){Cpu release=*c;release.sp=path.sp;release.x[0]=name;f_700009ced0(&release);}
            catherine_field_language.variants[language][i]=handle;
        }
        if(handle){Cpu ready=*c;ready.x[0]=handle;f_700008e520(&ready);if(ready.x[0]&1)return handle;}
        return original;
    }
    return original;
}
