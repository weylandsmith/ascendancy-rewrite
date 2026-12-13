#!/usr/bin/env python3
"""tABILS1: does the WM state-call 0x56ca4 (mode 0xe from the help loader,
mode 2 from the collapse leg) touch field +0x35? Forced-decode the callee."""
import sys
sys.path.insert(0, "scripts")
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
D = open("work/ascend_payload.bin", "rb").read()
m = Cs(CS_ARCH_X86, CS_MODE_32)
m.detail = True


def dump(lo, hi):
    p = lo
    while p < hi:
        got = False
        for ins in m.disasm(D[p:hi], p):
            got = True
            p = ins.address + ins.size
            mark = "   <== +0x35" if "+ 0x35]" in ins.op_str else ""
            print("  %07x  %-22s %s %s%s" % (ins.address, ins.bytes.hex(), ins.mnemonic, ins.op_str, mark))
        if not got:
            p += 1


print("=== 0x56ca4 (WM per-window state call, mode in ebx) ===")
dump(0x56CA4, 0x56D40)
