#!/usr/bin/env python3
"""t631-SHIPLISTALIGN: find writers/readers of widget field +0x8fa (the
per-row paint virtual the TYPE-10 list painter 0x32950 calls) and +0x8f6,
plus the row-geometry word fields +0x8c7/+0x8c9/+0x8cd/+0x8cf.

Byte scan over work/ascend_restored.bin (linear == guest addr, OQ-008),
then disassemble a short window at each hit to read the real instruction.
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

BIN = "/home/hrethric/projects/ascendancy/work/ascend_restored.bin"
D = open(BIN, "rb").read()
OFF = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x8fa
pat = OFF.to_bytes(4, "little")
md = Cs(CS_ARCH_X86, CS_MODE_32)

CODE_LO, CODE_HI = 0x1d4000 - 0x1d4000, len(D)  # obj0 code region, imagebase 0
hits = []
start = 0
while True:
    i = D.find(pat, start)
    if i < 0:
        break
    start = i + 1
    # decode backwards a little to find an instruction boundary containing it
    for back in range(1, 8):
        s = i - back
        if s < 0:
            break
        for ins in md.disasm(D[s:s + 16], s):
            if ins.address <= i < ins.address + ins.size:
                if "0x%x" % OFF in ins.op_str:
                    hits.append((s, ins.mnemonic, ins.op_str))
                break
seen = set()
for s, m, o in hits:
    k = (m, o)
    if k in seen:
        continue
    seen.add(k)
    print(f"0x{s:x}  {m} {o}")
print(f"\n{len(hits)} raw hits, {len(seen)} distinct instruction forms")
