#!/usr/bin/env python3
"""t631-ABILCHARGE probe 27 (DECISIVE on the trigger): does the window manager
itself deliver msg id 1 (the generic REFRESH whose generic handler 0x33ff8/
0x34033 invalidates+repaints) to windows — e.g. on show/raise/repaint? If so,
ABILITYWIN's override of msg 1 (readiness probe -> hide child[0] + relabel
child[1] "OK") runs whenever the dialog is refreshed, INCLUDING right after it
is opened, which is exactly the user's screenshot (formatted countdown + one OK
bar) and refutes _wip_tABILUSE2.md W6b ("open shows both faces").

Probes the WM-internal 0x56ca4 senders whose msg id is a VARIABLE (0x5687e,
0x56d09) plus the WM show/raise paths around them.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

dis(0x56820, 0x568a0, "WM loop with variable msg id -> 0x56ca4 @0x5687e")
dis(0x56930, 0x569e0, "WM senders ebx=8/6/7 @0x5695b..0x569ca")
