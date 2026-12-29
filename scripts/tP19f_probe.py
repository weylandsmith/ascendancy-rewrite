#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: three probes for the race-filter click trigger.

 1. data u32 xrefs to a handler ENTRY address (window class records hold the
    message handler as an absolute u32 = P0 + code offset) -- answers "which
    window's handler is 0x26b34".
 2. dump a jump table of N u32 code addresses (P0-relative) at a member offset.
 3. find code sites that load an immediate into dx/edx and then call a sender.

usage:
  tP19f_probe.py xrefdata 0x26b34
  tP19f_probe.py jumptable 0x1f1524 8
  tP19f_probe.py imm 0x3e [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
MEMBER = 0x82BB0


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def default_sav():
    return sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]


def printable(b):
    s = "".join(chr(c) if 32 <= c < 127 else "." for c in b)
    return s.strip(". ")


def main():
    mode = sys.argv[1]
    sav = default_sav()
    for a in sys.argv[2:]:
        if a.endswith(".sav"):
            sav = a
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} P0={p0:#x}")

    if mode == "xrefdata":
        t = int(sys.argv[2], 16)
        pat = struct.pack("<I", p0 + t)
        hits = []
        start = 0
        while True:
            i = mem.find(pat, start)
            if i < 0:
                break
            hits.append(i)
            start = i + 1
        print(f"u32 (P0+{t:#x}) = {p0+t:#x}: {len(hits)} data hits")
        for i in hits:
            aligned = "" if i % 4 == 0 else "  (UNALIGNED - likely coincidence)"
            print(f"  member {i:#x}  DS+{i-H:#x}{aligned}")
            if i % 4:
                continue
            print(f"    context u32s: " + " ".join(
                f"{struct.unpack_from('<I', mem, i + 4*k)[0]:#x}" for k in range(-2, 6)))
            print(f"    ascii -0x40: {printable(mem[i-0x40:i+0x40])}")
            print(f"    ascii -0x20: {printable(mem[i-0x20:i+0x20])}")

    elif mode == "jumptable":
        # POINTER LAW: a LINEAR address v lives at member index v + H
        # (verified: tP19e_dump indexes code at mem[p0 + H + code_off], and
        # F19 read the table at linear 0x1f1744 as member 0x1f1744 + 0x88).
        base = int(sys.argv[2], 16)
        n = int(sys.argv[3], 16) if len(sys.argv) > 3 and sys.argv[3].startswith("0x") else int(sys.argv[3])
        m = base + H
        for k in range(n):
            v = struct.unpack_from("<I", mem, m + 4 * k)[0]
            tgt = v - p0
            incode = CODE_LO <= tgt < CODE_HI
            print(f"  [{k}] member {m+4*k:#x} raw {v:#x} -> code {tgt:#x}"
                  f"{'' if incode else '  (NOT IN CODE SPAN)'}")

    elif mode == "imm":
        val = int(sys.argv[2], 16)
        code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        a = CODE_LO
        hits = []
        while a < CODE_HI:
            got = False
            for ins in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
                got = True
                if ins.mnemonic in ("mov", "movzx") and ins.op_str.startswith(
                        ("dx,", "edx,")) and ins.op_str.rstrip().endswith(hex(val)):
                    hits.append((ins.address, ins.mnemonic + " " + ins.op_str))
                a = ins.address + ins.size
            if not got:
                a += 1
        print(f"=== code sites loading {hex(val)} into dx/edx: {len(hits)}")
        for addr, txt in hits:
            # print the following 6 instructions looking for a call
            nxt = []
            for ins in md.disasm(code[addr - CODE_LO: addr - CODE_LO + 40], addr):
                nxt.append(f"{ins.address:#x} {ins.mnemonic} {ins.op_str}")
                if ins.mnemonic == "call" or len(nxt) >= 6:
                    break
            print(f"\n  {addr:#x}  {txt}")
            for l in nxt[1:]:
                print(f"      {l}")
    else:
        raise SystemExit("mode?")


if __name__ == "__main__":
    main()
