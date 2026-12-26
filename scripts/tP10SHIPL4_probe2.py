#!/usr/bin/env python3
"""tP10SHIPL4 probe 2: (a) all READS of [reg+0x5d] (order-state consumers,
esp. the state-7 march consumer); (b) writers of [win+0x4e42]; (c) the
kind-6 ghost stamp context 0x1d3a0..0x1d420; (d) msg 0x320 consumer."""
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
code = D.rt(CODE_LO, CODE_HI - CODE_LO)
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def disasm(lo, hi, limit=500):
    out = []
    for ins in md.disasm(D.rt(lo, hi - lo), lo):
        out.append(f"  {ins.address:05x}  {ins.bytes.hex():<10} "
                   f"{ins.mnemonic} {ins.op_str}")
        if len(out) >= limit:
            break
    return out


print("== every instruction mentioning [reg+0x5d] (byte/dword disp8/disp32) ==")
i = 0
seen = []
while i < len(code) - 8:
    b = code[i]
    hit = False
    if b in (0x80, 0x81, 0x82, 0x83, 0x38, 0x39, 0x3a, 0x3b, 0x88, 0x89,
             0xfe, 0xff, 0xc6, 0xc7):
        modrm = code[i + 1]
        mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
        if mod == 1 and rm != 4 and code[i + 2] == 0x5d:
            hit = True
        elif mod == 2 and rm != 4 and code[i + 2:i + 6] == b"\x5d\x00\x00\x00":
            hit = True
    if hit:
        va = CODE_LO + i
        ins = next(md.disasm(D.rt(va, 14), va), None)
        if ins:
            seen.append((va, f"  {va:05x}  {ins.bytes.hex():<12} {ins.mnemonic} {ins.op_str}"))
    i += 1
for va, line in seen:
    print(line)

print("\n== writers/reads of [reg+0x4e42] ==")
i = 0
while i < len(code) - 8:
    modrm_ok = False
    if code[i] in (0x66,):  # 16-bit operand forms
        pass
    for op in (0x89, 0x8b, 0x81, 0x3b, 0x39, 0x66):
        j = i
        if code[j] == 0x66:
            j += 1
        if code[j] != op:
            continue
        modrm = code[j + 1]
        mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
        if mod == 2 and rm != 4 and code[j + 2:j + 6] == b"\x42\x4e\x00\x00":
            va = CODE_LO + i
            ins = next(md.disasm(D.rt(va, 14), va), None)
            if ins:
                print(f"  {va:05x}  {ins.bytes.hex():<12} {ins.mnemonic} {ins.op_str}")
            modrm_ok = True
            break
    i += 1

print("\n== ghost kind-6 stamp context 0x1d3a0..0x1d420 ==")
print("\n".join(disasm(0x1d3a0, 0x1d420)))
