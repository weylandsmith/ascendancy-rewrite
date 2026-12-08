#!/usr/bin/env python3
"""tABIL-USE-2 step 7: WHO SENDS MSG 1, and does a hidden child still click?

Established (bar6): the help-block `button` keyword ADVANCES the child index
(0x3443a `ADD [EBP+0x72],4` / `INC [EBP+0x66]`), and inside a button block
`title` writes child+0x20 (0x344a4, keyword 'TITLE' 0x845b7). So for help
abil19: child[0] = `Use^Ability`, child[1] = `Cancel`. The not-ready leg HIDES
child[0] (0x37bc5 -> 0x56ca4 mode 2) and relabels child[1] to "OK" — one bar
reading OK, exactly the witness.

OPEN: msg 1 (the query leg) — is it a button press or a window refresh? The
FIRE leg is msg 50 param1 1, and windows.txt gives BOTH ABILBUTTONs
SENDMESSAGE 50 SENDPARAM1 0, so the help-block `msg N` field must land in a
child field the click path sends. Probes:
  P3 child click dispatcher 0x26f60..0x270a0 (visibility test? which field is
     the message? which is param1?)
  P4 every reference to the ABILITYWIN handler 0x37b6c in the image (class
     record slot layout)
  P5 sibling handler msg-1 legs (0x3ad00 region calls 0x56ca4 mode 2 too) for
     corroboration of "msg 1 = refresh"
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(lo, hi, note, limit=400):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        n += 1
        if n > limit: print("  ... truncated"); break

disasm(0x26F60, 0x270A0, "P3 child click dispatcher", limit=200)

print("\n== P4 references to 0x37b6c / 0x37b14 (LE bytes) ==")
for target in (0x37B6C, 0x37B14):
    pat = struct.pack("<I", target)
    hits = [m.start() for m in re.finditer(re.escape(pat), data)]
    print(f"  {hex(target)}: {[hex(h) for h in hits]}")
    for h in hits:
        if h > 0x80000:
            print(f"   data ref at {hex(h)}; class record neighbourhood:")
            for off in range(-0x20, 0x24, 4):
                v = struct.unpack("<I", data[h+off:h+off+4])[0]
                mark = "  <== handler" if off == 0 else ""
                print(f"     {hex(h+off)}: {hex(v)}{mark}")

disasm(0x3AD00, 0x3AD60, "P5 sibling handler around its mode-2 calls", limit=60)
