#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS step 5 (v2) — msg-3 consumer trace, per-handler recursive descent.

Calling convention (MEASURED this session from the broadcast pump fn_0x56b5c):
  0x56b62 mov edi,eax / 0x56b64 mov [esp+8],dx (msg id) / 0x56b69 mov [esp],ebx
  (arg1) / 0x56b6c mov [esp+4],ecx (arg2) ... 0x56c68 mov ebx,[esp] /
  0x56c6b mov ebp,[eax+0xa7] / 0x56c71 sar edx,0x10 / 0x56c74 call [ebp+8]
  => handler(entry eax=window, edx=msg id, ebx=arg1, ecx=arg2)
  For MSG 3 (posted at pump 0x54976): ebx = [0x484c4] SCANCEODE,
  ecx = [0x484c6] ASCII CHAR.

Method: recursive-descent decode from each handler entry (the linear sweep
misaligns at 0x51cc4/0x320f8 — both decode cleanly from their own entry),
follow the msg-id==3 path through jcc trees AND `jmp [reg*4+disp]` jump tables
(linear-form index tracking eax = edx + k), do NOT recurse into calls (record
them as leaves), and annotate every leaf with the reads of ecx (char) and ebx
(scancode) along the taken path.
"""
import pickle, re, struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
LO, HI = 0x14BB0, 0x82BB0
OBJ1 = 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)
def decode(a):
    if not (LO <= a < HI):
        return None
    for ins in md.disasm(DATA[a:a+15], a):
        return (ins.mnemonic, ins.op_str, ins.size)
    return None
def u32(a): return struct.unpack_from("<I", DATA, a)[0]

inst_re = re.compile(r"\[(?:e?[abcds]i|e?[abcds]x|ebp|esp) \+ 0xa7\]")
tables = {}
for a in range(LO, HI):
    d = decode(a)
    if d and d[0] == "mov" and inst_re.search(d[1]) and d[1].split(",")[1].strip().startswith("0x"):
        v = int(d[1].split(",")[1].strip(), 16)
        v = v + OBJ1 if v < OBJ1 else v
        tables.setdefault(v, a)
handlers = sorted({u32(v + 8) for v in tables})

CMP = re.compile(r"^(?P<reg>[a-z]+),\s*(?P<val>0x[0-9a-f]+|\d+)$")
R32 = {"ax":"eax","dx":"edx","bx":"ebx","cx":"ecx","si":"esi","di":"edi","bp":"ebp",
       "eax":"eax","ebx":"ebx","ecx":"ecx","edx":"edx","esi":"esi","edi":"edi","ebp":"ebp"}
JCOND = {
    "je": lambda c,v: c==v, "jz": lambda c,v: c==v,
    "jne": lambda c,v: c!=v, "jnz": lambda c,v: c!=v,
    "jb": lambda c,v: c<v, "jnae": lambda c,v: c<v, "jc": lambda c,v: c<v,
    "jbe": lambda c,v: c<=v, "jna": lambda c,v: c<=v,
    "jae": lambda c,v: c>=v, "jnb": lambda c,v: c>=v,
    "ja": lambda c,v: c>v, "jnbe": lambda c,v: c>v,
    "jl": lambda c,v: c<v, "jnge": lambda c,v: c<v,
    "jle": lambda c,v: c<=v, "jng": lambda c,v: c<=v,
    "jge": lambda c,v: c>=v, "jnl": lambda c,v: c>=v,
    "jg": lambda c,v: c>v, "jnle": lambda c,v: c>v,
}

BODY = {}
def body_of(entry, limit=0x2400):
    """linear sweep from the handler's OWN entry so every walk step sits on a
    real instruction boundary (the global sweep misaligns at 0x51cc4/0x320f8)."""
    if entry in BODY:
        return BODY[entry]
    d = {}
    a = entry
    end = min(entry + limit, HI)
    while a < end:
        ins = decode(a)
        if ins:
            d[a] = ins
            a += ins[2]
        else:
            a += 1
    BODY[entry] = d
    return d

def trace(entry, msg_id=3, budget=4000):
    bd = body_of(entry)
    def decode2(a):
        return bd.get(a)
    """state: (addr, path, visited, lin{reg:(coef,const) wrt edx}, reads)
    lin tracks eax/ecx/edx as linear fns of the incoming msg id (edx)."""
    out = []
    stack = [(entry, [], frozenset(), {"edx": (1, 0)}, [])]
    steps = 0
    while stack and steps < budget:
        a, path, vis, lin, reads = stack.pop()
        steps += 1
        while True:
            if a in vis or decode2(a) is None:
                out.append((path + [f"{a:#x}?"], "UNRESOLVED/out-of-body", reads)); break
            vis = vis | {a}
            mn, ops, sz = decode2(a)
            if a == 0x336b4:
                out.append((path, "GENERIC-DROP(msg3 falls to 0x30fa9 ret)", reads)); break
            low = ops.lower()
            if mn == "cmp":
                m = CMP.match(ops.replace("dword ptr ", "").replace("word ptr ", ""))
                if m and m.group("reg") in R32 and R32[m.group("reg")] in lin:
                    coef, konst = lin[R32[m.group("reg")]]
                    val = int(m.group("val"), 0)
                    cur = coef * msg_id + konst
                    nxt = a + sz
                    dn = decode2(nxt)
                    if dn and dn[0] in JCOND and dn[1].split()[0].startswith("0x"):
                        t = JCOND[dn[0]](cur, val)
                        np_ = path + [f"{a:#x} cmp {m.group('reg')},{val:#x}{'' if coef==0 and konst==0 else f'(={cur})'} {dn[0]}{'T' if t else 'F'}"]
                        tt = int(dn[1].split()[0], 16)
                        if t:
                            stack.append((tt, np_, vis, dict(lin), reads))
                        else:
                            np2 = np_
                        # fallthrough continues; reads unchanged
                        reads = reads
                        path = np_
                        a = nxt + dn[2]
                        continue
            if mn == "mov":
                parts = [t.strip() for t in low.split(",", 1)]
                if len(parts) == 2:
                    d0, s0 = parts
                    if d0 in R32:
                        d32 = R32[d0]
                        if s0 in ("edx", "dx"):
                            lin[d32] = (1, 0) if d32 != "edx" or d0 == "edx" else (1, 0)
                        elif s0 in R32 and R32[s0] in lin and d32 != R32[s0]:
                            lin[d32] = lin[R32[s0]]
                        elif s0.startswith("0x") or s0.isdigit():
                            lin[d32] = (0, int(s0, 0))
                        else:
                            lin.pop(d32, None)
                    if d0 not in ("ecx", "cx") and ("ecx" in low or "cl," in low):
                        reads.append((a, mn, ops))
                    if d0 in ("ecx", "cx"):
                        pass
                    elif "ecx" in low:
                        reads.append((a, mn, ops))
                    continue
            if mn in ("inc","dec","add","sub") and ops.startswith(("eax","ecx","edx","ax","cx","dx")):
                parts = [t.strip() for t in low.split(",", 1)]
                d32 = R32.get(parts[0])
                if d32 and d32 in lin and len(parts) == 2:
                    try:
                        k = int(parts[1], 0)
                    except ValueError:
                        lin.pop(d32, None); a += sz; continue
                    c, kn = lin[d32]
                    if mn == "inc": kn += 1
                    elif mn == "dec": kn -= 1
                    elif mn == "add": kn += k
                    elif mn == "sub": kn -= k
                    lin[d32] = (c, kn)
                a += sz; continue
            if mn == "and" and ops.startswith(("eax","ax")):
                a += sz; continue
            if "ecx" in low and mn not in ("mov",):
                reads.append((a, mn, ops))
            if "ebx" in low and mn not in ("mov",):
                reads.append((a, mn, ops))
            if mn == "call":
                if ops.startswith("0x"):
                    t = int(ops.split()[0], 16)
                    if t == 0x336b4:
                        out.append((path + [f"{a:#x} call generic"], "GENERIC-DROP(msg3 falls to 0x30fa9 ret)", reads)); break
                    out.append((path + [f"{a:#x} call {t:#x}"], "CALL", reads)); break
                out.append((path + [f"{a:#x} call {ops}"], "INDIRECT-CALL", reads)); break
            if mn == "jmp":
                if ops.startswith("0x"):
                    a = int(ops.split()[0], 16); continue
                m = re.match(r"dword ptr \[(e?[a-z]+) \* 4 \+ (0x[0-9a-f]+)\]", ops)
                if m:
                    ireg, disp = R32.get(m.group(1)), int(m.group(2), 16)
                    if ireg in lin:
                        coef, konst = lin[ireg]
                        idxv = coef * msg_id + konst
                        if 0 <= idxv <= 0x40:
                            tgt = u32(disp + idxv * 4)
                            out.append((path + [f"{a:#x} jumptable[{disp:#x}][{msg_id}->{idxv}] -> {tgt:#x}"], "JUMPTABLE", reads))
                            stack.append((tgt, path + [f"{a:#x} jt[{idxv}]"], vis, dict(lin), reads))
                            break
                    out.append((path + [f"{a:#x} jmp {ops}"], "INDIRECT-JMP-unresolved", reads)); break
            if mn == "ret":
                out.append((path, "RET", reads)); break
            a += sz
    return out

for v in sorted(tables):
    h = u32(v + 8)
    res = trace(h)
    print(f"\n### table {v:#x} handler {h:#x} installs@{tables[v]:#x}")
    seen_notes = {}
    for path, note, reads in res:
        key = note.split(":")[0]
        seen_notes.setdefault(key, []).append((path, note, reads))
    for k in sorted(seen_notes):
        print(f"  {k}: {len(seen_notes[k])}")
        for path, note, reads in seen_notes[k][:8]:
            kr = [f"{x:#x} {m2} {o2}" for x, m2, o2 in reads if "ecx" in o2 or "ebx" in o2][:4]
            print("    " + " > ".join(path[-7:]))
            if kr:
                print("        REG-READS: " + " | ".join(kr))
