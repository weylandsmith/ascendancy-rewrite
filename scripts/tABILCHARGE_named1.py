#!/usr/bin/env python3
"""t631-ABILCHARGE probe 13: who sends msg id 1 to a NAMED window?

0x56ce4 = wrapper: (eax=WM base, edx=name string, bx=msg id, [esp+0x10]=param)
  -> 0x56d1c lookup by name -> 0x56ca4(index, msg). Enumerate every caller with
its name string and msg id. If anything sends msg 1 to "ABILITYWIN" outside a
button press, that is the OPEN-TIME TRIGGER for the collapse.
Also enumerate callers of 0x56ca4 whose ebx comes from a variable.
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
POOL = 0x82bb0   # data-pool base (OQ-011 pool-relative law: imm -> pool offset)

def cstr(off):
    try:
        end = data.index(b"\0", off)
        s = data[off:end]
        if s and all(32 <= b < 127 for b in s):
            return s.decode()
    except ValueError:
        pass
    return None

def callers_of(target, back=48):
    out = []
    for o in range(0x14bb0, 0x82bb0-5):
        if data[o] == 0xe8:
            rel = struct.unpack("<i", data[o+1:o+5])[0]
            if o + 5 + rel == target:
                out.append(o)
    res = []
    for o in out:
        start = max(0x14bb0, o-back)
        edx = ebx = None
        for ins in md.disasm(data[start:o+5], start):
            if ins.mnemonic == "mov" and ins.op_str.startswith("edx,"):
                edx = ins.op_str.split(",",1)[1].strip()
            if ins.mnemonic == "mov" and ins.op_str.startswith("ebx,"):
                ebx = ins.op_str.split(",",1)[1].strip()
            if ins.mnemonic == "xor" and ins.op_str == "ebx, ebx": ebx = "0"
        name = None
        if edx and edx.startswith("0x"):
            v = int(edx, 16)
            cand = v if v >= 0x82bb0 else None
            name = cstr(cand) if cand else None
        res.append((o, edx, ebx, name))
    return res

print("== callers of 0x56ce4 (send msg to NAMED window) ==")
for o, edx, ebx, name in callers_of(0x56ce4):
    print(f"  @{o:#x}: name={edx} ({name!r}) msg={ebx}")

print("\n== callers of 0x56d1c (lookup window by name) — name strings ==")
for o, edx, ebx, name in callers_of(0x56d1c):
    print(f"  @{o:#x}: name={edx} ({name!r}) ebx={ebx}")
