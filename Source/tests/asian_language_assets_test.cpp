// Verify both regional text sets against the original packed resources.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "no_community_packs.h"
#include "pc_live_language_assets.h"
static int selected;
static std::string directory;
extern "C" int catherine_text_language_index(void){return selected;}
extern "C" int asset_pak_contains(const char*){return 0;}
extern "C" int asset_pak_read_romfs(void* output,uint64_t offset,size_t size){
 std::ifstream f(directory+"/"+std::to_string(offset)+".packed",std::ios::binary);return bool(f.read(static_cast<char*>(output),size));
}
extern "C" int asset_pak_read_alloc(const char* name,void** output,size_t* size){
 if(std::strcmp(name,"regional/asian-text.bin"))return 0;
 std::ifstream f(directory+"/asian-text.bin",std::ios::binary|std::ios::ate);if(!f)return 0;
 *size=size_t(f.tellg());*output=std::malloc(*size);f.seekg(0);return bool(f.read(static_cast<char*>(*output),*size));
}
extern "C" void asset_pak_free(void* p){std::free(p);}
extern "C" unsigned catherine_pc_text_utf16(uint16_t* out,unsigned capacity,const char* text){
 const char* translated=text;for(const auto& row:catherine_pc_translations)if(!std::strcmp(text,row.english)){translated=row.translated[selected-1];break;}
 auto* p=reinterpret_cast<const unsigned char*>(translated);unsigned count=0;
 while(*p&&count+1<capacity){uint32_t code=*p++;if(code>=0xc0){unsigned n=code<0xe0?1:code<0xf0?2:3;code&=(1u<<(6-n))-1;while(n--&&*p)code=(code<<6)|(*p++&63);}out[count++]=uint16_t(code);}if(capacity)out[count]=0;return count;
}
int main(int argc,char** argv){
 assert(argc==3);directory=argv[1];using namespace catherine::live_language;namespace asia=catherine::asian_language;
 unsigned messages=0,raws=0,pixels=0,embedded=0;
 auto& cache=asia::texts();
 for(unsigned row=0;row<std::size(catherine_asian_texts);++row){const auto& entry=catherine_asian_texts[row];
  for(unsigned from=0;from<2;++from){const auto* input=cache.read(entry.asset[from]);assert(input);const auto* raw=input->data()+entry.offset[from];uint64_t bank=0;
   for(const auto& location:catherine_asian_locations)if(location.row==row&&location.language==from){bank=uint64_t(uintptr_t(raw-location.offset));break;}
   for(selected=6;selected<8;++selected){const auto* target=cache.read(entry.asset[selected-6]);assert(target);const auto output=catherine_localized_message(uint64_t(uintptr_t(raw)),bank);
    if(std::memcmp(reinterpret_cast<const void*>(uintptr_t(output)),target->data()+entry.offset[selected-6],2*entry.words[selected-6])){std::fprintf(stderr,"Message mismatch row %u from %u to %d\n",row,from,selected);return 1;}++messages;
   }
  }
 }
 selected=6;
 for(const auto& spec:catherine_asian_banks){const auto* data=cache.read(spec.asset);assert(data);const auto* source=data->data()+spec.offset+24;const auto result=catherine_language_bank(uint64_t(uintptr_t(source)));assert(result);assert(!std::memcmp(reinterpret_cast<const void*>(uintptr_t(result+24)),source,word32(source+8)));}
 auto& raw_cache=asia::raw_texts();
 for(const auto& row:catherine_asian_raw_texts)for(unsigned from=0;from<2;++from){const auto* source=raw_cache.read(from);assert(source);const auto address=uint64_t(uintptr_t(source->data()+row.offset[from]));
  for(selected=6;selected<8;++selected){const auto* target=raw_cache.read(selected-6);assert(target);const auto result=catherine_language_raw_text(address);if(!result){const auto h=hash(source->data()+row.offset[from],2*row.words[from]);bool indexed=false;for(const auto& key:catherine_asian_raw_keys)if(key.hash==h&&key.words==row.words[from])indexed=true;assert(!indexed);continue;}if(std::memcmp(reinterpret_cast<const void*>(uintptr_t(result)),target->data()+row.offset[selected-6],2*row.words[selected-6])){std::fprintf(stderr,"Raw mismatch row=%u from=%u selected=%d key=%llx words=%u\n",unsigned(&row-catherine_asian_raw_texts),from,selected,hash(source->data()+row.offset[from],2*row.words[from]),row.words[from]);return 1;}++raws;}
 }
 for(selected=6;selected<8;++selected){unsigned size=0;const auto* piano=catherine_language_texture_data(1,&size);assert(piano&&size==1024*4096&&catherine_language_texture_match(piano,size,1024,4096)==1);const auto* pause=catherine_pause_model_data(selected,&size);assert(pause&&size>16&&!std::memcmp(pause,"GFS0",4));}
 auto& textures=asia::textures();
 for(unsigned row=0;row<std::size(catherine_asian_textures);++row){const auto& entry=catherine_asian_textures[row];
  for(unsigned from=0;from<2;++from){const auto* source=textures.read(from);assert(source);const auto id=catherine_language_texture_match(source->data()+entry.offset[from],entry.size,entry.width,entry.height);assert(id==row+2);
   for(selected=6;selected<8;++selected){unsigned size=0;const auto* output=catherine_language_texture_data(id,&size);const auto* target=textures.read(selected-6);assert(output&&target&&size==entry.size&&!std::memcmp(output,target->data()+entry.offset[selected-6],size));++pixels;}
  }
 }
 void* memory=VirtualAlloc(reinterpret_cast<void*>(0x7000ad0000ull),0x30000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);assert(memory==reinterpret_cast<void*>(0x7000ad0000ull));
 std::ifstream main(argv[2],std::ios::binary);main.seekg(0xad0000);assert(main.read(static_cast<char*>(memory),0x30000));
 const uint32_t groups[2][6]={{0xad4744,0xad47e4,0xad4954,0xad48a4,0xad4a08,0xad46b8},{0xae8b1c,0xaea804,0xaee4d8,0xaec700,0xaf02ac,0xae7848}};
 const auto& regional=asia::embedded();assert(regional.size()==9320);
 for(unsigned category=0;category<2;++category)for(unsigned from=0;from<6;++from){const uint64_t bank=0x7000000000ull+groups[category][from];const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
  for(unsigned row=0;row<word32(source+4);++row){const auto at=word32(source+16+4*row);const auto pages=word16(source+at+36);
   for(selected=6;selected<8;++selected){const auto* target=regional.data()+catherine_asian_embedded_offsets[category][selected-6];const unsigned to=word32(target+16+4*row);assert(!std::memcmp(source+at+4,target+to+4,32)&&pages==word16(target+to+36));
    for(unsigned page=0;page<pages;++page){const auto output=catherine_localized_message(bank+word32(source+at+40+4*page),bank);assert(output==uint64_t(uintptr_t(target+word32(target+to+40+4*page))));++embedded;}
   }
  }
 }
 assert(VirtualFree(memory,0,MEM_RELEASE));std::printf("PASS: %u text translations, %u field tables, %u pause textures, %u embedded captions; both piano atlases, pause models and regional message banks\n",messages,raws,pixels,embedded);
}
