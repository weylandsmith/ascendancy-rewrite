#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS step 5 (v3) — msg-3 consumer trace, per-handler walk from entry.

Calling convention (MEASURED from broadcast pump fn_0x56b5c: 0x56b64 mov
[esp+8],dx; 0x56c68 mov ebx,[esp]; 0x56c6b mov ebp,[eax+0xa7]; 0x56c71 sar
edx,0x10; 0x56c74 call [ebp+8]):
  handler(eax=window, edx=msg id, ebx=arg1, ecx=arg2)
  MSG 3 (posted at pump 0x54976): ebx=[0x484c4] SCANCECODE, ecx=[0x484c6] CHAR.

Walk each handler's msg-id==3 path (fresh capstone decode at each boundary —
the global linear sweep misaligns at 0x51cc4/0x320f8; per-entry decode is
correct), following jcc trees AND `jmp dword [reg*4+disp]` jump tables (linear
index tracking), treating calls as leaves, and recording every ecx/ebx read on
the taken path. Tail-jumps out of the handler are followed as new segments.
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
LO, HI = 0x14BB0, 0x82BB0
OBJ1 = 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)

_c = {}
def decode(a):
    if a in _c:
        return _c[a]
    r = None
    if LO <= a < HI - 15:
        for ins in md.disasm(DATA[a:a+15], a):
            r = (ins.mnemonic, ins.op_str, ins.size)
            break
    _c[a] = r
    return r
def u32(a): return struct.unpack_from("<I", DATA, a)[0]

inst_re = re.compile(r"\[(?:e?[abcds]i|e?[abcds]x|ebp|esp) \+ 0xa7\]")
tables = {}
for a in range(LO, HI):
    d = decode(a)
    if d and d[0] == "mov" and inst_re.search(d[1]) and d[1].split(",")[1].strip().startswith("0x"):
        v = int(d[1].split(",")[1].strip(), 16)
        v = v + OBJ1 if v < OBJ1 else v
        tables.setdefault(v, a)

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

