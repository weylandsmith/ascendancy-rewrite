#!/usr/bin/env python3
"""tABIL-USE-2 step 2: what are the two writes on the not-ready leg?

  A. 0x37bc5..0x37be0: mov eax,[ebp+0x67]; edx=[[eax]+0x41]; ebx=2;
     eax=0x7a35c; push 0; call 0x56ca4          <-- what is this call?
  B. 0x37c49..0x37c75: strcpy [[ebp+0x67]+4]+0x20 <- static 0x1e "OK"

Prints: the string at 0x7a35c, the callee 0x56ca4 prologue, the 10 disp32
sites of 0x67 with context (who writes [obj+0x67]), and the button-draw
callee 0x2fb38 prologue + its label operand.
"""
import re
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def disasm(lo, hi, note, stop_at_ret=True):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        if stop_at_ret and ins.mnemonic == "ret" and ins.address > lo + 4:
            break


def cstr(a, limit=90):
    end = data.find(b"\0", a)
    s = data[a:end if 0 < end < a + limit else a + limit]
    try:
        return repr(s.decode("latin-1"))
    except Exception:
        return s.hex(" ")


print("string @0x7a35c =", cstr(0x7A35C))
print("string @0x7a36c =", cstr(0x7A36C))
print("string @0x7a37c =", cstr(0x7A37C))
print("static.txt id map spot-check: 0x1c/0x1d/0x1e live in the STATIC string")
print("pool, not this one — see work/r1/game/static.txt ids 28/29/30.")

disasm(0x56CA4, 0x56D40, "callee 0x56ca4 (called with eax=name, ebx=2, push 0)")

print("\n== the 10 disp32==0x67 sites, context ==")
pat = struct.pack("<I", 0x67)
for m in re.finditer(re.escape(pat), data):
    o = m.start()
    print(f"\n-- site {hex(o)} --")
    for ins in md.disasm(data[max(0, o - 14):o + 18], max(0, o - 14)):
        mark = "  <== " if ins.address <= o < ins.address + ins.size else "     "
        print(f"{mark}{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
