"""Generate offset/hash metadata for the five verified game text sets; no game text is emitted."""
from pathlib import Path
import argparse,collections,hashlib,json,re,struct
import game_assets as game

R=Path(__file__).resolve().parents[2]
LANGUAGES='EFGIS'
COLUMNS=6
FNV=14695981039346656037
def digest(data):
 h=FNV
 for value in data:h=((h^value)*1099511628211)&0xffffffffffffffff
 return h

def messages(data):
 start=0;ordinal=0
 while True:
  start=data.find(b'\x78\x56\x34\x12',start)
  if start<0:return
  at=start;start+=4
  if at+40>len(data):continue
  size=struct.unpack_from('<I',data,at+12)[0];base=at+24
  table,count=struct.unpack_from('<II',data,base)
  if not 40<=size<=len(data)-at or not 0<count<=8192 or table<16 or base+table+4*count>at+size:continue
  for i in range(count):
   entry=base+struct.unpack_from('<I',data,base+table+4*i)[0]
   if entry<base or entry+40>at+size or struct.unpack_from('<I',data,entry)[0]!=0:continue
   name=data[entry+4:entry+36].split(b'\0')[0]
   pages=struct.unpack_from('<H',data,entry+36)[0]
   if not name or not 0<pages<=512 or entry+40+4*pages>at+size:continue
   for page in range(pages):
    offset=base+struct.unpack_from('<I',data,entry+40+4*page)[0]
    if offset<base or offset+2>at+size or data[offset:offset+2]!=b'\x41\xd8':continue
    end=offset;words=0
    while end+2<=at+size and words<8192:
     code=struct.unpack_from('<H',data,end)[0];end+=2;words+=1
     if code==0xd821:
      yield (ordinal,name,page),offset,data[offset:end],base,struct.unpack_from('<I',data,base+8)[0]
      break
     if 0xd800<=code<=0xdfff:
      extra=(code>>8)&7;end+=extra*2;words+=extra
  ordinal+=1

def canonical(path):
 matches=list(re.finditer(r'(?:^|/)([EFGIS])_|_([EFGIS])(?=/)',path))
 if len(matches)!=1:return None
 m=matches[0];a,b=m.span(1 if m.group(1)else 2)
 return path[:a]+'?'+path[b:],LANGUAGES.index(path[a])

