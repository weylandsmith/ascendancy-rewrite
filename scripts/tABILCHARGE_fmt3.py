#!/usr/bin/env python3
"""t631-ABILCHARGE probe 21 (DECISIVE): does the help-block loader 0x34148
SUBSTITUTE format arguments into a text record, or does it copy the raw text?

The msg-1 not-ready leg (0x37c11..0x37c48) sprintf's the record's OWN text
buffer (window+0xcd0) as the FORMAT string, with args (days, plural), into a
stack buffer and copies it back IN PLACE. If the loader stores help.txt's text
verbatim, then before any msg-1 the buffer still holds the literal template
"It will take %d day%s ..." -> a charging dialog's FIRST paint would render the
raw "%d day%s". That falsifies "opens collapsed" against the user's screenshot
(which shows a FORMATTED "23 days").
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

dis(0x341e8, 0x34300, "loader text/keyword branches (sprintf arg check)")
print("\n== 0x7739d (the loader's sprintf-ish) head ==")
dis(0x7739d, 0x773d0, "0x7739d")
print("\n== 0x76c79 (the msg-1 leg's sprintf) head ==")
dis(0x76c79, 0x76ca0, "0x76c79")