def trace(entry, msg_id=3, budget=3000):
    out = []
    stack = [(entry, [], frozenset(), {"edx": (1, 0)}, [], 0)]
    steps = 0
    while stack and steps < budget:
        a, path, vis, lin, reads, depth = stack.pop()
        steps += 1
        while True:
            if depth > 40:
                out.append((path, "DEPTH-CAP", reads)); break
            d = decode(a)
            if a in vis or d is None:
                out.append((path, "UNRESOLVED" if d is None else "LOOP", reads)); break
            vis = vis | {a}
            mn, ops, sz = d
            low = ops.lower()
            if a == 0x336b4:
                out.append((path + [f"{a:#x} generic"], "GENERIC-DROP", reads)); break
            if mn == "cmp":
                m = CMP.match(ops.replace("dword ptr ", "").replace("word ptr ", ""))
                if m and m.group("reg") in R32 and R32[m.group("reg")] in lin:
                    coef, konst = lin[R32[m.group("reg")]]
                    val = int(m.group("val"), 0)
                    cur = coef * msg_id + konst
                    nxt = a + sz
                    dn = decode(nxt)
                    if dn and dn[0] in JCOND and dn[1].split()[0].startswith("0x"):
                        t = JCOND[dn[0]](cur, val)
                        p2 = path + [f"{a:#x} cmp {m.group('reg')},{val:#x}"
                                     + (f"(cur={cur})" if (coef, konst) != (1, 0) else "")
                                     + f" {dn[0]}{'T' if t else 'F'}"]
                        tt = int(dn[1].split()[0], 16)
                        if t:
                            stack.append((tt, p2, vis, dict(lin), reads, depth + 1))
                        path = p2
                        a = nxt + dn[2]
                        continue
            if mn in ("mov", "movzx", "movsx", "lea", "and", "or", "xor", "add", "sub",
                      "inc", "dec", "cdq", "neg", "not", "test", "push", "pop", "xchg"):
                if mn == "mov":
                    parts = [t.strip() for t in low.split(",", 1)]
                    if len(parts) == 2:
                        d0, s0 = parts
                        if d0 in R32:
                            d32 = R32[d0]
                            if s0 in ("edx", "dx"):
                                lin[d32] = (1, 0)
                            elif s0 in R32 and R32[s0] in lin and d32 != R32[s0]:
                                lin[d32] = lin[R32[s0]]
                            elif re.fullmatch(r"0x[0-9a-f]+|\d+", s0):
                                lin[d32] = (0, int(s0, 0))
                            else:
                                lin.pop(d32, None)
                if mn in ("add", "sub", "inc", "dec"):
                    parts = [t.strip() for t in low.split(",", 1)]
                    d32 = R32.get(parts[0])
                    if d32 and d32 in lin:
                        c0, k0 = lin[d32]
                        if len(parts) == 2 and re.fullmatch(r"0x[0-9a-f]+|\d+", parts[1]):
                            k1 = int(parts[1], 0)
                            k0 += k1 if mn == "add" else -k1
                        elif mn == "inc":
                            k0 += 1
                        elif mn == "dec":
                            k0 -= 1
                        else:
                            c0 = None
                        if c0 is not None:
                            lin[d32] = (c0, k0)
                        else:
                            lin.pop(d32, None)
                if "ecx" in low or "cl," in low:
                    reads.append((a, mn, ops, "CHAR"))
                if "ebx" in low or "bl," in low:
                    reads.append((a, mn, ops, "SCAN"))
                a += sz
                continue
            if mn == "call":
                if ops.startswith("0x"):
                    t = int(ops.split()[0], 16)
                    if t == 0x336b4:
                        out.append((path + [f"{a:#x} call generic"], "GENERIC-DROP", reads)); break
                    out.append((path + [f"{a:#x} call {t:#x}"], "CALL-LEAF", reads)); break
                out.append((path + [f"{a:#x} call {ops}"], "INDIRECT-CALL", reads)); break
            if mn == "jmp":
                if ops.startswith("0x"):
                    a = int(ops.split()[0], 16)
                    continue
                m = re.match(r"dword ptr \[(e?[a-z]+) \* 4 \+ (0x[0-9a-f]+)\]", ops)
                if m:
                    ireg, disp = R32.get(m.group(1)), int(m.group(2), 16)
                    if ireg in lin and lin[ireg][0] in (0, 1):
                        c0, k0 = lin[ireg]
                        idxv = c0 * msg_id + k0
                        if 0 <= idxv <= 0x60:
                            tgt = u32(disp + idxv * 4)
                            stack.append((tgt, path + [f"{a:#x} jt[{disp:#x}][idx {idxv}] -> {tgt:#x}"],
                                          vis, dict(lin), reads, depth + 1))
                            break
                    out.append((path + [f"{a:#x} jmp {ops}"], "INDIRECT-JMP-unresolved", reads)); break
            if mn == "ret":
                out.append((path, "RET", reads)); break
            a += sz
    return out

for v in sorted(tables):
    h = u32(v + 8)
    res = trace(h)
    groups = {}
    for path, note, reads in res:
        groups.setdefault(note, []).append((path, reads))
    print(f"\n### table {v:#x} handler {h:#x} installs@{tables[v]:#x}")
    for k in sorted(groups):
        print(f"  {k}: {len(groups[k])}")
        for path, reads in groups[k][:6]:
            print("    " + " > ".join(path[-8:]))
            rr = [f"{x:#x} {m} {o}" for x, m, o, tag in reads if tag == "CHAR"][-5:]
            ss = [f"{x:#x} {m} {o}" for x, m, o, tag in reads if tag == "SCAN"][-5:]
            if rr: print("        CHAR(ecx) READS: " + " | ".join(rr))
            if ss: print("        SCAN(ebx) READS: " + " | ".join(ss))
