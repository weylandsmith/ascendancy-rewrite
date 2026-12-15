#!/usr/bin/env python3
"""probe 4: CODE-ADDRESS IMMEDIATE BASE LAW.

Hypothesis from probe 2/3: the jmp-table at 0x3dc59 reads [eax*4 + 0x28fb8],
and the five case targets (0x3dc61/0x3dd17/0x3ddc0/0x3de5a/0x3e2c8) live at
FILE 0x3db68..0x3db7c.  0x3db68 - 0x14bb0 == 0x28fb8 exactly.  So immediates
that name a CODE address are CODE-SEGMENT-RELATIVE (base 0x14bb0 = obj0 code
start per OQ-011), while the disassembler shows file offsets.

Test the law on addresses whose tables are already documented:
  EVENTWIN paint slot 0x2b3b4, ABILITYWIN paint slot 0x37cf8,
  TYPE-10 paint slot 0x32950, the builder 0x3db80.
For each, report where the file holds the u32 X and where it holds X-0x14bb0.
"""
import struct
data = open("work/ascend_restored.bin", "rb").read()
CODE_BASE = 0x14bb0

for X in (0x3db80, 0x2b3b4, 0x37cf8, 0x32950, 0x34a04, 0x3aa0a, 0x3b6f3):
    for (name, v) in (("raw", X), ("code-rel", X - CODE_BASE)):
        le = struct.pack("<I", v)
        hits = []
        off = 0
        while True:
            i = data.find(le, off)
            if i < 0:
                break
            hits.append(i)
            off = i + 1
        code_hits = [h for h in hits if 0x14bb0 <= h < 0x82bb0]
        data_hits = [h for h in hits if h >= 0x82bb0 or h < 0x14bb0]
        print(f"X={hex(X)} {name}={hex(v)}: {len(hits)} hits "
              f"code-region={[hex(h) for h in code_hits][:6]} "
              f"data-region={[hex(h) for h in data_hits][:8]}")
    print()
