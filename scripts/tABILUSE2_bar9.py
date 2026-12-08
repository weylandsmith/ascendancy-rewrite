#!/usr/bin/env python3
"""tABIL-USE-2 step 9: child+0x47 (the help-block `msg N` field) — who READS it?

Established: the helpwin child loader writes `msg N` into child+0x47
(0x344fc: edx = [[ebp+0x76]+0x67]+[ebp+0x72] deref; mov [edx+0x47],eax) and
`title` into child+0x20 (0x344a4, keyword 'TITLE' 0x845b7). windows.txt gives
ABILBUTTON0/1 SENDMESSAGE 50 / SENDPARAM1 0. Which field does the click path
send to the parent — and is +0x47 SENDMESSAGE, SENDPARAM1, or something else?
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

print("== readers/writers of [reg+0x47] (mod=01 rm=any disp8=0x47) ==")
pat = re.compile(rb"[\x8b\x89\x88\x3a\x38\xf6\xf7][\x40-\x4f]\x47")
hits = [m.start() for m in pat.finditer(data)]
print(len(hits), "sites:", [hex(h) for h in hits][:60])
for h in hits[:26]:
    print(f"\n-- {hex(h)} --")
    for ins in md.disasm(data[max(0, h-16):h+20], max(0, h-16)):
        mark = "  <== " if ins.address <= h < ins.address + ins.size else "     "
        print(f"{mark}{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
