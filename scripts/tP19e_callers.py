#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19e-RACECOUNT: who calls a given function, and with what in dx/ax?

The +0xd88 race-count word has exactly three record writers
(tNOTATION1_writes.py over the save's runtime code bytes):
  0x226c3  mov word [ebp+0xd88], 0          (a zero-init routine)
  0x22d05  mov word [eax+0xd88], dx         (function at 0x22ce4, dx = arg)
  0x26122  mov word [edi+0xd88], ax
To learn WHAT the word counts we need the value's producer, so this tool walks
BACKWARD from every `call <target>` site and prints the preceding window with
absolute DS operands annotated.

usage: tP19e_callers.py 0x22ce4 [0x26000 ...] [--back 0x50] [sav]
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


def annot(mn, ops, p0):
    out = []
    for tok in ops.replace("[", " [").split():
        t = tok.strip("[]")
        try:
            v = int(t, 16)
        except ValueError:
            out.append(tok)
            continue
        if DS <= v < DS + 0x200000:
            out.append(f"{t}(DS+{v - DS:#x})")
        elif v >= p0 and (v - p0) >= MEMBER:
            out.append(f"{t}(DS+{v - p0 - MEMBER:#x})")
        else:
            out.append(tok)
    return f"{mn:<8} " + " ".join(out)


def decode(code, start, n):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    return list(md.disasm(bytes(code[start - CODE_LO:start - CODE_LO + n]), start))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    back = 0x50
    for a in sys.argv[1:]:
        if a.startswith("--back"):
            back = int(a.split("=")[1], 16) if "=" in a else int(a.split("=")[-1])
    targets = [int(a, 16) for a in args if a.lower().startswith("0x")]
    savs = [a for a in args if not a.lower().startswith("0x")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    # Linear decode collecting call sites; capstone resyncs on failure.
    calls = {t: [] for t in targets}
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            if ins.mnemonic == "call":
                for t in targets:
                    if ins.op_str.strip() == hex(t):
                        calls[t].append(ins.address)
            a = ins.address + ins.size
        if not got:
            a += 1
    print(f"save={os.path.basename(sav)} P0={p0:#x}")
    for t in targets:
        print(f"\n=== call sites of {t:#x}: {len(calls[t])} "
              f"{[hex(x) for x in calls[t]]}")
        for cs in calls[t]:
            print(f"\n--- caller context before call@{cs:#x} "
                  f"({cs - back:#x}..{cs + 6:#x}) ---")
            for ins in decode(code, cs - back, back + 6):
                mark = "  <== CALL" if ins.address == cs else ""
                print(f"  {ins.address:#07x}  {annot(ins.mnemonic, ins.op_str, p0)}{mark}")


if __name__ == "__main__":
    main()