def main():
 p=argparse.ArgumentParser();p.add_argument('--out',type=Path,default=R/'Source/imports/base/guest-timing/include/pc_language_index.h');a=p.parse_args()
 assets=[];groups={};streams={};contexts={};bank_hashes={};stats=collections.Counter()
 from russian_language_sources import readers
 sources=readers()
 for layer in range(2):
  game.f=sources[layer]
  for archive in ['data/Base.cpk','data/Puzzle.cpk','data/Keyfree.cpk']:
   for row in game.cpk_entries(archive):
    path=row['path']
    if layer and not path.startswith('russian/'):continue
    key=canonical(path[8:] if layer else path)
    if layer and (key is None or key[1]!=0):continue
    if key is None or Path(path).suffix.lower()not in ['.bmd','.bf','.pac']:continue
    data=game.read_entry(row);found=list(messages(data))
    if not found:continue
    asset=len(assets);assets.append((row['offset'],row['size'],row['unpacked'],layer))
    for name,offset,text,base,bank_size in found:
     group=groups.setdefault((archive,key[0],name),[None]*COLUMNS)
     group[5 if layer else key[1]]=(asset,offset,len(text)//2)
     streams[(asset,offset)]=text
     bank_key=(asset,base,bank_size)
     if bank_key not in bank_hashes:bank_hashes[bank_key]=digest(data[base:base+bank_size])
     contexts[(asset,offset)]=(bank_hashes[bank_key],offset-base)
    stats[archive]+=len(found)
 rows=[];keys={};ambiguous=set()
 for key,group in groups.items():
  if not all(group[:5]):continue
  if group[5] is None:group[5]=group[0]
  row=len(rows);rows.append(group)
  targets=tuple(streams[(r[0],r[1])]for r in group)
  for language,source in enumerate(group):
   raw=targets[language];k=(digest(raw),len(raw)//2)
   previous=keys.get(k)
   if previous is not None:
    old=rows[previous[0]]
    if tuple(streams[(r[0],r[1])]for r in old)!=targets:ambiguous.add(k)
   else:keys[k]=(row,language)
 locations=[]
 for row,group in enumerate(rows):
  for language,source in enumerate(group):
   raw=streams[(source[0],source[1])];k=(digest(raw),len(raw)//2)
   if k in ambiguous:
    bank,offset=contexts[(source[0],source[1])];locations.append((bank,offset,digest(raw),row,len(raw)//2,language))
 keys={k:v for k,v in keys.items()if k not in ambiguous}
 # The piano model has one identically sized localized BC3 menu atlas.
 textures=[]
 for slot,language in enumerate(LANGUAGES+'E'):
  layer=int(slot==5);game.f=sources[layer];models=game.cpk_entries('data/Model.cpk')
  r=next(r for r in models if r['path']==('russian/' if layer else '')+'field/bg/'+language+'_f091_001.GMD')
  data=game.read_entry(r);start=0;found=[]
  while True:
   at=data.find(b'DDS ',start)
   if at<0:break
   start=at+4
   if at+128<=len(data)and struct.unpack_from('<II',data,at+12)==(4096,1024)and data[at+84:at+88]==b'DXT5':found.append(at)
  assert len(found)==1,found
  at=found[0];pixels=data[at+128:at+128+1024*4096]
  key=digest(pixels[:452*1024]+pixels[756*1024:])
  textures.append((len(assets),at,key));assets.append((r['offset'],r['size'],r['unpacked'],layer))
 out=['// Generated offset/hash metadata only; original text stays in assets.pak.','#pragma once','#include <stdint.h>',
      'struct CatherineLanguageAsset { uint64_t offset; uint32_t stored, unpacked; uint8_t layer; };',
      'struct CatherineLanguageText { uint32_t asset[6], offset[6]; uint16_t words[6]; };',
      'struct CatherineLanguageKey { uint64_t hash; uint32_t row; uint16_t words; uint8_t language; };',
      'struct CatherineLanguageBank { uint64_t hash; uint32_t asset, offset; };',
      'struct CatherineLanguageLocation { uint64_t bank; uint32_t offset; uint64_t hash; uint32_t row; uint16_t words; uint8_t language; };',
      'static const CatherineLanguageAsset catherine_language_assets[] = {']
 out += ['{%dull,%du,%du,%du},'%r for r in assets];out += ['};','static const CatherineLanguageText catherine_language_texts[] = {']
 for group in rows:
  out.append('{'+','.join('{'+','.join(str(r[i])for r in group)+'}'for i in range(3))+'},')
 out+=['};','static const CatherineLanguageKey catherine_language_keys[] = {']
 out += ['{0x%016xull,%du,%du,%du},'%(h,row,n,language)for (h,n),(row,language)in sorted(keys.items())]
 out+=['};','static const CatherineLanguageBank catherine_language_banks[] = {']
 out += ['{0x%016xull,%du,%du},'%(h,asset,base-24)for (asset,base,size),h in sorted(bank_hashes.items(),key=lambda r:r[1])]
 out+=['};','static const CatherineLanguageLocation catherine_language_locations[] = {']
 out += ['{0x%016xull,%du,0x%016xull,%du,%du,%du},'%r for r in sorted(set(locations))]
 out += ['};','static const uint32_t catherine_piano_assets[6] = {'+','.join(str(t[0])for t in textures)+'};',
         'static const uint32_t catherine_piano_offsets[6] = {'+','.join(str(t[1])for t in textures)+'};',
         'static const uint64_t catherine_piano_hashes[6] = {'+','.join('0x%016xull'%t[2]for t in textures)+'};','']
 a.out.write_text('\n'.join(out),encoding='utf-8',newline='\n')
 report=dict(assets=len(assets),messages=len(rows),source_keys=len(keys),ambiguous=len(ambiguous),context_locations=len(set(locations)),banks=dict(stats),header_sha256=hashlib.sha256(a.out.read_bytes()).hexdigest())
 (R/'Build/live-language/index.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)

if __name__=='__main__':main()
