"""Index localized pause/title models and complete DDS mip chains; emit metadata only."""
from pathlib import Path
import hashlib,json,struct,zlib
import game_assets as g
from generate_live_language_index import digest
R=Path(__file__).resolve().parents[2]
def expanded(d):
 if not d.startswith(b'ZZZ1'):return d
 size,count=struct.unpack_from('<II',d,12);base=32+16*count
 out=b''.join(zlib.decompress(d[base+off:base+off+n])for n,off in [struct.unpack_from('<II',d,32+16*i)for i in range(count)])
 assert len(out)==size;return out
def dds(d):
 start=0;out=[]
 while True:
  at=d.find(b'DDS ',start)
  if at<0:return out
  start=at+4
  if at+128>len(d)or struct.unpack_from('<I',d,at+4)[0]!=124:continue
  h,w=struct.unpack_from('<II',d,at+12);kind=d[at+84:at+88];levels=max(1,struct.unpack_from('<I',d,at+28)[0])
  assert kind in [b'DXT1',b'DXT3',b'DXT5'] and 0<w<=8192 and 0<h<=8192 and levels<=16
  block=8 if kind==b'DXT1'else 16;base=((w+3)//4)*((h+3)//4)*block
  size=sum(((max(1,w>>i)+3)//4)*((max(1,h>>i)+3)//4)*block for i in range(levels))
  assert at+128+size<=len(d)
  out.append((at+128,size,w,h,levels,base,digest(d[at+128:at+128+size]),digest(d[at+128:at+128+base])))
def main():
 from russian_language_sources import readers
 readers_=readers()
 assets=[];textures=[]
 for slot,language in enumerate('EFGISE'):
  layer=int(slot==5);g.f=readers_[layer]
  r=next(r for r in g.cpk_entries('data/Puzzle.cpk')if r['path']==('russian/' if layer else '')+'puzzle/'+language+'_puzzle.APK');assert r['size']==r['unpacked']
  g.f.seek(r['offset']);header=g.f.read(16);count=struct.unpack_from('<I',header,4)[0];table=g.f.read(count*176)
  for i in range(count):
   row=table[i*176:(i+1)*176]
   if row[:128].split(b'\0')[0].decode()!='puzzle/pausemenu/'+language+'_pause.GMD':continue
   stored=struct.unpack_from('<I',row,128)[0];offset=r['offset']+struct.unpack_from('<I',row,152)[0]
   g.f.seek(offset);raw=g.f.read(stored)
   if layer and raw.startswith(b'ZZZ1'):
    count_=struct.unpack_from('<I',raw,16)[0];base_=32+16*count_;stored=max(base_+off_+n_ for n_,off_ in (struct.unpack_from('<II',raw,32+16*j)for j in range(count_)));g.f.seek(offset);raw=g.f.read(stored)
   data=expanded(raw);assets.append((offset,stored,len(data),layer));textures.append(dds(data));break
 assert len(assets)==6 and len({len(x)for x in textures})==1
 rows=[];keys={};ambiguous=set()
 for i in range(len(textures[0])):
  sources=[t[i]for t in textures]
  if len({x[1:6]for x in sources[:5]})!=1 or len({x[6]for x in sources})==1:continue
  assert sources[5][2:4]==sources[0][2:4] and sources[5][5]==sources[0][5]
  row=len(rows);rows.append(sources)
  for source in sources:
   for h in source[6:8]:
    if h in keys and tuple(x[6]for x in rows[keys[h]])!=tuple(x[6]for x in sources):ambiguous.add(h)
    else:keys[h]=row
 keys={h:r for h,r in keys.items()if h not in ambiguous}
 # The title prompt lives in a separate scene object, not the piano atlas.
 # F/G/I can boot through a one-level standalone override. Recognize those
 # pixels too; use the complete native model mip chain for live replacements.
 prompt=[]
 for slot,language in enumerate('EFGISE'):
  layer=int(slot==5);g.f=readers_[layer];models=g.cpk_entries('data/Model.cpk')
  r=next(r for r in models if r['path']==('russian/' if layer else '')+'field/obj/'+language+'_m091_008.GMD')
  data=g.read_entry(r);source=dds(data)[0]
  assert source[2:4]==(1024,128) and source[5]==131072
  prompt.append(source);assets.append((r['offset'],r['size'],r['unpacked'],layer))
 prompt_row=len(rows);rows.append(prompt)
 for source in prompt:
  for h in source[6:8]:
   assert h not in keys;keys[h]=prompt_row
 aliases=[];g.f=readers_[0]
 for r in g.cpk_entries('data/Base.cpk'):
  if r['path'] not in ['title/'+l+'_pressanybutton.dds'for l in 'FGI']:continue
  source=dds(g.read_entry(r))[0];assert source[1:6]==(131072,1024,128,1,131072)
  assert source[6] not in keys and g.read_entry(r)[84:88]==b'DXT3'
  aliases.append((r,source))
 assert len(aliases)==3
 out=['// Original game data stays in assets.pak. Generated identities and offsets.','#pragma once','struct CatherineLanguageTexture { unsigned asset[6], offset[6], size, width, height, levels, base_size, russian_size, russian_levels; };','struct CatherineLanguageTextureKey { uint64_t hash; unsigned row; };','static const CatherineLanguageAsset catherine_language_texture_assets[] = {']
 out+=['{%dull,%du,%du,%du},'%x for x in assets];out+=['};','static const CatherineLanguageTexture catherine_language_textures[] = {']
 for i,row in enumerate(rows):
  sources='0,1,2,3,4,5' if i<prompt_row else '6,7,8,9,10,11'
  out.append('{{'+sources+'},{'+','.join(str(x[0])for x in row)+'},'+','.join(str(x)for x in row[0][1:6])+','+str(row[5][1])+','+str(row[5][4])+'},')
 out+=['};','static const CatherineLanguageTextureKey catherine_language_texture_keys[] = {'];out+=['{0x%016xull,%du},'%(h,r)for h,r in sorted(keys.items())];out+=['};','static const unsigned catherine_pause_model_assets[6]={0,1,2,3,4,5};','static const unsigned catherine_title_prompt_row=%du;'%prompt_row,'static const CatherineLanguageAsset catherine_title_prompt_overrides[] = {']
 out+=['{%dull,%du,%du},'%(r['offset'],r['size'],r['unpacked'])for r,source in aliases]
 out+=['};','static const unsigned catherine_title_prompt_bc2_identity=0x8000u;','static const uint64_t catherine_title_prompt_bc2_hashes[] = {']
 out+=['0x%016xull,'%source[6]for r,source in aliases]
 out+=['};','']
 p=R/'Source/imports/base/guest-timing/include/pc_language_texture_index.h';p.write_text('\n'.join(out),encoding='utf-8',newline='\n')
 report=dict(assets=len(assets),textures=len(rows),keys=len(keys),ambiguous=len(ambiguous),sha256=hashlib.sha256(p.read_bytes()).hexdigest())
 (R/'Build/live-language/texture-index.json').write_text(json.dumps(report,indent=2));print(json.dumps(report))
if __name__=='__main__':main()
