"""Portable decoder/CRC equivalence with automatic, AVX and generic CPU dispatch."""
from pathlib import Path
import concurrent.futures,json,os,random,struct,subprocess,sys,zlib
r=Path(__file__).resolve().parents[2];o=r/'Build/asset-decoder-cpu-tests';o.mkdir(exist_ok=True)
v=r/'Source/imports/base/third_party/libdeflate';mini=r/'Source/imports/base/third_party/miniz'
windows=sys.platform=='win32';m=json.loads((r/'Source/build-manifest.json').read_text());cpp=m['linker']if windows else'clang++';cc=str(Path(cpp).with_name('clang.exe'))if windows else'clang'
sources=[v/x for x in ['lib/deflate_decompress.c','lib/crc32.c','lib/utils.c','lib/x86/cpu_features.c','lib/arm/cpu_features.c']]+[mini/x for x in ['miniz.c','miniz_tinfl.c','miniz_zip.c']]
flags=['-O2','-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-DTEST_SUPPORT__DO_NOT_USE','-DMINIZ_NO_ZLIB_APIS','-DMINIZ_NO_DEFLATE_APIS','-DMINIZ_NO_STDIO','-D_CRT_SECURE_NO_WARNINGS']
if windows:flags+=['-Dstrtok_r=strtok_s','-Dstrdup=_strdup']
def compile_one(source):
 name=str(source.relative_to(v)if source.is_relative_to(v)else source.relative_to(mini)).replace('/','-').replace('\\','-');obj=o/(name+('.obj'if windows else'.o'))
 subprocess.run([cc,'-std=c11',*flags,'-I'+str(v),'-I'+str(mini),'-c',str(source),'-o',str(obj)],check=True);return str(obj)
with concurrent.futures.ThreadPoolExecutor(max_workers=4)as pool:objects=list(pool.map(compile_one,sources))
exe=o/('check.exe'if windows else'check-linux');subprocess.run([cpp,'-std=c++20',*flags,'-I'+str(v),'-I'+str(mini),str(r/'Source/tests/native-renderer/validate_asset_decoder.cpp'),*objects,'-o',str(exe)],check=True)
randomizer=random.Random(137);payload=[]
for i,n in enumerate([1,2,3,7,15,16,17,31,32,33,63,64,65,127,255,256,257,4095,4096,4097,65535,65536,65537,262143,262144,262145]):
 for kind in range(3):
  data=bytes(n)if kind==0 else randomizer.randbytes(n)if kind==1 else(bytes(range(256))*((n+255)//256))[:n]
  compressor=zlib.compressobj([1,6,9][i%3],zlib.DEFLATED,-15);encoded=compressor.compress(data)+compressor.flush();payload.append(struct.pack('<III',len(encoded),len(data),zlib.crc32(data))+encoded)
fixture=o/'streams.bin';fixture.write_bytes(struct.pack('<I',len(payload))+b''.join(payload));rows=[]
for name,disabled in [('auto',''),('avx','avx2,bmi2,avx512bw,avx512vl,vpclmulqdq,avx512_vnni,avx_vnni'),('generic','sse2,pclmulqdq,avx,avx2,bmi2,avx512bw,avx512vl,vpclmulqdq,avx512_vnni,avx_vnni')]:
 result=subprocess.run([str(exe),str(fixture)],env={**os.environ,'LIBDEFLATE_DISABLE_CPU_FEATURES':disabled},capture_output=True,text=True,check=True,timeout=30);print(name,result.stdout.strip(),flush=True);rows.append(dict(profile=name,output=result.stdout))
(o/('windows.json'if windows else'linux.json')).write_text(json.dumps(rows,indent=2))
