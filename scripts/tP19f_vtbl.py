#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: resolve a window record's CLASS vtable slot for a given virtual, and
find the dispatcher that calls it.

Layout facts measured this session (46/52/54.sav, all agree):
  window record: magic u32 0x12345678 at +0, NAME at +0x20, class pointer at
  +0xa7 stored GUEST-PHYSICAL (member = value + 0x88).
  The class pointer names a slice of one contiguous vtable pool, so two classes
  0x30 apart share entries; the slot INDEX (not the absolute address) is what a
  dispatcher uses.

usage:
  tP19f_vtbl.py slots COSMOSWnd RACE_1 RACECONTROLS
  tP19f_vtbl.py dispatcher 0x26b34        # which slot index holds it, and who
                                          # calls [reg+slot] near a mov reg,[w+0xa7]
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
            yield i, name, struct.unpack_from("<I", mem, i + 0xa7)[0]


def main():
    mode = sys.argv[1]
    savs = [a for a in sys.argv[2:] if a.endswith(".sav")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} P0={p0:#x} H={H:#x}")
    recs = list(records(mem))

    if mode == "slots":
        for want in [a for a in sys.argv[2:] if not a.endswith(".sav")]:
            for i, name, cls in recs:
                if name.upper() != want.upper():
                    continue
                m = cls + 0x88
                slots = [struct.unpack_from("<I", mem, m + 4 * k)[0] for k in range(12)]
                print(f"{name:<14} record member {i:#x} class {cls:#x} "
                      f"(vtable member {m:#x})")
                for k, v in enumerate(slots):
                    print(f"    +0x{4*k:02x}: {v:#x} = P0+{v-p0:#x}")
                print(f"    +0xd8 byte = {mem[i+0xd8]:#04x}")

    elif mode == "dispatcher":
        target = int(sys.argv[2], 16)
        lin = p0 + target
        # which class slices contain it, and at which slot index
        idx = mem.find(struct.pack("<I", lin))
        print(f"handler {lin:#x} at member {idx:#x}")
        for i, name, cls in recs:
            m = cls + 0x88
            if m <= idx < m + 0x40:
                print(f"  class {cls:#x} of {name!r} reaches it at slot "
                      f"+0x{idx-m:02x}")
        # find `call dword ptr [reg + K]` preceded (within 0x40) by
        # `mov reg, dword ptr [reg2 + 0xa7]`
        code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        a = CODE_LO
        sites = []
        while a < CODE_LO + len(code) - 16:
            got = False
            for ins in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
                got = True
                if ins.mnemonic == "call" and ins.op_str.startswith("dword ptr ["):
                    off = ins.op_str.split("[")[1].split("]")[0]
                    try:
                        k = int(off, 16) if off.startswith("0x") else int(off)
                    except ValueError:
                        k = None
                    if k is not None:
                        lo = max(CODE_LO, ins.address - 0x40)
                        back = list(md.disasm(code[lo - CODE_LO:ins.address - CODE_LO], lo))
                        if any(b.mnemonic == "mov" and "+ 0xa7]" in b.op_str
                               and b.op_str.split()[1].startswith("dword ptr")
                               for b in back):
                            sites.append((ins.address, k))
                a = ins.address + ins.size
            if not got:
                a += 1
        print(f"\n=== virtual dispatch sites (call [reg+K] after loading [w+0xa7]): "
              f"{len(sites)}")
        from collections import Counter
        print("  slot histogram: " + ", ".join(f"+0x{k:x}x{c}" for k, c in
                                               sorted(Counter(k for _, k in sites).items())))
        for addr, k in sites:
            if k == target - 0:
                pass
        # report sites whose slot index matches the handler's slot for COSMOSWnd
        for addr, k in sites:
            if k in (0x8, 0xc):
                print(f"  {addr:#x}  call [reg+0x{k:x}]")


if __name__ == "__main__":
    main()
