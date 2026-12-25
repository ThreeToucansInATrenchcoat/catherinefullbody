"""Generate regional community-pack lookup aliases from the owner's game dumps.

Only positions, sizes, sprite rectangles and hashes are emitted. No game text
or artwork is included. Run again when supporting a different source revision.
"""
from pathlib import Path
import argparse,ast,collections,ctypes,json,re,struct,sys,zlib
from cpk_translation import read_table
ROOT=Path(__file__).resolve().parents[2]
# Reuse the existing CRILAYLA and BMD parsers without opening a default assets.pak.
namespace={'struct':struct}
for filename,definition in [('game_assets.py','decompress'),('generate_live_language_index.py','messages')]:
    tree=ast.parse((ROOT/'Source/tools'/filename).read_text())
    node=next(n for n in tree.body if isinstance(n,ast.FunctionDef) and n.name==definition)
    exec(compile(ast.Module(body=[node],type_ignores=[]),filename,'exec'),namespace)
decode=namespace['decompress']

def messages(data):
    start=0;ordinal=0
    while True:
        at=data.find(b'\x78\x56\x34\x12',start)
        if at<0:return
        start=at+4
        if at+40>len(data):continue
        length=struct.unpack_from('<I',data,at+12)[0];base=at+24
        if not 40<=length<=len(data)-at:continue
        table,count,size=struct.unpack_from('<III',data,base)
        if table!=16 or not 0<count<=8192 or base+table+4*count>at+length:continue
        offsets=[base+struct.unpack_from('<I',data,base+table+4*i)[0] for i in range(count)]
        ordered=sorted(set(offsets));ends=dict(zip(ordered,ordered[1:]+[base+size]))
        for entry in offsets:
            if entry<base or entry+40>at+length:continue
            kind=struct.unpack_from('<I',data,entry)[0]
            name=data[entry+4:entry+36].split(b'\0')[0]
            pages=struct.unpack_from('<H',data,entry+36)[0]
            if kind not in (0,1) or not name or not 0<pages<=512:continue
            positions=[base+struct.unpack_from('<I',data,entry+40+4*i)[0] for i in range(pages)]+[ends[entry]]
            for page,(first,last) in enumerate(zip(positions,positions[1:])):
                if first<base or not first<last<=at+length or data[first:first+2]!=b'A\xd8':continue
                raw=data[first:last]
                # The two pillow-tip entries alias a page followed by orphaned
                # bytes. The translation compiler only keys its accessible text.
                if name==b'MSG_020_c' and first-base==3656:
                    end=0
                    while end+2<=len(raw):
                        op=struct.unpack_from('<H',raw,end)[0]
                        end+=2+2*((op>>8)&7) if 0xd800<=op<=0xdfff else 2
                        if op==0xd821:raw=raw[:end];break
                if len(raw)<=32768:yield (ordinal,name,page),first,raw,base,size
        ordinal+=1

def digest(data):
    value=14695981039346656037
    for b in data:value=((value^b)*1099511628211)&0xffffffffffffffff
    return value

def canonical(path):
    return re.sub(r'(?:[ECK]_)|(?:_[ECK](?=/))','',path)

def language(path):
    found=re.findall(r'(?:^|/|!)([EFGISCK])_|_([EFGISCK])(?=/)',path)
    return {a or b for a,b in found}

def expanded(data):
    if not data.startswith(b'ZZZ1'):return data
    size,count=struct.unpack_from('<II',data,12);base=32+16*count
    result=b''.join(zlib.decompress(data[base+at:base+at+n]) for n,at in
                    (struct.unpack_from('<II',data,32+16*i) for i in range(count)))
    assert len(result)==size
    return result

def children(data):
    if len(data)<16:return
    count=struct.unpack_from('<I',data,4)[0]
    if not 0<count<8192 or 16+count*176>len(data):return
    for i in range(count):
        at=16+i*176
        name=data[at:at+128].split(b'\0')[0].decode('utf8','replace')
        size,offset=struct.unpack_from('<I',data,at+128)[0],struct.unpack_from('<I',data,at+152)[0]
        if offset<16+count*176 or offset+size>len(data):return
        yield name,expanded(data[offset:offset+size])

