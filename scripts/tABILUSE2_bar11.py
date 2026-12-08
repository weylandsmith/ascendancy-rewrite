#!/usr/bin/env python3
"""tABIL-USE-2 step 11: does msg 1 reach the ABILITYWIN handler at OPEN time?

The handler 0x37b6c (class record 0x8893c slot, reached via the WM vtable+8
message pump) dispatches: msg 0 -> dismiss 0x33ff8, msg 1 -> QUERY (hide
child[0] + relabel child[1] OK when not ready), msg 50 -> fire (p1==1) /
dismiss (p1==0). Both ABILBUTTONs SENDMESSAGE 50 SENDPARAM1 0 (windows.txt),
so msg 1 is NOT a button press -> candidate: the WM sends msg 1 on
show/open. Probe: the panel opener 0x33f40 tail + the window-show path
0x56ce2 (lookup-by-name then send) callers' msg values.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(lo, hi, note, limit=220):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        n += 1
        if n > limit: print(" ... truncated"); break

disasm(0x33F40, 0x34148, "panel opener 0x33f40 (tail matters: does it send msg 1?)", limit=240)
