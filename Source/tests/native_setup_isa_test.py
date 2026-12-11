"""CPU audit must distinguish guarded runtime kernels from project leaks."""
from pathlib import Path
import sys,struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from native_setup_isa import guarded_setup_kernel,guarded_gc_kernel
from skin_kernel_isa import guarded_skin_kernel
origin='zlibstatic:chunkset_avx512.c.obj'
assert guarded_setup_kernel('inflate_fast_avx512',{'bzhi':3},origin)
assert not guarded_setup_kernel('inflate_fast_avx512',{'vfmadd132ps':1},origin)
assert not guarded_setup_kernel('inflate_fast_avx512',{'bzhi':1},'210-written-candidate.obj')
assert not guarded_setup_kernel('public_decompress',{'bzhi':1},origin)
assert not guarded_setup_kernel('inflate_fast_avx2',{'vmovdqu8':1},'zlibstatic:chunkset_avx2.c.obj',evex=True)
# Actual x86 code bytes: cmp [__isa_available],6; jl fallback; VPMinUQ.
start=0x1000;isa=0x2000;name='?GetPromotedBytes@GCHeap@WKS@@UEAA_KH@Z';gc='Runtime.WorkstationGC:gcwks.cpp.obj'
code=bytes.fromhex('833d')+struct.pack('<i',isa-(start+7))+bytes.fromhex('067c0662f2fd083bccc3')
assert guarded_gc_kernel(name,{'vpminuq':1},gc,code,start,[start+9],isa)
for bad,where in [(code.replace(bytes.fromhex('067c'),bytes.fromhex('057c')),isa),(code,isa+1),(code.replace(bytes.fromhex('7c06'),bytes.fromhex('7d06')),isa)]:
 assert not guarded_gc_kernel(name,{'vpminuq':1},gc,bad,start,[start+9],where)
assert not guarded_gc_kernel(name,{'vpminuq':1},'210-written-candidate.obj',code,start,[start+9],isa)
assert not guarded_gc_kernel(name,{'vpminuq':1,'vfmadd132ps':1},gc,code,start,[start+9],isa)
# A callee-saved register may hold the flag, as in the actual pinned GC.
load=bytes.fromhex('448b25')+struct.pack('<i',isa-(start+7))
register=load+bytes.fromhex('4183fc067c0662f2fd083bccc3')
assert guarded_gc_kernel(name,{'vpminuq':1},gc,register,start,[start+13],isa)
assert not guarded_gc_kernel(name,{'vpminuq':1},gc,register,start,[start+13],isa+1)
print('PASS guarded runtime origins/instructions and binary ISA guards; missing/wrong guards rejected')
