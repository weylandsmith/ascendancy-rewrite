#!/usr/bin/env python3
"""tABIL-USE-2 step 10: DECIDE — is child+0x47 SENDMESSAGE or SENDPARAM1?

The windows.txt table loader parses SENDMESSAGE/SENDPARAM1 into child fields.
If SENDMESSAGE -> +0x47, then the help block's `msg 1` makes the Use child send
msg 1 (QUERY) and the collapse happens on PRESS. If SENDMESSAGE -> some other
offset and SENDPARAM1 -> +0x47, then the Use child sends 50/param1=1 = FIRE and
msg 1 must come from the window manager (open/refresh) instead.

Method: find the literal 'SENDMESSAGE' / 'SENDPARAM1' / 'SENDPARAM2' strings in
the data pool, find code referencing them, and read the child-field offset each
keyword writes.
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

KEYS = [b"SENDMESSAGE", b"SENDPARAM1", b"SENDPARAM2", b"SHAPEFRAME", b"NAME",
        b"PARENT", b"MOUSEFOCUS", b"WINITEMS", b"HELPINDEX"]
print("== literal keyword locations ==")
locs = {}
for k in KEYS:
    hits = [m.start() for m in re.finditer(re.escape(k + b"\0"), data)]
    locs[k] = hits
    print(f"  {k.decode():12s}: {[hex(h) for h in hits][:6]}")

def imm_refs(imm):
    pat = struct.pack("<I", imm)
    return [m.start() for m in re.finditer(re.escape(pat), data)]

def disasm(lo, hi, note, limit=90):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        n += 1
        if n > limit: print(" ... truncated"); break

for k in (b"SENDMESSAGE", b"SENDPARAM1", b"SENDPARAM2"):
    for h in locs[k][:3]:
        refs = imm_refs(h)
        print(f"\n{k.decode()} @ {hex(h)}: code refs {[hex(r) for r in refs]}")
        for r in refs:
            if r < 0x82000:
                disasm(max(0, r - 8), r + 60, f"{k.decode()} ref site {hex(r)}", limit=22)
