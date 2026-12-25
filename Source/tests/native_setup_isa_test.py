"""CPU audit must distinguish guarded runtime kernels from project leaks."""
from pathlib import Path
import sys,struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from native_setup_isa import guarded_setup_kernel,guarded_gc_kernel
from spirv_jump_table import verified_table_size, inside_table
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

# A two-entry SPIRV-Tools switch followed by another plausible image RVA.
def switch_size(guard, targets=(0x1000,0x1003,0x1005), available=12):
    code=bytes.fromhex(guard+"4898488d15") + struct.pack("<i", -0x100e)
    code+=bytes.fromhex("8b8c82")+struct.pack("<I",0x101b)+bytes.fromhex("4803caffe1c3")
    return verified_table_size(code,0x1000,0,available,lambda rva,n:struct.pack("<3I",*targets)[:n])
assert switch_size("83f8017715")==8
assert switch_size("83f9017715")==0  # different register
assert switch_size("83f8017615")==0  # different conditional branch
assert switch_size("83f8017715",available=4)==0
assert switch_size("83f8017715",targets=(0x1000,0x1100,0x1003))==0
assert inside_table(0x101d,6,0x101b,8)
assert not inside_table(0x101e,6,0x101b,8)
print('PASS guarded runtime kernels and bounded SPIRV-Tools jump tables')

# Hoisted image base, guarded six-entry table. Reject base clobbering.
def hoisted_size(clobber=False):
    code=bytes.fromhex("4c8d0d")+struct.pack("<i",-(0x1000+7))
    code+=bytes.fromhex("4589c9" if clobber else "0f1f00")
    code+=bytes.fromhex("8b481c83c10583f905770d418b9489")+struct.pack("<I",0x1023)
    code+=bytes.fromhex("4903d1ffe2c3")
    assert len(code)==0x23
    return verified_table_size(code,0x1000,0,24,lambda rva,n:struct.pack("<6I",*([0x1000]*6))[:n])
assert hoisted_size()==24
assert hoisted_size(True)==0
