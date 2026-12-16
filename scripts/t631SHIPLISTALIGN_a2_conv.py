#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-A2: is the +0x8fa callback arg a row RECT or a struct?

F8's honest negative was: linear disasm of 0x25d4c opens with a struct-
validation prologue (cmp [esp+0x1a0],0x1d72 etc.), which looked like a data-
refresh callback rather than a row painter. This probe settles the calling
convention question from the FLEET PRECEDENT instead: the fleet list installs
0x50d10 at widget+0x8fa (0x51d86 per F6), and 0x50d10 is a known-good row
painter (tFLEETROW-BITE). If 0x50d10 has the SAME prologue shape, the
'0x1d72 struct' is the row-rect struct and 0x25d4c IS the row painter.
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

d = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def dis(lo, hi, label):
    print(f"===== {label} {lo:#x}..{hi:#x} =====")
    for ins in md.disasm(d[lo:hi], lo):
        print(f"{ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")


if __name__ == "__main__":
    args = sys.argv[1:]
    if args:
        for i in range(0, len(args), 3):
            dis(int(args[i], 16), int(args[i+1], 16), args[i+2])
    else:
        dis(0x32a70, 0x32ad0, "generic TYPE-10 list painter call site")
        dis(0x50d10, 0x50da0, "fleet row callback entry")
        dis(0x25d30, 0x25d52, "PLANLIST row callback entry (fn start 0x25d30)")
