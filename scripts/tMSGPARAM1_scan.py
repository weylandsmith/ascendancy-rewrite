#!/usr/bin/env python3
"""tMSGPARAM1: resyncing payload disassembly scanner.

capstone's disasm() generator STOPS at the first undecodable byte, so a naive
whole-segment scan silently covers only the first few KB (measured: a
0x14bb0..0x82bb0 scan returned 0 hits for disp 0x45 even though 0x30bc7
`mov word ptr [eax+0x45],0` is in range).  scan() below resumes one byte past
the failure, so coverage is complete.

  scan_lo(resyncing)  -> used by tMSGPARAM1_sendstores.py
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

import os
_HERE = os.path.dirname(os.path.abspath(__file__))
# runnable from work/r1/ (where it was written) or scripts/ (the tracked copy)
for _cand in (os.path.join(_HERE, '..', 'ascend_payload.bin'),
              os.path.join(_HERE, 'ascend_payload.bin'),
              'work/ascend_payload.bin'):
    if os.path.exists(_cand):
        DATA = open(_cand, 'rb').read()
        break
else:
    raise SystemExit("ascend_payload.bin not found (expected work/ascend_payload.bin)")


def md():
    m = Cs(CS_ARCH_X86, CS_MODE_32)
    m.detail = True
    return m


def scan(lo, hi, pred):
    """Call pred(ins) for every decodable instruction in [lo,hi), resyncing
    one byte past each failure. Returns list of (addr, ins)."""
    m = md()
    out = []
    p = lo
    while p < hi:
        got = False
        for ins in m.disasm(DATA[p:hi], p):
            got = True
            p = ins.address + ins.size
            if pred is not None and pred(ins):
                out.append((ins.address, ins))
        if not got:
            p += 1
    return out


def fmt(addr, ins):
    return "  %07x  %-22s %s %s" % (addr, ins.bytes.hex(), ins.mnemonic, ins.op_str)


if __name__ == "__main__":
    lo = int(sys.argv[1], 16)
    hi = int(sys.argv[2], 16)
    for a, i in scan(lo, hi, None):
        print(fmt(a, i))
