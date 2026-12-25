#!/usr/bin/env python3
"""tP10-SHIPBUILDER: locate the vendor's ship-NAME popup by finding every call
site of the static-string getter 0x21a20 that loads index 34 ("Name Your Ship")
or 35 ("Rename Your Ship?") or 31 ("Name Your Colony").

Static trust boundary (STATE.md guardrails): rel32 call edges are trusted; the
`mov eax, imm` index operands here are CODE immediates, not data immediates, so
reading them out of work/ascend_restored.bin is in bounds (tNOTATION-1 forbids
reading DATA immediates from the restored image).

Getter law: docs/re/_wip_tSYS2DETAIL2_F5.md -- 0x21a20 is the global string-table
accessor, index in eax, returns pointer.
String ids: extracted/ascend00/static.txt slots #31/#34/#35 (planwin.cpp region).

Run under /home/hrethric/tools/revenv/bin/python.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

IMG = "work/ascend_restored.bin"
GETTER = 0x21a20
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
WANT = {0x22: "Name Your Ship", 0x23: "Rename Your Ship?",
        0x1f: "Name Your Colony"}

data = open(IMG, "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

# 1. every call site of the getter in the code range
sites = []
i = CODE_LO
while True:
    i = data.find(b"\xe8", i + 1, CODE_HI)
    if i < 0:
        break
    rel = int.from_bytes(data[i + 1:i + 5], "little", signed=True)
    if (i + 5 + rel) & 0xFFFFFFFF == GETTER:
        sites.append(i)
print(f"getter 0x21a20 call sites in [{CODE_LO:#x},{CODE_HI:#x}): {len(sites)}")
print("sites:", ", ".join(hex(s) for s in sites))

# 2. for each, decode the preceding 40 bytes; record the last eax immediate load
hits = {}
allidx = {}
for s in sites:
    start = max(CODE_LO, s - 40)
    insns = list(md.disasm(data[start:s + 5], start))
    idx = None
    for ins in insns[:-1]:
        if ins.mnemonic == "mov" and ins.op_str.startswith("eax,"):
            op = ins.op_str.split(",", 1)[1].strip()
            if op.startswith("0x"):
                try:
                    idx = int(op, 16)
                except ValueError:
                    pass
    allidx[s] = idx
    if idx in WANT:
        hits[s] = (idx, insns)

for s in sorted(allidx):
    print(f"  site {s:#07x} eax-imm={allidx[s]}")

for s, (idx, insns) in sorted(hits.items()):
    print(f"\n=== call {s:#x} index {idx} (static.txt #{idx} = {WANT[idx]!r}) ===")
    for ins in insns:
        print(f"  {ins.address:05x}  {ins.mnemonic} {ins.op_str}")
