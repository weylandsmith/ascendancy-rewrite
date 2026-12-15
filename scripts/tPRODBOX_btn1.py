#!/usr/bin/env python3
"""t631-PRODBOXPOPUP probe 3: the PLANETALLOC msg-1 button-composition leg and
the msg-50 click arm, read verbatim.

Open questions this probe answers:
  (A) KEY LAW: how does the msg-50 arm derive the key it stores at ds:0x74528
      from the sending child (SENDPARAM1 / SENDMESSAGE)?  Two docs disagree:
      indpopups.h maps PLPOP param 4 -> key 4 (FULL-INFO), while
      docs/re/planets-ui.md S2 claims a remap 4->3 (SQUARE) and
      SENDMESSAGE==51 -> 4.  Which is right decides WHICH case the user's
      "production box" popup is, and therefore whether it has buttons.
  (B) BUTTON LEG: the gate at 0x3d3ae (cmp key,3) and the n==1 special path at
      0x3d684 (label getter(30) 'OK').  Which keys produce a NON-EMPTY id array,
      and does the FULL-INFO (key 4) leg produce one?
  (C) BUTTON RECT: confirm rec+8=0x151(337) rec+0x10=0x16f(367), x cursor
      0xa0, spread (0x1df-x)/n.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


disasm(0x3d7e0, 0x3d880, "msg arms / msg-50 key store (0x3d7e0..0x3d880)")
disasm(0x3d397, 0x3d420, "msg-1 button composition head + key gate")
disasm(0x3d500, 0x3d730, "button legs + consumer (0x3d500..0x3d730)")
