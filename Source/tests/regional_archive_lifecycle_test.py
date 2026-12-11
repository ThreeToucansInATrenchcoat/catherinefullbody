"""Exercise the actual archive request/readiness/release routines with regional names."""
from pathlib import Path
import json
import subprocess

ROOT = Path(__file__).resolve().parents[2]
manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text())
source = next(Path(row['source']).read_text() for row in manifest['units']
              if 'void f_70000412a0(Cpu *c) {' in Path(row['source']).read_text())
functions = []
for name in ('700003fe50', '7000040120', '7000040240', '7000040950', '70000412a0', '7000041350', '70000413d0'):
    start = source.index('void f_' + name + '(Cpu *c) {')
    end = source.index('\nvoid f_', start + 1)
    functions.append(source[start:end])

code = r'''
#include "cpu.h"
#include "simd.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static int language, opens, releases, file_checks;
static const char* expected_file;
int catherine_text_language_index(void){return language;}
int catherine_russian_assets(void){return 0;}
int asset_pak_russian_available(void){return 0;}
int asset_pak_russian_inner_path(const char*){return 0;}
int asset_pak_peek_profile(void){return 0;}
#include "regional_asset_paths.h"
static unsigned char manager[0x2000], globals[0x1000], cache[0xa0*1024], objects[8][0x200], stack[4096];
static uintptr_t translate(uint64_t a){
    if(a>=0x7000cc9000ull && a<0x7000cca000ull)return (uintptr_t)(globals+a-0x7000cc9000ull);
    return a>=0x7000cfe000ull && a<0x7000d00000ull
        ? (uintptr_t)(manager+a-0x7000cfe000ull) : (uintptr_t)a;
}
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
#undef LD32
#undef LD64
#undef ST64
#define LD32(a) (*(const u32u*)translate(a))
#define LD64(a) (*(const u64u*)translate(a))
#define ST64(a,v) (*(u64u*)translate(a)=(uint64_t)(v))
static const char* canonical(const char* path){
    return language==5?catherine_japanese_asset_path(path)
        :language>=6?catherine_asian_asset_path(path):path;
}
void f_7000041f10(Cpu*c){c->x[0]=0;}
void f_70005c8000(Cpu*c){strcpy((char*)(uintptr_t)c->x[0],(const char*)(uintptr_t)c->x[1]);}
void f_70003cbff0(Cpu*c){
    assert(!strcmp((const char*)(uintptr_t)c->x[1],expected_file));
    ST32(c->x[3],1);++file_checks;
}
void f_7000040120(Cpu*c);
void f_70005c80f0(Cpu*c){c->x[0]=strcmp((const char*)(uintptr_t)c->x[0],(const char*)(uintptr_t)c->x[1]);}
void f_700003fc30(Cpu*c){
    assert(opens<8);unsigned char* obj=objects[opens++];
    strcpy((char*)obj+8,canonical((const char*)(uintptr_t)c->x[0]));
    ST32((uintptr_t)obj+4,12);c->x[0]=(uintptr_t)obj;
}
void f_7000041120(Cpu*c){ST64(c->x[0],1);}
void f_7000115f90(Cpu*c){assert(0 && "test mutex should be null");}
void f_7000040de0(Cpu*c){
    assert(c->x[0]==0x7000cfeed0ull || c->x[0]==0x7000cfef48ull);
    ST64(c->x[0],0);ST64(c->x[0]+0x70,0);++releases;
}
void rt_udf(Cpu*c,uint64_t pc){abort();}
''' + '\n'.join(functions) + r'''
static Cpu context(const char* path){
    Cpu c={0};c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=(uintptr_t)path;return c;
}
static unsigned request(const char* path){Cpu c=context(path);f_70000412a0(&c);assert(c.sp==(uintptr_t)(stack+sizeof stack));return (unsigned)c.x[0];}
static void ready(const char* path){Cpu c=context(path);f_70000413d0(&c);assert(c.x[0]==1);}
static void release(const char* path){Cpu c=context(path);f_7000041350(&c);}
static void reset(void){memset(manager,0,sizeof manager);memset(objects,0,sizeof objects);opens=releases=0;}
static unsigned alias_cases;
static void check_file(const char* source,const char* target){
    // This loader deliberately retains the other regional face as its fallback.
    if(language>=6 && (!strcmp(source,"font/catherine.ttf") || !strcmp(source,"font/Catherine.ttf")))
        target=language==7?"font/C_Catherine.ttf":"font/K_Catherine.ttf";
    if(language>=6 && !strcmp(source,"font/c_catherine.ttf"))target="font/C_Catherine.ttf";
    if(language>=6 && !strcmp(source,"font/k_catherine.ttf"))target="font/K_Catherine.ttf";
    unsigned size=0;Cpu c=context(source);expected_file=target;file_checks=0;
    memset(cache,0,0xa0);cache[0]=1;strcpy((char*)cache+0x10,target);
    ST64(0x7000cc95f8ull,(uintptr_t)cache);ST64((uintptr_t)cache+0x90,0x12345678);ST32((uintptr_t)cache+0x98,17);
    c.x[1]=(uintptr_t)&size;f_7000040120(&c);assert(c.x[0]==0x12345678 && size==17);
    c=context(source);c.x[1]=1;f_7000040240(&c);assert(c.x[0]==1 && !file_checks);
    c=context(source);f_7000040240(&c);assert(c.x[0]==1 && file_checks==1);
    c=context(source);f_7000040950(&c);assert(c.x[0]==1 && file_checks==2);
    assert(!strcmp(canonical(target),target));
    const size_t length=strlen(source);
    if(length>=4 && !strcmp(source+length-4,".apk")){
        reset();assert(request(source)==0);ready(source);
        assert(request(target)==0 && opens==1);
        release(target);assert(releases==1 && !LD64(0x7000cfef40ull));
        assert(request(source)==0);ready(target);release(source);
        assert(releases==2 && !LD64(0x7000cfef40ull));
    }
    ++alias_cases;
}
int main(void){
    for(language=0;language<8;++language){
        reset();
        if(language<5){check_file("cellphone/E_cellphone.APK","cellphone/E_cellphone.APK");check_file("unknown/resource.bin","unknown/resource.bin");reset();}
        assert(request("cellphone/E_cellphone.APK")==0);ready("cellphone/E_cellphone.APK");
        assert(request("cellphone/E_cellphone.APK")==0 && opens==1);
        release("cellphone/E_cellphone.APK");assert(releases==1 && !LD64(0x7000cfef40ull));
        // The phone must leave both slots available for the normal puzzle transition.
        assert(request("puzzle/puzzle.APK")==0);ready("puzzle/puzzle.APK");
        assert(request("makaimura/E_makaimura.APK")==1);ready("makaimura/E_makaimura.APK");
        assert(request("third/archive.APK")==UINT32_MAX && opens==3);
        release("unknown/archive.APK");assert(releases==1);
        release("makaimura/E_makaimura.APK");assert(releases==2 && !LD64(0x7000cfefb8ull));
        assert(request("cellphone/E_cellphone.APK")==1);ready("cellphone/E_cellphone.APK");
        release("cellphone/E_cellphone.APK");assert(releases==3 && LD64(0x7000cfef40ull) && !LD64(0x7000cfefb8ull));
        release("puzzle/puzzle.APK");assert(releases==4);
    }
    for(language=5;language<8;++language){
        if(language==5){
            for(size_t i=0;i<sizeof catherine_japanese_paths/sizeof *catherine_japanese_paths;++i)
                check_file(catherine_japanese_paths[i].source,catherine_japanese_paths[i].target);
        }else{
            for(size_t i=0;i<sizeof catherine_asian_paths/sizeof *catherine_asian_paths;++i)
                check_file(catherine_asian_paths[i].source,catherine_asian_paths[i].target[language-6]);
            check_file("font/Catherine.ttf",language==7?"font/C_Catherine.ttf":"font/K_Catherine.ttf");
        }
    }
    printf("%u regional name cases passed through the real cache, existence and metadata-query routines.\n",alias_cases);
    puts("Regional archive lifecycle: all 8 languages, both slots, deduplication and puzzle transition passed.");
}
'''
out = ROOT / 'Build/regional-archive-test'
out.mkdir(exist_ok=True)
fixture = out / 'lifecycle.c'
fixture.write_text(code)
exe = out / 'lifecycle.exe'
subprocess.run([manifest['compiler'], '-O2', '-D_CRT_SECURE_NO_WARNINGS', '-I'+str(ROOT/'Source/imports/reference/runtime'),
                '-I'+str(ROOT/'Source/imports/base/guest-timing/include'), str(fixture), '-o', str(exe)], check=True)
subprocess.run([str(exe)], check=True)
