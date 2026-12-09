#!/usr/bin/env python3
"""tSHIPYARD-2: recursive-descent x86 disassembly of the SHIPDESSCREEN message
handler region in work/ascend_restored.bin (linear==file offset, OQ-008
imagebase-0 loader model). A LINEAR objdump pass desyncs on this code
(multi-byte immediates / padding), so follow real control-flow edges instead.

Usage: tSHIPYARD2_disasm.py START [START...]   (hex, region 0x26000..0x29a00)
Prints reachable basic blocks in address order.
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

BIN = "/home/hrethric/projects/ascendancy/work/ascend_restored.bin"
DATA = open(BIN, "rb").read()
import os
LO, HI = [int(x,16) for x in os.environ.get("RANGE","0x26000 0x29a00").split()]


def blocks(starts):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    seen, out = set(), {}
    work = list(starts)
    while work:
        s = work.pop()
        if s in seen or not (LO <= s < HI):
            continue
        seen.add(s)
        seq = []
        for ins in md.disasm(DATA[s:HI], s):
            seq.append(ins)
            m = ins.mnemonic
            if m == "ret" or m == "retf" or m == "jmp":
                if m == "jmp":
                    try:
                        work.append(int(ins.op_str, 16))
                    except ValueError:
                        pass
                break
            if m.startswith("j"):
                try:
                    work.append(int(ins.op_str, 16))
                except ValueError:
                    pass
        if seq:
            out[s] = seq
    return out


if __name__ == "__main__":
    starts = [int(a, 16) for a in sys.argv[1:]] or [0x26b34]
    bs = blocks(starts)
    for s in sorted(bs):
        print(f"--- block @0x{s:x} ---")
        for ins in bs[s]:
            print(f"  {ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
