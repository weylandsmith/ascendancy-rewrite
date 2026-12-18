#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS — every window handler table and what it does with MSG 3.

MECHANISM (probe 2, this session):
  BROADCAST fn_0x56b5c  0x56c6b `mov ebp,[eax+0xa7]`; 0x56c74 `call [ebp+8]`
      where edx = msg id (u16, sar 0x10 from the stack arg), ebx = arg1,
      ecx = arg2. The msg-3 poster is the input pump 0x54976 (ebx=[0x484c4]
      scancode, ecx=[0x484c6] ASCII char) after the game key dispatcher
      fn_0x54d18 returns -1 (tFLEETLIST-R9 F3).
  TARGETED fn_0x56ca4   0x56cd1/0x56cda same slot, msg id arrives in EBX.
  So [window+0xa7] = handler vtable, slot +8 = the msg dispatcher.

TABLE ADDRESS NORMALISATION (measured this session): the immediate stored at
[w+0xa7] appears in the restored image in BOTH spellings — obj1-RELATIVE
(e.g. 0x58e8 at 0x1ac21) and payload-ABSOLUTE (0x88498 at 0x1abe6), and
0x58e8 + 0x82bb0 == 0x88498 (pointer law OQ-011: obj1 data base). Normalise
imm < 0x82bb0 by +0x82bb0, then dedupe.

OUTPUT per distinct table: the vtable slots, the msg-id compares inside the
+8 handler (with the taken branch), whether it reads the key words
[0x484c4]/[0x484c6], and whether it tails into the generic fn_0x336b4 (which
DROPS msg 3 at 0x30fa9).
"""
import pickle, re, struct, sys

DATA = open("work/ascend_restored.bin", "rb").read()
idx = pickle.load(open("scratchpad/msg3_insn_index.pkl", "rb"))
insns = idx["insns"]
LO, HI = idx["lo"], idx["hi"]
OBJ1 = 0x82BB0

def u32(a):
    return struct.unpack_from("<I", DATA, a)[0]

inst_re = re.compile(r"\[(?:e?[abcds]i|e?[abcds]x|ebp|esp) \+ 0xa7\]")
tables = {}
for a in sorted(insns):
    mn, ops, sz = insns[a]
    if mn == "mov" and inst_re.search(ops):
        dst, src = [t.strip() for t in ops.split(",", 1)]
        if src.startswith("0x"):
            v = int(src, 16)
            v = v + OBJ1 if v < OBJ1 else v
            tables.setdefault(v, []).append(a)

def fn_extent(h, limit=0x1800):
    """reachable basic-block set from h, stopping at ret/jmp-out."""
    seen, work, calls = set(), [h], set()
    end = min(h + limit, HI)
    while work:
        a = work.pop()
        while a < end and a in insns:
            if a in seen:
                break
            seen.add(a)
            mn, ops, sz = insns[a]
            if mn in ("call", "jmp") and ops.startswith("0x"):
                t = int(ops.split()[0], 16)
                if mn == "call":
                    calls.add(t)
                    a += sz
                    continue
                if LO <= t < HI and t not in seen:
                    work.append(t)
                break
            if mn.startswith("j"):
                m = re.match(r"(0x[0-9a-f]+)$", ops)
                if m:
                    t = int(m.group(1), 16)
                    if LO <= t < HI and t not in seen:
                        work.append(t)
                a += sz
                continue
            if mn == "ret":
                break
            a += sz
    return seen, calls

CMP = re.compile(r"^(?P<reg>dx|edx|ax|eax),\s*(?P<val>0x[0-9a-f]+|\d+)$")
MSGREGS = {"dx", "edx"}
MOV_FROM_MSG = re.compile(r"^(?:dx|edx|ax|eax)$")
GENERIC = 0x336b4

def msg_regs(body):
    """32-bit-level forward-prop: full regs that received the entry msg-id reg.
    Handlers do `mov edi,edx` / `mov ebp,edx` early and compare the copy, so
    propagation at 32-bit granularity is required (dx -> edx -> edi)."""
    regs = {"edx"}
    changed = True
    while changed:
        changed = False
        for a in sorted(body):
            mn, ops, sz = insns[a]
            if mn not in ("mov", "movsx", "movzx"):
                continue
            parts = [t.strip() for t in ops.split(",", 1)]
            if len(parts) != 2:
                continue
            d, s = parts
            s32 = {"dx": "edx", "edx": "edx"}.get(s)
            d32 = {"ax": "eax", "dx": "edx", "bx": "ebx", "cx": "ecx",
                   "si": "esi", "di": "edi", "bp": "ebp",
                   "eax": "eax", "ebx": "ebx", "ecx": "ecx", "edx": "edx",
                   "esi": "esi", "edi": "edi", "ebp": "ebp"}.get(d)
            if s32 in regs and d32 and d32 not in regs:
                regs.add(d32); changed = True
    return regs

rows = []
for v in sorted(tables):
    h = u32(v + 8)
    slots = [u32(v + 4 * k) for k in range(6)]
    body, calls = fn_extent(h) if LO <= h < HI else (set(), set())
    mregs = msg_regs(body)
    arms, keyreads = [], []
    for a in sorted(body):
        mn, ops, sz = insns[a]
        if mn == "cmp":
            m = CMP.match(ops.replace("dword ptr ", ""))
            if m and {"dx": "edx", "ax": "eax"}.get(m.group("reg"), m.group("reg")) in mregs:
                nxt = a + sz
                taken = insns.get(nxt, ("", "", 0))[1].split()[0] if nxt in insns else "?"
                arms.append((a, int(m.group("val"), 0), insns[nxt][0] if nxt in insns else "?", taken))
        if "0x484c4" in ops or "0x484c6" in ops:
            keyreads.append((a, mn, ops))
        if mn in ("jmp", "call") and ops.startswith("dword ptr ["):
            keyreads.append((a, "INDIRECT-" + mn, ops))
    rows.append((v, h, slots, arms, keyreads, GENERIC in calls, len(body)))

print(f"== {len(tables)} distinct handler tables ({len(rows)} after normalising obj1 base) ==")
print(f"{'table':>8} {'+8 handler':>11} {'->generic336b4':>14} {'body':>6}  msg-id cmps inside handler")
for v, h, slots, arms, keyreads, gen, nb in rows:
    aid = sorted(set(i for _, i, _, _ in arms))
    kr = " KEYREAD" if keyreads else ""
    print(f"{v:#8x} {h:#11x} {str(gen):>14} {nb:>6}  " + " ".join(hex(i) for i in aid) + kr)
    for a, i, jmn, tgt in arms:
        if i in (2, 3, 4, 5, 6, 7):
            print(f"        {a:#07x} cmp dx,{i:#x} -> {jmn} {tgt}")
    for a, mn, ops in keyreads:
        print(f"        KEY {a:#07x} {mn} {ops}")
print()
print("== slot map (+0,+4,+8,+0xc,+0x10,+0x14) ==")
for v, h, slots, *_ in rows:
    print(f"{v:#8x} " + " ".join(f"{s:#x}" for s in slots))
