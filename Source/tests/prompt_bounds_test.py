"""Check full button replacement in the cutscene and puzzle sprite sheets."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile

from renderer_sources import root, unit, part

source = unit(255)
code = r"""
#include <cassert>
#include "controller_asset_images.h"
using namespace nx::nvn;
""" + part(source, 'struct Patch {', '// Native artwork retains') + r"""
void check(const Patch& p, int left, int top, int right, int bottom, bool keyboard) {
    // Nontransparent bounds measured on the unmodified localized DDS sheets.
    assert(p.x <= left && p.y <= top && p.x+p.w >= right && p.y+p.h >= bottom);
    const auto* image = supplied_art::find(keyboard ? supplied_art::keyboard('A')
                                                  : supplied_art::gamepad(1, p.button));
    assert(image);
    controller_art::Canvas sheet(2048,1024);
    sheet.rect(left,top,right-left,bottom-top,{255,255,255,255});
    assert(supplied_art::draw(sheet,image,p.x,p.y,p.w,p.h));
    controller_art::Canvas clean(p.w,p.h);
    assert(supplied_art::draw(clean,image,0,0,p.w,p.h));
    for(int y=0;y<p.h;++y)
        assert(!std::memcmp(&sheet.pixels[((p.y+y)*sheet.w+p.x)*4],
                            &clean.pixels[y*p.w*4],p.w*4));
}
int main() {
    for(bool keyboard:{false,true}) {
        const auto rows=patches(10,keyboard);
        assert(rows.size()==8);
        for(int i=0;i<8;++i) {
            int x=552+40*(i%4);
            check(rows[i],x+(i<4?2:0),i<4?99:140,x+37,i<4?136:177,keyboard);
        }
        for(int kind:{5,12}) {
            int count=0;
            for(auto p:patches(kind,keyboard)) if(p.x<=380 && p.x+p.w>380 && p.y<=624 && p.y+p.h>624) {
                assert(p.button==(keyboard?20u:0u));
                check(p,352,598,408,654,keyboard);
                ++count;
            }
            assert(count==1);
        }
    }
}
"""

with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    (folder/'CathAssets').mkdir()
    shutil.copyfile(root/'Build/CathAssets/prompts.rgba', folder/'CathAssets/prompts.rgba')
    src = folder/'check.cpp'
    src.write_text(code)
    exe = folder/('check.exe' if os.name == 'nt' else 'check')
    subprocess.run([os.environ.get('CXX','clang++'),'-std=c++20',
                    '-I'+str(root/'Source/imports/graphics/src/nvn'),str(src),'-o',str(exe)],
                   cwd=folder,check=True)
    subprocess.run([str(exe)],cwd=folder,check=True)
    print('PASS cutscene and Grab button coverage for keyboard and Xbox prompts')
