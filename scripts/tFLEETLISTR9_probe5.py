#!/home/hrethric/tools/revenv/bin/python3
"""tFLEETLIST-R9 probe 5: the keyboard consumer road.

Measured at probe 4: fn_0x2a6c0-ish reads INT 16h AH=1 (status) then AH=0
(get) and stores [0x484a0] = key-available flag (-1/0), [0x484c4] = scan code
word, [0x484c6] = char word; fn_0x2a5f0 reads INT 16h AH=2 -> [0x484c8] shift
flags and [0x484ac] (shift-bool, REFUTED-ROUTES 2025-12 line 2020).

This probe censuses every referrer of those four globals (linear sweep, per
flowmap F0) and dumps the consumer bodies, to find the key -> window-msg
translator and whether any path can deliver msg 0x191/0x192.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)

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

GLOBALS = {0x484a0: "key_available", 0x484c4: "scan_code",
           0x484c6: "key_char", 0x484c8: "shift_flags", 0x484ac: "shift_bool"}

print("== referrers of the keyboard globals (linear sweep, disp32) ==")
refs = {}
for a in sorted(insns):
    m, o, s = insns[a]
    for tok in o.replace(",", " ").replace("[", " ").replace("]", " ").split():
        if tok.startswith("0x"):
            try:
                v = int(tok, 16)
            except ValueError:
                continue
            if v in GLOBALS:
                refs.setdefault(v, []).append((a, m, o))
for g in sorted(refs):
    print(f"\n-- [{g:#x}] {GLOBALS[g]}: {len(refs[g])} referrers")
    for a, m, o in refs[g]:
        print(f"   {a:#07x}  {m:8s} {o}")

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

dump(0x2a6a0, 0x2a740, "the INT16 AH=1/AH=0 reader")
