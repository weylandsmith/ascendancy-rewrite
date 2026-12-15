#!/usr/bin/env python3
"""t631-ABILCHARGE probe 16: identify the function containing the two msg-1
senders (0x3b6d3, 0x3b7ed) and what event reaches it. Resync-hunt its prologue,
then find its callers and the dispatch key that reaches the sender blocks.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def clean_run(start, size=0x40):
    """a plausible function start: disassembles >= size bytes with push/mov prologue"""
    try:
        ins = list(md.disasm(data[start:start+size], start))
    except Exception:
        return None
    if not ins or sum(i.size for i in ins) < size - 4:
        return None
    return ins

print("== prologue hunt backwards from 0x3b6d3 ==")
found = []
for s in range(0x3b200, 0x3b6d3):
    ins = clean_run(s, 0x60)
    if ins and ins[0].mnemonic in ("push", "mov", "sub", "enter") and ins[0].size <= 4:
        found.append((s, [f"{i.mnemonic} {i.op_str}" for i in ins[:6]]))
for s, d in found[:10]:
    print(f"  {s:#x}: " + " | ".join(d))

print("\n== dispatch head of the fn containing 0x3b6d3 (resync at each candidate) ==")
if found:
    s = found[-1][0]
    for ins in md.disasm(data[s:0x3b6d3+5], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
