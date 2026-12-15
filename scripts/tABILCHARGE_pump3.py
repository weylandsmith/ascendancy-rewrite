#!/usr/bin/env python3
"""t631-ABILCHARGE probe 26 (DECISIVE on the trigger): read the pump's jump
table at 0x41220 correctly (indices 0..8, jump targets in 0x55e8e..0x56340) and
dump the msg id 1 case. If the pump handles id 1 as a generic refresh/repaint,
then msg 1 reaches EVERY window on refresh and ABILITYWIN's override makes the
collapse refresh-driven. If the pump has no id-1 case that broadcasts, the only
msg-1 source is a button's SENDMESSAGE param (help.txt `msg 1`).

Also verify the child record field map: +0x43 = parent window index,
+0x47 = the help.txt `msg N` value written at 0x3450f.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

print("== jump table at 0x41220 (9 cases, 0x55e77 cmp dx,8 / ja 0x56336) ==")
for i in range(9):
    v = struct.unpack("<I", data[0x41220+i*4:0x41224+i*4])[0]
    print(f"  msg {i}: -> {v:#x}")

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

# the child `msg` keyword writer at 0x3450f, with context, to confirm field +0x47
dis(0x344e0, 0x34520, "child 'msg' keyword writer (field +0x47?)")
