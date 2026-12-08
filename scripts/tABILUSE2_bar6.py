#!/usr/bin/env python3
"""tABIL-USE-2 step 6: the two semantics the port's click law depends on.

  P1 Which keyword advances the child index in the child-config loader
     (0x34380..0x34440) — i.e. is child[0] the FIRST `button` block?
  P2 Which child field does the help block's `msg N` write — SENDMESSAGE or
     SENDPARAM1? (Decides whether `button / msg 1` sends 1 or 50/1.)
  P3 The child click dispatcher 0x26f60..0x27090: what msg/params does a child
     window send to its parent when clicked?
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def cstr(a, limit=48):
    end = data.find(b"\0", a)
    s = data[a:end if 0 < end < a + limit else a + limit]
    try: return repr(s.decode("latin-1"))
    except Exception: return s.hex(" ")

def disasm(lo, hi, note, limit=400):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        note2 = ""
        if ins.mnemonic == "mov" and ", 0x" in ins.op_str:
            try:
                imm = int(ins.op_str.split(", 0x")[1], 16)
                if 0x84000 <= imm < 0x86000:
                    note2 = f"   ; {cstr(imm)}"
            except Exception:
                pass
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}{note2}")
        n += 1
        if n > limit: print("  ... truncated"); break

disasm(0x34380, 0x34444, "P1 child-index advance")
disasm(0x345E0, 0x34780, "P2 rest of the keyword chain (msg? shape? sound?)")
disasm(0x26F60, 0x27090, "P3 child click dispatcher")
