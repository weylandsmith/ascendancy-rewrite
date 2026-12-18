#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS step 4 — for every handler table, trace what MSG 3 does.

For each distinct [w+0xa7] handler: walk the msg-id dispatch tree from the
handler entry following the branch that msg id == 3 takes, printing each
decision, until reaching either
  (a) a tail/recursive call into the generic handler fn_0x336b4 -> drop at
      0x30fa9 (msg 3 falls off the 2/3 arm: 0x30f55 cmp dx,2 / jb 0x30f9f;
      0x30f9f cmp dx,1 / je 0x30d37; else 0x30fa9 xor eax,eax; ret), or
  (b) a consumer block (no exit for id 3 — print the block's calls), or
  (c) the handler's own ret with no msg-3 arm (default path).

Prints, per table: window-name hint = the installer function's enclosing
string reference if any (skipped; tables keyed by handler address), the path,
and the verdict CONSUMES / DROPS-VIA-GENERIC / DEFAULT-RET.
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
    if mn == "mov" and inst_re.search(ops) and ops.split(",")[1].strip().startswith("0x"):
        v = int(ops.split(",")[1].strip(), 16)
        v = v + OBJ1 if v < OBJ1 else v
        tables.setdefault(v, []).append(a)

MSGREG32 = {"dx": "edx", "ax": "eax", "edx": "edx", "eax": "eax"}
CMP = re.compile(r"^(?P<reg>dx|edx|ax|eax),\s*(?P<val>0x[0-9a-f]+|\d+)$")

def prop_regs(entry, limit=0x1800):
    """reachable set + regs receiving the msg-id reg."""
    seen, work = set(), [entry]
    end = min(entry + limit, HI)
    while work:
        a = work.pop()
        while a < end and a in insns and a not in seen:
            seen.add(a)
            mn, ops, sz = insns[a]
            if mn in ("call",):
                a += sz; continue
            if mn.startswith("j"):
                m = re.match(r"(0x[0-9a-f]+)$", ops)
                if m and LO <= int(m.group(1), 16) < HI:
                    work.append(int(m.group(1), 16))
                a += sz; continue
            if mn == "ret":
                break
            a += sz
    regs = {"edx"}
    changed = True
    while changed:
        changed = False
        for a in sorted(seen):
            mn, ops, sz = insns[a]
            if mn in ("mov", "movsx", "movzx"):
                parts = [t.strip() for t in ops.split(",", 1)]
                if len(parts) != 2:
                    continue
                d, s = parts
                s32 = MSGREG32.get(s, s if s in ("edx",) else None)
                d32 = {"ax":"eax","dx":"edx","bx":"ebx","cx":"ecx","si":"esi",
                       "di":"edi","bp":"ebp","eax":"eax","ebx":"ebx","ecx":"ecx",
                       "edx":"edx","esi":"esi","edi":"edi","ebp":"ebp"}.get(d)
                if s32 == "edx" and d32 and d32 not in regs:
                    regs.add(d32); changed = True
    return seen, regs

def trace_msg3(entry, limit=0x1800):
    """follow msg==3 through the dispatch tree; return (verdict, path, calls)."""
    seen, regs = prop_regs(entry, limit)
    path, calls = [], []
    a, steps = entry, 0
    while a is not None and steps < 60:
        steps += 1
        if a not in insns:
            path.append((a, "<not decoded>")); break
        mn, ops, sz = insns[a]
        if a == 0x336b4:
            path.append((a, "JMP/CALL generic fn_0x336b4 -> 0x30f55 -> 0x30fa9 DROP msg3"))
            return "DROPS-VIA-GENERIC", path, calls
        if mn == "call" and ops.startswith("0x"):
            t = int(ops.split()[0], 16)
            calls.append((a, t))
            if t == 0x336b4:
                path.append((a, f"call {t:#x} generic -> DROP"))
                return "DROPS-VIA-GENERIC", path, calls
            a += sz; continue
        if mn == "cmp":
            m = CMP.match(ops.replace("dword ptr ", ""))
            if m and MSGREG32.get(m.group("reg"), m.group("reg")) in regs:
                val = int(m.group("val"), 0)
                nxt = a + sz
                jm = insns.get(nxt, ("", "", 0))[0]
                tgt = insns.get(nxt, ("", "", 0))[1].split()[0] if nxt in insns else "?"
                path.append((a, f"cmp {m.group('reg')},{val:#x} -> {jm} {tgt}"))
                taken = None
                if jm.startswith("j"):
                    t = int(tgt, 16) if tgt.startswith("0x") else None
                    if jm in ("je","jz"):      taken = t if val == 3 else None
                    elif jm in ("jne","jnz"):  taken = None if val == 3 else t
                    elif jm in ("jb","jnae","jc"): taken = t if 3 < val else None
                    elif jm in ("jbe","jna"):  taken = t if 3 <= val else None
                    elif jm in ("jae","jnb"):  taken = t if 3 >= val else None
                    elif jm in ("ja","jnbe"):  taken = t if 3 > val else None
                    elif jm in ("jl","jnge"):  taken = t if 3 < val else None
                    elif jm in ("jle","jng"):  taken = t if 3 <= val else None
                    elif jm in ("jge","jnl"):  taken = t if 3 >= val else None
                    elif jm in ("jg","jnle"):  taken = t if 3 > val else None
                    nxt2 = nxt + insns[nxt][2] if nxt in insns else None
                    a = taken if taken is not None else nxt2
                    continue
            a += sz; continue
        if mn == "jmp" and ops.startswith("0x"):
            a = int(ops.split()[0], 16); continue
        if mn == "ret":
            path.append((a, "ret (msg-3 path ends here)"))
            return "DEFAULT-RET", path, calls
        a += sz
    return "WALK-TRUNCATED", path, calls

handlers = sorted({u32(v + 8) for v in tables})
print(f"{len(tables)} tables, {len(handlers)} distinct +8 handlers")
for v in sorted(tables):
    h = u32(v + 8)
    verdict, path, calls = trace_msg3(h)
    print(f"\ntable {v:#x} handler {h:#x} installs@ " + ",".join(f"{s:x}" for s in tables[v][:4]))
    print(f"  verdict(msg3) = {verdict}")
    for a, note in path[:14]:
        print(f"    {a:#07x}  {note}")
