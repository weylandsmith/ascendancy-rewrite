#!/usr/bin/env python3
"""t631-ABILCHARGE probe 22: locate the function containing 0x3b28f (a SECOND
formatter of the countdown buffer window+0xcd0) and 0x3b6d3/0x3b7ed (the only
two direct senders of window msg id 1), then enumerate its callers.

Method: scan backwards for a standard prologue (push regs; mov ebp,esp;
sub esp,imm) and verify a clean linear decode from there to 0x3b700.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
TARGET = 0x3b700

def clean_from(start, upto=TARGET):
    try:
        ins = list(md.disasm(data[start:upto+0x40], start))
    except Exception:
        return None
    if not ins: return None
    covered = sum(i.size for i in ins)
    if covered < (upto - start): return None
    return ins

best = []
for s in range(0x3af00, 0x3b290):
    b0, b1 = data[s], data[s+1]
    is_prologue = (b0 in (0x55, 0x53, 0x56, 0x57) or
                   (b0 == 0x81 and b1 == 0xec) or (b0 == 0x83 and b1 == 0xec))
    if not is_prologue: continue
    ins = clean_from(s)
    if ins is None: continue
    txt = [f"{i.mnemonic} {i.op_str}" for i in ins[:8]]
    best.append((s, txt))
for s, txt in best[-6:]:
    print(f"candidate start {hex(s)}: " + " | ".join(txt))

if best:
    s = best[-1][0]
    print(f"\n===== function body {hex(s)}..0x3b340 =====")
    for ins in md.disasm(data[s:0x3b340], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
