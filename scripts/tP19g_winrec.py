#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19g: read the runtime WINDOW RECORDS for the round-advance buttons and
find the generic click dispatcher that sends a child's SENDMESSAGE id to its
parent.

Established by tP19f (docs/re/flowmap-racecontrols.md RC-2): windows.txt
`SENDMESSAGE N` is stored in the record's +0x43 HIGH WORD, and the click path
sends it with fn 0x56ca4(eax = target window, dx = id).  NEXTTURN /
NEXTTURNCONT both say PARENT NONE in windows.txt, so the question this script
answers is: what is the record's parent POINTER at runtime, and which class
handler therefore receives id 7 / id 8?

usage: tP19g_winrec.py [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
MAGIC = 0x12345678
WANT = ("NEXTTURN", "NEXTTURNCONT", "TURNCONT", "RACECONTROLS", "COSMOSWnd")


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def printable(b):
    return "".join(chr(c) if 32 <= c < 127 else "." for c in b).strip(".")


def main():
    savs = [a for a in sys.argv[1:] if a.endswith(".sav")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} P0={p0:#x} H={H:#x}")

    recs = {}
    start = 0
    while True:
        i = mem.find(MAGIC.to_bytes(4, "little"), start)
        if i < 0:
            break
        start = i + 1
        name = printable(mem[i + 0x20:i + 0x40]).split(".")[0]
        if name and len(name) >= 3:
            recs.setdefault(name, i)
    print(f"window records found: {len(recs)}")

    # the COSMOSWnd class pointer is the reference class (tP19f: 0x247a4c)
    cos = recs.get("COSMOSWnd")
    if cos:
        # tP19f: COSMOSWnd's class vtable is 0x247a4c and record+0xa7 holds it
        for off in (0x00, 0x04, 0xa7, 0x10):
            v = struct.unpack_from("<I", mem, cos + off)[0]
            print(f"COSMOSWnd member={cos:#x} +0x{off:02x}={v:#x}"
                  + ("  <- class 0x247a4c" if v == 0x247a4c else ""))

    print("\n=== the round-advance records ===")
    for nm in WANT:
        i = recs.get(nm)
        if i is None:
            print(f"{nm}: NOT FOUND")
            continue
        cls = struct.unpack_from("<I", mem, i + 0xa7)[0]
        handler = None
        # class ptr is DS-linear (tP19f: 0x247a4c); member index = linear + H,
        # so slot +8 of its vtable is at mem[cls + H + 8] and holds a CODE
        # offset in the payload space the disassembler uses.
        if cls and cls + 0x8c < len(mem):
            handler = struct.unpack_from("<I", mem, cls + H + 8)[0]
        w41 = struct.unpack_from("<I", mem, i + 0x41)[0]
        w43 = struct.unpack_from("<I", mem, i + 0x43)[0]
        w63 = struct.unpack_from("<I", mem, i + 0x63)[0]
        parent = None
        for off in range(0x00, 0x80, 4):
            v = struct.unpack_from("<I", mem, i + off)[0]
            if v == cos:
                parent = off
        print(f"{nm}: member={i:#x} class={cls:#x} "
              f"class+8 handler={handler:#x} +0x41={w41:#010x} "
              f"+0x43={w43:#010x} (hi={w43 >> 16:#x} lo={w43 & 0xffff:#x}) "
              f"+0x63={w63:#x} offset-holding-COSMOSWnd-member={parent}")
        print("   +0x00..0x70 words: " + " ".join(
            f"{struct.unpack_from('<I', mem, i + o)[0]:#x}"
            for o in range(0x00, 0x74, 4)))

    # generic dispatcher: `mov edx,[reg+0x43]` followed within a few insns by
    # `shr edx,0x10` and a call to a sender (0x56ca4 direct / 0x56ad4 queued).
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = list(md.disasm(code, CODE_LO))
    print("\n=== sites loading [+0x43] then shifting >>0x10 within 6 insns ===")
    for k, i in enumerate(ins):
        if i.mnemonic == "mov" and "+ 0x43]" in i.op_str and \
           i.op_str.startswith("edx"):
            win = ins[k:k + 7]
            if any(x.mnemonic == "sar" and "0x10" in x.op_str and
                   "edx" in x.op_str for x in win):
                calls = [f"{x.address:#x} {x.mnemonic} {x.op_str}"
                         for x in win if x.mnemonic == "call"]
                print(f"  {i.address:#07x}  {i.mnemonic} {i.op_str}  "
                      f"calls={calls}")


if __name__ == "__main__":
    main()
