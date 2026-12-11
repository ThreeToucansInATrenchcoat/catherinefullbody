"""Audit ELF function instructions against the AVX baseline and guarded kernels."""
from pathlib import Path
import argparse, collections, hashlib, json, struct
import capstone
from asset_decoder_isa import guarded_asset_kernel
from skin_kernel_isa import guarded_skin_kernel
from capstone.x86_const import X86_GRP_AVX2,X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA,X86_GRP_FMA4,X86_GRP_XOP

p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--report',type=Path,required=True);p.add_argument("--allow-dispatched-assets",action="store_true");a=p.parse_args()
data=a.exe.read_bytes();assert data[:6]==b'\x7fELF\x02\x01','Expected little-endian ELF64'
header=struct.unpack_from('<16sHHIQQQIHHHHHH',data)
assert header[2]==62,'Expected x86-64'
sections=[struct.unpack_from('<IIQQQQIIQQ',data,header[6]+i*header[11]) for i in range(header[12])]
functions={}
for section in sections:
    if section[1]!=2:continue
    strings=sections[section[6]];names=data[strings[4]:strings[4]+strings[5]]
    for at in range(section[4],section[4]+section[5],section[9]):
        name,info,other,index,address,size=struct.unpack_from('<IBBHQQ',data,at)
        if info&15!=2 or not size or not 0<index<len(sections):continue
        code=sections[index]
        if not code[2]&4:continue
        symbol=names[name:names.find(b'\0',name)].decode()
        functions.setdefault((address,size),(symbol,code[4]+address-code[3]))
assert functions,'ELF must retain its function symbol table'
dis=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64);dis.skipdata=True
detail=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64);detail.detail=True
new_groups={X86_GRP_AVX2,X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA,X86_GRP_FMA4,X86_GRP_XOP}
extra={'andn','bextr','blsi','blsmsk','blsr','bzhi','mulx','pdep','pext','rorx','sarx','shlx','shrx','lzcnt'}
found={};forbidden=[];decoded=0
for (address,size),(name,offset) in functions.items():
    counts=collections.Counter();non_fma=False;too_new=False
    code=data[offset:offset+size]
    for at,length,mnemonic,operands in dis.disasm_lite(code,address):
        decoded+=1
        if mnemonic not in extra and 'pclmul'not in mnemonic and not mnemonic.startswith('v'):continue
        encoded=code[at-address:at-address+length]
        ins=next(detail.disasm(encoded,at,count=1),None)
        if ins is None:continue
        if mnemonic not in extra and 'pclmul'not in mnemonic and not (new_groups.intersection(ins.groups) or mnemonic.startswith(('vfm','vfnm')) or encoded[0]==0x62):continue
        counts[mnemonic]+=1
        non_fma|=not mnemonic.startswith(('vfm','vfnm'))
        too_new|=mnemonic in extra or bool({X86_GRP_AVX512,X86_GRP_F16C,X86_GRP_FMA4,X86_GRP_XOP}.intersection(ins.groups)) or encoded[0]==0x62
    if not counts:continue
    avx2=name.startswith('cpu_avx2_') and not too_new and not any(k.startswith(('vfm','vfnm')) for k in counts)
    stems=('run_cpu_morph','skin_dot','run_cpu_skin')
    fma=not too_new and not non_fma and '6replay' in name and any(stem in name for stem in stems)
    asset=a.allow_dispatched_assets and guarded_asset_kernel(name,counts)
    skin=guarded_skin_kernel(name,counts,too_new=too_new)
    accepted=avx2 or fma or asset or skin
    found[name]=dict(instructions=dict(counts),guarded=accepted)
    if not accepted:forbidden.append(name)
report=dict(passed=not forbidden,cpu_baseline='x86-64-v2 + AVX',exe=str(a.exe),exe_sha256=hashlib.sha256(data).hexdigest(),
            decoded_instructions=decoded,functions_with_newer_instructions=found,unexpected_functions=forbidden)
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2))
print(json.dumps(dict(passed=not forbidden,decoded_instructions=decoded,unexpected_functions=forbidden,report=str(a.report))),flush=True)
raise SystemExit(bool(forbidden))
