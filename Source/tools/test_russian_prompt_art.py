"""Check translated prompt atlases, all layouts, bindings and untouched art."""
from pathlib import Path
import json, shutil, subprocess

ROOT = Path(__file__).resolve().parents[2]


def main():
    out = ROOT/'Build/russian-prompts/check'
    out.mkdir(exist_ok=True)
    source = (ROOT/'Source/imports/graphics/src/nvn/nvn_controller_art.cpp').read_text().split('void controller_art_refresh(')[0]
    fixture = r'''
} // namespace nx::nvn
#include <cassert>
#include <iostream>
namespace {unsigned selected_layout=0;uint64_t selected_map=0xfedcba9876543210ull;}
namespace nx {void log(const char*,...) {}}
namespace nx::plat {
InputLayout active_input_layout() noexcept{return InputLayout(selected_layout);}
InputLayout prompt_input_layout() noexcept{return InputLayout(selected_layout);}
unsigned keyboard_binding(unsigned i) noexcept{return catherine::kDefaultKeyboard[i];}
uint64_t keyboard_binding_version() noexcept{return 1;}
uint64_t controller_binding_map(){return selected_map;}
}
namespace catherine::community {
uint64_t texture_identity(const uint8_t*,size_t,unsigned,unsigned){return 0;}
int selected(){return -1;}
bool live_sheets_available(){return false;}
bool read_sheet_asset(uint64_t,unsigned,unsigned,std::vector<uint8_t>&){return false;}
const void* find_texture(const uint8_t*,size_t,unsigned,unsigned){return nullptr;}
void apply_texture(const void*,uint8_t*,size_t,unsigned,unsigned){}
void arrange_labels(const void*,std::vector<LabelSlot>&,unsigned,unsigned&){}
void paint_labels(const std::vector<LabelSlot>&,uint8_t*,unsigned,unsigned){}
}
extern "C" {
int catherine_text_language_index(){return 8;}
int catherine_display_language_index(){return 8;}
unsigned catherine_language_texture_match(const uint8_t*,unsigned,unsigned,unsigned){return 0;}
const uint8_t* catherine_language_texture_data(unsigned,unsigned*){return nullptr;}
}
using namespace nx::nvn;
void intact(const std::vector<uint8_t>& before,const std::vector<uint8_t>& after,const Identity& id,bool keyboard){
 assert(before.size()==after.size());auto regions=patches(id.kind,keyboard);
 if(id.kind==5||id.kind==12)regions.push_back({0,360,604,40,40});
 // Config writes the PC Advanced heading into this spare cell and updates
 // the same cell in its mip chain. The Russian pack has its own Audio tab.
 if(id.kind==9)regions.push_back({0,740,944,284,80});
 size_t offset=0;
 for(unsigned level=0;offset<before.size();++level){
  assert(level<16);const unsigned w=std::max(1u,id.w>>level),h=std::max(1u,id.h>>level),bx=(w+3)/4,by=(h+3)/4;
  std::vector<bool> mask(size_t(bx)*by);
  for(const auto& p:regions){
   unsigned x0=unsigned(p.x)>>level,y0=unsigned(p.y)>>level;
   unsigned x1=std::min(w,(unsigned(p.x+p.w)+(1u<<level)-1)>>level),y1=std::min(h,(unsigned(p.y+p.h)+(1u<<level)-1)>>level);
   for(unsigned y=y0/4;y<(y1+3)/4;++y)for(unsigned x=x0/4;x<(x1+3)/4;++x)mask[size_t(y)*bx+x]=true;
  }
  for(size_t b=0;b<mask.size();++b)if(!mask[b])assert(!memcmp(before.data()+offset+b*16,after.data()+offset+b*16,16));
  offset+=size_t(bx)*by*16;
 }
}
int main(int argc,char** argv){
 assert(argc>2&&(argc-1)%2==0);unsigned cases=0;
 for(int arg=1;arg<argc;arg+=2){
  unsigned kind=unsigned(std::stoi(argv[arg]));std::ifstream input(argv[arg+1],std::ios::binary);
  std::vector<uint8_t> d((std::istreambuf_iterator<char>(input)),{});assert(d.size()>128);
  unsigned w,h,levels;memcpy(&h,d.data()+12,4);memcpy(&w,d.data()+16,4);memcpy(&levels,d.data()+28,4);levels=std::max(1u,levels);
  std::vector<uint8_t> original(d.begin()+128,d.end());
  for(unsigned family=0;family<5;++family){
   selected_layout=family;selected_map=0xfedcba9876543210ull;
   GpuImage image;image.width=w;image.height=h;image.levels=levels;image.format=VK_FORMAT_BC3_UNORM_BLOCK;
   auto changed=original;controller_art_identify(image,changed.data(),changed.size());assert(image.controller_art_id&&image.controller_art_id<0x10000);
   unsigned index=image.controller_art_id-1;assert(identities[index].kind==kind);assert(changed!=original);
   intact(original,changed,identities[index],family==0);
   const auto first=changed;selected_map^=0x1111ull;assert(controller_art_changed(image));
   changed=original;controller_art_identify(image,changed.data(),changed.size());
   const auto edits=patches(kind,family==0);
   if(family&&std::any_of(edits.begin(),edits.end(),[](const auto& p){return p.button<4;}))assert(changed!=first);
   intact(original,changed,identities[index],family==0);
   const auto& layout=hd_layout(index,family==0);auto hd=hd_canvas(index,configuration());assert(hd.h==layout.height);
   // Native DDS loading allocates several mips, then uploads level zero alone.
   // Its last upload must still be identified and retain live prompt updates.
   auto prefix=std::vector<uint8_t>(original.begin(),original.begin()+size_t(w)*h);
   GpuImage partial;partial.width=w;partial.height=h;partial.levels=std::max(2u,levels);partial.format=image.format;
   controller_art_identify(partial,prefix.data(),prefix.size());assert(partial.controller_art_id==image.controller_art_id);
   assert(prefix!=std::vector<uint8_t>(original.begin(),original.begin()+size_t(w)*h));
   std::cout<<"PASS kind "<<kind<<" layout "<<family<<" mips "<<levels<<std::endl; ++cases;
  }
 }
 std::cout<<"PASS "<<cases<<" Russian atlas/layout cases, live remaps and untouched artwork in every mip\n";
}
'''
    (out/'fixture.cpp').write_text(source+fixture, encoding='utf-8')
    for name in ['bc_fixture.cpp','sha_fixture.cpp']:
        shutil.copyfile(ROOT/'Build/issue25/renderer-check'/name, out/name)
    (out/'CathAssets').mkdir(exist_ok=True)
    shutil.copyfile(ROOT/'Build/CathAssets/prompts.rgba', out/'CathAssets/prompts.rgba')
    args = ['clang++','-std=c++20','-O2','-ffunction-sections','-fms-runtime-lib=static',
            '-DNX_SHADERS_STANDALONE','-DCATHERINE_HIGH_REFRESH_BUILD','-DNOMINMAX','-D_CRT_SECURE_NO_WARNINGS']
    for inc in ['Source/imports/base/guest-timing/include','Source/imports/base','Source/imports/graphics/include',
                'Source/imports/graphics/src','Source/imports/graphics/src/nvn','C:/recomp/wetrix_dc/VulkanSDK/Include']:
        args += ['-I', str(ROOT/inc) if ':' not in inc else inc]
    args += ['-I',str(ROOT/'Source/native-renderer'),'-ivfsoverlay',str(ROOT/'Source/native-renderer/selected-vfs.json')]
    args += [str(out/name) for name in ['fixture.cpp','bc_fixture.cpp','sha_fixture.cpp']]
    args += ['-Wl,/OPT:REF','-o',str(out/'check.exe')]
    subprocess.run(args,check=True)
    rows = json.loads((ROOT/'Build/russian-prompts/catalog.json').read_text())
    command = [str(out/'check.exe')]
    for row in rows:
        command += [str(row['kind']),str(ROOT/'Build/russian-prompts'/(row['tag']+'.dds'))]
    subprocess.run(command,cwd=out,check=True)


if __name__ == '__main__':
    main()
