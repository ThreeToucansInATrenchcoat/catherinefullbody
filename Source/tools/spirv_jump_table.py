"""Recognize bounded MSVC switch tables embedded in SPIRV-Tools code."""
import struct
from collections import deque

import capstone
from capstone.x86_const import X86_OP_REG, X86_OP_IMM, X86_OP_MEM, X86_REG_RIP


def inside_table(address, size, start, length):
    return start <= address and address + size <= start + length


def low32(name):
    # Convert rax/rsi and r8-r15 to their 32-bit register names.
    return name + "d" if name[1:].isdigit() else "e" + name[1:]


def verified_table_size(code, fn, image, available, read):
    """Only exempt a directly indexed table whose complete extent is proven."""
    table = fn + len(code)
    rva = table - image
    if available < 8 or struct.pack("<I", rva) not in code:
        return 0
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    decoder.detail = True
    recent = deque(maxlen=16)
    for ins in decoder.disasm(code, fn):
        recent.append(ins)
        if ins.mnemonic != "jmp" or len(recent) < 6:
            continue
        seq = list(recent)
        # MSVC also hoists the image-base LEA above the index calculation.
        # Accept that layout only while the base remains live and the guarded
        # load/add/jump sequence stays intact in this basic block.
        if [i.mnemonic for i in seq[-3:]]==["mov","add","jmp"] and seq[-5].mnemonic=="cmp" and seq[-4].mnemonic=="ja":
            slot=seq[-3].operands[1]
            if slot.type==X86_OP_MEM:
                for at in range(len(seq)-6,-1,-1):
                    candidate=seq[at]
                    if candidate.mnemonic!="lea" or candidate.operands[0].reg!=slot.mem.base:continue
                    base_name=decoder.reg_name(slot.mem.base)
                    aliases={base_name,low32(base_name)}
                    middle=seq[at+1:-5]
                    if any(i.group(capstone.CS_GRP_JUMP) or i.group(capstone.CS_GRP_CALL) or
                           aliases.intersection(decoder.reg_name(r) for r in i.regs_access()[1]) for i in middle):break
                    seq=seq[-5:-3]+[candidate]+seq[-3:]
                    break
        lea, load, add, jump = seq[-4:]
        if (lea.mnemonic, load.mnemonic, add.mnemonic) != ("lea", "mov", "add"):
            continue
        base, origin = lea.operands
        dest, slot = load.operands
        if (base.size != 8 or origin.type != X86_OP_MEM or origin.mem.base != X86_REG_RIP or
                lea.address + lea.size + origin.mem.disp != image or
                dest.type != X86_OP_REG or dest.size != 4 or slot.type != X86_OP_MEM or
                slot.mem.base != base.reg or slot.mem.scale != 4 or slot.mem.disp != rva):
            continue
        target = jump.operands[0]
        if (target.type != X86_OP_REG or target.reg == base.reg or
                low32(decoder.reg_name(target.reg)) != decoder.reg_name(dest.reg) or
                [op.reg for op in add.operands if op.type == X86_OP_REG] != [target.reg, base.reg]):
            continue
        # cmp index, maximum / ja default / optional sign extension or unrelated move.
        index = decoder.reg_name(slot.mem.index)
        if not index or slot.mem.index == base.reg:
            continue
        checked = low32(index)
        if seq[-5].mnemonic != "ja":
            if len(seq) < 7:
                continue
            move = seq.pop(-5)
            if move.mnemonic == "cdqe" and index == "rax":
                pass
            elif move.mnemonic in ("mov", "movsxd") and move.operands[0].type == X86_OP_REG:
                dst, src = move.operands
                if dst.size not in (4, 8):
                    continue
                if decoder.reg_name(dst.reg) in (index, checked):
                    if src.type != X86_OP_REG or src.size != 4:
                        continue
                    checked = decoder.reg_name(src.reg)
            else:
                continue
        cmp, branch = seq[-6:-4]
        if (cmp.mnemonic != "cmp" or branch.mnemonic != "ja" or
                not jump.address + jump.size <= branch.operands[0].imm < table):
            continue
        reg, limit = cmp.operands
        if reg.type != X86_OP_REG or decoder.reg_name(reg.reg) != checked or limit.type != X86_OP_IMM:
            continue
        size = 4 * (limit.imm + 1)
        if not 8 <= size <= available:
            continue
        data = read(rva, size)
        if len(data) == size and all(fn <= image + t < table for t, in struct.iter_unpack("<I", data)):
            return size
    return 0
