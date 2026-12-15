#!/usr/bin/env python3
"""t631-ABILCHARGE probe 1: find the TRIGGER that collapses the ABILITYWIN
button bar when the ability is still CHARGING.

Hypotheses (from _wip_tABILUSE2.md W4/W6b, which claimed the opener 0x37b14
never probes readiness -> open shows BOTH faces):
  H1  a CALLER of the opener 0x37b14 probes readiness 0x43b50 (or sends msg 1)
      before/after opening.
  H2  the ABILITYWIN paint slot 0x37cf8 probes readiness before calling the
      generic layout pass 0x34a04.
  H3  neither -> TRIGGER UNKNOWN (say so; name the capture that settles it).

Roles (D46): 0x37b14 = TRIGGER-side opener; 0x43b50 = PREDICATE (readiness);
0x56ca4(idx,2) = RESOLVER (hide child); 0x37c49 relabel = RESOLVER.
"""
import re, struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

def find_calls(target, lo=0x14bb0, hi=0x82bb0):
    """E8 rel32 call sites of target inside obj0 code."""
    out = []
    for m in re.finditer(b"\xe8", data):
        o = m.start()
        if o + 5 > len(data):
            continue
        rel = struct.unpack("<i", data[o+1:o+5])[0]
        if o + 5 + rel == target and lo <= o < hi:
            out.append(o)
    return out

# --- H1: callers of the opener 0x37b14 -------------------------------------
callers = find_calls(0x37b14)
print("callers of opener 0x37b14:", [hex(c) for c in callers])
for c in callers:
    # show generous prologue context so a guard above the call is visible
    disasm(max(0x14bb0, c-0x60), c+0x20, f"caller context of 0x37b14 @{hex(c)}")

# --- does any caller reach 0x43b50 within +/-0x200? ------------------------
print("\n== callers containing a call to readiness probe 0x43b50 nearby ==")
for c in callers:
    near = [o for o in find_calls(0x43b50) if abs(o-c) < 0x200]
    print(f"  caller {hex(c)}: 0x43b50 calls within 0x200: {[hex(n) for n in near]}")

# --- all callers of the readiness predicate 0x43b50 ------------------------
pc = find_calls(0x43b50)
print("\nALL call sites of 0x43b50 (readiness predicate):", [hex(x) for x in pc])

# --- H2: the paint slot ----------------------------------------------------
disasm(0x37cf8, 0x37d80, "ABILITYWIN paint slot")

# --- the opener head -------------------------------------------------------
disasm(0x37b14, 0x37b70, "opener 0x37b14 head")
