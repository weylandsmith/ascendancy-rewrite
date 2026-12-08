#!/usr/bin/env python3
"""tABIL-USE-2 step 3: WHO OWNS THE BAR.

The not-ready leg of the ABILITYWIN handler writes the label of the object at
[[ebp+0x67]+4]+0x20 with static id 0x1e "OK" (0x37c49..0x37c75). Open seam:
is that object the dialog's ONE generic bottom bar, or one of two button
widgets built from the help block's two `button` records?

Probes (all read-only, base-0 restored image):
  A. every mov r32,[r32+0x67] / mov [r32+0x67],r32 / mov byte [r32+0x67] site
     (8B/89/88 with modrm mod=01 disp8=0x67) -- who reads/writes field +0x67.
  B. the help-record BUTTON draw branch 0x34c48..0x34ccc in full.
  C. the button draw callee 0x2fb38 head -- where does its label come from.
  D. the panel opener 0x33f40..0x34148 -- any store to +0x67 / bar-building
     call, and where the block's button TITLE goes.
"""
import re
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def disasm(lo, hi, note, limit=400):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        n += 1
        if n > limit:
            print("  ... truncated")
            break


print("== A. sites touching [reg+0x67] (modrm mod=01 rm=any disp8=0x67) ==")
pat = re.compile(rb"[\x8b\x89\x88][\x40-\x4f]\x67")
hits = [m.start() for m in pat.finditer(data)]
print(len(hits), "sites:", [hex(h) for h in hits][:80])
for h in hits[:40]:
    print(f"\n-- {hex(h)} --")
    for ins in md.disasm(data[max(0, h - 12):h + 14], max(0, h - 12)):
        mark = "  <== " if ins.address <= h < ins.address + ins.size else "     "
        print(f"{mark}{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x34C48, 0x34CD3, "B. help-record BUTTON draw branch (type 1)", limit=200)
disasm(0x2FB38, 0x2FC40, "C. button draw callee 0x2fb38 head", limit=140)
