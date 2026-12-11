"""Prepare the optional runtime overlay from the verified private translation.

No base CPK, executable image or keys enter the output. Original resources are
referenced by virtual ranges; the four APKs retain their required neutral art.
The input artifact is never modified. Runtime data uses independent Zstd frames.
"""
from pathlib import Path
import argparse,hashlib,json,struct,sys,zipfile,zlib
from cpk_translation import archive,write_table,repair_apk
from make_russian_assets import translate_main

ROOT=Path(__file__).resolve().parents[2]
def u32(n):return struct.pack('<I',n)
def u64(n):return struct.pack('<Q',n)
def string(s):
 b=s.encode('utf-8');return u32(len(b))+b
def align(n):return (n+2047)&~2047
def key(r):return '/'.join(filter(None,(r.get('DirName'),r.get('FileName'))))

def main():
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument('--input',type=Path,required=True);p.add_argument('--sets',type=Path,required=True)
 p.add_argument('--canonical-pak',type=Path,required=True);p.add_argument('--zstd-python',type=Path,required=True)
 p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 assert a.input.resolve()!=a.output.resolve()
 sys.path.insert(0,str(a.zstd_python));import zstandard as zs
 decoder=zs.ZstdDecompressor();encoder=zs.ZstdCompressor(level=22,write_checksum=True)
 manifest=json.loads(zipfile.ZipFile(a.input).read('manifest.json'))
 import ast
 game=ast.parse((ROOT/'Source/tools/game_assets.py').read_text())
 node=next(n for n in game.body if isinstance(n,ast.FunctionDef)and n.name=='decompress')
 ns={'struct':struct};exec(compile(ast.Module(body=[node],type_ignores=[]),'decompress','exec'),ns)
 decode=lambda b:bytes(ns['decompress'](b))
 patch=a.sets/'PATCH/contents/0100BF00112C0000/romfs/data'
 names=('Base.cpk','Keyfree.cpk','Model.cpk','Puzzle.cpk')
 resources={(r['archive'],r['path']):r for r in manifest['resources']if r['kind']!='apk-child'}
 overlays={(r['archive'],r['path'])for r in manifest['apk_overlays']}
 assets=[];bykey={};byarchive={};legacy=[];newframes={}
 old=json.loads((ROOT/'Source/resources/assets-required-russian.json').read_text())
 offsets={Path(r['path']).name:r['romfsOffset']for r in old['files']if r.get('romfsOffset',-1)>=0}
 with zipfile.ZipFile(a.input)as source:
  for name in names:
   _,original,original_base=archive(a.sets/'1.01 western/romfs/data'/name)
   original_rows={key(r):r for r in original[4]}
   _,translated,base=archive(patch/name);position=(a.sets/'1.01 western/romfs/data'/name).stat().st_size
   with (patch/name).open('rb')as stream:
    for row in translated[4]:
     path=key(row);r=resources.get((name,path));apk=(name,path)in overlays
     if not r and not apk:continue
     stream.seek(base+row['FileOffset']);raw=stream.read(row['FileSize'])
     data=decode(raw)
     if apk:
      data=repair_apk(data);frame='runtime/apk/'+name+'/'+path+'.zst';newframes[frame]=encoder.compress(data)
     else:
      frame=r['payload']['zip_entry'];assert decoder.decompress(source.read(frame))==data
     index=len(assets);bykey[name,path]=index;assets.append((frame,len(data),zlib.crc32(data)))
     byarchive.setdefault(name,[]).append((row,index,len(data)))
     position=align(position)
     legacy.append((offsets[name]+position,len(raw),len(data),index));position+=len(raw)
  # Live texture replacements address decoded APK children directly, rather
  # than the enclosing CPK row. Preserve those original index identities too.
  parent_cache={}
  for resource in manifest['resources']:
   if resource['kind']!='apk-child':continue
   archive_name,parent=resource['archive'],resource['parent_path'];parent_id=bykey[archive_name,parent]
   if parent_id not in parent_cache:parent_cache[parent_id]=decoder.decompress(newframes[assets[parent_id][0]])
   data=parent_cache[parent_id];child=next(i for i in range(struct.unpack_from('<I',data,4)[0])if data[16+176*i:16+176*i+128].split(b'\0')[0].decode()==resource['path'])
   at=struct.unpack_from('<I',data,16+176*child+152)[0];stored=struct.unpack_from('<I',data,16+176*child+128)[0]
   payload=resource['payload'];decoded=decoder.decompress(source.read(payload['zip_entry']));index_id=len(assets)
   assets.append((payload['zip_entry'],len(decoded),zlib.crc32(decoded)))
   parent_offset=next(row[0]for row in legacy if row[3]==parent_id)
   legacy.append((parent_offset+at,stored,len(decoded),index_id))
  with zipfile.ZipFile(a.canonical_pak)as basepak:original_main=basepak.read('main.image')
  ips=decoder.decompress(source.read(next(r['payload']['zip_entry']for r in manifest['auxiliary_payloads']if r['role']=='original_translation_IPS')))
  translated_main=translate_main(original_main,ips)
  edits=bytearray(b'CATRED01');runs=[];i=0
  while i<len(original_main):
   if original_main[i]==translated_main[i]:i+=1;continue
   start=i;i+=1
   while i<len(original_main)and original_main[i]!=translated_main[i]:i+=1
   runs.append((start,translated_main[start:i]))
  edits+=u32(len(runs))
  for at,b in runs:edits+=u32(at)+u32(len(b))+b
  variants=[];metadata={}
  for profile,folder in [(0,'1.0 western'),(0,'1.01 western'),(1,'1.0 japanese'),(2,'1.0 chinese-korean')]:
   cpks=[]
   for name in names:
    path=a.sets/folder/'romfs/data'/name;header,toc,base=archive(path)
    with path.open('rb')as f:crc=zlib.crc32(f.read(2048))
    position=path.stat().st_size;rows=[r.copy()for r in toc[4]];segments=[];nextid=max(r.get('ID',-1)for r in rows)+1
    for row,index,size in byarchive[name]:
     position=align(position);extra=row.copy();extra.update(DirName='russian'+('/'+row['DirName']if row['DirName']else ''),FileOffset=position-base,FileSize=size,ExtractSize=size,ID=nextid)
     nextid+=1;rows.append(extra);segments.append((position,index));position+=size
    position=align(position);meta=header[4][0].copy();meta.update(ContentOffset=base,ContentSize=position-base,TocOffset=position,Files=len(rows),Sorted=0)
    table=write_table(toc[0],toc[1],toc[2],toc[3],rows);meta['TocSize']=len(table)
    head=write_table(header[0],header[1],header[2],header[3],[meta]);assert len(head)<=2048
    prefix='runtime/tables/'+folder.replace(' ','-')+'/'+name
    metadata[prefix+'.header']=head.ljust(2048,b'\0');metadata[prefix+'.toc']=table
    cpks.append((name,path.stat().st_size,crc,position+len(table),prefix+'.header',position,prefix+'.toc',segments))
   variants.append((profile,cpks))
  index=bytearray(b'CATRRU01')+u32(len(assets))
  for frame,size,crc in assets:index+=string(frame)+u32(size)+u32(crc)
  index+=u32(len(legacy))
  for off,stored,size,id in legacy:index+=u64(off)+u32(stored)+u32(size)+u32(id)
  index+=u32(len(variants))
  for profile,cpks in variants:
   index+=u32(profile)+u32(len(cpks))
   for name,size,crc,length,head,at,toc,segments in cpks:
    index+=string(name)+u64(size)+u32(crc)+u64(length)+string(head)+u64(at)+string(toc)+u32(len(segments))
    for at,id in segments:index+=u64(at)+u32(id)
  index+=u32(zlib.crc32(original_main))+u32(zlib.crc32(translated_main))
  inner=sorted({child["path"].lower()for parent in manifest["apk_overlays"]for child in parent["children"]})
  index+=u32(len(inner))
  for name in inner:index+=string(name)
  a.output.parent.mkdir(parents=True,exist_ok=True);temp=a.output.with_suffix('.building')
  with zipfile.ZipFile(temp,'w',zipfile.ZIP_STORED)as out:
   for n in source.namelist():
    if n != 'README.txt':out.writestr(n,source.read(n))
   out.writestr('README.txt',runtime_readme())
   for n,b in newframes.items():out.writestr(n,b)
   for n,b in metadata.items():out.writestr(n,b,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
   out.writestr('runtime/main.edits',edits,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
   out.writestr('runtime/index.bin',index,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
  temp.replace(a.output)
 print(json.dumps(dict(output=str(a.output),bytes=a.output.stat().st_size,assets=len(assets),variants=len(variants),sha256=hashlib.file_digest(a.output.open('rb'),'sha256').hexdigest())))

def runtime_readme():
 return ('Optional Russian translation for Catherine Full Body\n\n'
  'Place Russian.pak beside the game executable, then choose Russian in the text-language settings. '
  'Keep your existing assets.pak. This optional archive is not a standalone game.\n\n'
  'Supported original data: Western 1.0 and 1.01, Japanese 1.0, Chinese/Korean 1.0. '
  'Requires a game build with optional Russian.pak support. '
  'Switching to or from Russian on Japanese and Chinese/Korean data takes effect after restarting.\n\n'
  'Resources are decompressed in memory as needed; no extracted translation cache is created. '
  'The original translation manifest and FORMAT.txt describe the source payloads; '
  'runtime/index.bin, runtime/main.edits and runtime/tables contain the additional integration data.\n')

if __name__=='__main__':main()
