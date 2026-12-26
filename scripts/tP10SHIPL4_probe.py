#!/usr/bin/env python3
"""tP10-SHIPCMD-L4 probes: (1) float constants DS 0x45d/0x461/0x465 etc;
(2) writers of the kind-6 clip stamp; (3) [win+0xbc] writer 0x1c9a1 context;
(4) order-state-7 consumer census over the turn engine.
Run under /home/hrethric/tools/revenv/bin/python."""
import struct
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
code = D.rt(CODE_LO, CODE_HI - CODE_LO)
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def disasm(lo, hi, pat=None, limit=500):
    out = []
    for ins in md.disasm(D.rt(lo, hi - lo), lo):
        line = (f"  {ins.address:05x}  {ins.bytes.hex():<10} "
                f"{ins.mnemonic} {ins.op_str}")
        if pat is None or (pat in line):
            out.append(line)
            if len(out) >= limit:
                break
    return out


print("== FLOAT CONSTS (DS region, member index DS+off+H) ==")
for off in (0x432, 0x436, 0x43e, 0x446, 0x45d, 0x461, 0x465, 0x469, 0x472,
            0x47b, 0x486):
    b = D.MEM[D.H + D.DS + off: D.H + D.DS + off + 8]
    f32 = struct.unpack("<f", b[:4])[0]
    print(f"  DS+{off:#05x}: f32={f32!r}  bytes={b[:4].hex()}")

print("\n== byte-stores of imm 6 (clip kind stamp candidates) 0x1b000..0x1e000 ==")
for i in range(0x1b000 - CODE_LO, 0x1e000 - CODE_LO):
    op = code[i]
    if op == 0xC6:  # mov r/m8, imm8
        ins = next(md.disasm(D.rt(CODE_LO + i, 12), CODE_LO + i), None)
        if ins and ins.mnemonic == "mov" and ins.op_str.endswith(", 6"):
            print(f"  {CODE_LO+i:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")

print("\n== [win+0xbc] writer context 0x1c960..0x1c9f2 ==")
print("\n".join(disasm(0x1c950, 0x1c9f2)))

print("\n== order-state +0x5d consumers: cmp byte [reg+0x5d],imm ==")
for i in range(0, len(code) - 8):
    # 80 /7 ib  with modrm mod=01 disp8=0x5d
    if code[i] == 0x80 and (code[i + 1] & 0xF8) == 0x38 and code[i + 2] == 0x5d:
        va = CODE_LO + i
        ins = next(md.disasm(D.rt(va, 12), va), None)
        if ins:
            print(f"  {va:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
    if code[i] == 0x80 and (code[i + 1] & 0xC7) == 0x80 and code[i + 1: i + 2]:
        modrm = code[i + 1]
        mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
        if mod == 2 and reg == 7 and rm != 4 and code[i + 2:i + 6] == b"\x5d\x00\x00\x00":
            va = CODE_LO + i
            ins = next(md.disasm(D.rt(va, 12), va), None)
            if ins:
                print(f"  {va:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
