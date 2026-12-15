#!/usr/bin/env python3
"""probe 6: NAME THE WINDOW CLASS whose msg handler is 0x3d2fc and whose paint
slot is 0x3db7c (class descriptor found at file 0x88a00:
  [+0x00]=0x3d25c [+0x04]=0x30d08 [+0x08]=0x3d2fc [+0x0c]=0x3db7c
  [+0x10]=0x311b8 [+0x14]=0x316f0
 — the same slot layout tABILS1/tEVENTBTN measured for ABILITYWIN at 0x88934
 (msg 0x37b6c, paint 0x37cf8) and the TYPE-10 listbox at 0x88820 (msg 0x32664,
 paint 0x32950)).

(A) the class-descriptor store: window+0xa7 writers at 0x1561c/0x15654/0x1abe6/
    0x1ac21 — find the TYPE -> descriptor TABLE and its base/index law.
(B) what msgs 4 and 5 are: the GENERIC handler 0x336b4's dispatch for dx=4/5,
    versus this class's unconditional `return -1` (the modality swallow).
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def d(s, e, label):
    print(f"\n===== {label}: {hex(s)}..{hex(e)} =====")
    for ins in md.disasm(data[s:e], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


d(0x1ab80, 0x1ac60, "A: window+0xa7 class-descriptor store")
d(0x155e0, 0x15680, "A2: the other +0xa7 writers (0x5850)")
d(0x336b4, 0x33740, "B: generic handler head/dispatch")