def textures(data):
    names={};rects=collections.defaultdict(dict)
    if data.startswith(b'SPR0'):
        count,frames,table,frame_table=struct.unpack_from('<HHII',data,20)
        for i in range(count):
            at=table+48*i
            names[struct.unpack_from('<I',data,at+8)[0]]=struct.unpack_from('<I',data,at)[0]
        for i in range(frames):
            at=frame_table+160*i
            frame,sheet=struct.unpack_from('<II',data,at)
            rect=struct.unpack_from('<4i',data,at+32)
            if min(rect)>=0 and min(rect[2:])>0:rects[sheet][frame]=rect
    result=[]
    for m in re.finditer(b'DDS \x7c\x00\x00\x00',data):
        at=m.start()
        if at+128>len(data):continue
        height,width=struct.unpack_from('<II',data,at+12)
        kind=data[at+84:at+88]
        if kind not in (b'DXT1',b'DXT3',b'DXT5') or not (0<width<=8192 and 0<height<=8192):continue
        size=((width+3)//4)*((height+3)//4)*(8 if kind==b'DXT1' else 16)
        pixels=data[at+128:at+128+size]
        if len(pixels)!=size:continue
        # Match the piano fingerprint after the PC Config/Exit rearrangement.
        hashed=digest(pixels[:452*1024]+pixels[756*1024:]) if (width,height,size)==(1024,4096,4194304) else digest(pixels)
        result.append(((8,width,height,size,hashed),rects[names.get(at,-1)]))
    return result

def raw_fields(data,name):
    result={}
    def field(key,at,limit):
        end=at
        while end+2<=len(data) and end-at<limit*2 and data[end:end+2]!=b'\0\0':end+=2
        if end>at and end+2<=len(data):result[key]=data[at:end+2]
    if name.lower().endswith('.dat') and 'mail' in name.lower():
        count=struct.unpack_from('>I',data)[0]
        stride=(len(data)-132)//count
        if stride in (0x1878,0x2278):
            reply_bytes=40 if stride==0x1878 else 60
            for row in range(count):
                fields=[(172,0x28,20),(212,0x50,20),(308,0x78,256)]
                fields.extend((1112+i*196,0x27c+i*(reply_bytes+4),reply_bytes//2) for i in range(128))
                for key,off,limit in fields:
                    at=132+row*stride+off;end=at
                    while end-at<limit*2 and data[end:end+2]!=b'\0\0':end+=2
                    if end>at and end-at<limit*2:
                        raw=data[at:end+2]
                        result[row,key]=b''.join(raw[i:i+2][::-1] for i in range(0,len(raw),2))
        else:
            assert stride==26064
            for row in range(count):
                for off,limit in [(172,20),(212,48),(308,400)]+[(1112+i*196,96) for i in range(128)]:
                    field((row,off),26064*row+off,limit)
    if name.endswith('database.pac'):
        for label in [b'KF/dbHelpText.ex2b',b'KF/dbUIActWinTargetName.ex2b',b'MF/dbMfZangeQA.ex2b',b'LG/dbLgJukebox.ex2b']:
            if label not in data:continue
            a=data.index(label)+256
            if data[a:a+4]!=b'EX2B':continue
            base=a+64+struct.unpack_from('<I',data,a+64)[0]+20
            count=struct.unpack_from('<I',data,a+72)[0]
            for i in range(count):
                pos=base+4*i
                field((label.decode(),i),pos+struct.unpack_from('<I',data,pos)[0],4096)
    return result

def resources(source,western,model_names=None):
    import hashlib,pickle
    signatures=[(p.name,p.stat().st_size,p.stat().st_mtime_ns) for p in (source/'romfs/data').glob('*.cpk')]
    tag=hashlib.sha256((str(source.resolve())+repr(signatures)+'regional-v3').encode()).hexdigest()[:16]
    cache=ROOT/'Build/regional-languages'/('metadata-'+tag+'.pickle')
    if cache.exists():
        print(source.name,"cached",flush=True)
        output=pickle.loads(cache.read_bytes())
        # Mail normalization follows the regional phone adapter. Refresh these
        # small members separately when reusing the expensive texture index.
        path=source/'romfs/data/Base.cpk'
        with path.open('rb') as stream:
            meta=read_table(stream,0)[4][0];base=min(meta['TocOffset'],meta['ContentOffset'])
            for row in read_table(stream,meta['TocOffset'])[4]:
                name='/'.join(x for x in [row.get('DirName'),row.get('FileName')] if x)
                if ('Base',name) not in output or not name.lower().endswith('.dat') or 'mail' not in name.lower():continue
                stream.seek(base+row['FileOffset']);blob=bytes(decode(stream.read(row['FileSize'])))
                pages,raw,images=output['Base',name]
                output['Base',name]=(pages,raw_fields(blob,name),images)
        return output
    output={}
    for archive in ['Base','Keyfree','Puzzle','Model']:
        path=source/'romfs/data'/(archive+'.cpk')
        with path.open('rb') as stream:
            meta=read_table(stream,0)[4][0];base=min(meta['TocOffset'],meta['ContentOffset'])
            for row in read_table(stream,meta['TocOffset'])[4]:
                name='/'.join(x for x in [row.get('DirName'),row.get('FileName')] if x)
                langs=language(name)
                if archive=='Model':
                    if western and langs!={'E'}:continue
                    if not western and (archive,canonical(name)) not in model_names:continue
                if western and langs and langs!={'E'}:continue
                if not name.lower().endswith(('.bmd','.bf','.pac','.dat','.dds','.gmd','.apk','.spr')):continue
                stream.seek(base+row['FileOffset']);data=expanded(bytes(decode(stream.read(row['FileSize']))))
                parts=[(name,data)]
                if name.lower().endswith('.apk'):
                    parts.extend((name+'!'+child,blob) for child,blob in children(data))
                for key,blob in parts:
                    if western and language(key) and language(key)!={'E'}:continue
                    found=list(messages(blob))
                    pages={label:(1,size,offset-bank,len(raw),digest(raw)) for label,offset,raw,bank,size in found}
                    raw=raw_fields(blob,key)
                    for label,offset,text,bank,size in found:
                        start=text.find(b'\x28\xd8');end=text.find(b'\x29\xd8',start+2)
                        if start>=0 and end>start+2:
                            name=text[start+2:end]
                            while name.endswith(b'\0\0'):name=name[:-2]
                            name+=b'\0\0'
                            if len(name)%2==0:raw[('speaker',label)]=name
                    images=textures(blob)
                    if pages or raw or images:output[archive,key]=(pages,raw,images)
        print(source.name,archive,len(output),flush=True)
    cache.parent.mkdir(parents=True,exist_ok=True);cache.write_bytes(pickle.dumps(output))
    return output

def control_hash(raw):
    commands=bytearray();at=0
    while at+2<=len(raw):
        op=struct.unpack_from('<H',raw,at)[0]
        if 0xd800<=op<=0xdfff:
            size=2+2*((op>>8)&7)
            if at+size>len(raw):return 0
            commands.extend(raw[at:at+size]);at+=size
        else:at+=2
    return digest(bytes(commands))

def english_controls(source):
    output={}
    for archive in ['Base','Keyfree','Puzzle']:
        with (source/'romfs/data'/(archive+'.cpk')).open('rb') as stream:
            meta=read_table(stream,0)[4][0];base=min(meta['TocOffset'],meta['ContentOffset'])
            for row in read_table(stream,meta['TocOffset'])[4]:
                name='/'.join(x for x in [row.get('DirName'),row.get('FileName')] if x)
                if language(name)!={'E'} or not name.lower().endswith(('.bmd','.bf','.pac')):continue
                stream.seek(base+row['FileOffset']);blob=bytes(decode(stream.read(row['FileSize'])))
                for label,offset,raw,bank,size in messages(blob):
                    output[1,size,offset-bank,len(raw),digest(raw)]=control_hash(raw)
    return output

def generate(args):
    global digest
    if args.hash_library:
        lib=ctypes.CDLL(str(args.hash_library));lib.fnv.argtypes=[ctypes.c_void_p,ctypes.c_size_t];lib.fnv.restype=ctypes.c_uint64
        digest=lambda data:lib.fnv(data,len(data))
    import zstandard
    english=resources(args.western,True)
    lookup={(a,canonical(n)):v for (a,n),v in english.items()}
    aliases={};conflicts=set();moves=[];stats={}
    def add(source,target,rectangles=()):
        if source==target:return
        value=(target,tuple(rectangles))
        if source in aliases and aliases[source]!=value:conflicts.add(source)
        else:aliases[source]=value
    for region in [args.japanese,args.asian]:
        counter=collections.Counter();data=resources(region,False,{(a,canonical(n)) for a,n in english if a=="Model"})
        for (a,n),(pages,raw,images) in data.items():
            target=lookup.get((a,canonical(n)))
            if target is None:counter['unmatched_resources']+=1;continue
            for label,key in pages.items():
                if label in target[0]:add(key,target[0][label]);counter['message_pages']+=1
            for label,text in raw.items():
                if label in target[1]:
                    to=target[1][label]
                    add((2,0,0,len(text),digest(text)),(2,0,0,len(to),digest(to)));counter['raw_fields']+=1
            if len(images)==len(target[2]):
                for (key,frames),(to,original) in zip(images,target[2]):
                    if key[1:4]!=to[1:4]:continue
                    rects=[original[i]+frames[i] for i in original.keys()&frames.keys() if original[i]!=frames[i]]
                    add(key,to,rects);counter['texture_sheets']+=1
        stats[region.name]=dict(counter)
    # Ambiguous raw strings keep their native fallback instead of guessing.
    for key in conflicts:aliases.pop(key,None)
    controls=english_controls(args.western)
    raw=bytearray()
    for key,(target,rects) in sorted(aliases.items()):
        first=len(moves);moves.extend(rects);count=len(rects)
        if key[0]==1:
            checksum=controls.get(target,0);first=checksum&0xffffffff;count=checksum>>32
        raw.extend(struct.pack('<4IQ4IQII',*key,*target,first,count))
    for row in moves:raw.extend(struct.pack('<8H',*row))
    compressed=zstandard.ZstdCompressor(level=19,write_checksum=True).compress(raw)
    out=['// Generated regional aliases. Hashes, offsets and sprite rectangles only.','#pragma once',
         f'static constexpr unsigned alias_count={len(aliases)}, move_count={len(moves)};',
         f'static constexpr size_t decoded_bytes={len(raw)};',
         'static constexpr unsigned char compressed[] = {']
    out+=['    '+','.join(map(str,compressed[i:i+32]))+',' for i in range(0,len(compressed),32)];out+=['};','static constexpr struct { unsigned bytes; uint64_t hash; } western_confessional[] = {']
    fields=next(raw for (archive,name),(pages,raw,images) in english.items() if archive=='Keyfree' and name=='keyfree/database/E_database.pac')
    for cell in range(294):
        text=fields.get(('MF/dbMfZangeQA.ex2b',cell),b'')
        out.append('{%d,0x%016xull},'%(len(text),digest(text) if text else 0))
    out+=['};','']
    args.out.write_text('\n'.join(out),encoding='ascii',newline='\n')
    stats.update(aliases=len(aliases),ambiguous=len(conflicts),moves=len(moves),bytes=len(compressed))
    args.report.write_text(json.dumps(stats,indent=2));print(json.dumps(stats),flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser()
    for name in ['western','japanese','asian']:p.add_argument('--'+name,type=Path,required=True)
    p.add_argument('--hash-library',type=Path)
    p.add_argument('--out',type=Path,default=ROOT/'Source/imports/base/guest-timing/include/community_regional_index.inc')
    p.add_argument('--report',type=Path,required=True)
    generate(p.parse_args())
