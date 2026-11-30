"""List instructions outside the compatible CPU baseline in PE executable code.

Runtime libraries can contain CPUID-dispatched kernels. Those are reported by
symbol, rather than treating their presence as an unconditional requirement.
"""
from pathlib import Path
import argparse,bisect,collections,hashlib,json,re
import capstone,pefile
from capstone.x86_const import X86_GRP_AVX2,X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA,X86_GRP_FMA4,X86_GRP_XOP

p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--report',type=Path,required=True);p.add_argument('--allow-avx',action='store_true');a=p.parse_args()
pe=pefile.PE(str(a.exe));symbols={};origins={}
mapping=a.exe.with_suffix('.map')
if mapping.exists():
 for line in mapping.read_text(errors='replace').splitlines():
  m=re.match(r'\s*0001:[0-9a-f]+\s+(\S+)\s+([0-9a-f]{12,16})\s+(?:f\s+)?(.*)',line,re.I)
  if m:symbols.setdefault(int(m[2],16),m[1]);origins.setdefault(m[1],m[3].strip())
addresses=sorted(symbols)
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
found=collections.defaultdict(collections.Counter);examples={};total=skipped=0
# REP BSF (decoded as TZCNT) is also valid on older CPUs when its input is
# nonzero; Clang uses it for ctz with an undefined zero case on this baseline.
extra={'andn','bextr','blsi','blsmsk','blsr','bzhi','mulx','pdep','pext','rorx','sarx','shlx','shrx','lzcnt'}
for section in pe.sections:
 if not section.Characteristics&0x20000000:continue
 data=section.get_data();base=pe.OPTIONAL_HEADER.ImageBase+section.VirtualAddress
 for address,size,mnemonic,operands in dis.disasm_lite(data,base):
  total+=1;skipped+=mnemonic=='.byte'
  if not(mnemonic.startswith('v')and mnemonic not in {'verr','verw'})and mnemonic not in extra:continue
  if mnemonic not in extra and not newer_vector(mnemonic,data[address-base:address-base+size]):continue
  index=bisect.bisect_right(addresses,address)-1
  symbol=symbols[addresses[index]]if index>=0 else hex(address)
  found[symbol][mnemonic]+=1;examples.setdefault(symbol,dict(address=hex(address),instruction=mnemonic+' '+operands))
functions={name:dict(instructions=dict(counts),example=examples[name],origin=origins.get(name,''))for name,counts in sorted(found.items())}
project=[name for name,value in functions.items()if not value['origin'].lower().startswith(('libcmt:','libcpmt:','libucrt:','libvcruntime:'))]
report=dict(passed=not project,cpu_baseline='x86-64-v2 + AVX'if a.allow_avx else 'x86-64-v2',exe=str(a.exe.resolve()),exe_sha256=hashlib.sha256(a.exe.read_bytes()).hexdigest(),decoded_instructions=total,skipped_bytes=skipped,functions=functions,project_functions_with_newer_instructions=project)
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2))
print(json.dumps(dict(decoded=total,runtime_dispatch_functions=len(found)-len(project),project_functions=project,report=str(a.report))),flush=True)
raise SystemExit(bool(project))
