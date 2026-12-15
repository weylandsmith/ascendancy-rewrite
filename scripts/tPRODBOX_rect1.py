#!/usr/bin/env python3
"""t631-PRODBOXPOPUP probe 1: the msg-50 indicator popup builder's RECT law.

Question (defect c): is the popup rect anchored to the CLICKED widget, or
screen-centred?  docs/re/_wip_tPF2c.md / indpopups.h claim
(wx+10, wy+10)..(wx+0x145, wy+0xcf) "from the clicked widget's X0/Y0"
(0x3dbe5..0x3dc34).  Read the builder entry and the rect computation
verbatim: which record do the coordinate reads come from, and where does that
record come from (clicked widget vs the popup window record itself)?

Roles per D46: builder entry = RESOLVER for the popup content; the rect
computation = PRESENTATION.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


# builder entry + rect computation
disasm(0x3db80, 0x3dc61, "builder entry + rect law")
