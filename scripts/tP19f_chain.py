#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: close the click->mask chain.

Chain under test:
  RACECONTROLS click case (0x321ca, switch 0x3210a -> table 0x1f1524)
    -> 0x32266 `mov eax,0x2bc35c; mov edx,[esi+0x63]; call 0x56ca4`
    -> COSMOSWnd message handler 0x26b34 case dx == 0x3e
    -> mask toggle at 0x27824.

This script answers the three links that are still data, not code:
  (1) what message id does the RACECONTROLS record carry at +0x63 (and its
      neighbours +0x41/+0x43, which the same case reads)?
  (2) does the global at DS+0x7a35c point at the COSMOSWnd record?
  (3) what does the sender 0x56ca4 do with eax/edx/ecx/ebx (which register
      carries the parameter the handler reads at [esp+0x10] = the callee-saved
      ebx of the caller)?

usage: tP19f_chain.py [sav]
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


def printable(b):
    return "".join(chr(c) if 32 <= c < 127 else "." for c in b).strip(".")


def records(mem):
    pat = struct.pack("<I", 0x12345678)
    start = 0
    while True:
        i = mem.find(pat, start)
        if i < 0:
            break
        start = i + 1
        name = printable(mem[i + 0x20:i + 0x40]).split(".")[0]
        if name and len(name) >= 3:
            yield i, name


def main():
    savs = [a for a in sys.argv[1:] if a.endswith(".sav")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} P0={p0:#x} H={H:#x}")

    recs = {name: i for i, name in records(mem)}
    for nm in ("RACECONTROLS", "COSMOSWnd"):
        i = recs.get(nm)
        if i is None:
            print(f"{nm}: NOT FOUND")
            continue
        print(f"\n{nm} record member {i:#x} (guest-phys {i-0x88:#x}, "
              f"DS-linear {i-H:#x})")
        for off in (0x41, 0x43, 0x57, 0x63, 0xab, 0xaf, 0xb1, 0xd8):
            w = struct.unpack_from("<I", mem, i + off)[0]
            print(f"   +0x{off:02x} = {w:#010x}  (low16 {w & 0xffff:#x} "
                  f"high16 {w >> 16:#x})")

    # (2) the global the click case targets
    glin = 0x2bc35c
    gm = glin - p0 + H
    val = struct.unpack_from("<I", mem, gm)[0]
    print(f"\nglobal DS+0x{glin - DS - 0x88:#x} (linear {glin:#x}, member {gm:#x}) "
          f"= {val:#x}")
    for nm, i in recs.items():
        if val in (i, i - 0x88):
            print(f"   -> points at record {nm!r} (member {i:#x})")

    # (1b) the control table's per-slot word the click case indexes
    rc = recs.get("RACECONTROLS")
    if rc is not None:
        base = struct.unpack_from("<I", mem, rc + 0xab)[0]
        bm = base + 0x88
        print(f"\nRACECONTROLS control table: stored ptr {base:#x} -> member {bm:#x}")
        for k in range(8):
            rec = bm + 14 * k
            print(f"   slot {k}: +0(id)={struct.unpack_from('<H', mem, rec)[0]:#x} "
                  f"+0xa(flags)={struct.unpack_from('<H', mem, rec + 0xa)[0]:#x} "
                  f"+0xc={struct.unpack_from('<I', mem, rec + 0xc)[0]:#x}")

    # (3) the sender helper
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    print("\n=== sender fn 0x56ca4 ===")
    for ins in md.disasm(code[0x56ca4 - CODE_LO: 0x56ca4 - CODE_LO + 0x70], 0x56ca4):
        print(f"  {ins.address:#07x}  {ins.mnemonic} {ins.op_str}")


if __name__ == "__main__":
    main()
