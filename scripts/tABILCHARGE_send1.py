#!/usr/bin/env python3
"""t631-ABILCHARGE probe 8: enumerate senders of message ids to windows.

0x56ca4(eax=WM base 0x7a35c, edx=window index, ebx=mode/msg id, ecx, [esp]=p)
  -> window vtable+8 with dx = msg id.  This is the dispatcher.
Enumerate every call site of 0x56ca4 and the ebx value fed to it, grouped.
If msg id 1 has senders OTHER than a button press (e.g. window open / repaint
pump), then ABILITYWIN's msg-1 readiness leg runs at OPEN time.
"""
import re, struct, collections
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

TARGET = 0x56ca4
hits = []
for o in range(0x14bb0, 0x82bb0-5):
    if data[o] == 0xe8:
        rel = struct.unpack("<i", data[o+1:o+5])[0]
        if o + 5 + rel == TARGET:
            hits.append(o)
print(f"{len(hits)} call sites of 0x56ca4")

def back_trace(o, depth=40):
    """return list of insns before o, and the last ebx assignment seen"""
    start = max(0x14bb0, o-depth)
    insns = list(md.disasm(data[start:o+5], start))
    ebx = None
    for ins in insns:
        if ins.mnemonic == "mov" and ins.op_str.startswith("ebx,"):
            ebx = ins.op_str.split(",",1)[1].strip()
        if ins.mnemonic in ("xor",) and ins.op_str == "ebx, ebx":
            ebx = "0"
    return ebx, insns

groups = collections.defaultdict(list)
for o in hits:
    ebx, insns = back_trace(o)
    groups[ebx].append(o)
for k, v in sorted(groups.items(), key=lambda kv: str(kv[0])):
    print(f"  ebx={k}: {len(v)} sites {[hex(x) for x in v]}")
