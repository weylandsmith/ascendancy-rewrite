#!/usr/bin/env python3
"""t631-ABILCHARGE probe 12: enumerate senders of WINDOW messages (0x56ad4 =
queue msg to window index; ebx = msg id, edx = window index, ecx = param) and
read the WM dispatcher 0x56600..0x566c0 (ebx=eax site at 0x56689).

Goal: find a path that delivers msg id 1 to ABILITYWIN at/near OPEN time.
"""
import re, struct, collections
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x56620, 0x566d0, "WM dispatcher around 0x56689")

hits = []
for o in range(0x14bb0, 0x82bb0-5):
    if data[o] == 0xe8:
        rel = struct.unpack("<i", data[o+1:o+5])[0]
        if o + 5 + rel == 0x56ad4:
            hits.append(o)
print(f"\n== {len(hits)} call sites of 0x56ad4 (queue msg to window) ==")
groups = collections.defaultdict(list)
for o in hits:
    start = max(0x14bb0, o-40)
    ebx = edx = None
    for ins in md.disasm(data[start:o+5], start):
        if ins.mnemonic == "mov" and ins.op_str.startswith("ebx,"):
            ebx = ins.op_str.split(",",1)[1].strip()
        if ins.mnemonic == "mov" and ins.op_str.startswith("edx,"):
            edx = ins.op_str.split(",",1)[1].strip()
        if ins.mnemonic == "xor" and ins.op_str == "ebx, ebx": ebx = "0"
        if ins.mnemonic == "xor" and ins.op_str == "edx, edx": edx = "0"
    groups[(ebx, edx)].append(o)
for (ebx, edx), v in sorted(groups.items(), key=lambda kv: str(kv[0])):
    print(f"  msgid={ebx} winidx={edx}: {len(v)} {[hex(x) for x in v]}")
