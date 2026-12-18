#!/usr/bin/env python3
"""tFLEETMAP probe 2: who installs the STATSHIPLST row callback [w+0x8fa],
what that callback is, who posts msg 8 / msg 0x1c02, and the [0x9f100] writer
census. work/ascend_restored.bin base-0."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)

def dis(lo, hi, label=""):
    print(f"===== {label} {lo:#x}..{hi:#x} =====")
    for ins in md.disasm(DATA[lo:hi], lo):
        print(f"{ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")

def scan_imm(imm, width=4):
    """byte-scan imm32 occurrences, disambiguate by trying all start offsets
    in [j-8, j] and keeping instructions whose disp/imm bytes cover j."""
    pat = imm.to_bytes(width, "little")
    out = []
    start = CODE_LO
    while True:
        j = DATA.find(pat, start, CODE_HI)
        if j < 0:
            break
        start = j + 1
        found = None
        for back in range(0, 10):
            lo = j - back
            for ins in md.disasm(DATA[lo:lo+16], lo):
                if ins.address <= j < ins.address + ins.size:
                    if f"0x{imm:x}" in ins.op_str:
                        found = (ins.address, ins.mnemonic, ins.op_str)
                    break
            if found:
                break
        if found:
            out.append(found)
    return out

def callers_of(target, ctx=28):
    hits = []
    for i in range(CODE_LO, CODE_HI - 5):
        if DATA[i] != 0xE8:
            continue
        rel = int.from_bytes(DATA[i+1:i+5], "little", signed=True)
        if i + 5 + rel == target:
            hits.append(i)
    return hits

import sys
mode = sys.argv[1] if len(sys.argv) > 1 else "all"

if mode in ("all", "cb"):
    print("### 1. callback body at 0x50d10 (installed by FLEETWND 0x51d86)")
    dis(0x50d10, 0x50d10+0x120, "cb50d10")

if mode in ("all", "setters"):
    print("\n### 2. callers of 0x33458 (setter of [w+0x8fa]) with edx provenance")
    for h in callers_of(0x33458):
        print(f"-- site {h:#x}")
        dis(max(h-28, CODE_LO), h+5, "")

if mode in ("all", "9f100"):
    print("\n### 3. ds:0x9f100 references")
    for a, m, o in scan_imm(0x9f100):
        print(f"  {a:#07x}  {m}\t{o}")

if mode in ("all", "msg8"):
    print("\n### 4. mov edx,8 immediates (candidate msg-8 posters)")
    # 66 ba 08 00 (mov dx,8) and ba 08 00 00 00 (mov edx,8)
    for pat, name in ((b"\x66\xba\x08\x00", "mov dx,8"), (b"\xba\x08\x00\x00\x00", "mov edx,8")):
        start = CODE_LO
        while True:
            j = DATA.find(pat, start, CODE_HI)
            if j < 0:
                break
            start = j + 1
            print(f"-- {name} @ {j:#x}; ctx after:")
            dis(j, min(j+40, CODE_HI), "")
