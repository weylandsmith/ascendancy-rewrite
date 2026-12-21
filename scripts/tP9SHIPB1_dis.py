#!/usr/bin/env python3
"""tP9-SHIPBUILD-B1: linear-sweep disassembler over work/ascend_restored.bin.

Address model: docs/re/*.md cite obj0 code addresses as PAYLOAD FILE
OFFSETS (the documented code range [0x14bb0,0x82bb0) is file-offset space;
objdump -b binary on this file prints the same numbers).  Guest linear =
file offset + 0x1bf450 per the OQ-011 pointer law if you need RAM.

Usage: tP9SHIPB1_dis.py <start_hex> [stop_hex|len] [--count N]
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

BIN = "/home/hrethric/projects/ascendancy/work/ascend_restored.bin"
DATA = open(BIN, "rb").read()
BASE = 0x0  # docs/re citations are file offsets into the restored image


def dis(lin, stop=None, count=200):
    off = lin - BASE
    end = (stop - BASE) if stop else min(len(DATA), off + count * 8)
    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    cs.detail = False
    out = []
    n = 0
    for ins in cs.disasm(DATA[off:end], lin):
        out.append("%08x  %-8s %s" % (ins.address, ins.mnemonic, ins.op_str))
        n += 1
        if n >= count:
            break
    return "\n".join(out)


if __name__ == "__main__":
    start = int(sys.argv[1], 16)
    stop = int(sys.argv[2], 16) if len(sys.argv) > 2 else None
    cnt = 400
    if "--count" in sys.argv:
        cnt = int(sys.argv[sys.argv.index("--count") + 1])
    print(dis(start, stop, cnt))
