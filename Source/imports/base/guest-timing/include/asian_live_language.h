#pragma once
// Included after the common immutable-resource cache and regional indices.
namespace catherine::asian_language {
using namespace catherine::live_language;
inline unsigned selected(){return catherine_text_language_index()==7?1u:0u;}
inline Assets& texts(){static Assets cache(catherine_asian_assets,std::size(catherine_asian_assets));return cache;}
inline Assets& raw_texts(){static Assets cache(catherine_asian_raw_assets,std::size(catherine_asian_raw_assets));return cache;}
inline Assets& textures(){static Assets cache(catherine_asian_texture_assets,std::size(catherine_asian_texture_assets));return cache;}
inline Assets& pianos(){static Assets cache(catherine_asian_piano_assets,std::size(catherine_asian_piano_assets));return cache;}
inline const std::vector<uint8_t>& embedded(){
 static const auto bytes=[] {
  std::vector<uint8_t> result;void* data=nullptr;size_t size=0;
  if(asset_pak_read_alloc("regional/asian-text.bin",&data,&size)){
   if(size==catherine_asian_embedded_bytes)result.assign(static_cast<uint8_t*>(data),static_cast<uint8_t*>(data)+size);
   asset_pak_free(data);
  }
  return result;
 }();return bytes;
}
inline uint64_t embedded_message(uint64_t raw,uint64_t native_bank,const uint32_t* group){
 const auto& data=embedded();if(data.empty()||!group)return raw;
 const unsigned category=group[0]==0xad4744?0:1,offset=catherine_asian_embedded_offsets[category][selected()];
 if(offset>data.size()||data.size()-offset<16)return raw;
 const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(native_bank));const auto* output=data.data()+offset;
 const unsigned count=word32(source+4),size=word32(output+8);
 if(count!=word32(output+4)||count>8192||size>data.size()-offset)return raw;
 for(unsigned i=0;i<count;++i){
  const unsigned from=word32(source+16+4*i),to=word32(output+16+4*i);
  if(to>size||size-to<40||word32(source+from)||word32(output+to)||std::memcmp(source+from+4,output+to+4,32))continue;
  const unsigned pages=word16(source+from+36);if(pages!=word16(output+to+36))continue;
  for(unsigned page=0;page<pages;++page)if(native_bank+word32(source+from+40+4*page)==raw){const unsigned target=word32(output+to+40+4*page);return target<size?uint64_t(uintptr_t(output+target)):raw;}
 }
 return raw;
}
inline uint64_t bank(uint64_t address){
 if(catherine::live_language::embedded_banks(address))return address-24;
 if(!address)return 0;const auto* bytes=reinterpret_cast<const uint8_t*>(uintptr_t(address));
 const auto size=word32(bytes+8),table=word32(bytes),count=word32(bytes+4);
 if(table!=16||!count||count>8192||size>(64u<<20)||size<16+4*count)return 0;
 const auto h=hash(bytes,size);auto first=std::begin(catherine_asian_banks),last=std::end(catherine_asian_banks);
 const auto found=std::lower_bound(first,last,h,[](const auto& row,uint64_t value){return row.hash<value;});
 if(found==last||found->hash!=h)return 0;
 auto& cache=texts();std::lock_guard lock(cache.mutex);const auto* data=cache.read(found->asset);
 if(!data||uint64_t(found->offset)+24+size>data->size())return 0;
 return uint64_t(uintptr_t(data->data()+found->offset));
}
inline uint64_t message(uint64_t raw,uint64_t native_bank){
 if(const auto* group=catherine::live_language::embedded_banks(native_bank))return embedded_message(raw,native_bank,group);
 if(!raw||word16(reinterpret_cast<const void*>(uintptr_t(raw)))!=0xd841)return raw;
 const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(raw));unsigned words=0;bool complete=false;
 while(words<8192){const auto code=word16(source+2*words++);if(code==0xd821){complete=true;break;}if(code>=0xd800&&code<=0xdfff)words+=(code>>8)&7;}
 if(!complete||words>8192)return raw;
 const auto h=hash(source,size_t(words)*2);unsigned row=UINT32_MAX,language=0;
 auto first=std::begin(catherine_asian_keys),last=std::end(catherine_asian_keys);
 auto found=std::lower_bound(first,last,h,[](const auto& entry,uint64_t value){return entry.hash<value;});
 for(;found!=last&&found->hash==h;++found)if(found->words==words){row=found->row;language=found->language;break;}
 if(row==UINT32_MAX&&native_bank&&raw>=native_bank&&raw-native_bank<(64u<<20)){
  const auto* bytes=reinterpret_cast<const uint8_t*>(uintptr_t(native_bank));const auto size=word32(bytes+8),table=word32(bytes),count=word32(bytes+4);
  if(table==16&&count&&count<=8192&&size<=(64u<<20)&&size>=16+4*count&&raw-native_bank<size){
   const auto b=hash(bytes,size);auto begin=std::begin(catherine_asian_locations),end=std::end(catherine_asian_locations);
   auto loc=std::lower_bound(begin,end,b,[](const auto& entry,uint64_t value){return entry.bank<value;});
   for(;loc!=end&&loc->bank==b;++loc)if(loc->offset==raw-native_bank&&loc->hash==h&&loc->words==words){row=loc->row;language=loc->language;break;}
  }
 }
 const auto target=selected();if(row==UINT32_MAX||row>=std::size(catherine_asian_texts)||language==target)return raw;
 const auto& entry=catherine_asian_texts[row];auto& cache=texts();std::lock_guard lock(cache.mutex);const auto* data=cache.read(entry.asset[target]);
 if(!data||uint64_t(entry.offset[target])+2ull*entry.words[target]>data->size())return raw;
 return uint64_t(uintptr_t(data->data()+entry.offset[target]));
}
inline uint64_t raw_text(uint64_t raw){
 if(!raw)return 0;const auto* source=reinterpret_cast<const uint16_t*>(uintptr_t(raw));
 // Preserve native field meanings such as Close versus the PC Off caption.
 unsigned words=0;while(words<4096&&word16(source+words))++words;if(words==4096)return 0;++words;
 const auto h=hash(reinterpret_cast<const uint8_t*>(source),2u*words);auto first=std::begin(catherine_asian_raw_keys),last=std::end(catherine_asian_raw_keys);
 const auto key=std::lower_bound(first,last,h,[](const auto& row,uint64_t value){return row.hash<value;});
 if(key!=last&&key->hash==h&&key->words==words){
 const auto& row=catherine_asian_raw_texts[key->row];const unsigned language=selected();auto& cache=raw_texts();std::lock_guard lock(cache.mutex);const auto* data=cache.read(row.asset[language]);
 if(!data||uint64_t(row.offset[language])+2ull*row.words[language]>data->size())return 0;
 return uint64_t(uintptr_t(data->data()+row.offset[language]));
 }
 // Captions created by the PC menu can already be in either regional locale.
 static std::array<std::array<std::vector<uint16_t>,2>,std::size(catherine_pc_translations)> captions;
 for(const auto& row:catherine_pc_translations){
  for(unsigned language=0;language<3;++language){
   const char* text=language?row.translated[4+language]:row.english;uint16_t match[256];unsigned used=0;
   const auto* p=reinterpret_cast<const unsigned char*>(text);
   while(*p&&used+1<256){uint32_t code=*p++;if(code>=0xc0){unsigned n=code<0xe0?1:code<0xf0?2:3;code&=(1u<<(6-n))-1;for(unsigned i=0;i<n&&*p;++i)code=(code<<6)|(*p++&63);}match[used++]=uint16_t(code);}
   match[used]=0;unsigned i=0;while(i<used&&source[i]==match[i])++i;if(i!=used||source[i])continue;
   auto& translated=captions[&row-catherine_pc_translations][selected()];
   if(translated.empty()){translated.resize(256);const auto n=catherine_pc_text_utf16(translated.data(),256,row.english);translated.resize(n+1);}
   return uint64_t(uintptr_t(translated.data()));
  }
 }
 return 0;
}
inline unsigned texture_match(const uint8_t* pixels,unsigned size,unsigned width,unsigned height){
 if(width==1024&&height==4096&&size==1024*4096){const auto h=hash(pixels+756*1024,size-756*1024,hash(pixels,452*1024));if(std::find(std::begin(catherine_asian_piano_hashes),std::end(catherine_asian_piano_hashes),h)!=std::end(catherine_asian_piano_hashes))return 1;}
 bool dimensions=false;for(const auto& row:catherine_asian_textures)if((row.size==size||row.base_size==size)&&row.width==width&&row.height==height){dimensions=true;break;}if(!dimensions)return 0;
 const auto h=hash(pixels,size);auto first=std::begin(catherine_asian_texture_keys),last=std::end(catherine_asian_texture_keys);const auto found=std::lower_bound(first,last,h,[](const auto& row,uint64_t value){return row.hash<value;});
 return found==last||found->hash!=h?0:found->row+2;
}
inline const uint8_t* texture_data(unsigned identity,unsigned* size){
 if(!size)return nullptr;const auto language=selected();
 if(identity>=2){const unsigned row=identity-2;if(row>=std::size(catherine_asian_textures))return nullptr;const auto& entry=catherine_asian_textures[row];auto& cache=textures();std::lock_guard lock(cache.mutex);const auto* data=cache.read(entry.asset[language]);if(!data||uint64_t(entry.offset[language])+entry.size>data->size())return nullptr;*size=entry.size;return data->data()+entry.offset[language];}
 if(identity!=1)return nullptr;auto& cache=pianos();std::lock_guard lock(cache.mutex);auto& result=cache.piano[language];
 if(result.empty()){const auto* data=cache.read(language);const auto offset=catherine_asian_piano_offsets[language];if(!data||uint64_t(offset)+128+1024*4096>data->size())return nullptr;result.assign(data->begin()+offset+128,data->begin()+offset+128+1024*4096);std::memcpy(result.data()+452*1024,result.data()+604*1024,152*1024);catherine_paint_exit_game(result.data()+604*1024,language+6);}
 *size=unsigned(result.size());return result.data();
}
inline const uint8_t* pause_model(unsigned language,unsigned* size){
 if(language<6||language>7||!size)return nullptr;auto& cache=textures();std::lock_guard lock(cache.mutex);const auto* data=cache.read(language-6);if(!data||data->size()<16||std::memcmp(data->data(),"GFS0",4))return nullptr;*size=unsigned(data->size());return data->data();
}
}
