// Exercise native font variant ownership across live locale changes.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include "live_language_font_guest.h"
static unsigned selected,built,destroyed;
int catherine_text_language_index(void){return (int)selected;}
uint64_t catherine_language_raw_text(uint64_t raw){return raw;}
void f_700006b160(Cpu* c){assert(0);}
void f_700006b3b0(Cpu* c){assert(0);}
void f_70000686b0(Cpu* c){assert(0);}
void f_7000068870(Cpu* c){assert(0);}
void f_700006ca80(Cpu* c){assert(c->x[6]==0);c->x[0]=0x10000+16u*++built;}
void f_700006e190(Cpu* c){assert(c->x[0]==0x1234);const uint64_t value=LD64(c->x[1]);assert(value>0x10000 && value!=0x8888);++destroyed;}
int main(void){
    void* memory=VirtualAlloc((void*)(uintptr_t)0x7000cc0000ull,0x30000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);assert(memory==(void*)(uintptr_t)0x7000cc0000ull);
    ST64(0x7000cc9f98ull,0x7000cd0000ull);ST64(0x7000cd0000ull,0x7000cd1000ull);ST64(0x7000cd1040ull,0x1234);
    Cpu cpu={0};uint64_t args[8]={0x1234,0,0,0x4567,1,0,0x8888,0};
    catherine_live_font_register(0x8888,args,0,0,2);
    selected=1;uint64_t french=catherine_localized_font(&cpu,0x8888);assert(french!=0x8888 && built==1);
    assert(catherine_localized_font(&cpu,0x8888)==french && built==1);
    selected=2;assert(catherine_localized_font(&cpu,0x8888)!=french && built==2);
    selected=8;uint64_t inu=catherine_localized_font(&cpu,0x8888);assert(inu!=french && built==3);
    assert(catherine_localized_font(&cpu,0x8888)==inu && built==3);
    selected=0;assert(catherine_localized_font(&cpu,0x8888)==0x8888);
    catherine_live_font_release(&cpu,0x8888);assert(destroyed==3);
    selected=3;assert(catherine_localized_font(&cpu,0x8888)==0x8888 && built==3);
    assert(VirtualFree(memory,0,MEM_RELEASE));
    puts("PASS: raw font variants allocate independently, reuse cached locales, and release all owned variants");
}
