"""Generate metadata recipes for additive Russian CPK conversion. No payloads."""
from pathlib import Path
import argparse,base64,hashlib,json,zipfile
from romfs_layout import build_layout
from make_russian_assets import translate_main,IPS_HASH,digest
from cpk_translation import merge

ROOT=Path(__file__).resolve().parents[2]
ARCHIVES=('Base.cpk','Keyfree.cpk','Model.cpk','Puzzle.cpk')

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--western-pak',type=Path,default=ROOT/'Build/assets.pak')
    parser.add_argument('--original-folder',type=Path,default=Path('C:/catherine/base version'))
    parser.add_argument('--patch',type=Path,required=True)
    parser.add_argument('--merged-folder',type=Path,default=ROOT/'Build/russian-merged')
    parser.add_argument('--merge',action='store_true')
    args=parser.parse_args()
    manifest=json.loads((ROOT/'Source/resources/assets-required.json').read_text())
    old={f['path']:f.copy() for f in manifest['files']}
    ips=[p for p in args.patch.rglob('*.ips') if digest(p)==IPS_HASH];assert len(ips)==1
    aliases=[]
    if args.merge:
        records=[]
        for name in ARCHIVES:
            matches=list(args.patch.rglob(name));assert len(matches)==1
            rows=merge(args.original_folder/'romfs/data'/name,matches[0],args.merged_folder/name)
            records.append({'name':Path(name).stem,'files':rows});print('Merged',name,len(rows),flush=True)
        (args.merged_folder/'aliases.json').write_text(json.dumps(records,indent=2)+'\n',encoding='utf-8')
    records=json.loads((args.merged_folder/'aliases.json').read_text())
    for record in records:aliases.extend((row[0],row[1]) for row in record['files'])
    manifest.update(locale='ru',packageSha256=[],canonicalPackageSha256='')
    for name in ARCHIVES:
        input=next(f for f in manifest['files'] if f['path']=='romfs/data/'+name)
        translated=list(args.patch.rglob(name));assert len(translated)==1
        prepared=args.merged_folder/name
        input.update(translation='patch/'+name,preparedSize=prepared.stat().st_size,preparedSha256=digest(prepared))
        manifest['files'].append(dict(path='patch/'+name,size=translated[0].stat().st_size,sha256=digest(translated[0]),kind='translation',romfsOffset=-1))
    patch_path='patch/'+ips[0].name
    manifest['files'].append(dict(path=patch_path,size=ips[0].stat().st_size,sha256=IPS_HASH,kind='translation',romfsOffset=-1))
    main=next(m for m in manifest['modules'] if m['name']=='main')
    manifest['originalMainSha256']=main['imageSha256']
    with zipfile.ZipFile(args.western_pak) as package:
        source=package.read('main.image');assert hashlib.sha256(source).hexdigest()==main['imageSha256']
    main.update(patch=patch_path,imageSha256=hashlib.sha256(translate_main(source,ips[0].read_bytes())).hexdigest())
    rows=[dict(path=f['path'][6:],size=f.get('preparedSize',f['size'])) for f in manifest['files'] if f.get('romfsOffset',-1)>=0]
    total,metadata,offsets=build_layout(rows)
    for file in manifest['files']:
        if file.get('romfsOffset',-1)>=0:file['romfsOffset']=offsets[file['path'][6:]]
    manifest.update(romfsSize=total,romfsMetadata=[dict(offset=o,data=base64.b64encode(b).decode()) for o,b in metadata])
    (ROOT/'Source/resources/assets-required-russian.json').write_text(json.dumps(manifest,indent=1)+'\n',encoding='utf-8',newline='\n')
    # The original payload offsets inside each merged CPK remain unchanged.
    ranges=[]
    for file in manifest['files']:
        if file.get('romfsOffset',-1)>=0 and file['path'].endswith('.cpk'):
            previous=old[file['path']];ranges.append((previous['romfsOffset'],previous['size'],file['romfsOffset']))
    header=['#pragma once','// Original archive positions only; no game payload.','struct CatherineOriginalArchive { uint64_t before, size, after; };','static const CatherineOriginalArchive catherine_original_archives[] = {']
    header+=['{%dull,%dull,%dull},'%row for row in ranges];header+=['};','']
    include=ROOT/'Source/imports/base/guest-timing/include'
    (include/'russian_archive_index.h').write_text('\n'.join(header),encoding='utf-8',newline='\n')
    aliases=sorted(set(aliases),key=lambda row:row[0].lower())
    header=['#pragma once','// Translation resource aliases only; payloads are supplied by the user.','static const struct {const char *source,*target;} catherine_russian_paths[] = {']
    header+=['{'+json.dumps(a)+','+json.dumps(b)+'},' for a,b in aliases];header+=['};','']
    (include/'russian_asset_index.h').write_text('\n'.join(header),encoding='utf-8',newline='\n')
    first=bytearray(262144)
    for offset,data in metadata:
        if offset<262144:first[offset:min(262144,offset+len(data))]=data[:262144-offset]
    assert offsets['data/Base.cpk']==512
    with (args.merged_folder/'Base.cpk').open('rb') as stream:first[512:]=stream.read(262144-512)
    source_base=list(args.patch.rglob('Base.cpk'))[0]
    with source_base.open('rb') as stream:probe=stream.read(65536)
    profile=dict(id='russian',label='Western + Russian (unofficial translation)',package='assets-russian.pak',manifest='assets-required-russian.json',languages=['en','fr','de','it','es','ru'],packageBytes=[],romfsBytes=total,romfsProbeEntry='romfs/blocks/000000.bin',romfsProbeSha256=hashlib.sha256(first).hexdigest(),sourceProbes=[dict(name='Base.cpk',bytes=source_base.stat().st_size,prefixBytes=65536,sha256=hashlib.sha256(probe).hexdigest())])
    path=ROOT/'Source/resources/assets-profiles.json';catalog=json.loads(path.read_text());catalog['profiles']=[p for p in catalog['profiles'] if p['id']!='russian']+[profile]
    path.write_text(json.dumps(catalog,indent=2)+'\n',encoding='utf-8',newline='\n')
    print('Combined Russian profile:',len(aliases),'resource aliases;',total,'RomFS bytes',flush=True)

if __name__=='__main__':main()
