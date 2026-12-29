#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: who transfers control to a code address? (jumps, jcc, calls)

Linear-decodes the save's runtime code span (pointer law: code bytes at
p0+H+CODE_LO, DS = 0x242000) and lists every jmp/jcc/call whose immediate target
equals each requested address.  This is how a message-handler CASE BODY's message
id is recovered: the vendor's window message handlers are one big function whose
root is a binary search on the message id in ecx, so every case body has exactly
one incoming control transfer, and walking up to the handler's entry tells you
which window dispatches it.

usage: tP19f_xfer.py 0x27824 [0x31d58 ...] [sav]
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


def main():
    args = sys.argv[1:]
    savs = [a for a in args if not a.lower().startswith("0x")]
    targets = {int(a, 16) for a in args if a.lower().startswith("0x")}
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    xfer = {t: [] for t in targets}
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
            got = True
            m = ins.mnemonic
            if m == "call" or m.startswith("j"):
                ops = ins.op_str.strip()
                if ops.startswith("0x"):
                    try:
                        t = int(ops, 16)
                    except ValueError:
                        t = None
                    if t in xfer:
                        xfer[t].append((ins.address, m))
            a = ins.address + ins.size
        if not got:
            a += 1
    print(f"save={os.path.basename(sav)} P0={p0:#x}")
    for t in sorted(targets):
        print(f"\n=== control transfers INTO {t:#x}: {len(xfer[t])}")
        for addr, m in xfer[t]:
            print(f"  {addr:#x}  {m}")


if __name__ == "__main__":
    main()
