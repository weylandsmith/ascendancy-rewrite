#!/home/hrethric/tools/revenv/bin/python3
"""tFLEETLIST-R9: who posts msg 0x191/0x192 to STATSHIPLST, and does the key
road arm the hold-repeat timer?

work/ascend_restored.bin is base-0 (file offset == address). Code region
[0x14bb0,0x82bb0) per the pointer law (docs/re/r1-savestate.md, OQ-011 CLOSED).

Method (per flowmap-fleetlist.md F0): a LINEAR SWEEP advancing by ins.size,
resyncing +1 when capstone yields nothing -- a raw byte scan for a disp32/immediate
finds bytes but not operands.

Prints:
  1. every decoded site in the code region whose operand is the immediate
     0x191 or 0x192 (any instruction form), with the enclosing function start
     (nearest preceding pushed-ebp prologue) so poster sites can be grouped.
  2. the callers of each poster function (E8 rel32 census).
  3. for each poster: does its body call fn_0x56374 (timer arm) / fn_0x5669c /
     fn_0x56730 / fn_0x56434 (repeat teardown) -- i.e. does the KEY road arm the
     same hold-repeat timer the mouse road arms at 0x333f2/0x3340f.
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

# ---- 1. linear sweep: decode the whole code region once, resync +1 on gaps ----
insns = {}          # addr -> (mnem, op_str, size)
addr = CODE_LO
while addr < CODE_HI - 15:
    chunk = DATA[addr:addr + 15]
    got = False
    for ins in md.disasm(chunk, addr):
        insns[ins.address] = (ins.mnemonic, ins.op_str, ins.size)
        addr = ins.address + ins.size
        got = True
        if addr >= CODE_HI - 15:
            break
    if not got:
        addr += 1
print(f"sweep: {len(insns)} instructions decoded in [{CODE_LO:#x},{CODE_HI:#x})")

TARGET_IMM = {0x191, 0x192, 0x193}

def imm_of(op_str):
    """all hex immediates in an operand string"""
    out = []
    for tok in op_str.replace(",", " ").split():
        if tok.startswith("0x"):
            try:
                out.append(int(tok, 16))
            except ValueError:
                pass
    return out

hits = []
for a in sorted(insns):
    mn, ops, sz = insns[a]
    if mn in ("push", "mov", "cmp", "sub", "add", "xor", "and", "or", "test", "movzx", "movsx"):
        for v in imm_of(ops):
            if v in TARGET_IMM:
                hits.append((a, mn, ops, v))
print(f"\n== 1. IMMEDIATE SITES for {sorted(hex(v) for v in TARGET_IMM)} ==")
for a, mn, ops, v in hits:
    print(f"  {a:#07x}  {mn:6s} {ops:38s}   imm={v:#x}")

# ---- function starts: nearest preceding 'push ebp' followed by 'mov ebp,esp' ----
def func_start(a):
    for b in range(a, max(a - 0x2000, CODE_LO), -1):
        if b in insns and insns[b][0] == "push" and insns[b][1] == "ebp":
            nxt = b + insns[b][2]
            if nxt in insns and insns[nxt][0] == "mov" and insns[nxt][1].startswith("esp"):
                return b
    return None

posters = {}
for a, mn, ops, v in hits:
    f = func_start(a)
    posters.setdefault(f, []).append((a, mn, ops, v))
print("\n== 1b. GROUPED BY ENCLOSING FUNCTION ==")
for f in sorted(posters, key=lambda x: (x is None, x)):
    print(f"\n  func {f:#07x}" if f else "\n  func <unknown>")
    for a, mn, ops, v in posters[f]:
        print(f"      {a:#07x}  {mn} {ops}   imm={v:#x}")

# ---- 2. callers of each poster function ----
print("\n== 2. E8 CALLERS OF EACH POSTER FUNCTION ==")
for f in sorted(posters, key=lambda x: (x is None, x)):
    if f is None:
        continue
    callers = []
    for a in sorted(insns):
        mn, ops, sz = insns[a]
        if mn == "call" and ops.startswith("0x"):
            try:
                if int(ops.split()[0], 16) == f:
                    callers.append(a)
            except ValueError:
                pass
    print(f"  {f:#07x} <- {len(callers)} site(s): " + ", ".join(f"{c:#x}" for c in callers[:20]))

# ---- 3. timer-arm / teardown calls inside each poster ----
TIMER = {0x56374: "arm(period)", 0x5669c: "input-change-sub",
         0x56730: "cancel", 0x56434: "slot-clear(-1)",
         0x5649c: "slot-read", 0x564d8: "slot-write",
         0x56b5c: "broadcast", 0x56ca4: "targeted-post"}
print("\n== 3. TIMER/POST CALLS INSIDE EACH POSTER FUNCTION ==")
for f in sorted(posters, key=lambda x: (x is None, x)):
    if f is None:
        continue
    # body extent: up to the next function start or +0x900
    end = f + 0x900
    found = {}
    for a in sorted(insns):
        if not (f <= a < end):
            continue
        mn, ops, sz = insns[a]
        if mn == "call" and ops.startswith("0x"):
            try:
                t = int(ops.split()[0], 16)
            except ValueError:
                continue
            if t in TIMER:
                found.setdefault(t, []).append(a)
    print(f"  func {f:#07x}: " + (", ".join(f"{TIMER[t]}@{hex(min(v))}" for t, v in sorted(found.items())) or "NONE"))
