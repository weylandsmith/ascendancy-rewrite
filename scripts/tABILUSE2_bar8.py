#!/usr/bin/env python3
"""tABIL-USE-2 step 8: decode the child-config keyword pool (pool-relative
law OQ-011: imm + 0x82bb0 = file offset) and find the branch handling the
help block's `msg` keyword — WHICH CHILD FIELD does `msg N` write?
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def cstr(a, limit=40):
    end = data.find(b"\0", a)
    s = data[a:end if 0 < end < a + limit else a + limit]
    try: return repr(s.decode("latin-1"))
    except Exception: return s.hex(" ")

print("== keyword pool (immediate + 0x82bb0) ==")
for imm in (0x197b, 0x1985, 0x19b8, 0x1a0d, 0x1a13, 0x1a22, 0x1a31, 0x1a36,
            0x1a3c, 0x1a3f, 0x1a42, 0x1a47, 0x1a56, 0x1a65, 0x1a71, 0x1c8f,
            0x1ca1, 0x1cab, 0x84592, 0x845a1, 0x845a8, 0x845b7, 0x845c7, 0x845cd):
    a = imm + 0x82bb0 if imm < 0x80000 else imm
    print(f"  imm {hex(imm)} -> {hex(a)}: {cstr(a)}")

def disasm(lo, hi, note, limit=400):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        note2 = ""
        if ins.mnemonic == "push" and ins.op_str.startswith("0x"):
            try:
                imm = int(ins.op_str, 16)
                if imm < 0x80000: note2 = f"   ; {cstr(imm + 0x82bb0)}"
            except Exception: pass
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}{note2}")
        n += 1
        if n > limit: print("  ... truncated"); break

# the msg-keyword branch lives between the title branch (0x34493) and the
# PANE branch (0x34517) chain: dump 0x34780..0x349e5 (the tail of the chain)
disasm(0x34771, 0x349E5, "tail of the child-config keyword chain (msg?)", limit=260)
