"""Narrow audit rules for the pinned NativeAOT 10.0.14 installer runtime.

zlib-ng 2.2.5 selects these routines through its CPU/OS checked functable:
https://github.com/dotnet/runtime/blob/v10.0.14/src/native/external/zlib-ng/functable.c
The GC's compiler-generated vector loops have a separate binary-verified
__isa_available >= 6 guard. No project or public decoder entry is exempted.
"""
import capstone
from capstone.x86_const import X86_OP_MEM, X86_OP_IMM, X86_REG_RIP, X86_OP_REG

_ZLIB = {
 'CHUNKCOPY': {'chunkset_avx2.c.obj','chunkset_avx512.c.obj'},
 'adler32_avx512_vnni': {'adler32_avx512_vnni.c.obj'},
 'adler32_fold_copy_avx512_vnni': {'adler32_avx512_vnni.c.obj'},
 'adler32_fold_copy_impl': {'adler32_avx2.c.obj','adler32_avx512.c.obj','adler32_avx512_vnni.c.obj'},
 'chunkmemset_avx2': {'chunkset_avx2.c.obj'},
 'chunkmemset_avx512': {'chunkset_avx512.c.obj'},
 'compare256_avx2_static': {'compare256_avx2.c.obj'},
 'crc32_fold_pclmulqdq': {'crc32_pclmulqdq.c.obj'},
 'crc32_fold_pclmulqdq_copy': {'crc32_pclmulqdq.c.obj'},
 'crc32_fold_pclmulqdq_final': {'crc32_pclmulqdq.c.obj'},
 'crc32_fold_vpclmulqdq': {'crc32_vpclmulqdq.c.obj'},
 'crc32_fold_vpclmulqdq_copy': {'crc32_vpclmulqdq.c.obj'},
 'crc32_fold_vpclmulqdq_final': {'crc32_vpclmulqdq.c.obj'},
 'crc32_pclmulqdq': {'crc32_pclmulqdq.c.obj'},
 'crc32_vpclmulqdq': {'crc32_vpclmulqdq.c.obj'},
 'fold_16_vpclmulqdq_copy': {'crc32_vpclmulqdq.c.obj'},
 'inflate_fast_avx2': {'chunkset_avx2.c.obj'},
 'inflate_fast_avx512': {'chunkset_avx512.c.obj'},
 'longest_match_avx2': {'compare256_avx2.c.obj'},
 'longest_match_slow_avx2': {'compare256_avx2.c.obj'},
 'slide_hash_avx2': {'slide_hash_avx2.c.obj'},
}
_OPS = set('bzhi shrx shlx pclmulqdq vpclmulqdq vmovd vmovdqu8 vmovdqu32 vpxord vpsadbw vpaddd vpdpbusd vpermd vextracti128 vpslld vextracti64x4 vpbroadcastw vpmaddubsw vpmaddwd vpbroadcastd vpbroadcastq vpaddb vpshufb vinserti128 vpcmpleb vpcmpeqb vpmovmskb vinserti32x4 vpternlogd vextracti32x4 vxorps vpternlogq vpsubusw'.split())

def guarded_setup_kernel(name, instructions, origin, *, evex=False):
 if not instructions or ':' not in origin:return False
 library,obj=origin.lower().split(':',1)
 if library!='zlibstatic' or obj not in _ZLIB.get(name,set()):return False
 if obj.endswith('_avx2.c.obj') and evex:return False
 if obj=='crc32_pclmulqdq.c.obj':return set(instructions)<={'pclmulqdq'}
 return set(instructions)<=_OPS

_GC = {'?GetPromotedBytes@GCHeap@WKS@@UEAA_KH@Z',
       '?mark_phase@gc_heap@WKS@@CAXH@Z',
       '?process_mark_overflow@gc_heap@WKS@@CAHH@Z'}

def guarded_gc_kernel(name,instructions,origin,code,start,sites,isa_available):
 if name not in _GC or origin.lower()!='runtime.workstationgc:gcwks.cpp.obj':return False
 if not instructions or set(instructions)!={'vpminuq'} or not sites or isa_available is None:return False
 dis=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64);dis.detail=True;dis.skipdata=True
 previous=None;regions=[];isa_registers=set();previous_is_isa=False
 def reg_name(reg):
  name=dis.reg_name(reg)
  return {'ebx':'rbx','edi':'rdi','esi':'rsi','ebp':'rbp'}.get(name,name[:-1] if name.startswith('r') and name.endswith('d') else name)
 for ins in dis.disasm(code,start):
  if previous and previous_is_isa and ins.mnemonic=='jl' and ins.operands[0].type==X86_OP_IMM:
   end=ins.operands[0].imm
   if ins.address+ins.size<end:regions.append((ins.address+ins.size,end))
  ops=ins.operands if ins.id else []
  def isa_memory(op):return op.type==X86_OP_MEM and op.mem.base==X86_REG_RIP and ins.address+ins.size+op.mem.disp==isa_available
  previous_is_isa=(ins.mnemonic=='cmp' and len(ops)==2 and ops[1].type==X86_OP_IMM and ops[1].imm==6 and
                   (isa_memory(ops[0]) or ops[0].type==X86_OP_REG and reg_name(ops[0].reg) in isa_registers))
  if ins.id:
   for reg in ins.regs_access()[1]:isa_registers.discard(reg_name(reg))
  if ins.mnemonic=='mov' and len(ops)==2 and ops[0].type==X86_OP_REG and isa_memory(ops[1]):
   reg=reg_name(ops[0].reg)
   if reg in {'r12','r13','r14','r15','rbx','rdi','rsi','rbp'}:isa_registers.add(reg)
  previous=ins
 return all(any(begin<=site<end for begin,end in regions)for site in sites)
