"""Merge user-supplied CPK translations as separately named resources."""
from pathlib import Path
import struct

FORMATS={0:'>B',1:'>b',2:'>H',3:'>h',4:'>I',5:'>i',6:'>Q',7:'>q',8:'>f',9:'>d',10:'>I',11:'>II'}

def read_table(stream,offset):
    stream.seek(offset);magic,flag,size=struct.unpack('<4sIQ',stream.read(16));raw=stream.read(size)
    if raw[:4]!=b'@UTF':
        key=0x655f;data=bytearray()
        for value in raw:data.append(value^(key&255));key=key*0x4115&65535
        raw=bytes(data)
    assert raw[:4]==b'@UTF'
    _,_,rows,strings,data,name,count,width,n=struct.unpack_from('>4sIIIIIHHI',raw)
    def text(at):
        at+=8+strings;return raw[at:raw.index(0,at)].decode('utf-8')
    def value(kind,at):
        values=struct.unpack_from(FORMATS[kind],raw,at);at+=struct.calcsize(FORMATS[kind]);out=values[0]
        if kind==10:out=text(out)
        elif kind==11:out=raw[8+data+out:8+data+out+values[1]]
        return out,at
    schema=[];at=32
    for _ in range(count):
        tag,ref=struct.unpack_from('>BI',raw,at);at+=5;storage,kind=tag&0xf0,tag&15;constant=None
        if storage==0x30:constant,at=value(kind,at)
        schema.append((text(ref),kind,storage,constant))
    result=[]
    for index in range(n):
        at=8+rows+index*width;row={}
        for field,kind,storage,constant in schema:
            if storage==0x50:out,at=value(kind,at)
            else:out=constant
            row[field]=out
        result.append(row)
    return magic,flag,text(name),[(field,kind) for field,kind,_,_ in schema],result

def write_table(magic,flag,name,schema,rows):
    strings=bytearray();refs={};binary=bytearray()
    def string(value):
        if value not in refs:refs[value]=len(strings);strings.extend(value.encode('utf-8')+b'\0')
        return refs[value]
    name_ref=string(name)
    def value(kind,item):
        if kind==10:item=string(item)
        if kind==11:
            at=len(binary);binary.extend(item);return struct.pack('>II',at,len(item))
        return struct.pack(FORMATS[kind],item)
    columns=bytearray();variable=[];width=0
    for field,kind in schema:
        items=[row[field] for row in rows]
        storage=0x10 if all(v is None for v in items) else 0x30 if all(v==items[0] for v in items) else 0x50
        columns.extend(struct.pack('>BI',storage|kind,string(field)))
        if storage==0x30:columns.extend(value(kind,items[0]))
        elif storage==0x50:variable.append((field,kind));width+=struct.calcsize(FORMATS[kind])
    values=bytearray()
    for row in rows:
        for field,kind in variable:values.extend(value(kind,row[field]))
    row_offset=32+len(columns);string_offset=row_offset+len(values);data_offset=string_offset+len(strings)
    raw=struct.pack('>4sIIIIIHHI',b'@UTF',data_offset+len(binary)-8,row_offset-8,string_offset-8,data_offset-8,name_ref,len(schema),width,len(rows))+columns+values+strings+binary
    key=0x655f;encrypted=bytearray()
    for byte in raw:encrypted.append(byte^(key&255));key=key*0x4115&65535
    return struct.pack('<4sIQ',magic,flag,len(encrypted))+encrypted

def archive(path):
    with Path(path).open('rb') as stream:
        header=read_table(stream,0);meta=header[4][0];toc=read_table(stream,meta['TocOffset'])
    return header,toc,min(meta['TocOffset'],meta['ContentOffset'])

def repair_apk(data):
    # Some Russian APK members retain an old compressed length although the
    # complete translated ZZZ1 stream fits in the member's allocated range.
    if len(data)<16:return data
    count=struct.unpack_from('<I',data,4)[0]
    if not 0<count<8192 or 16+176*count>len(data):return data
    offsets=[struct.unpack_from('<I',data,16+176*i+152)[0] for i in range(count)]
    if any(offset<16+176*count or offset>len(data) for offset in offsets):return data
    result=bytearray(data)
    for i,offset in enumerate(offsets):
        if data[offset:offset+4]!=b'ZZZ1' or offset>len(data)-32:continue
        chunks=struct.unpack_from('<I',data,offset+16)[0];base=32+16*chunks
        if not 0<chunks<=1024 or offset+base>len(data):continue
        needed=max(base+n+at for n,at in (struct.unpack_from('<II',data,offset+32+16*j) for j in range(chunks)))
        end=min([v for v in offsets if v>offset]+[len(data)])
        stored=struct.unpack_from('<I',data,16+176*i+128)[0]
        if stored<needed<=end-offset:struct.pack_into('<I',result,16+176*i+128,needed)
    return bytes(result)

def merge(original,translation,output):
    header,toc,base=archive(original);_,translated,patch_base=archive(translation)
    meta=header[4][0].copy();rows=[r.copy() for r in toc[4]]
    key=lambda row: '/'.join(v for v in (row.get('DirName'),row.get('FileName')) if v)
    originals={key(row):row for row in rows};added=[]
    alignment=meta['Align'];align=lambda n:(n+alignment-1)//alignment*alignment
    target=Path(output);target.parent.mkdir(parents=True,exist_ok=True)
    with Path(original).open('rb') as source,Path(translation).open('rb') as patch,target.open('w+b') as out:
        while True:
            block=source.read(4*1024*1024)
            if not block:break
            out.write(block)
        next_id=max(r.get('ID',-1) for r in rows)+1
        for row in translated[4]:
            name=key(row);old=originals[name]
            patch.seek(patch_base+row['FileOffset']);data=patch.read(row['FileSize']);assert len(data)==row['FileSize']
            if row['FileSize']==old['FileSize'] and row['ExtractSize']==old['ExtractSize']:
                source.seek(base+old['FileOffset'])
                if source.read(old['FileSize'])==data:continue
            if name.lower().endswith('.apk') and row['FileSize']==row['ExtractSize']:data=repair_apk(data)
            position=align(out.tell());out.write(bytes(position-out.tell()));out.write(data)
            extra=row.copy();extra['DirName']='russian'+('/'+row['DirName'] if row['DirName'] else '')
            extra['FileOffset']=position-base;extra['ID']=next_id;next_id+=1;rows.append(extra)
            added.append((name,'russian/'+name,position,len(data),row['ExtractSize']))
        position=align(out.tell());out.write(bytes(position-out.tell()))
        # Appended aliases do not follow CRI's native path collation. Advertise
        # an unsorted TOC so the binder builds its lookup index correctly.
        meta.update(ContentOffset=base,ContentSize=position-base,TocOffset=position,Files=len(rows),Sorted=0)
        table=write_table(toc[0],toc[1],toc[2],toc[3],rows);meta['TocSize']=len(table)
        out.write(table);out.seek(0);chunk=write_table(header[0],header[1],header[2],header[3],[meta])
        assert len(chunk)<=0x800;out.write(chunk);out.write(bytes(0x800-len(chunk)))
    return added
