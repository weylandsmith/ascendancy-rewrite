#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19-CORNERPROBE: the VENDOR's corner-probe EXTENT, read from runtime code
bytes (the tNOTATION-1 law: decode from the SAVE, never the restored image).

QUESTION (docs/re/_wip_tP18RACECTRL.md F11). The port paints the "Exit <ESC>"
corner glyph when the cursor is within kCornerProbePx = 24 px of BOTH edges of
a screen corner -- an explicitly LABELLED PORT DEFAULT (exitpopup.h:34 "no
vendor capture covers the corner probe"). 78x47 glyph flush to the corner
therefore covers x 562..639 / y 433..479, which swallows 3 of the 7
RACECONTROLS filter slots (474,442-632,472). The vendor frames show no glyph
there (tP18 F11 pixel census), so the DEFAULT is too big. The extent question
has a STATIC answer: the mouse pump fn_0x54650 computes the SCREEN-CORNER
INDEX [core+0x24da8] at 0x54739..0x54792 (banked: docs/re/_wip_tMSG45GESTURE.md
F2 "0 at (0,0), 1 at (639,0), 2 at (0,479), 3 at (639,479), else -1"). The
comparison CONSTANTS in that span are the extent; whether it is an exact-point
test or a band is exactly what the port guessed.

Prints the decoded span with DS-relative annotation, then prints every
immediate compared in the corner-index computation so the extent is readable
without re-reading x86.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP19CORNER_probe.py [lo hi]
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DS_LIMIT = 0x82BB0


def newest_readable_save():
    """The ring writer churns a .sav every ~10 s, so the newest file can be
    mid-write (zipfile.BadZipFile). Walk back to the newest that opens."""
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime, reverse=True)
    for f in fs:
        try:
            with zipfile.ZipFile(f) as z:
                z.read("Memory")
            return f
        except Exception:
            continue
    raise RuntimeError("no readable .sav in the ring")


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    path = newest_readable_save()
    mem, H = save_mem(path)
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x54700
    hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x547b0
    print(f"save={os.path.basename(path)} H={H:#x} P0={p0:#x} "
          f"span={lo:#x}..{hi:#x}")
    code = mem[p0 + H + lo: p0 + H + hi]

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    def annotate(ins):
        out = []
        for op in ins.operands:
            if op.type == 3 and op.mem.base == 0 and op.mem.index == 0:
                d = op.mem.disp
                if d >= DS:
                    out.append(f"[DS {d - DS:#x}]")
                elif d >= DS_LIMIT:
                    out.append(f"[DS {d - DS_LIMIT:#x}*(img)]")
            elif op.type == 2:
                v = op.imm
                if DS <= v < DS + 0x200000:
                    out.append(f"imm->[DS {v - DS:#x}]")
                elif DS_LIMIT <= v < DS:
                    out.append(f"imm->{v:#x} [DS {v - DS_LIMIT:#x}(img)]")
        return " ; " + " ".join(out) if out else ""

    # capstone 5.0.7's disasm() generator STOPS at the first byte it cannot
    # decode (here: `lock xchg edx,[0x24d002]` at 0x54700) and yields NOTHING.
    # Resync by stepping one byte and re-disassembling, or the whole span
    # silently prints zero instructions (hit on the first run of this script).
    pos, end = lo, hi
    while pos < end:
        chunk = bytes(mem[p0 + H + pos: p0 + H + end])
        got = 0
        for ins in md.disasm(chunk, pos):
            got = 1
            print(f"  {ins.address:05x}  {ins.mnemonic:<8} {ins.op_str:<34}"
                  f"{annotate(ins)}")
            pos = ins.address + ins.size
        if not got:
            print(f"  {pos:05x}  <undecodable byte "
                  f"{mem[p0 + H + pos]:02x}> resync")
            pos += 1


if __name__ == "__main__":
    main()
