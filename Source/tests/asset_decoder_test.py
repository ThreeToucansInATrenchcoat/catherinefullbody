"""Compare the production ZIP reader with byte fixtures, CRC corruption and legacy fallback."""
from pathlib import Path
import json,os,subprocess,sys,struct,random,zipfile
r=Path(__file__).resolve().parents[2];o=r/'Build/asset-decoder-tests';o.mkdir(exist_ok=True)
sys.path.insert(0,str(r/'Source/tools'))
import test_asset_folder as assets
assets.OUT=o;assets.NATIVE=o/'reader.exe'
assets.compile_reader();exe=assets.NATIVE;small=o/'small';small.mkdir(exist_ok=True);assets.fixture(small);rows=[]
for blocks in [0,1,2]:
 env={**os.environ,'CATHERINE_ASSET_DECODER':str(blocks)};result=subprocess.run([str(exe),'pak',str(small/'assets.pak'),str(small/'romfs-reference.bin')],cwd=small,env=env,capture_output=True,text=True,check=True);print(blocks,result.stdout.strip(),flush=True);rows.append(dict(blocks=blocks,test='boundaries',output=result.stdout))
# More unique blocks than the largest tested cache, then revisit them in a different order.
big=o/'eviction';big.mkdir(exist_ok=True);entries={name:bytes(range(256))for name in ['main.image','subsdk0.image','subsdk1.image','sdk.image','spirv/results.tsv']};blocksize=262144
for block in range(600):entries[f'romfs/blocks/{block:06d}.bin']=bytes(((block*17+j*3+(j//257))&255)for j in range(4096))*(blocksize//4096)
assets.write_pack(big/'assets.pak',entries,600*blocksize)
rng=random.Random(134);samples=big/'samples.bin'
with samples.open('wb')as f:
 f.write(struct.pack('<QI',600*blocksize,1200))
 for i in range(1200):
  block=i%600 if i<600 else rng.randrange(600);at=rng.randrange(blocksize);length=min([1,15,4096,65537,262145][i%5],600*blocksize-block*blocksize-at)
  offset=block*blocksize+at;data=b''.join(entries[f'romfs/blocks/{b:06d}.bin']for b in range(block,(offset+length+blocksize-1)//blocksize))[at:at+length]
  assert len(data)==length;f.write(struct.pack('<QI',offset,length));f.write(data)
for blocks in [0,1,2]:
 result=subprocess.run([str(exe),'paksamples',str(big/'assets.pak'),str(samples)],cwd=big,env={**os.environ,'CATHERINE_ASSET_DECODER':str(blocks)},capture_output=True,text=True,check=True);print(blocks,result.stdout.strip(),flush=True);rows.append(dict(blocks=blocks,test='eviction',output=result.stdout))
(o/'reader-validation.json').write_text(json.dumps(rows,indent=2))

reference=small/"romfs-reference.bin";original=(small/"assets.pak").read_bytes()
# A harmless byte after the final Deflate stream is accepted by the original ZIP reader.
with zipfile.ZipFile(small/'assets.pak')as z:
 infos=z.infolist();last=infos[-1];assert last.filename=='catherine-pak.manifest';header=last.header_offset;name,extra=struct.unpack_from('<HH',original,header+26);end=header+30+name+extra+last.compress_size;central=z.start_dir
padded=bytearray(original[:end]+b'\0'+original[end:]);struct.pack_into('<I',padded,header+18,last.compress_size+1);at=central+1
while padded[at:at+4]==b'PK\x01\x02':
 name,extra,comment=struct.unpack_from('<HHH',padded,at+28);filename=padded[at+46:at+46+name].decode()
 if filename==last.filename:struct.pack_into('<I',padded,at+20,last.compress_size+1)
 at+=46+name+extra+comment
assert padded[at:at+4]==b'PK\x05\x06';struct.pack_into('<I',padded,at+16,central+1);fallback=o/'fallback.pak';fallback.write_bytes(padded)
for mode in [1,2]:
 result=subprocess.run([str(exe),'pakfallback',str(fallback),str(reference)],cwd=o,env={**os.environ,'CATHERINE_ASSET_DECODER':str(mode)},capture_output=True,text=True,check=True);print(mode,result.stdout.strip(),flush=True);rows.append(dict(test='legacy-padding-fallback',mode=mode,output=result.stdout))
# Corrupt one module's payload while retaining its expected CRC and manifest.
with zipfile.ZipFile(small/'assets.pak')as z:info=z.getinfo('main.image')
name,extra=struct.unpack_from('<HH',original,info.header_offset+26);at=info.header_offset+30+name+extra+info.compress_size//2;bad=bytearray(original);bad[at]^=0x80;corrupt=o/'corrupt.pak';corrupt.write_bytes(bad)
for mode in [0,1,2]:
 result=subprocess.run([str(exe),'pakbadmodule',str(corrupt),str(reference)],cwd=o,env={**os.environ,'CATHERINE_ASSET_DECODER':str(mode)},capture_output=True,text=True,check=True);print(mode,'corrupt module rejected',flush=True);rows.append(dict(test='CRC corruption rejected',mode=mode,passed=True))
(o/'validation.json').write_text(json.dumps(rows,indent=2))
