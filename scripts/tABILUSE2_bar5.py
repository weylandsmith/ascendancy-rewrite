#!/usr/bin/env python3
"""tABIL-USE-2 step 5: (A) opener 0x37b14 — does opening run the query leg?
(B) 0x56ca4 call-site census with the mode constant each caller passes.
(C) keyword strings the child-config loader parses (0x1a0d/0x1a13/0x1a22/
    0x1a31/0x1a3c/0x845a8/0x845b7/0x845c7/0x845cd).
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(lo, hi, note, limit=200):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        n += 1
        if n > limit: print("  ... truncated"); break

def cstr(a, limit=60):
    end = data.find(b"\0", a)
    s = data[a:end if 0 < end < a + limit else a + limit]
    try: return repr(s.decode("latin-1"))
    except Exception: return s.hex(" ")

disasm(0x37B14, 0x37B90, "A. ABILITYWIN opener 0x37b14 (does it query at open?)")

print("\n== B. call sites of 0x56ca4 with the preceding mov ebx,imm ==")
target = 0x56CA4
found = 0
for m in re.finditer(b"\xe8", data):
    o = m.start()
    rel = struct.unpack("<i", data[o+1:o+5])[0]
    if o + 5 + rel == target:
        ctx = list(md.disasm(data[max(0,o-26):o+5], max(0, o-26)))
        mode = "?"
        for ins in ctx:
            if ins.mnemonic == "mov" and ins.op_str.startswith("ebx,"):
                mode = ins.op_str.split(",")[1].strip()
        print(f"  call@{hex(o)}  ebx={mode}")
        found += 1
print(f"  {found} call sites")

print("\n== C. loader keyword strings ==")
for a in (0x1a0d, 0x1a13, 0x1a22, 0x1a31, 0x1a3c, 0x845a8, 0x845b7, 0x845c7, 0x845cd):
    print(f"  {hex(a)}: {cstr(a)}")
print("\n== static.txt id check (0x1c/0x1d/0x1e live where?) ==")
# static string getter 0x21a20: dump its head to see the table base
disasm(0x21A20, 0x21A60, "getter 0x21a20 head", limit=25)
