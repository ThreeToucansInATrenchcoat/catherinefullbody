"""List instructions outside the compatible CPU baseline in PE executable code.

Runtime libraries can contain CPUID-dispatched kernels. Those are reported by
symbol, rather than treating their presence as an unconditional requirement.
"""
from pathlib import Path
import argparse,bisect,collections,hashlib,json,re,struct
import capstone,pefile
from asset_decoder_isa import guarded_asset_kernel
from skin_kernel_isa import guarded_skin_kernel
from native_setup_isa import guarded_setup_kernel, guarded_gc_kernel
from capstone.x86_const import X86_GRP_AVX2,X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA,X86_GRP_FMA4,X86_GRP_XOP

p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--report',type=Path,required=True);p.add_argument('--allow-avx',action='store_true');p.add_argument('--allow-dispatched-avx2',action='store_true',help='allow AVX2 only in the dedicated runtime-dispatched kernel object');p.add_argument('--allow-dispatched-fma',action='store_true',help='allow FMA only in the CPU/OS-guarded skin/morph kernel functions');p.add_argument("--allow-dispatched-assets",action="store_true",help="allow only the pinned libdeflate CPUID-dispatched kernels");a=p.parse_args()
if a.allow_dispatched_assets and not a.allow_avx:p.error('--allow-dispatched-assets requires --allow-avx')
if a.allow_dispatched_avx2 and not a.allow_avx:p.error('--allow-dispatched-avx2 requires --allow-avx')
if a.allow_dispatched_fma and not a.allow_avx:p.error('--allow-dispatched-fma requires --allow-avx')
pe=pefile.PE(str(a.exe));symbols={};origins={};isa_available=None
mapping=a.exe.with_suffix('.map')
if mapping.exists():
 for line in mapping.read_text(errors='replace').splitlines():
  m=re.match(r'\s*0001:[0-9a-f]+\s+(\S+)\s+([0-9a-f]{12,16})\s+(?:f\s+)?(.*)',line,re.I)
  if m:
   address=int(m[2],16);symbols.setdefault(address,m[1]);origins.setdefault(address,m[3].strip())
  isa=re.match(r'\s*[0-9a-f]+:[0-9a-f]+\s+__isa_available\s+([0-9a-f]{12,16})\s',line,re.I)
  if isa:isa_available=int(isa[1],16)
addresses=sorted(symbols)

def jump_table(start):
 # MSVC places image-relative switch targets after a function in .text. At some
 # image layouts they decode as newer instructions (XOP vprotd, FMA). Verify the
 # image-base load, indexed dispatch and every target; return the verified size.
 i=bisect.bisect_left(addresses,start);end=addresses[i+1]if i+1<len(addresses)else start
 while i>=0 and symbols[addresses[i]].startswith('$LN'):i-=1
 if i<0:return 0
 fn=addresses[i];image=pe.OPTIONAL_HEADER.ImageBase
 if origins[fn]!=origins[start] or start-fn>65536 or start%4:return 0
 code=pe.get_data(fn-image,start-fn)
 # mov r32,[base+index*4+table]; add r64,base (either operand order); jmp r64
 dispatch=re.search(rb'\x8b[\x84\x8c\x94][\x80-\xbf]'+re.escape(struct.pack('<I',start-image))+rb'[\x48\x49\x4c\x4d]\x03.(?:\x41)?\xff[\xe0-\xe7]',code,re.S)
 if not dispatch:return 0
 loads=re.finditer(rb'(?=[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d](.{4}))',code[:dispatch.start()],re.S)
 if not any(fn+m.start()+7+struct.unpack('<i',m[1])[0]==image for m in loads):return 0
 size=0
 for target,in struct.iter_unpack('<I',pe.get_data(start-image,(end-start)&~3)):
  if not fn<=image+target<start:break
  size+=4
 return size

tables={s:size for s in addresses if origins[s].startswith('SPIRV-Tools:') and symbols[s].startswith('$LN') and (size:=jump_table(s))}
dis=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64);dis.skipdata=True
details=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64);details.detail=True
new_groups={X86_GRP_AVX2,X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA,X86_GRP_FMA4,X86_GRP_XOP}
def newer_vector(mnemonic,encoded):
 if not a.allow_avx:return True
 # Some Capstone FMA encodings have no feature group. Check the mnemonic too.
 if mnemonic.startswith(('vfm','vfnm'))or encoded[0]==0x62:return True
 instruction=next(details.disasm(encoded,0,count=1))
 return bool(new_groups.intersection(instruction.groups))
if a.allow_avx:
 assert not newer_vector('vaddps',bytes.fromhex('c5fc58c0'))
 assert not newer_vector('vpxor',bytes.fromhex('c5f9efc0'))
 assert newer_vector('vpxor',bytes.fromhex('c5fdefc0'))
 assert newer_vector('vfmadd132ps',bytes.fromhex('c4e27998c0'))
