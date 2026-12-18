#!/home/hrethric/tools/revenv/bin/python3
"""tFLEETLIST-R9 probe 2: the KEYBOARD input road.

Q: which code posts msg 0x191/0x192 (the STATSHIPLST pager ids) besides the
mouse press road at 0x333de/0x333fb? Is there a key->msg translator?

Prints:
  A. every call site of fn_0x56b5c (broadcast) / fn_0x56ca4 (targeted post)
     with the preceding edx (msg id) setup, so we can census WHICH msg ids the
     engine posts from where.
  B. INT 16h / INT 9 / keyboard-ish sites (cd 16, cd 09) and their enclosing fn.
  C. data-region tables containing 0x191/0x192 as u16/u32 values, with code
     referrers (disp32) to the table address.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

insns = {}
addr = CODE_LO
while addr < CODE_HI - 15:
    got = False
    for ins in md.disasm(DATA[addr:addr + 15], addr):
        insns[ins.address] = (ins.mnemonic, ins.op_str, ins.size)
        addr = ins.address + ins.size
        got = True
        if addr >= CODE_HI - 15:
            break
    if not got:
        addr += 1

def sdis(lo, hi):
    return " | ".join(f"{a:#07x} {m} {o}" for a, (m, o, s) in
                      sorted((a, insns[a]) for a in range(lo, hi) if a in insns))

def func_start(a):
    for b in range(a, max(a - 0x3000, CODE_LO), -1):
        e = insns.get(b)
        if e and e[0] == "push" and e[1] == "ebp":
            nxt = b + e[2]
            n = insns.get(nxt)
            if n and n[0] == "mov" and n[1].replace(" ", "") in ("ebp,esp",):
                return b
    return None

POSTERS = {0x56b5c: "broadcast", 0x56ca4: "targeted"}
print("== A. POST CALL SITES + msg-id (edx) SETUP ==")
sites = [a for a, (m, o, s) in insns.items()
         if m == "call" and o.startswith("0x") and (o.split()[0].startswith("0x56b5c") or o.split()[0].startswith("0x56ca4"))]
sites.sort()
print(f"{len(sites)} sites")
for a in sites:
    mn, ops, sz = insns[a]
    which = POSTERS[0x56b5c] if "56b5c" in ops else POSTERS[0x56ca4]
    # backward scan up to 40 bytes for the last edx assignment
    prev = [x for x in insns if x < a and x > a - 60]
    prev.sort()
    setup = ""
    for x in reversed(prev):
        m2, o2, _ = insns[x]
        if m2 in ("mov", "movsx", "movzx") and o2.startswith("edx"):
            setup = f"{x:#07x} {m2} {o2}"
            break
    f = func_start(a)
    print(f"  {a:#07x} call {ops:10s} [{which:9s}] edx<- {setup or '???':38s} fn={f and hex(f)}")

print("\n== B. SOFTWARE INTS (cd) IN CODE ==")
for a in sorted(insns):
    m, o, s = insns[a]
    if m == "int":
        print(f"  {a:#07x} int {o}   fn={func_start(a) and hex(func_start(a))}")

print("\n== C. DATA VALUES 0x191/0x192 (u16/u32) IN THE DATA REGION + referrers ==")
DATA_LO, DATA_HI = CODE_HI, min(len(DATA), 0x8cc83)
cands = []
for a in range(DATA_LO, DATA_HI - 4):
    v16 = int.from_bytes(DATA[a:a+2], "little")
    if v16 in (0x191, 0x192, 0x190, 0x193):
        cands.append((a, "u16", v16))
print(f"{len(cands)} raw u16 candidates in [{DATA_LO:#x},{DATA_HI:#x}) (noisy)")
# referrers: disp32 in code pointing at any candidate
disp = {}
for a, (m, o, s) in insns.items():
    for tok in o.replace(",", " ").replace("[", " ").replace("]", " ").split():
        if tok.startswith("0x"):
            try:
                v = int(tok, 16)
            except ValueError:
                continue
            if DATA_LO <= v < DATA_HI:
                disp.setdefault(v, []).append(a)
hits = [(a, v, disp.get(a, [])) for a, k, v in cands if disp.get(a)]
print(f"  candidates WITH code referrers: {len(hits)}")
for a, k, v in hits[:40]:
    rs = disp[a]
    print(f"   {a:#07x} = {v:#x} referrers: " + ", ".join(f"{r:#x}({insns[r][0]} {insns[r][1]})" for r in sorted(rs)[:6]))
