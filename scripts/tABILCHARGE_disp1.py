#!/usr/bin/env python3
"""t631-ABILCHARGE probe 5: WHAT IS msg id 1 in the window handler contract?

The ABILITYWIN handler 0x37b6c dispatches on dx: <1 -> 0x37ca1 (generic),
==1 -> readiness QUERY leg, ==0x32 -> fire. If msg 1 is the WM's PAINT message
then the QUERY leg runs on EVERY REPAINT, not on the button press -- which
would explain the user's screenshot (dialog OPENED while charging shows one
centred OK) without any probe in the opener.

Probes:
 A. find the window-class vtable of ABILITYWIN: window obj +0xa7 = vtable,
    vtable[+0xc] = repaint, vtable[+8] = msg/state. Find where the handler
    0x37b6c is referenced (a vtable slot or a window-record table).
 B. find the WM dispatcher: code that loads a msg id and does call [vtable+8].
 C. enumerate msg ids used by OTHER handlers with a `cmp dx,1` first branch to
    see whether 1 behaves like paint (repaint = set +0x35/+0x39 = -1 then
    call vtable+0xc -- EXACTLY what 0x37c78 does!).
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def find_u32(val):
    pat = struct.pack("<I", val)
    return [m.start() for m in re.finditer(re.escape(pat), data)]

print("== A: absolute references to handler 0x37b6c (vtable/table entries) ==")
refs = find_u32(0x37b6c)
print([hex(r) for r in refs])
for r in refs:
    print(f"  ref@{hex(r)} neighbours:",
          " ".join(f"{struct.unpack('<I', data[q:q+4])[0]:#x}"
                   for q in range(r-0x10, r+0x14, 4)))

print("\n== also refs to paint slot 0x37cf8 ==")
print([hex(r) for r in find_u32(0x37cf8)])

print("\n== B: indirect call sites `call dword ptr [reg+8]` in obj0 ==")
hits = []
for o in range(0x14bb0, 0x82bb0-8):
    b = data[o]
    if b == 0xff and (data[o+1] & 0xc7) == 0x40:
        modrm = data[o+1]
        disp = modrm >> 6
        rm = modrm & 7
        if disp == 1 and rm == 0:   # [reg+disp8]
            d = struct.unpack("b", data[o+2:o+3])[0]
            if d == 8:
                hits.append(o)
print(len(hits), "sites of call [r+8] (disp8)")
print([hex(h) for h in hits][:60])
