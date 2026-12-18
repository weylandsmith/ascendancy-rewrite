#!/home/hrethric/tools/revenv/bin/python3
"""tFLEETLIST-R9 probe 4: THE KEY ROAD.

Corrected calling convention (measured this session): for the TARGETED poster
fn_0x56ca4 the MSG ID is in EBX (0x546e8 mov ebx,6 / 0x546fa mov ebx,7 = the
msg-6/7 leave/enter posts of flowmap R2/R3), EDX = target window slot, ECX =
arg. For the BROADCAST poster fn_0x56b5c the msg id is in EDX (0x54ab2 mov
edx,4 / 0x54b23 mov edx,5 = msg 4/5 per flowmap R4/R5).

Prints:
  A. heads of fn_0x56ca4 / fn_0x56b5c (confirm the arg roles)
  B. EVERY poster site with its ebx/edx msg-id setup (backward scan), so the
     full msg-id census is visible incl. computed ids
  C. the three INT 16h sites' function bodies (the key reader)
  D. fn_0x56e13 (posts msg 1 broadcast at 0x57003, msg 2 at 0x56f0f) — candidate
     key-event pump
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

insns = {}
addr = CODE_LO
while addr < CODE_HI - 15:
    got = list(md.disasm(DATA[addr:addr + 15], addr))
    if not got:
        addr += 1
        continue
    for ins in got:
        insns[ins.address] = (ins.mnemonic, ins.op_str, ins.size)
        addr = ins.address + ins.size
        if addr >= CODE_HI - 15:
            break

def dump(lo, hi, label):
    print(f"\n== {label}  [{lo:#x},{hi:#x}) ==")
    a = lo
    while a < hi:
        got = list(md.disasm(DATA[a:a+15], a))
        if not got:
            print(f"  {a:#07x}  (db {DATA[a]:02x})")
            a += 1
            continue
        for ins in got:
            print(f"  {ins.address:#07x}  {ins.mnemonic:8s} {ins.op_str}")
            a = ins.address + ins.size
            if a >= hi:
                break

dump(0x56b5c, 0x56bf0, "A1. fn_0x56b5c broadcast head")
dump(0x56ca4, 0x56d40, "A2. fn_0x56ca4 targeted head")

print("\n== B. POSTER SITES: msg-id setup (ebx for targeted, edx for broadcast) ==")
sites = sorted(a for a, (m, o, s) in insns.items()
               if m == "call" and o.startswith(("0x56b5c", "0x56ca4")))
for a in sites:
    mn, ops, sz = insns[a]
    want = "edx" if "56b5c" in ops else "ebx"
    prev = sorted(x for x in insns if a - 70 < x < a)
    setup = "???"
    for x in reversed(prev):
        m2, o2, _ = insns[x]
        if m2 in ("mov", "movsx", "movzx", "lea", "inc", "dec", "xor", "add", "sub") and o2.startswith(want):
            setup = f"{x:#07x} {m2} {o2}"
            if m2 == "xor" and o2.replace(" ", "") == f"{want},{want}":
                setup += " (=0)"
            break
    print(f"  {a:#07x} call {ops:9s} {want}<- {setup}")

dump(0x2a5e0, 0x2a640, "C1. int 0x16 @0x2a5f8")
dump(0x2a6c0, 0x2a740, "C2. int 0x16 @0x2a6e7 / 0x2a6fd")
dump(0x56e13, 0x57030, "D. fn_0x56e13 (posts msg 2 / msg 1 broadcast)")
