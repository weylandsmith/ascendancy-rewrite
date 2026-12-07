#!/usr/bin/env python3
"""tSYS2-PLANET-ART: disassemble fn 0x1bfa4..0x1c9fe (the system-view FIELD
display-list item builder, list [obj+0x1d2a] stride 0x35 per tSYS2LANES F9/F10)
and print every instruction that touches the item fields the renderer fn 0x1a4f8
reads for its SHAPE-BLIT arm: +5 (shape slot), +7 (record index), +0xf (scale),
+0x13..+0x19 (ellipse radii), +0x1f (colour flag), +0x31/+0x33 (flags), plus
every shape-fetch call 0x1fc34 and every stride-0x35 item walk.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
LO, HI = 0x1bfa4, 0x1c9fe
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

WANT_DISP = ("+ 0x5]", "+ 0x7]", "+ 0xf]", "+ 0x13]", "+ 0x15]", "+ 0x17]",
             "+ 0x19]", "+ 0x1f]", "+ 0x31]", "+ 0x33]", "+ 0x25]", "+ 0x27]")
rows = []
for ins in md.disasm(data[LO:HI], LO):
    s = f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}"
    op = ins.op_str
    is_store = ins.mnemonic.lower().startswith("mov") and op.startswith(("byte ptr [", "word ptr [", "dword ptr [", "WORD PTR ["))
    dest = op.split(",")[0]
    interesting = any(d in dest for d in WANT_DISP)
    call = ins.mnemonic.lower() == "call"
    stride = "0x35" in op
    if interesting or (call and ins.op_str.strip() in ("0x1fc34", "0x5d5a1", "0x5efb8", "0x39a00", "0x53324", "0x53374", "0x530b4")) or stride:
        rows.append(s)
print(f"== fn 0x{LO:x}..0x{HI:x}: {len(rows)} interesting insns")
for r in rows:
    print(r)