found=collections.defaultdict(collections.Counter);examples={};forbidden_dispatch=set();non_fma=set();evex_functions=set();locations=collections.defaultdict(list);total=skipped=0
# REP BSF (decoded as TZCNT) is also valid on older CPUs when its input is
# nonzero; Clang uses it for ctz with an undefined zero case on this baseline.
extra={'andn','bextr','blsi','blsmsk','blsr','bzhi','mulx','pdep','pext','rorx','sarx','shlx','shrx','lzcnt'}
for section in pe.sections:
 if not section.Characteristics&0x20000000:continue
 data=section.get_data();base=pe.OPTIONAL_HEADER.ImageBase+section.VirtualAddress
 for address,size,mnemonic,operands in dis.disasm_lite(data,base):
  total+=1;skipped+=mnemonic=='.byte'
  if not(mnemonic.startswith('v')and mnemonic not in {'verr','verw'})and mnemonic not in extra and 'pclmul'not in mnemonic:continue
  if mnemonic not in extra and 'pclmul'not in mnemonic and not newer_vector(mnemonic,data[address-base:address-base+size]):continue
  index=bisect.bisect_right(addresses,address)-1
  start=addresses[index] if index>=0 else address
  if address<start+tables.get(start,0):continue
  symbol=(symbols[start]+'#'+hex(start))if index>=0 else hex(address)
  encoded=data[address-base:address-base+size]
  if encoded[0]==0x62:evex_functions.add(symbol)
  if not mnemonic.startswith(('vfm','vfnm')):non_fma.add(symbol)
  if mnemonic in extra or 'pclmul'in mnemonic or mnemonic.startswith(('vfm','vfnm'))or encoded[0]==0x62:forbidden_dispatch.add(symbol)
  elif mnemonic.startswith('v'):
   instruction=next(details.disasm(encoded,0,count=1))
   if {X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA,X86_GRP_FMA4,X86_GRP_XOP}.intersection(instruction.groups):forbidden_dispatch.add(symbol)
  locations[symbol].append(address)
  found[symbol][mnemonic]+=1;examples.setdefault(symbol,dict(address=hex(address),instruction=mnemonic+' '+operands))
functions={key:dict(symbol=key.rsplit('#',1)[0],instructions=dict(counts),example=examples[key],origin=origins.get(int(key.rsplit('#',1)[1],16),'') if '#'in key else '')for key,counts in sorted(found.items())}
project=[name for name,value in functions.items()if not value['origin'].lower().startswith(('libcmt:','libcpmt:','libucrt:','libvcruntime:'))]
dispatched=[]
if a.allow_dispatched_avx2:
 dispatched=[name for name in project if name not in forbidden_dispatch and functions[name]['origin'].lower().endswith('265-cpu_avx2.obj')]
 project=[name for name in project if name not in dispatched]
assets=[]
if a.allow_dispatched_assets:
 assets=[name for name in project if guarded_asset_kernel(functions[name]['symbol'],functions[name]['instructions'],functions[name]['origin'])]
 project=[name for name in project if name not in assets]
fma=[]
if a.allow_dispatched_fma:
 stems=('?run_cpu_morph_fast@','?skin_dot@','?run_cpu_skin@','?$run_cpu_skin_fused_original@','?$run_cpu_skin_fused_repeated@','?$run_cpu_skin_fused@','?$run_cpu_skin_compact_preserved@')
 fma=[name for name in project if name not in non_fma and name not in evex_functions and
      functions[name]['origin'].lower().endswith('210-written-candidate.obj') and
      '@replay@nvn@nx@@'in functions[name]['symbol'] and any(stem in functions[name]['symbol'] for stem in stems)]
 project=[name for name in project if name not in fma]
skin=[]
if a.allow_dispatched_fma:
 skin=[name for name in project if guarded_skin_kernel(functions[name]['symbol'],functions[name]['instructions'],functions[name]['origin'],too_new=name in evex_functions) and
       (name not in non_fma or a.allow_dispatched_avx2)]
 project=[name for name in project if name not in skin]
setup=[]
for key in project:
 f=functions[key]
 accepted=guarded_setup_kernel(f['symbol'],f['instructions'],f['origin'],evex=key in evex_functions)
 if not accepted and '#' in key:
  start=int(key.rsplit('#',1)[1],16);i=bisect.bisect_right(addresses,start);end=addresses[i]if i<len(addresses)else start
  offset=pe.get_offset_from_rva(start-pe.OPTIONAL_HEADER.ImageBase)
  accepted=guarded_gc_kernel(f['symbol'],f['instructions'],f['origin'],pe.__data__[offset:offset+end-start],start,locations[key],isa_available)
 if accepted:setup.append(key)
project=[name for name in project if name not in setup]
report=dict(passed=not project,verified_jump_tables=[hex(x) for x in sorted(tables)],dispatched_setup_runtime_functions=setup,dispatched_avx2_functions=dispatched,dispatched_asset_decoder_functions=assets,dispatched_fma_functions=fma,dispatched_skin_helpers=skin,cpu_baseline='x86-64-v2 + AVX'if a.allow_avx else 'x86-64-v2',exe=str(a.exe.resolve()),exe_sha256=hashlib.sha256(a.exe.read_bytes()).hexdigest(),decoded_instructions=total,skipped_bytes=skipped,functions=functions,project_functions_with_newer_instructions=project)
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2))
print(json.dumps(dict(decoded=total,runtime_dispatch_functions=len(found)-len(project),project_functions=project,report=str(a.report))),flush=True)
raise SystemExit(bool(project))
