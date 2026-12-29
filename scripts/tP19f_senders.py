#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: census of send-message sites — what message ids are sent, and where
from.  The vendor's sender is fn 0x56ca4 (eax = target window, dx = message id,
pushed params); every `call 0x56ca4` site gets its dx producer traced back a few
instructions so a specific id (e.g. 0x3e, the race-filter mask toggle) can be
located by its SEND SITE rather than by an immediate that may not exist.

usage: tP19f_senders.py [callee 0x56ca4] [msg 0x3e]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    callee = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x56CA4
    want = int(sys.argv[2], 16) if len(sys.argv) > 2 else None
    savs = [a for a in sys.argv[3:] if a.endswith(".sav")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    a = CODE_LO
    sites = []
    while a < CODE_HI:
        got = False
        for ins in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
            got = True
            if ins.mnemonic == "call" and ins.op_str.strip() == hex(callee):
                lo = max(CODE_LO, ins.address - 0x60)
                back = list(md.disasm(code[lo - CODE_LO:ins.address - CODE_LO], lo))
                dxsrc = None
                for b in reversed(back):
                    o = b.op_str
                    if b.mnemonic == "mov" and o.startswith(("dx,", "edx,")):
                        src = o.split(",", 1)[1].strip()
                        try:
                            v = int(src, 16)
                            dxsrc = ("imm", v)
                        except ValueError:
                            dxsrc = ("reg/mem", src)
                        break
                    if b.mnemonic in ("ret", "jmp") and b.address != back[-1].address:
                        break
                sites.append((ins.address, dxsrc))
            a = ins.address + ins.size
        if not got:
            a += 1
    print(f"save={os.path.basename(sav)} P0={p0:#x} callee={callee:#x}: "
          f"{len(sites)} call sites")
    imms = {}
    for addr, src in sites:
        if src and src[0] == "imm":
            imms.setdefault(src[1], []).append(addr)
    print("immediate message ids sent: " + ", ".join(
        f"{k:#x}x{len(v)}" for k, v in sorted(imms.items())))
    if want is not None:
        print(f"\n=== sites with dx = {want:#x} ===")
        for addr in imms.get(want, []):
            print(f"  call@{addr:#x}")
            lo = max(CODE_LO, addr - 0x40)
            for b in md.disasm(code[lo - CODE_LO: addr - CODE_LO + 6], lo):
                mark = "  <== CALL" if b.address == addr else ""
                print(f"    {b.address:#07x}  {b.mnemonic} {b.op_str}{mark}")
        if want not in imms:
            print("  (no immediate site; non-immediate dx sites follow)")
            for addr, src in sites:
                if src and src[0] == "reg/mem":
                    print(f"  call@{addr:#x}  dx <- {src[1]}")


if __name__ == "__main__":
    main()
