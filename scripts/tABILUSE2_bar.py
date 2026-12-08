#!/usr/bin/env python3
"""tABIL-USE-2: settle the OPEN SEAM of docs/re/_wip_tABILUSE2.md.

Seam: does the charging ABILITYWIN dialog have TWO button records with Cancel
suppressed, or ONE generic bottom bar whose LABEL is swapped at runtime?

Evidence produced here (base-0 restored image work/ascend_restored.bin):
  1. disasm of the ABILITYWIN handler not-ready leg 0x37bc5..0x37c9b  -- which
     fields does it write (one write or two)?
  2. every disp32 site for [obj+0x67] (the bar object pointer the label write
     reads) -- who sets it.
  3. disasm of the button draw path 0x34c48..0x34ccc and of 0x2fb38 prologue
     -- does the help-record button path draw a bar, and where does its label
     come from?
Read-only. Offsets only.
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

IMG = "work/ascend_restored.bin"
data = open(IMG, "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = False


def disasm(lo, hi, note):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


import struct
import re

def disp_sites(disp, width=4):
    """every file offset whose 4-byte LE value == disp (a disp32 operand)."""
    pat = struct.pack("<I", disp)
    return [m.start() for m in re.finditer(re.escape(pat), data)]


disasm(0x37bc5, 0x37c9c, "ABILITYWIN handler NOT-READY leg")
disasm(0x37b90, 0x37bc5, "ABILITYWIN handler dispatch + READY leg")

print("\n== disp32 sites of 0x67 (window field +0x67, byte-ish) ==")
s = disp_sites(0x67)
print(len(s), [hex(o) for o in s][:60])
print("\n== disp32 sites of 0x20 (label slot +0x20) — count only ==")
s2 = disp_sites(0x20)
print(len(s2), "sites (too generic to enumerate)")
