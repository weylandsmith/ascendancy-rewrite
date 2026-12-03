#!/usr/bin/env python3
"""tSYSSCR-9L P2 — esp-tracked disassembly of the row painter fn 0x14bc0.

Purpose: the 0x2fb38 name-text call args are read through SHIFTING [esp+K]
slots (pushes change K). Track esp from the prologue so every [esp+K] read
maps to a CANONICAL frame offset (esp0-0x8c = frame base after prologue),
then report who writes each slot. Removes the arg-slot misread failure mode
that bit t9J ('rec 0x11') and my own first pass this session.

Usage: tSYSSCR9l_esp.py [start] [end]
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

start = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x14BC0
end = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x14D10

# prologue: push esi, edi, ebp ; sub esp,0x80  -> frame base = esp0-0x8c
esp = 0
lines = list(md.disasm(data[start:end], start))
# seed from prologue
for i in lines:
    m, ops = i.mnemonic, i.op_str
    note = ""
    if m == "push":
        esp -= 4
        note = f"esp-=4 -> frame{esp:+#x}" if False else ""
    elif m == "pop":
        esp += 4
    elif m == "sub" and ops.startswith("esp,"):
        esp -= int(ops.split(",")[1], 16)
    elif m == "add" and ops.startswith("esp,"):
        esp += int(ops.split(",")[1], 16)
    elif m == "call":
        pass  # push of return addr is invisible to callee-relative esp maps
    elif m == "ret":
        esp += 4
    tag = ""
    if "[esp" in ops:
        import re as _re
        mm = _re.search(r"\[esp\s*\+\s*(0x[0-9a-f]+|\d+)\]", ops)
        if mm:
            k = int(mm.group(1), 0)
            tag = f"   ; [esp+0x{k:x}] = FRAME 0x{esp + k:x}"
    print(f"{i.address:05x}  {m} {ops}{tag}")
