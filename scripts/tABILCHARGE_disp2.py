#!/usr/bin/env python3
"""t631-ABILCHARGE probe 6: the window-class record at 0x8893c and the WM
dispatcher that calls the msg handler slot.
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

base = 0x88900
print("== window-class record region 0x88900..0x889a0 (u32 dump) ==")
for q in range(base, 0x889a0, 4):
    v = struct.unpack("<I", data[q:q+4])[0]
    mark = "  <== ABILITYWIN msg handler" if v == 0x37b6c else ("  <== paint" if v == 0x37cf8 else "")
    print(f"  {q:#08x}: {v:#x}{mark}")

print("\n== refs to 0x88934 (likely class-record base) ==")
print([hex(m.start()) for m in re.finditer(re.escape(struct.pack("<I", 0x88934)), data)])
print("== refs to 0x88938 ==")
print([hex(m.start()) for m in re.finditer(re.escape(struct.pack("<I", 0x88938)), data)])
print("== refs to 0x8893c ==")
print([hex(m.start()) for m in re.finditer(re.escape(struct.pack("<I", 0x8893c)), data)])
