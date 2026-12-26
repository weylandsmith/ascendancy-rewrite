#!/usr/bin/env python3
"""tP10SHIPL4 probe 3: (a) FULL disp8 scan for [reg+0x5d] (any opcode);
(b) readers of [reg+0x1d16] (the kind-6 sun/ghost clip ptr) -> the painter;
(c) readers of the ship point-order triple [reg+0x6a];
(d) fn 0x49f28 head (the ship-update kick after an order)."""
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
code = D.rt(CODE_LO, CODE_HI - CODE_LO)
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def scan_disp(disp, label, disp32=False):
    print(f"== {label} ==")
    i = 0
    n = 0
    while i < len(code) - 8:
        modrm = code[i + 1] if i + 1 < len(code) else 0
        mod, rm = modrm >> 6, modrm & 7
        hit = False
        if not disp32 and mod == 1 and rm != 4 and code[i + 2] == disp:
            hit = True
        if disp32 and mod == 2 and rm != 4 and code[i + 2:i + 6] == disp.to_bytes(4, "little"):
            hit = True
        if hit:
            va = CODE_LO + i
            ins = next(md.disasm(D.rt(va, 16), va), None)
            if ins:
                print(f"  {va:05x}  {ins.bytes.hex():<12} {ins.mnemonic} {ins.op_str}")
                n += 1
        i += 1
    print(f"  ({n} hits)")


def disasm(lo, hi):
    for ins in md.disasm(D.rt(lo, hi - lo), lo):
        print(f"  {ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")


scan_disp(0x5d, "ALL disp8 [reg+0x5d] refs (any opcode)")
scan_disp(0x1d16, "disp32 [reg+0x1d16] refs (ghost/sun clip ptr)", disp32=True)
scan_disp(0x6a, "ALL disp8 [reg+0x6a] refs (point-order X)")
print("\n== fn 0x49f28 head ==")
disasm(0x49f28, 0x49fa0)
