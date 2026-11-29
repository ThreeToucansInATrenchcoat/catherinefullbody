"""Index the supplied Chinese/Korean resources; emit hashes and offsets only."""
from pathlib import Path
import argparse,collections,hashlib,json,re,struct
import game_assets as game
from generate_live_language_index import messages,digest
from generate_live_language_textures import expanded,dds

R=Path(__file__).resolve().parents[2]
INCLUDE=R/'Source/imports/base/guest-timing/include'
LANGUAGES='CK'

def canonical(path):
 matches=list(re.finditer(r'(?:^|/)([CK])_|_([CK])(?=/)|/([CK])/',path))
 if len(matches)!=1:return None
 m=matches[0];group=next(i for i in [1,2,3]if m.group(i));a,b=m.span(group)
 return path[:a]+'?'+path[b:],LANGUAGES.index(path[a])

def main():
 p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--work',type=Path,required=True);args=p.parse_args()
 manifest=json.loads((R/'Source/resources/assets-required-asian.json').read_text())
 file_offsets={f['path'][6:]:f['romfsOffset']for f in manifest['files']if f['romfsOffset']>=0}
 archives={};payloads={}
 for archive in ['Base','Keyfree','Puzzle','Model']:
  path=args.source/'romfs/data'/(archive+'.cpk')
  with path.open('rb')as stream:
   game.f=stream;header=game.table(0)[0];base=min(header['TocOffset'],header['ContentOffset'])
   rows=game.table(header['TocOffset']);entries=[]
   for row in rows:
    name='/'.join(s for s in [row.get('DirName'),row.get('FileName')]if s)
    at=base+row['FileOffset'];entries.append(dict(path=name,offset=file_offsets['data/'+archive+'.cpk']+at,size=row['FileSize'],unpacked=row['ExtractSize']))
    key=canonical(name)
    if key or 'puzzle/puzzle.APK'==name:
     cached=args.work/'decoded'/archive/name
     if cached.is_file():data=cached.read_bytes()
     else:
      stream.seek(at);data=bytes(game.decompress(stream.read(row['FileSize'])));assert len(data)==row['ExtractSize']
      cached.parent.mkdir(parents=True,exist_ok=True);cached.write_bytes(data)
     assert len(data)==row['ExtractSize'];payloads[(archive,name)]=data
   archives[archive]=entries
 assets=[];groups={};streams={};contexts={};bank_hashes={}
 for archive in ['Base','Puzzle','Keyfree']:
  for row in archives[archive]:
   key=canonical(row['path'])
   if key is None or Path(row['path']).suffix.lower()not in ['.bmd','.bf','.pac']:continue
   data=payloads[(archive,row['path'])];found=list(messages(data))
   if not found:continue
   asset=len(assets);assets.append((row['offset'],row['size'],row['unpacked']))
   for name,offset,text,base,bank_size in found:
    group=groups.setdefault((archive,key[0],name),[None]*2);group[key[1]]=(asset,offset,len(text)//2)
    streams[(asset,offset)]=text;bank_key=(asset,base,bank_size)
    if bank_key not in bank_hashes:bank_hashes[bank_key]=digest(data[base:base+bank_size])
    contexts[(asset,offset)]=(bank_hashes[bank_key],offset-base)
 rows=[];keys={};ambiguous=set()
 for key,group in groups.items():
  if not all(group):continue
  row=len(rows);rows.append(group);targets=tuple(streams[(v[0],v[1])]for v in group)
  for language,source in enumerate(group):
   raw=targets[language];k=(digest(raw),len(raw)//2)
   if k in keys:
    old=rows[keys[k][0]]
    if tuple(streams[(v[0],v[1])]for v in old)!=targets:ambiguous.add(k)
   else:keys[k]=(row,language)
 locations=[]
 for row,group in enumerate(rows):
  for language,source in enumerate(group):
   raw=streams[(source[0],source[1])];k=(digest(raw),len(raw)//2)
   if k in ambiguous:
    bank,off=contexts[(source[0],source[1])];locations.append((bank,off,digest(raw),row,len(raw)//2,language))
 keys={k:v for k,v in keys.items()if k not in ambiguous}
 out=['// Generated regional metadata only; original text and artwork stay in the user asset package.','#pragma once',
      'struct CatherineAsianLanguageText { uint32_t asset[2], offset[2]; uint16_t words[2]; };',
      'static const CatherineLanguageAsset catherine_asian_assets[] = {']
 out+=['{%dull,%du,%du},'%v for v in assets];out+=['};','static const CatherineAsianLanguageText catherine_asian_texts[] = {']
 for group in rows:out.append('{'+','.join('{'+','.join(str(v[i])for v in group)+'}'for i in range(3))+'},')
 out+=['};','static const CatherineLanguageKey catherine_asian_keys[] = {']
 out+=['{0x%016xull,%du,%du,%du},'%(h,row,n,l)for(h,n),(row,l)in sorted(keys.items())]
 out+=['};','static const CatherineLanguageBank catherine_asian_banks[] = {']
 out+=['{0x%016xull,%du,%du},'%(h,asset,base-24)for(asset,base,size),h in sorted(bank_hashes.items(),key=lambda v:v[1])]
 out+=['};','static const CatherineLanguageLocation catherine_asian_locations[] = {']
 out+=['{0x%016xull,%du,0x%016xull,%du,%du,%du},'%v for v in sorted(set(locations))];out+=['};']
 # Complete piano models are loaded from their own regional archive.
 piano=[]
 for pre in LANGUAGES:
  name='field/bg/'+pre+'_f091_001.GMD';row=next(v for v in archives['Model']if v['path']==name);data=payloads[('Model',name)]
  found=[v for v in dds(data)if v[2:4]==(1024,4096)];assert len(found)==1
  at,size,w,h,levels,base,full_hash,base_hash=found[0];pixels=data[at:at+base]
  piano.append((row,at-128,digest(pixels[:452*1024]+pixels[756*1024:])))
 out+=['static const CatherineLanguageAsset catherine_asian_piano_assets[] = {']+['{%dull,%du,%du},'%(v[0]['offset'],v[0]['size'],v[0]['unpacked'])for v in piano]+['};']
 out+=['static const unsigned catherine_asian_piano_offsets[2]={'+','.join(str(v[1])for v in piano)+'};','static const uint64_t catherine_asian_piano_hashes[2]={'+','.join('0x%016xull'%v[2]for v in piano)+'};']
 # Native field UTF-16 tables, keyed by exact table text and context.
 raw_assets=[];tables=[]
 for pre in LANGUAGES:
  row=next(v for v in archives['Keyfree']if v['path']==f'keyfree/database/{pre}_database.pac');data=payloads[('Keyfree',row['path'])];raw_assets.append((row['offset'],row['size'],row['unpacked']));texts={}
  for name in [b'KF/dbHelpText.ex2b',b'KF/dbUIActWinTargetName.ex2b']:
   a=data.index(name)+256;assert data[a:a+4]==b'EX2B';size=struct.unpack_from('<I',data,a+4)[0];base=a+64+struct.unpack_from('<I',data,a+64)[0]+20;n=struct.unpack_from('<I',data,a+72)[0]
   for i in range(n):
    off=base+4*i+struct.unpack_from('<I',data,base+4*i)[0];end=off
    while end+2<=a+size and data[end:end+2]!=b'\0\0':end+=2
    assert end+2<=a+size;texts[(name,i)]=(off,data[off:end+2])
  tables.append(texts)
 assert set(tables[0])==set(tables[1]);raw_rows=[];raw_keys={};raw_ambiguous=set()
 for name in tables[0]:
  row=[t[name]for t in tables];targets=tuple(v[1]for v in row);i=len(raw_rows);raw_rows.append(row)
  for off,raw in row:
   key=(digest(raw),len(raw)//2)
   if key in raw_keys and tuple(v[1]for v in raw_rows[raw_keys[key]])!=targets:raw_ambiguous.add(key)
   else:raw_keys[key]=i
 out+=['static const CatherineLanguageAsset catherine_asian_raw_assets[] = {']+['{%dull,%du,%du},'%v for v in raw_assets]+['};','static const CatherineAsianLanguageText catherine_asian_raw_texts[] = {']
 for row in raw_rows:out+=['{{0,1},{'+','.join(str(v[0])for v in row)+'},{'+','.join(str(len(v[1])//2)for v in row)+'}},']
 out+=['};','static const CatherineLanguageKey catherine_asian_raw_keys[] = {']+['{0x%016xull,%du,%du,0},'%(h,i,n)for(h,n),i in sorted(raw_keys.items())if(h,n)not in raw_ambiguous]+['};']
 # The region uses a common APK with localized pause model members.
 texture_assets=[];textures=[]
 for pre in LANGUAGES:
  apk=next(v for v in archives['Puzzle']if v['path'].lower()in ['puzzle/puzzle.apk',f'puzzle/{pre.lower()}_puzzle.apk']);data=payloads[('Puzzle',apk['path'])];count=struct.unpack_from('<I',data,4)[0]
  for i in range(count):
   row=data[16+i*176:16+(i+1)*176];name=row[:128].split(b'\0')[0].decode()
   if name.lower()!=f'puzzle/pausemenu/{pre.lower()}_pause.gmd':continue
   stored=struct.unpack_from('<I',row,128)[0];off=struct.unpack_from('<I',row,152)[0];raw=data[off:off+stored];content=expanded(raw)
   texture_assets.append((apk['offset']+off,stored,len(content)));textures.append(dds(content));break
 assert len(textures)==2 and len(textures[0])==len(textures[1])
 texture_rows=[];texture_keys={}
 for i in range(len(textures[0])):
  sources=[v[i]for v in textures]
  if len({v[1:6]for v in sources})!=1 or len({v[6]for v in sources})==1:continue
  row=len(texture_rows);texture_rows.append(sources)
  for source in sources:
   for h in source[6:8]:texture_keys[h]=row
 out+=['struct CatherineAsianLanguageTexture { unsigned asset[2], offset[2], size, width, height, levels, base_size; };','static const CatherineLanguageAsset catherine_asian_texture_assets[] = {']+['{%dull,%du,%du},'%v for v in texture_assets]+['};','static const CatherineAsianLanguageTexture catherine_asian_textures[] = {']
 for row in texture_rows:out+=['{{0,1},{'+','.join(str(v[0])for v in row)+'},'+','.join(str(v)for v in row[0][1:6])+'},']
 out+=['};','static const CatherineLanguageTextureKey catherine_asian_texture_keys[] = {']+['{0x%016xull,%du},'%(h,i)for h,i in sorted(texture_keys.items())]+['};','']
 (INCLUDE/'asian_language_index.h').write_text('\n'.join(out),newline='\n')
 report=dict(messages=len(rows),keys=len(keys),banks=len(bank_hashes),assets=len(assets),raw_texts=len(raw_rows),piano_models=len(piano),pause_textures=len(texture_rows),source=str(args.source))
 args.work.mkdir(exist_ok=True);(args.work/'language-index.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)

if __name__=='__main__':main()
