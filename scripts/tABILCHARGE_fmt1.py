#!/usr/bin/env python3
"""t631-ABILCHARGE probe 18: is the '%d day%s' countdown template formatted at
PARSE time (block loader 0x34148) or PAINT time (generic painter 0x34a04), or
ONLY in the msg-1 not-ready leg (0x37bc5)?

Sites: 0x3b28f/0x3b2b5 touch window+0xcd0 (the formatted countdown buffer).
Identify their function, its callers, and whether 0x34148/0x34a04 contain any
sprintf (0x76c79) call over a record's text.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

# resync the function around 0x3b28f: scan back for a clean prologue
start = None
for s in range(0x3b150, 0x3b290):
    try:
        ins = list(md.disasm(data[s:s+0x120], s))
    except Exception:
        continue
    if sum(i.size for i in ins) >= 0x110 and ins[0].mnemonic in ("push", "sub", "mov"):
        start = s
print("resync candidate for fn containing 0x3b28f:", hex(start) if start else None)
if start:
    dis(start, 0x3b320, "fn around 0x3b28f")
