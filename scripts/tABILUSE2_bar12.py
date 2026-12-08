#!/usr/bin/env python3
"""tABIL-USE-2 step 12: DECISIVE — does anything send msg/mode 1 to ABILITYWIN
at OPEN time? If yes the dialog opens collapsed; if no it opens with both
button faces and collapses only on the msg-1 (Use) leg.

Census said mode 1 reaches 0x56ca4 only at 0x3b6d3 and 0x3b7ed; the ABILITYWIN
open path is 0x55ffb..0x56010 (t409) and 0x56058 sends mode 0xd to something.
Dump all three regions.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def cstr(a, limit=40):
    end = data.find(b"\0", a)
    s = data[a:end if 0 < end < a + limit else a + limit]
    try: return repr(s.decode("latin-1"))
    except Exception: return s.hex(" ")

def disasm(lo, hi, note, limit=120):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        note2 = ""
        for tok in ins.op_str.split(", "):
            tok = tok.strip()
            if tok.startswith("0x") and tok[2:].isalnum():
                try:
                    imm = int(tok, 16)
                    if 0x82bb0 <= imm < 0x88000:
                        note2 = f"   ; {cstr(imm)}"
                    elif imm == 0x7a35c:
                        note2 = "   ; WM table base"
                except ValueError:
                    pass
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}{note2}")
        n += 1
        if n > limit: print(" ... truncated"); break

disasm(0x55FE0, 0x56070, "ABILITYWIN open path (rail msg 5) — does it send msg/mode 1 after 0x37b14?")
disasm(0x3B6A0, 0x3B800, "the only mode-1 senders 0x3b6d3 / 0x3b7ed — which window family?", limit=140)
