#!/home/hrethric/tools/revenv/bin/python3
"""tFLEETLIST-R9 probe 3: dump the candidate key-road regions.

  A. STATSHIPLST handler head 0x32664..0x32700 (msg dispatch)
  B. the add/sub 0x192 sites at 0x25bb8 / 0x25c44 / 0x2627a / 0x26670 / 0x26689
  C. fn_0x53d46 targeted post at 0x546f3 (msg id computed into ecx) 0x54600..0x54720
  D. broad sweep: ANY instruction whose operand immediates include 0x191/0x192
     (all mnemonics incl. lea), plus data-region u32/u16 tables equal to 0x191
     that a jump table might index.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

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

dump(0x32664, 0x32700, "A. STATSHIPLST handler head")
dump(0x25b90, 0x25c90, "B1. add eax/edx 0x192 site 0x25bb8/0x25c44")
dump(0x26250, 0x262a0, "B2. add eax 0x192 site 0x2627a")
dump(0x26640, 0x266c0, "B3. add/sub eax 0x192 sites 0x26670/0x26689")
dump(0x54660, 0x54720, "C. fn_0x53d46 targeted post w/ computed msg id")

print("\n== D. ALL immediate-0x191/0x192 sites (every mnemonic) ==")
a = CODE_LO
while a < CODE_HI - 15:
    got = list(md.disasm(DATA[a:a+15], a))
    if not got:
        a += 1
        continue
    for ins in got:
        toks = ins.op_str.replace(",", " ").replace("[", " ").replace("]", " ").split()
        for t in toks:
            if t.startswith("0x") and t.rstrip("l").lower() in ("0x191", "0x192", "0x190", "0x193", "0x194"):
                print(f"  {ins.address:#07x}  {ins.mnemonic:8s} {ins.op_str}")
        a = ins.address + ins.size
        if a >= CODE_HI - 15:
            break
    if not got:
        a += 1
